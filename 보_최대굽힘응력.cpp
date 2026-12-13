#include <stdio.h>  // printf, scanf, fgets, getchar 등 표준 입출력 함수 사용
#include <stdlib.h> // strtod() 함수로 문자열을 실수로 변환하며 입력 형식을 검증하기 위해 포함
#include <math.h>   // isfinite() 함수로 NaN·Inf 등 비정상 실수 입력을 거부하기 위해 포함

#define PI 3.141592653589793 // 원형 단면의 단면이차모멘트 계산에 사용할 원주율 상수

// 보의 지지 조건을 나타내는 열거형 (1: 외팔보, 2: 단순지지보)
typedef enum
{
    SUPPORT_CANTILEVER = 1, // 외팔보 (끝단 집중하중)
    SUPPORT_SIMPLY     = 2  // 단순지지보 (중앙 집중하중)
} SupportType;

// 보의 단면 형상을 나타내는 열거형 (1: 직사각형, 2: 원형)
typedef enum
{
    SECTION_RECT = 1, // 직사각형 단면 (폭 b, 높이 h)
    SECTION_CIRC = 2  // 원형 단면 (지름 d)
} CrossSection;

// 보의 기하·하중 조건과 계산 결과를 함께 저장하는 구조체
typedef struct
{
    SupportType support;  // 지지 조건 열거형
    CrossSection section; // 단면 형상 열거형
    double load_N;        // 작용 하중 P [N]
    double length_m;      // 보의 길이 L [m]
    double width_m;       // 직사각형 폭 b [m] (원형일 때는 0)
    double height_m;      // 직사각형 높이 h [m] 또는 원형 지름 d [m]
    double max_moment;    // 계산된 최대 굽힘 모멘트 M_max [N*m]
    double inertia;       // 계산된 단면이차모멘트 I [m^4]
    double max_stress;    // 계산된 최대 굽힘 응력 sigma_max [MPa]
} Beam;

// 입력 버퍼에 남은 잔여 문자를 비우는 함수
void clear_input_buffer(void)
{
    int ch; // 버퍼 문자 읽기용 변수
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// 양의 실수 1개를 줄 단위로 검증하며 입력받는 함수 (성공 시 1, EOF 시 0 반환)
int read_positive_double(const char *prompt, double *out)
{
    char buf[128]; // 한 줄 입력을 저장할 버퍼
    char *p;       // 앞쪽 공백 건너뜀 포인터
    char *end;     // strtod() 변환 종료 위치 포인터
    double val;    // 변환된 실수 값

    while (1)
    {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) // 입력 종료(EOF) 시 0 반환
        {
            return 0;
        }

        // 버퍼에 개행 문자가 없고 EOF도 아니면 긴 입력의 잔여 문자를 비우고 재입력 요구
        p = buf;
        while (*p != '\0' && *p != '\n')
        {
            p++;
        }
        if (*p != '\n' && !feof(stdin))
        {
            clear_input_buffer();
            printf("  입력이 너무 깁니다. 다시 입력하세요.\n");
            continue;
        }

        // 앞쪽 공백·탭 건너뛰기
        p = buf;
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }
        if (*p == '\n' || *p == '\r' || *p == '\0') // 빈 줄 입력 거부
        {
            printf("  숫자만 입력해야 합니다. 다시 입력하세요.\n");
            continue;
        }

        val = strtod(p, &end); // 문자열을 double로 변환하고 끝 위치 기록
        if (end == p)          // 숫자로 시작하지 않는 입력 거부
        {
            printf("  숫자만 입력해야 합니다. 다시 입력하세요.\n");
            continue;
        }

        // 뒤쪽 공백·탭 건너뛴 뒤 남은 문자가 있으면(예: 12abc) 거부
        while (*end == ' ' || *end == '\t')
        {
            end++;
        }
        if (*end != '\n' && *end != '\r' && *end != '\0')
        {
            printf("  숫자 뒤에 문자를 붙일 수 없습니다. 다시 입력하세요.\n");
            continue;
        }

        if (!isfinite(val)) // NaN, Inf, -Inf 등 유한하지 않은 값 거부
        {
            printf("  유한한 실수만 입력해야 합니다. 다시 입력하세요.\n");
            continue;
        }
        if (val <= 0.0) // 길이·하중·치수는 0보다 커야 함
        {
            printf("  0보다 큰 값을 입력해야 합니다. 다시 입력하세요.\n");
            continue;
        }

        *out = val; // 검증 통과한 양의 실수 저장
        return 1;   // 정상 입력 완료
    }
}

// 사용자로부터 보의 지지 조건, 단면 형상, 하중, 치수를 입력받는 함수
int input_beam(Beam *b)
{
    int choice; // 메뉴 선택 번호 임시 변수
    int ret;    // scanf 반환값 저장 변수

    // 1. 지지 조건 선택
    while (1)
    {
        printf("지지 조건 선택 (1: 외팔보 끝단하중, 2: 단순지지보 중앙하중): ");
        ret = scanf("%d", &choice);
        if (ret == EOF) return 0;
        clear_input_buffer();
        if (ret == 1 && (choice == SUPPORT_CANTILEVER || choice == SUPPORT_SIMPLY))
        {
            b->support = (SupportType)choice;
            break;
        }
        printf("  1 또는 2만 입력하세요.\n");
    }

    // 2. 단면 형상 선택
    while (1)
    {
        printf("단면 형상 선택 (1: 직사각형, 2: 원형): ");
        ret = scanf("%d", &choice);
        if (ret == EOF) return 0;
        clear_input_buffer();
        if (ret == 1 && (choice == SECTION_RECT || choice == SECTION_CIRC))
        {
            b->section = (CrossSection)choice;
            break;
        }
        printf("  1 또는 2만 입력하세요.\n");
    }

    // 3. 하중 및 보 길이 입력
    if (!read_positive_double("작용 하중 P [N]: ", &b->load_N)) return 0;
    if (!read_positive_double("보의 길이 L [m]: ", &b->length_m)) return 0;

    // 4. 선택된 단면 형상에 따른 단면 치수 입력
    if (b->section == SECTION_RECT)
    {
        if (!read_positive_double("단면 폭 b [m]: ", &b->width_m)) return 0;
        if (!read_positive_double("단면 높이 h [m]: ", &b->height_m)) return 0;
    }
    else
    {
        b->width_m = 0.0; // 원형 단면에서는 폭 미사용
        if (!read_positive_double("단면 지름 d [m]: ", &b->height_m)) return 0;
    }

    return 1; // 모든 입력 완료
}

// 열거형 분기를 통해 최대 굽힘 모멘트, 단면이차모멘트, 최대 굽힘 응력을 계산하는 함수
void calc_beam_stress(Beam *b)
{
    double y_max = 0.0; // 중립축에서 최외곽 섬유까지의 거리 y_max [m]

    // 1. 지지 조건에 따른 최대 굽힘 모멘트 M_max [N*m] 계산
    switch (b->support)
    {
        case SUPPORT_CANTILEVER:
            b->max_moment = b->load_N * b->length_m; // 외팔보: M_max = P * L
            break;
        case SUPPORT_SIMPLY:
            b->max_moment = (b->load_N * b->length_m) / 4.0; // 단순지지보: M_max = P * L / 4
            break;
        default:
            b->max_moment = 0.0;
            break;
    }

    // 2. 단면 형상에 따른 단면이차모멘트 I [m^4] 및 최대 거리 y_max [m] 계산
    switch (b->section)
    {
        case SECTION_RECT:
            // 직사각형 단면: I = b * h^3 / 12, y_max = h / 2
            b->inertia = (b->width_m * b->height_m * b->height_m * b->height_m) / 12.0;
            y_max = b->height_m / 2.0;
            break;
        case SECTION_CIRC:
            // 원형 단면: I = pi * d^4 / 64, y_max = d / 2
            b->inertia = (PI * b->height_m * b->height_m * b->height_m * b->height_m) / 64.0;
            y_max = b->height_m / 2.0;
            break;
        default:
            b->inertia = 1.0;
            y_max = 0.0;
            break;
    }

    // 3. 최대 굽힘 응력 계산: sigma_max [Pa] = M_max * y_max / I, MPa 단위로 변환 (/ 1e6)
    b->max_stress = ((b->max_moment * y_max) / b->inertia) / 1000000.0;
}

// 입력된 지지 조건·단면 형상과 치수를 텍스트(ASCII) 기호로 출력하는 함수
void print_beam_diagram(const Beam *b)
{
    printf("\n");
    if (b->support == SUPPORT_CANTILEVER)
    {
        printf("[보 형상 개략도 - 외팔보 (끝단 집중하중)]\n");
        printf("                          P = %.2f N\n", b->load_N);
        printf("                                |\n");
        printf("                                v\n");
        printf("||+-----------------------------+\n");
        printf("||+-----------------------------+\n");
        printf("  |<-------- L = %.3f m ------>|\n", b->length_m);
    }
    else
    {
        printf("[보 형상 개략도 - 단순지지보 (중앙 집중하중)]\n");
        printf("               P = %.2f N\n", b->load_N);
        printf("                    |\n");
        printf("                    v\n");
        printf("  +-----------------+-----------------+\n");
        printf("  +-----------------+-----------------+\n");
        printf(" /_\\                                 /_\\\n");
        printf("  |<---------- L = %.3f m ---------->|\n", b->length_m);
    }

    printf("\n");
    if (b->section == SECTION_RECT)
    {
        printf("[단면 형상 개략도 - 직사각형 단면]\n");
        printf("   +------------+\n");
        printf("   |            |  ^\n");
        printf("  -|------------|- | h = %.4f m\n", b->height_m);
        printf("   |            |  v\n");
        printf("   +------------+\n");
        printf("   <b = %.4f m>\n", b->width_m);
    }
    else
    {
        printf("[단면 형상 개략도 - 원형 단면]\n");
        printf("      .------.\n");
        printf("    .'        '.  ^\n");
        printf("   -|----------|- | d = %.4f m\n", b->height_m);
        printf("    '.        .'  v\n");
        printf("      '------'\n");
    }
}

// 계산된 보의 조건과 최대 굽힘 응력 결과를 출력하는 함수
void print_beam_result(const Beam *b)
{
    print_beam_diagram(b); // 결과 수치 위에 보·단면 텍스트 도해 출력

    printf("\n[보 최대 굽힘 응력 계산 결과]\n");
    printf("지지 조건        : %s\n",
           b->support == SUPPORT_CANTILEVER ? "외팔보 (끝단 집중하중)" : "단순지지보 (중앙 집중하중)");
    printf("단면 형상        : %s\n",
           b->section == SECTION_RECT ? "직사각형 단면" : "원형 단면");
    printf("하중 P / 길이 L  : %.2f N / %.3f m\n", b->load_N, b->length_m);
    if (b->section == SECTION_RECT)
    {
        printf("단면 치수(b x h) : %.4f m x %.4f m\n", b->width_m, b->height_m);
    }
    else
    {
        printf("단면 지름(d)     : %.4f m\n", b->height_m);
    }
    printf("최대 굽힘 모멘트 : %.4f N*m\n", b->max_moment);
    printf("단면이차모멘트 I : %.6e m^4\n", b->inertia);
    printf("최대 굽힘 응력   : %.4f MPa\n", b->max_stress);
}

// 프로그램 종료 전 Enter 입력을 대기하는 함수
void wait_for_exit(void)
{
    printf("\n-----------Press Enter to exit-----------\n");
    getchar(); // 실행 창이 바로 닫히지 않도록 대기
}

int main(void)
{
    Beam beam; // 보의 조건과 결과를 담을 구조체 변수 선언

    if (!input_beam(&beam)) // 조건 및 치수 입력 (EOF 시 정상 종료)
    {
        return 0;
    }
    calc_beam_stress(&beam);  // 최대 굽힘 모멘트, 단면이차모멘트, 최대 굽힘 응력 계산
    print_beam_result(&beam); // 결과 출력
    wait_for_exit();          // 종료 대기

    return 0; // 프로그램 정상 종료
}

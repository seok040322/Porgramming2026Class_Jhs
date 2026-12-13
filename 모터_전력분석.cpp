#include <stdio.h> // fopen, fgets, fscanf, fprintf, fclose, printf 등 표준 입출력 함수 사용
#include <math.h>  // sqrt() 함수를 사용해 표준편차를 계산하기 위해 포함

#define MAX_SAMPLES  100                // 읽어들일 수 있는 최대 데이터 개수
#define MAX_PATH_LEN 512                // 파일 경로 문자열 버퍼 최대 길이
#define INPUT_FILE   "motor_data.txt"   // 입력 데이터 파일명
#define OUTPUT_FILE  "motor_result.txt" // 출력 결과를 저장할 파일명

// 측정 항목 구분용 열거형 (전압, 전류, 전력 통계 계산 공통 처리)
typedef enum
{
    METRIC_VOLTAGE = 0,
    METRIC_CURRENT = 1,
    METRIC_POWER   = 2
} MetricType;

// 모터의 한 시점 측정값과 계산된 전력을 저장하는 구조체
typedef struct
{
    double time_s;  // 측정 시간 [s]
    double voltage; // 모터 전압 [V]
    double current; // 모터 전류 [A]
    double power;   // 계산된 전력 P = V * I [W]
} MotorSample;

// 평균, 분산, 표준편차 통계 결과를 저장하는 구조체
typedef struct
{
    double mean;     // 평균
    double variance; // 분산
    double std_dev;  // 표준편차
} Stats;

// 실행 파일 경로(argv[0])에서 마지막 '\' 또는 '/'까지를 잘라 실행 폴더 경로를 dir에 저장하는 함수
void get_exe_dir(const char *exe_path, char *dir, int dir_size)
{
    int i = 0;        // 문자열 복사 인덱스
    int last_sep = -1; // 마지막 경로 구분자의 위치 (없으면 -1)

    while (exe_path[i] != '\0' && i < dir_size - 1)
    {
        dir[i] = exe_path[i];
        if (exe_path[i] == '\\' || exe_path[i] == '/')
        {
            last_sep = i; // 구분자 위치 기억
        }
        i++;
    }
    dir[last_sep + 1] = '\0'; // 구분자 다음에서 잘라 폴더 경로만 남김 (구분자가 없으면 빈 문자열)
}

// 폴더 경로 dir 뒤에 파일명 name을 이어 붙여 전체 경로를 out에 저장하는 함수
void make_path(const char *dir, const char *name, char *out, int out_size)
{
    int i = 0; // out 쓰기 인덱스
    int j = 0; // name 읽기 인덱스

    while (dir[i] != '\0' && i < out_size - 1) // 폴더 경로 복사
    {
        out[i] = dir[i];
        i++;
    }
    while (name[j] != '\0' && i < out_size - 1) // 파일명 이어 붙이기
    {
        out[i++] = name[j++];
    }
    out[i] = '\0';
}

// 입력 파일에서 헤더를 건너뛰고 시간·전압·전류 데이터를 읽어 개수를 반환하는 함수
int load_motor_data(const char *filename, MotorSample samples[], int max_count)
{
    FILE *fp;         // 파일 포인터 선언
    char header[128]; // 첫 줄 헤더 문자열을 건너뛰기 위한 버퍼
    int count = 0;    // 실제로 읽은 데이터 행 개수

    fp = fopen(filename, "r"); // 읽기 모드로 파일 열기
    if (fp == NULL)
    {
        printf("오류: '%s' 파일을 열 수 없습니다.\n", filename);
        return -1;
    }

    // 첫 번째 줄(time_s,voltage_V,current_A) 건너뛰기
    if (fgets(header, sizeof(header), fp) == NULL)
    {
        fclose(fp);
        return 0;
    }

    // 쉼표(,)로 구분된 3개의 실수(시간, 전압, 전류)를 반복해서 읽기
    while (count < max_count &&
           fscanf(fp, "%lf,%lf,%lf", &samples[count].time_s,
                  &samples[count].voltage, &samples[count].current) == 3)
    {
        samples[count].power = 0.0; // 전력 필드는 추후 계산 전 0으로 초기화
        count++;                    // 유효 데이터 수 증가
    }

    fclose(fp); // 파일 닫기
    return count;
}

// 읽어들인 전압과 전류로 각 시점의 전력(P = V * I)을 계산하는 함수
void compute_powers(MotorSample samples[], int count)
{
    int i; // 반복문 제어 변수

    for (i = 0; i < count; i++)
    {
        samples[i].power = samples[i].voltage * samples[i].current; // P = V * I [W]
    }
}

// 지정된 항목(전압/전류/전력)의 값을 꺼내는 보조 함수
double get_metric_value(const MotorSample *s, MetricType type)
{
    switch (type)
    {
        case METRIC_VOLTAGE: return s->voltage;
        case METRIC_CURRENT: return s->current;
        case METRIC_POWER:   return s->power;
    }
    return 0.0;
}

// 지정된 항목에 대한 평균, 모분산(N), 모표준편차를 계산해 Stats 구조체에 저장하는 함수
void calc_stats(const MotorSample samples[], int count, MetricType type, Stats *out)
{
    int i;             // 반복문 제어 변수
    double sum = 0.0;  // 합계 누적 변수
    double sq_sum = 0.0; // 편차 제곱합 누적 변수
    double diff;       // (측정값 - 평균) 편차 임시 변수

    // 1. 평균 계산
    for (i = 0; i < count; i++)
    {
        sum += get_metric_value(&samples[i], type);
    }
    out->mean = sum / count;

    // 2. 분산 및 표준편차 계산 (측정 데이터 전체 N개 기준)
    for (i = 0; i < count; i++)
    {
        diff = get_metric_value(&samples[i], type) - out->mean;
        sq_sum += diff * diff;
    }
    out->variance = sq_sum / count;    // 분산 = 편차 제곱합 / N
    out->std_dev  = sqrt(out->variance); // 표준편차 = sqrt(분산)
}

// 읽어들인 데이터와 전력, 통계 결과를 지정된 출력 스트림(콘솔 또는 파일)에 출력하는 함수
void write_report(FILE *stream, const MotorSample samples[], int count,
                  const Stats *v_stat, const Stats *i_stat, const Stats *p_stat)
{
    int i; // 반복문 제어 변수

    fprintf(stream, "=== 모터 전압·전류·전력 측정 데이터 (총 %d개) ===\n", count);
    fprintf(stream, "   시간(s)    전압(V)    전류(A)    전력(W)\n");
    for (i = 0; i < count; i++)
    {
        fprintf(stream, "  %7.1f   %8.2f   %8.3f   %8.3f\n",
                samples[i].time_s, samples[i].voltage, samples[i].current, samples[i].power);
    }

    fprintf(stream, "\n=== 통계 요약 (모분산/모표준편차, N = %d 기준) ===\n", count);
    fprintf(stream, "  항목         평균         분산       표준편차\n");
    fprintf(stream, "  전압(V)   %9.4f   %10.6f   %10.6f\n",
            v_stat->mean, v_stat->variance, v_stat->std_dev);
    fprintf(stream, "  전류(A)   %9.4f   %10.6f   %10.6f\n",
            i_stat->mean, i_stat->variance, i_stat->std_dev);
    fprintf(stream, "  전력(W)   %9.4f   %10.6f   %10.6f\n",
            p_stat->mean, p_stat->variance, p_stat->std_dev);
}

// 계산된 전체 보고서를 txt 파일로 저장하는 함수 (성공 시 1, 실패 시 0 반환)
int save_report_file(const char *filename, const MotorSample samples[], int count,
                     const Stats *v_stat, const Stats *i_stat, const Stats *p_stat)
{
    FILE *fp; // 출력 파일 포인터 선언

    fp = fopen(filename, "w"); // 쓰기 모드로 결과 파일 열기
    if (fp == NULL)
    {
        printf("오류: '%s' 파일을 저장할 수 없습니다.\n", filename);
        return 0;
    }

    write_report(fp, samples, count, v_stat, i_stat, p_stat); // 파일 스트림으로 결과 기록
    fclose(fp); // 파일 닫기
    return 1;
}

// 프로그램 종료 전 Enter 입력을 대기하는 함수
void wait_for_exit(void)
{
    printf("\n-----------Press Enter to exit-----------\n");
    getchar(); // 실행 창이 바로 닫히지 않도록 대기
}

int main(int argc, char *argv[])
{
    char exe_dir[MAX_PATH_LEN];       // 실행 파일(.exe)이 있는 폴더 경로
    char input_path[MAX_PATH_LEN];    // 실행 폴더 기준 입력 파일 전체 경로
    char output_path[MAX_PATH_LEN];   // 실행 폴더 기준 결과 파일 전체 경로
    MotorSample samples[MAX_SAMPLES]; // 측정 데이터를 저장할 구조체 배열
    Stats v_stat, i_stat, p_stat;     // 전압, 전류, 전력의 통계 결과 구조체
    int count;                        // 실제로 읽은 데이터 개수

    // 0. argv[0](실행 파일 경로)에서 실행 폴더를 구해 입력·결과 파일 경로 생성
    if (argc > 0 && argv[0] != NULL)
    {
        get_exe_dir(argv[0], exe_dir, MAX_PATH_LEN);
    }
    else
    {
        exe_dir[0] = '\0'; // 실행 경로를 알 수 없으면 현재 작업 폴더 기준
    }
    make_path(exe_dir, INPUT_FILE, input_path, MAX_PATH_LEN);
    make_path(exe_dir, OUTPUT_FILE, output_path, MAX_PATH_LEN);

    // 1. txt 파일에서 전압·전류 데이터 읽기
    count = load_motor_data(input_path, samples, MAX_SAMPLES);
    if (count <= 0)
    {
        printf("처리할 데이터가 없습니다.\n");
        wait_for_exit();
        return 1;
    }

    // 2. 각 시점의 전력(P = V * I) 계산
    compute_powers(samples, count);

    // 3. 전압, 전류, 전력의 평균·분산·표준편차 계산
    calc_stats(samples, count, METRIC_VOLTAGE, &v_stat);
    calc_stats(samples, count, METRIC_CURRENT, &i_stat);
    calc_stats(samples, count, METRIC_POWER,   &p_stat);

    // 4. 콘솔 화면에 결과 출력 및 txt 파일로 저장 (저장된 전체 경로 함께 출력)
    write_report(stdout, samples, count, &v_stat, &i_stat, &p_stat);
    if (save_report_file(output_path, samples, count, &v_stat, &i_stat, &p_stat))
    {
        printf("\n결과가 다음 경로에 저장되었습니다:\n  %s\n", output_path);
    }

    wait_for_exit(); // 종료 대기
    return 0;        // 프로그램 정상 종료
}

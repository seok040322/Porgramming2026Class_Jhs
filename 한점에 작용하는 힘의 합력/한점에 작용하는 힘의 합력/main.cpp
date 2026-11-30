#include <stdio.h>
#include <math.h>

//힘의 크기: 배열 f는 포인터(double *)로 전달됨
double Mag(double (*f)) 
{
    return sqrt((f[0] * f[0]) + (f[1] * f[1]) + (f[2] * f[2]));
}

//정렬로 가장 큰 힘의 케이블 번호 찾기 (번호표 idx를 크기순으로 정렬)
int FindLargest(double (*f)[3], int n)  //열이 3개인 2차원 배열(4x3 행렬)을 가리키는 배열 포인터
{
    int idx[4] = { 0, 1, 2, 3 }, i, j, t;  // 케이블 번호표(0~3번) 준비

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (Mag(f[idx[j]]) < Mag(f[idx[j + 1]]))
            {   

                // 앞 번호 케이블의 힘이 뒷 번호 케이블의 힘보다 작으면
                t = idx[j];   // 두 번호표의 위치를 서로 맞바꿈 (내림차순 정렬)
                idx[j] = idx[j + 1]; 
                idx[j + 1] = t;  

            }

        }

    }

    return idx[0];  // 내림차순 정렬 후 맨 앞(0번)에 있는 가장 큰 힘의 케이블 번호 반환

}

int main(void) 
{
    const char* strCableName[4] = { "Cable-1", "Cable-2", "Cable-3", "Cable-4" }; //const를 사용해서 바꿀수 없는 ("Cable-1" ~ "Cable-4") 4개를 가리키는 포인터 배열을 선언
    
    // 4개 케이블의 [Fx, Fy, Fz] 힘 성분(단위: N)을 저장한 2차원 배열
    double dArrCableForce[4][3] = { {120.0,  50.0,  -30.0}, //Cable-1
                                   {-80.0, 140.0,   60.0},  //Cable-2
                                   { 45.0, -95.0,  110.0},  //Cable-3
                                   {-60.0, -70.0, -150.0} }; //Cable-4
    double r[3] = { 0, 0, 0 };
    int i, j, k;

    printf("%-9s%8s%8s%8s |%8s\n", "Force", "Fx", "Fy", "Fz", "|F| [N]");
    for (i = 0; i < 4; i++) 
    {
       
        for (j = 0; j < 3; j++) r[j] = dArrCableForce[i][j] + r[j];  //합력 누적 
        printf("%-9s%8.1f%8.1f%8.1f |%8.1f\n", strCableName[i], dArrCableForce[i][0], dArrCableForce[i][1], dArrCableForce[i][2], Mag(dArrCableForce[i]));
   
    }

    printf("%-9s%8.1f%8.1f%8.1f |%8.1f\n", "Resultant", r[0], r[1], r[2], Mag(r));

    k = FindLargest(dArrCableForce, 4);
    printf("Largest force : %s (%.1f N)\n", strCableName[k], Mag(dArrCableForce[k]));

    return 0;
}
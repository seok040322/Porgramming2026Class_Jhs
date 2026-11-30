#include <stdio.h>
#include "random.h"

#define ARRAY_SIZE 10

// 정렬 방식 선택
int input(void)
{
    int Input_Selection = 0;

    printf("Please select a method for organizing the numbers.\n");
    printf("Ascending order : 1\n");
    printf("Descending order : 2\n");

    scanf_s("%d", &Input_Selection);

    return Input_Selection;
}

// 오름차순, 내림차순 정렬 함수
void SortArray(int arr[], int size, int selection)
{
    int temp = 0;

    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if ((selection == 1 && arr[i] > arr[j]) ||
                (selection == 2 && arr[i] < arr[j]))
            {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main(void)
{
    // 난수 시드 생성
    GenRandSeed();

    // 크기가 10인 배열 선언
    int arr[ARRAY_SIZE] = { 0 };

    // 배열에 난수 저장
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        arr[i] = (int)GenRandNum(201) - 100;
    }

    // 정렬 전 배열 출력
    printf("Before sorting:\n");

    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("arr[%d] = %d\n", i, arr[i]);
    }
    
    //숫자 정리 방식 입력
    int selection = input();

    while (selection != 1 && selection != 2)
    {
        printf("Invalid selection. Please try again.\n\n");
        selection = input(); // 다시 입력받기
    }

    // 정렬 함수 호출
    SortArray(arr, ARRAY_SIZE, selection);

    // 정렬 후 배열 출력
    printf("\nAfter sorting:\n");

    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    system("pause");
    return 0;
}

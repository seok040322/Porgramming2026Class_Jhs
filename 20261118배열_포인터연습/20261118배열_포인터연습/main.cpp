#include <stdio.h>

#define ARRAY_SIZE 10

void swap(int* pa, int* pb)
{
	int nTemp;

	nTemp = *pa;
	*pa = *pb;
	*pb = nTemp;

	return;
}

void Print_array(const int* pArr, int nSize)
{
	for (int i = 0; i < nSize; i++)
	{
		printf("%d_", *(pArr + i));  //pArr[i]);
	}
	printf("\n");
	return;
}

void bubble_sort(int* pArr, int nSize) //자료 오름차순 정리기능
{
	for (int i = 0; i < nSize - 1; i++)
	{
		for (int j = 0; j < nSize - 1 - i; j++)
		{

			if (pArr[j] < pArr[j + 1])
			{
				swap(&pArr[j], &pArr[j + 1]);
			}
		}
	}
	return;
}

int main(void)
{
	int nARRData[ARRAY_SIZE] = { 42, 7, 93, 15, 68, 3, 81, 29, 56, 10 };

	printf("before bubble_sort : \n");
	Print_array(nARRData, sizeof(nARRData) / sizeof(nARRData[0]));

	printf("\nsorting...\n");

	// 누락되었던 bubble_sort 함수 호출 추가!
	bubble_sort(nARRData, sizeof(nARRData) / sizeof(nARRData[0]));

	Print_array(nARRData, sizeof(nARRData) / sizeof(nARRData[0]));

	printf("after bubble_sort : \n");
	Print_array(nARRData, sizeof(nARRData) / sizeof(nARRData[0]));

	return 0;
}
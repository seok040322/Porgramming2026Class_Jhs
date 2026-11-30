#include <stdio.h>

#define DATA_AIZE 5

int main(void)
{
	int arrData[DATA_AIZE] = { 75, 82, 83, 60, 50 };
	int *ptData = arrData;

	for (int i = 0; i < DATA_AIZE; i++)
	{
		printf("arrData[%d]=%d\n",i, arrData[i]);
		printf("arrData[%d]=%d\n",i, *(arrData+i));
		printf("arrData[%d]=%d\n",i, ptData[i]);
		printf("arrData[%d]=%d\n", i, *(ptData+i));
		printf("arrData[%d]=%d\n", i, ptData[i]);
		printf("arrData[%d]=%x\n", i, &arrData[i]);

	}
	return 0;
}
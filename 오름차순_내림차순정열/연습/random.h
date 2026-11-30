#ifndef RANDNUM_H
#define RANDNUM_H

#include <stdlib.h>
#include <time.h>

#define END_COND 999

//난수 시드 생성
static inline void GenRandSeed(void) 
{
    srand((unsigned int)time(NULL));
}

//배열에 난수 저장
static inline unsigned int GenRandNum(unsigned int nRange) 
{
    unsigned int nRes = 0;
    unsigned int nNum = rand();

    nRes = nNum % nRange;

    return nRes;
}

#endif

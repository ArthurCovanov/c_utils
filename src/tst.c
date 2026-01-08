/*************************************/
/* Name        : c_utils.c           */
/* Author      : Arthur Covanov      */
/* Version     : 0.1                 */
/* Copyright   : GPL                 */
/* Description : Usefull tools for C */
/*************************************/

#include "c_utils/tst.h"

C_UTILS_API int test1(int a, int b)
{
#ifdef DYNAMIC_API_COMPILATION
	return a+b;
#else
	return a-b;
#endif
}

C_UTILS_API int test2(int a, int b)
{
#ifdef DYNAMIC_API_COMPILATION
	return a*b;
#else
	return a/b;
#endif
}

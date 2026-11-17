/**
 * @file    tst.c
 * @brief   Implementation of the c_utils test helpers.
 *
 * @details Defines test1() and test2(). Their behaviour depends on whether
 *          DYNAMIC_API_COMPILATION is defined; see c_utils/tst.h.
 *
 * @par Français
 *          Implémentation des utilitaires de test de c_utils. Définit test1()
 *          et test2(), dont le comportement dépend de DYNAMIC_API_COMPILATION ;
 *          voir c_utils/tst.h.
 *
 * @note    c_utils (Abyssal Engine)
 */

#include "c_utils/tst.h"

/**
 * @brief   Implementation of test1().
 * @see     test1() in c_utils/tst.h for the full contract.
 */
C_UTILS_API int test1(int a, int b)
{
#ifdef DYNAMIC_API_COMPILATION
	return a+b;
#else
	return a-b;
#endif
}

/**
 * @brief   Implementation of test2().
 * @see     test2() in c_utils/tst.h for the full contract.
 * @warning Division by zero in static builds, see the header.
 */
C_UTILS_API int test2(int a, int b)
{
#ifdef DYNAMIC_API_COMPILATION
	return a*b;
#else
	return a/b;
#endif
}

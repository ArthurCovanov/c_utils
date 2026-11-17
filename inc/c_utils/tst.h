/**
 * @file    tst.h
 * @brief   Public interface of the c_utils test helpers.
 *
 * @details Declares two small arithmetic helpers, test1() and test2(), whose
 *          operation depends on whether DYNAMIC_API_COMPILATION is defined.
 *          They are called by main.c as a smoke test. Also defines the
 *          platform macros PRINT_SIZE_T and C_UTILS_API (see IO_utils.h).
 *
 * @par Français
 *          Interface publique des utilitaires de test de c_utils : deux petites
 *          fonctions arithmétiques, test1() et test2(), dont l'opération dépend
 *          de la définition de DYNAMIC_API_COMPILATION. Appelées par main.c.
 *          Définit aussi les macros PRINT_SIZE_T et C_UTILS_API.
 *
 * @todo    The intended purpose of test1() and test2() is not documented.
 *          Confirm they are scaffolding and should remain in the public API.
 *
 * @note    c_utils (Abyssal Engine)
 */

#ifndef INC_TST_H_
#define INC_TST_H_

/**
 * @brief   Format fragment used to print a size_t (without the leading '%').
 *
 * @par Français
 *          Fragment de format pour afficher un size_t (sans le '%' initial).
 *
 * @details Expands to PRIu64 or PRIu32 on Windows (64 or 32 bit), and to
 *          "zu" elsewhere. PRIu64/PRIu32 come from <inttypes.h>, which this
 *          header does not include.
 *
 * @warning On Windows, the user must include <inttypes.h> before using it.
 */
/**
 * @brief   Symbol visibility and DLL import/export specifier of the API.
 *
 * @par Français
 *          Spécificateur de visibilité des symboles et d'import/export DLL
 *          de l'API publique.
 *
 * @details Windows: __declspec(dllexport) when C_UTILS_EXPORTS is defined
 *          (building the DLL), __declspec(dllimport) when
 *          DYNAMIC_API_COMPILATION is defined (using the DLL), empty otherwise
 *          (static build). Other platforms: visibility("default").
 */
#ifdef _WIN32
#	ifdef _WIN64
#		define PRINT_SIZE_T PRIu64
#	else
#		define PRINT_SIZE_T PRIu32
#	endif
#	ifdef DYNAMIC_API_COMPILATION
#		ifdef C_UTILS_EXPORTS
#			define C_UTILS_API __declspec(dllexport)
#		else
#			define C_UTILS_API __declspec(dllimport)
#		endif
#	else
#		define C_UTILS_API
#	endif
#else
#	define PRINT_SIZE_T "zu"
#	define C_UTILS_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>

/**
 * @brief   Add or subtract two integers depending on the build mode.
 *
 * @par Français
 *          Additionne ou soustrait deux entiers selon le mode de compilation.
 *
 * @param[in]     a  First operand.
 * @param[in]     b  Second operand.
 * @return  a + b when DYNAMIC_API_COMPILATION is defined, a - b otherwise.
 *
 * @warning The result depends on DYNAMIC_API_COMPILATION, so static and
 *          dynamic builds return different values.
 */
C_UTILS_API int test1(int a, int b);

/**
 * @brief   Multiply or divide two integers depending on the build mode.
 *
 * @par Français
 *          Multiplie ou divise deux entiers selon le mode de compilation.
 *
 * @param[in]     a  Dividend or first factor.
 * @param[in]     b  Divisor or second factor.
 * @return  a * b when DYNAMIC_API_COMPILATION is defined, a / b otherwise.
 *
 * @warning In static builds, b == 0 causes a division by zero (undefined
 *          behaviour).
 */
C_UTILS_API int test2(int a, int b);

#ifdef __cplusplus
}
#endif

#endif /* INC_TST_H_ */

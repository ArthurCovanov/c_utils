/**
 * @file    string_utils.h
 * @brief   Public interface of the c_utils string helpers.
 *
 * @details Declares stprintf(), a sprintf-like function that allocates its
 *          result, and is_string_in_strings_array(), a linear search in an
 *          array of strings. Also defines the platform macros PRINT_SIZE_T and
 *          C_UTILS_API (see IO_utils.h).
 *
 * @par Français
 *          Interface publique des utilitaires de chaînes de c_utils :
 *          stprintf(), variante de sprintf qui alloue son résultat, et
 *          is_string_in_strings_array(), recherche linéaire dans un tableau de
 *          chaînes. Définit aussi les macros PRINT_SIZE_T et C_UTILS_API.
 *
 * @note    c_utils (Abyssal Engine)
 */

#ifndef INC_STRING_UTILS_H_
#define INC_STRING_UTILS_H_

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
 * @brief   Format a string into a newly allocated buffer (sprintf-like).
 *
 * @par Français
 *          Formate une chaîne dans un tampon nouvellement alloué (type sprintf).
 *
 * @param[out]    _Dest    Receives the address of the allocated, NUL-terminated
 *                         result. Not assigned on the error paths (see @warning).
 * @param[in]     _Format  printf-style format string.
 * @param[in]     ...      Arguments consumed by _Format.
 * @return  On success, the number of characters written (excluding the
 *          terminating NUL). The caller must free(*_Dest). On a sizing error,
 *          a negative value is returned and *_Dest is untouched.
 *
 * @warning The buffer is sized by a first vsnprintf() pass, then filled by an
 *          unbounded vsprintf(). This is only safe if both passes produce the
 *          same output.
 * @warning The malloc() result is not checked: a NULL allocation is
 *          dereferenced.
 * @warning If the second pass fails or its length differs from the first,
 *          the buffer is freed, *_Dest is not assigned and the (possibly
 *          non-negative) count is returned. A non-negative value does not
 *          always mean success.
 * @todo    __restrict__ is a GCC/Clang extension, not ISO C; consider the
 *          standard restrict keyword if C99 is required.
 */
C_UTILS_API int stprintf(char ** __restrict__ _Dest, const char * __restrict__ _Format, ...);

/**
 * @brief   Find the index of a string in an array of strings.
 *
 * @par Français
 *          Recherche l'indice d'une chaîne dans un tableau de chaînes.
 *
 * @param[in]     searched_string  NUL-terminated string to look for.
 * @param[in]     strings_array    Array of size NUL-terminated strings.
 * @param[in]     size             Number of elements in strings_array.
 * @return  Index of the first element equal (strcmp) to searched_string, or -1
 *          if it is not found or if searched_string or strings_array is NULL.
 *
 * @warning `size < 0` is always false for size_t, so that check never fires.
 * @warning A NULL element in strings_array is passed to strcmp(), which is
 *          undefined behaviour.
 */
C_UTILS_API int is_string_in_strings_array(const char* searched_string, char** strings_array, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* INC_STRING_UTILS_H_ */

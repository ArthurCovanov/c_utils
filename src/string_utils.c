/**
 * @file    string_utils.c
 * @brief   Implementation of the c_utils string helpers.
 *
 * @details Defines stprintf() and is_string_in_strings_array(), whose public
 *          contracts are documented in c_utils/string_utils.h.
 *
 * @par Français
 *          Implémentation des utilitaires de chaînes de c_utils. Définit
 *          stprintf() et is_string_in_strings_array(), dont le contrat public
 *          est documenté dans c_utils/string_utils.h.
 *
 * @note    c_utils (Abyssal Engine)
 */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "c_utils/string_utils.h"

/**
 * @brief   Implementation of stprintf().
 * @see     stprintf() in c_utils/string_utils.h for the full contract.
 * @warning Unchecked malloc() and unbounded vsprintf(), see the header.
 */
C_UTILS_API int stprintf(char ** __restrict__ _Dest, const char * __restrict__ _Format, ...)
{
	va_list arg;
	int size = 0;
	int done = 0;
	char *result = NULL;

	va_start (arg, _Format);
	size = vsnprintf(NULL, size, _Format, arg);
	va_end (arg);

	if(size < 0)
		return size;

	result = (char*) malloc((size+1)*sizeof(char));
	result[0]='\0';

	va_start (arg, _Format);
	done = vsprintf(result, _Format, arg);
	va_end (arg);

	if(done < 0 || done != size)
	{
		free(result);
		result = NULL;
		return done;
	}

	result[done] = '\0';

	*_Dest = result;
	return done;
}

/**
 * @brief   Implementation of is_string_in_strings_array().
 * @see     is_string_in_strings_array() in c_utils/string_utils.h.
 * @warning `size < 0` never fires for size_t, see the header.
 */
C_UTILS_API int is_string_in_strings_array(const char* searched_string, char** strings_array, size_t size)
{
	if(NULL == searched_string || NULL == strings_array || size < 0)
		return -1;
	size_t i = 0;
	for (i = 0; i < size; i++)
	{
		if (!strcmp(searched_string, strings_array[i]))
			return i;
	}
	return -1;
}

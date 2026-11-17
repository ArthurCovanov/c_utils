/**
 * @file    IO_utils.h
 * @brief   Public interface of the c_utils file I/O helpers.
 *
 * @details Currently declares no function. It defines the platform macros
 *          PRINT_SIZE_T and C_UTILS_API, which are shared with the other
 *          c_utils headers.
 *
 * @par Français
 *          Interface publique des utilitaires d'entrée/sortie fichiers de
 *          c_utils. Aucune fonction n'est déclarée pour le moment : le fichier
 *          définit les macros de plateforme PRINT_SIZE_T et C_UTILS_API,
 *          partagées avec les autres en-têtes de c_utils.
 *
 * @todo    No I/O function is declared yet. Confirm whether this header is a
 *          placeholder or is expected to gain declarations.
 *
 * @note    c_utils (Abyssal Engine)
 */

#ifndef INC_IO_UTILS_H_
#define INC_IO_UTILS_H_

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

#ifdef __cplusplus
}
#endif

#endif /* INC_IO_UTILS_H_ */

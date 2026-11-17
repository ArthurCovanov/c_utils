/**
 * @file    main.c
 * @brief   Demo executable exercising a few c_utils functions.
 *
 * @details Prints a greeting, the results of test1() and test2(), and the
 *          formatted string produced by stprintf(). It is a manual smoke test
 *          of the library and is not part of the library API.
 *
 * @par Français
 *          Exécutable de démonstration utilisant quelques fonctions de c_utils :
 *          affiche un message d'accueil, les résultats de test1() et test2(),
 *          et la chaîne formatée par stprintf(). Test de fumée manuel, hors API.
 *
 * @note    c_utils (Abyssal Engine)
 */

#include <stdio.h>
#include <stdlib.h>

#include <c_utils/tst.h>
#include <c_utils.h>

/**
 * @brief   Program entry point: prints a few c_utils results.
 *
 * @par Français
 *          Point d'entrée du programme : affiche quelques résultats de c_utils.
 *
 * @param[in]     argc  Argument count (unused).
 * @param[in]     argv  Argument vector (unused).
 * @return  EXIT_SUCCESS.
 *
 * @warning tstptr is an uninitialised char**, but stprintf() writes through
 *          *_Dest, so the call dereferences an indeterminate pointer
 *          (undefined behaviour). It should be a char* whose address is passed.
 *          Not fixed here (comments-only change).
 */
int main(int argc, char** argv)
{
	printf("Hello\n");
	printf("%i\n", test1(4,2));
	printf("%i\n", test2(4,2));
	char** tstptr;
	stprintf(tstptr, "TST %i", test1(6,3));
	printf("%s\n", *tstptr);
	free(*tstptr);
	return EXIT_SUCCESS;
}

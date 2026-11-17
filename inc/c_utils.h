/**
 * @file    c_utils.h
 * @brief   Umbrella header of the c_utils library.
 *
 * @details Includes the public c_utils headers (IO_utils.h and
 *          string_utils.h). The extern "C" block guards C++ builds so that
 *          C++ code can link against the library; the sub-headers also carry
 *          their own extern "C" guards.
 *
 * @par Français
 *          En-tête général de la bibliothèque c_utils : inclut les en-têtes
 *          publics (IO_utils.h, string_utils.h). Le bloc extern "C" permet
 *          l'édition de liens depuis du code C++ ; les sous-en-têtes ont
 *          également leurs propres blocs extern "C".
 *
 * @todo    The extern "C" block is empty: the includes are placed before it,
 *          so it wraps no declaration. Check whether the includes should be
 *          moved inside the block (sub-headers already guard themselves).
 *
 * @note    c_utils (Abyssal Engine)
 */

#ifndef INC_C_UTILS_H_
#define INC_C_UTILS_H_

#include "c_utils/IO_utils.h"
#include "c_utils/string_utils.h"

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef __cplusplus
}
#endif

#endif /* INC_C_UTILS_H_ */

/**
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries.
 *
 * Subject to your compliance with these terms, you may use Microchip
 * software and any derivatives exclusively with Microchip products.
 * It is your responsibility to comply with third party license terms
 * applicable to your use of third party software (including open
 * source software) that may accompany Microchip software.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES,
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE,
 * INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,
 * MERCHANTABILITY, AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL,
 * PUNITIVE, INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE
 * OF ANY KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED,
 * EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE
 * DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW,
 * MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN ANY WAY RELATED TO
 * THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY, THAT YOU
 * HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * @file        nonsecure_entry.c
 * @ingroup     trng_demo
 * @brief       Implements hooks for Non-secure application.
 * @details     This file implements Non-secure callable functions in secure project.
 *
 *
 * MISRA C:2025 Deviations:
 *
 *   Rule 8.4 - Required
 *     Description: A compatible declaration shall be visible when an object or
 *                  function with external linkage is defined.
 *     Justification: Inherent characteristic of the Microchip MPLAB X TrustZone
 *                    dual-project architecture. The secure_TRNG_Generate function
 *                    has the cmse_nonsecure_entry attribute, which makes it a
 *                    Non-secure Callable (NSC) entry point exposed to the
 *                    Non-secure project at link time. The Secure project
 *                    headers cannot be included directly in the Non-secure
 *                    project without causing redefinition errors with
 *                    crypto_rng.h.
 *     Scope: secure_TRNG_Generate entry point function definition.
 *
 *   Rule 11.8 - Required
 *     Description: A conversion shall not remove any const, volatile or _Atomic
 *                  qualification from the type pointed to by a pointer.
 *     Justification: cmse_check_address_range() accepts a (void *) parameter.
 *                    The const qualifier on the input pointer must be cast away
 *                    to call this CMSE intrinsic. The function performs a
 *                    read-only address range check; no writes occur through the
 *                    cast pointer.
 *     Scope: The (void *) cast in isNonSecureMemory.
 */

#include <arm_cmse.h>
#include <stdint.h>
#include <stddef.h>
#include "../crypto/common_crypto/crypto_rng.h"

// *****************************************************************************
// Section: Private Helper Functions — Non-Secure Memory Check
// *****************************************************************************

/**
 * @brief Verify that a pointer range is in non-secure memory with read/write access.
 * @param ptr  Pointer to the start of the region
 * @param size Size of the memory region in bytes
 * @return true if the entire range is valid non-secure read/write memory
 */
static bool isNonSecureMemory(const void *ptr, size_t size)
{
    bool valid = false;

    if (ptr != NULL)
    {
        /* MISRA Rule 11.8: see file header. */
        valid = (cmse_check_address_range((void *)ptr, size,
                 CMSE_NONSECURE | CMSE_MPU_READWRITE) != NULL);
    }

    return valid;
}

// *****************************************************************************
// Section: Non-Secure Entry Point - TRNG
// *****************************************************************************

/**
 * @brief Secure entry point for TRNG random byte generation.
 * @param outputBuffer Pointer to output buffer (must be in non-secure memory)
 * @param bufferSize   Number of random bytes to generate
 * @return crypto_Rng_Status_E status code
 */
/* MISRA Rule 8.4: see file header. */
crypto_Rng_Status_E __attribute__((cmse_nonsecure_entry))
secure_TRNG_Generate(uint8_t *outputBuffer, uint32_t bufferSize)
{
    crypto_Rng_Status_E status = CRYPTO_RNG_ERROR_ARG;

    if (isNonSecureMemory(outputBuffer, (size_t)bufferSize))
    {
        status = Crypto_Rng_Generate(
            CRYPTO_HANDLER_HW_INTERNAL,
            outputBuffer,
            bufferSize,
            NULL,
            0U,
            0U
        );
    }

    return status;
}

/* End of File */
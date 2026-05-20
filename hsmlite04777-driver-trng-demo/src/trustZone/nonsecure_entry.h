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
 * @file        nonsecure_entry.h
 * @ingroup     trng_demo
 * @brief       Function prototype declarations for Non-secure callable functions.
 * @details     This file is used to declare non-secure callable functions in non-secure project.
 */

// Section: Included Files

#ifndef NONSECURE_ENTRY_H_
#define NONSECURE_ENTRY_H_

/**
 * @typedef crypto_Rng_Status_E
 * @brief Enumeration for Result codes for TRNG operations.
 */
typedef enum
{
    CRYPTO_RNG_ERROR_NOTSUPPTED = -127,
    CRYPTO_RNG_ERROR_SEED       = -126,
    CRYPTO_RNG_ERROR_NONCE      = -125,
    CRYPTO_RNG_ERROR_ARG        = -124,
    CRYPTO_RNG_ERROR_SID        = -123,
    CRYPTO_RNG_ERROR_HDLR       = -122,
    CRYPTO_RNG_ERROR_FAIL       = -121,
    CRYPTO_RNG_SUCCESS = 0,
}crypto_Rng_Status_E;

/* NSC function to generate random numbers */
extern crypto_Rng_Status_E secure_TRNG_Generate(uint8_t* outputBuffer,uint32_t bufferSize);

#endif /* NONSECURE_ENTRY_H_ */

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
 * @file        app_trng.c
 * @ingroup     trng_demo
 * @brief       Implementation of TRNG demonstration application.
 * @details     This file contains the implementation of TRNG demonstration functions.
 *
 * MISRA C:2025 Deviations:
 *
 *   Rule 21.6 - Required
 *     Description: The standard library input/output functions shall not be used.
 *     Justification: printf() is required for UART-based demo output.
 *     Scope: All printf() call sites in this file.
 */

#include <string.h>
#include "definitions.h"
#include "trustZone/nonsecure_entry.h"
#include "app_trng.h"

extern void SYSTICK_DelayMs(uint32_t delay_ms);

static inline void printHexArray(const char *label, const uint8_t *data, uint32_t size)
{
    (void)printf("\r\n ---------------------------------------------------------------------------------------------");
    (void)printf("\r\n  %s  :  ", label);
    for (uint32_t i = 0U; i < size; i++)
    {
        if (((i % 16U) == 0U) && (i != 0U))
        {
            (void)printf("\r\n              ");
        }
        (void)printf(" 0x%02X", data[i]);
    }
}

bool APP_TRNG_GenerateAES256Key(void)
{
    uint8_t aes256Key[AES_256_KEY_SIZE] = { 0U };
    crypto_Rng_Status_E status;
    bool result = false;

    (void)printf(BLUE"\r\n Step 1: TRNG as Entropy Source: AES-256 Key \n"RESET_COLOR);
    (void)printf("\r\n Generating 256-bit (32-byte) AES symmetric key using TRNG...");

    status = secure_TRNG_Generate(aes256Key, AES_256_KEY_SIZE);

    if (status == CRYPTO_RNG_SUCCESS)
    {
        printHexArray("AES Key", aes256Key, AES_256_KEY_SIZE);
        (void)printf(GREEN"\r\n SUCCESS\n"RESET_COLOR);
        (void)printf("\r\n Key Size: %d bytes (256 bits)", AES_256_KEY_SIZE);
        (void)printf("\r\n Use Case: Symmetric encryption/decryption with AES-256");
        (void)printf("\r\n ---------------------------------------------------------------------------------------------\r\n");
        result = true;
    }
    else
    {
        (void)printf(RED"\r\n ERROR (Code: %d)"RESET_COLOR, status);
        (void)printf("\r\n ---------------------------------------------------------------------------------------------\r\n");
    }

    return result;
}

bool APP_TRNG_GenerateAES_IV(void)
{
    uint8_t aesIV[AES_IV_SIZE] = { 0U };
    crypto_Rng_Status_E status;
    bool result = false;

    (void)printf(BLUE"\r\n Step 2: TRNG as Entropy Source: AES Initialization Vector (IV) \n"RESET_COLOR);
    (void)printf("\r\n Generating 128-bit (16-byte) IV for AES encryption using TRNG...");

    status = secure_TRNG_Generate(aesIV, AES_IV_SIZE);

    if (status == CRYPTO_RNG_SUCCESS)
    {
        printHexArray("AES IV", aesIV, AES_IV_SIZE);
        (void)printf(GREEN"\r\n\n SUCCESS\n"RESET_COLOR);
        (void)printf("\r\n IV Size: %d bytes (128 bits)", AES_IV_SIZE);
        (void)printf("\r\n Use Case: Initialization vector for AES CBC/CTR/GCM modes");
        (void)printf("\r\n ---------------------------------------------------------------------------------------------\r\n");
        result = true;
    }
    else
    {
        (void)printf(RED"\r\n ERROR (Code: %d)"RESET_COLOR, status);
        (void)printf("\r\n ---------------------------------------------------------------------------------------------\r\n");
    }

    return result;
}

void APP_TRNG_Run(void)
{
    (void)printf("\r\n");
    (void)printf(MAG"\r\n ***************************** TRNG TrustZone Demo Application ********************************\r\n"RESET_COLOR);
    (void)printf(MAG"\r\n ********************** Non-Secure World <-> Secure World Communication ***********************\r\n"RESET_COLOR);
    (void)printf("\r\n");

    if (APP_TRNG_GenerateAES256Key())
    {
        SYSTICK_DelayMs(1000U);
    }

    if (APP_TRNG_GenerateAES_IV())
    {
        SYSTICK_DelayMs(1000U);
    }

    (void)printf("\r\n");
    (void)printf(MAG"\r\n ********************************** TRNG Demo Complete ***************************************"RESET_COLOR);
}

/* End of File */
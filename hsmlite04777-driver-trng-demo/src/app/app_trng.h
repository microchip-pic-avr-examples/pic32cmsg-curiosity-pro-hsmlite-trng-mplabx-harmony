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
 * @file        app_trng.h
 * @ingroup     trng_demo
 * @brief       Header file for TRNG demonstration application.
 * @details
 * This header file provides function prototypes and definitions for the
 * TRNG demonstration application.
 */

#ifndef APP_TRNG_H
#define APP_TRNG_H

#include <stdint.h>

#define RESET_COLOR "\033""[0m"
#define RED "\033""[1;31m"
#define GREEN "\033""[1;32m"
#define BLUE "\033""[1;34m"
#define MAG "\033""[1;35m"

/* AES-256 key size in bytes */
#define AES_256_KEY_SIZE    32

/* AES IV size in bytes (128 bits) */
#define AES_IV_SIZE         16

/**
 * @brief Generate AES-256 symmetric key using TRNG
 *
 * This function demonstrates using TRNG as an entropy source for
 * cryptographic key generation. It generates a 256-bit (32-byte)
 * AES symmetric key using the secure TRNG via NSC interface.
 *
 * @return true if key generation successful, false otherwise
 */
bool APP_TRNG_GenerateAES256Key(void);

/**
 * @brief Generate 128-bit IV (Initialization Vector) using TRNG
 *
 * This function demonstrates using TRNG as an entropy source for
 * generating initialization vectors. It generates a 128-bit (16-byte)
 * IV suitable for AES encryption using the secure TRNG via NSC interface.
 *
 * @return true if IV generation successful, false otherwise
 */
bool APP_TRNG_GenerateAES_IV(void);

/**
 * @brief Run comprehensive TRNG demonstration
 *
 * This function runs a complete TRNG demonstration by:
 * Demonstrating TRNG as entropy source for cryptographic operations:
 *    - AES-256 key generation
 *    - 128-bit IV generation
 */
void APP_TRNG_Run(void);

#endif /* APP_TRNG_H */
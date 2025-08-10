/**************************************/
/* Author: Pavlo Nykolyn              */
/* Last modification date: 15/04/2024 */
/**************************************/

/**
 * \file
 * \author Pavlo Nykolyn
 *
 * a collection of macros that define byte constants
 */

#ifndef BYTE_H_INCLUDED
#define BYTE_H_INCLUDED

// bit masks
#define B_MSB  (1 << 7)
#define B_7    (1 << 6)
#define B_6    (1 << 5)
#define B_5    (1 << 4)
#define B_4    (1 << 3)
#define B_3    (1 << 2)
#define B_2    (1 << 1)
#define B_LSB  1
#define B_LOW  0
// nibbles
#define N_0  B_LOW
/* low nibble */
#define L_1                     B_LSB
#define L_2               B_2
#define L_3  (            B_2 | B_LSB)
#define L_4  (      B_3              )
#define L_5  (      B_3 |       B_LSB)
#define L_6  (      B_3 | B_2        )
#define L_7  (      B_3 | B_2 | B_LSB)
#define L_8  (B_4                    )
#define L_9  (B_4 |             B_LSB)
#define L_A  (B_4 |       B_2        )
#define L_B  (B_4 |       B_2 | B_LSB)
#define L_C  (B_4 | B_3              )
#define L_D  (B_4 | B_3 |       B_LSB)
#define L_E  (B_4 | B_3 | B_2        )
#define L_F  (B_4 | B_3 | B_2 | B_LSB)
/* high nibble */
#define H_1                       B_5
#define H_2                 B_6
#define H_3  (              B_6 | B_5)
#define H_4  (        B_7            )
#define H_5  (        B_7 |       B_5)
#define H_6  (        B_7 | B_6      )
#define H_7  (        B_7 | B_6 | B_5)
#define H_8  (B_MSB                  )
#define H_9  (B_MSB |             B_5)
#define H_A  (B_MSB |       B_6      )
#define H_B  (B_MSB |       B_6 | B_5)
#define H_C  (B_MSB | B_7            )
#define H_D  (B_MSB | B_7 |       B_5)
#define H_E  (B_MSB | B_7 | B_6      )
#define H_F  (B_MSB | B_7 | B_6 | B_5)

#endif

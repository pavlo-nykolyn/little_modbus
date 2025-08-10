/**************************************/
/* Author: Pavlo Nykolyn              */
/* Last modification date: 10/08/2025 */
/**************************************/

/**
 * \file
 * \author Pavlo Nykolyn
 *
 * collects functions, macros and external variables that operate on byte sequences
 */

#ifndef UTIL_BYTE_H_INCLUDED
#define UTIL_BYTE_H_INCLUDED

#include "boolean.h"
#include "byte_defs.h"
#include "byte.h"

// is the underlying representation little-endian?
inline enum bool_flag_t isLE(void)
{
   static const int one = 1;
   static const b_t* const pFirst = (b_t*) &one; // extracting the left-most byte
   return *pFirst & B_LSB;
}

/**
 * \brief encodes an unsigned integer as a word using little-endian representation;
 * \param[in] val source;
 * \param[in,out] wd target;
 * \attention \a wd will be reset before the encoding takes place;
 * \warning if the source exceeds ((2 ^ 16) - 1) or unsigned is represented
 *          as a single byte, \a wd will encode zero
 */
void enc_word_le(unsigned val,
                 w_t wd);

/**
 * \brief decodes a word into an unsigned integer
 * \param[in] wd source (little-endian representation);
 * \return the decoded integer
 */
unsigned dec_word_le(const w_t wd);

/**
 * similar to enc_word_le but, big-endian representation is used instead
 */
void enc_word_be(unsigned val,
                 w_t wd);

/**
 * \brief decodes a word into an unsigned integer
 * \param[in] wd source (big-endian representation);
 * \return the decoded integer
 */
unsigned dec_word_be(const w_t wd);

/**
 * \brief computes the CRC-16 of a byte sequence;
 * \param[in] sz_seq amount of bytes;
 * \param[in,out] seq target sequence;
 * \param[in] poly generator polynomial;
 * \param[out] crc the computed CRC
 */
void comp_CRC16(const unsigned sz_seq, b_t seq[static sz_seq],
                const w_t poly,
                w_t crc);

/**
 * \brief resets the content of a byte sequence;
 * \param[in] sz_seq amount of bytes;
 * \param[in,out] seq target sequence
 */
void reset_seq(const unsigned sz_seq, b_t seq[static sz_seq]);

#endif // UTIL_BYTE_H_INCLUDED

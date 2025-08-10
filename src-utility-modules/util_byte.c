/**************************************/
/* Author: Pavlo Nykolyn              */
/* Last modification date: 10/08/2025 */
/**************************************/

#include <stdio.h>
#include "util_byte.h"

/* idempotence property */
#define IDEM(b) ((b) & ((H_F) | (L_F)))
#define WRAP_IDEM(b) IDEM(b)

static void reset_wd(w_t wd)
{
   wd[0] = B_LOW;
   wd[1] = B_LOW;
}

extern enum bool_flag_t isLE(void);

void enc_word_le(unsigned val,
                 w_t wd)
{
   reset_wd(wd);
   if (val > 65535)
      goto WORD_LE_EXIT;
   static const unsigned uns_sz = (unsigned) /** safe cast */ sizeof(unsigned);
   if (uns_sz == 1)
      goto WORD_LE_EXIT;
   const b_t* pByte = (b_t*) &val;
   if (isLE()) {
      wd[0] = *pByte;
      wd[1] = *(pByte + 1);
   }
   else {
      wd[0] = *(pByte + 1);
      wd[1] = *pByte;
   }
   WORD_LE_EXIT:
   ; // inhibits warnings that may be produced by a compilation system
}

unsigned dec_word_le(const w_t wd)
{
   unsigned val = 0;
   b_t* pByte = (b_t*) &val;
   if (isLE()) {
      *pByte = WRAP_IDEM(wd[0]);
      *(pByte + 1) = WRAP_IDEM(wd[1]);
   }
   else {
      *pByte = WRAP_IDEM(wd[1]);
      *(pByte + 1) = WRAP_IDEM(wd[0]);
   }
   return val;
}

unsigned dec_word_be(const w_t wd)
{
   unsigned val = 0;
   b_t* pByte = (b_t*) &val;
   if (isLE()) {
      *pByte = WRAP_IDEM(wd[1]);
      *(pByte + 1) = WRAP_IDEM(wd[0]);
   }
   else {
      *pByte = WRAP_IDEM(wd[0]);
      *(pByte + 1) = WRAP_IDEM(wd[1]);
   }
   return val;
}

void enc_word_be(unsigned val,
                 w_t wd)
{
   reset_wd(wd);
   if (val > 65535)
      goto WORD_BE_EXIT;
   static const unsigned uns_sz = (unsigned) /** safe cast */ sizeof(unsigned);
   if (uns_sz == 1)
      goto WORD_BE_EXIT;
   const b_t* pByte = (b_t*) &val;
   if (isLE()) {
      wd[0] = *(pByte + 1);
      wd[1] = *pByte;
   }
   else {
      wd[0] = *pByte;
      wd[1] = *(pByte + 1);
   }
   WORD_BE_EXIT:
   ; // inhibits warnings that may be produced by a compilation system
}

void comp_CRC16(const unsigned sz_seq, b_t seq[static sz_seq],
                const w_t poly,
                w_t crc)
{
   crc[0] = H_F | L_F;
   crc[1] = H_F | L_F;
   for (unsigned i = 0; i < sz_seq; i ++) {
      crc[1] ^= seq[i];
      unsigned cnt = 0;
      b_t high = B_LOW;
      while (cnt < 8) {
         high = crc[1] & B_LSB;
         crc[1] >>= 1;
         if (crc[0] & B_LSB)
            crc[1] |= B_MSB;
         crc[0] >>= 1;
         if (high) {
            crc[0] ^= poly[0];
            crc[1] ^= poly[1];
         }
         cnt ++;
      }
   }
   // byte swap
   b_t tmp = crc[0];
   crc[0] = crc[1];
   crc[1] = tmp;
}

void reset_seq(const unsigned sz_seq, b_t seq[static sz_seq])
{
   for (unsigned i = 0; i < sz_seq; i ++)
      seq[i] = B_LOW;
}

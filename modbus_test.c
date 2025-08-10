#include <stdio.h>
#include "util_byte.h"
#include "modbus.h"

int main()
{
   unsigned a = 513;
   w_t b = {[0] = B_LOW,
            [1] = B_LOW};
   enc_word_be(a,
               b);
   printf("BIG ENDIAN -- %2.2X%2.2X\n", b[0], b[1]);
   enc_word_le(a,
               b);
   printf("LITTLE ENDIAN -- %2.2X%2.2X\n", b[0], b[1]);
   mb_Master anEntity = {.mb_slvAddr = L_1,
                         .mb_fc = MB_FC_R_I_REG,
                         .mb_frm_pLoad_idx = -1};
   enum mb_cdLst cd = mb_PrepFrm_r(&anEntity,
                                   1,
                                   1);
   for (unsigned i = 0; i < anEntity.mb_frm_sz; i ++)
      printf("%2.2X", anEntity.mb_frm[i]);
   printf("\n");
   w_t c = {[0] = H_B | L_3,
            [1] = L_1};
   unsigned val_le = dec_word_le(c);
   unsigned val_be = dec_word_be(c);
   printf("little-endian -> %u | big-endian -> %u\n", val_le, val_be);
   return 0;
}

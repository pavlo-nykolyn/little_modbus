/**************************************/
/* Author: Pavlo Nykolyn              */
/* Last modification date: 10/08/2025 */
/**************************************/

#include "modbus.h"

#define MB_EXC_MASK  (H_8) // if set within a function code, the answering slave entity triggered an exception

static const w_t poly = {[0] = H_A,
                         [1] = L_1};

enum mb_cdLst mb_PrepFrm_r(mb_Master* restrict mb_pMt,
                           const unsigned mb_initAddr,
                           const unsigned mb_numElem)
{
   enum mb_cdLst mb_cd = mb_succ;
   if (!mb_pMt) {
      mb_cd = mb_invPrm;
      goto PREPARE_EXIT;
   }
   if (mb_pMt -> mb_frm_sz) {
      reset_seq(mb_pMt -> mb_frm_sz, mb_pMt -> mb_frm);
      mb_pMt -> mb_frm_sz = 0;
      mb_pMt -> mb_frm_pLoad_idx = -1;
   }
   *(mb_pMt -> mb_frm) = mb_pMt -> mb_slvAddr;
   *((mb_pMt -> mb_frm) + 1) = mb_pMt -> mb_fc;
   // initial address
   enc_word_be(mb_initAddr,
               (mb_pMt -> mb_frm) + 2);
   // number of elements
   enc_word_be(mb_numElem,
               (mb_pMt -> mb_frm) + 4);
   // computing the CRC sequence
   comp_CRC16(6, mb_pMt -> mb_frm,
              poly,
              (mb_pMt -> mb_frm) + 6);
   mb_pMt -> mb_frm_sz = 8;
   PREPARE_EXIT:
   return mb_cd;
}

enum mb_cdLst mb_ParseFrm_r(mb_Master* restrict mb_pMt)
{
   enum mb_cdLst mb_cd = mb_succ;
   if (!mb_pMt) {
      mb_cd = mb_invPrm;
      goto PARSE_EXIT;
   }
   // spurious frame
   if ((mb_pMt -> mb_slvAddr) != *(mb_pMt -> mb_frm)) {
      mb_cd = mb_wrSlvAddr;
      goto PARSE_EXIT;
   }
   // computing the CRC sequence
   w_t compCRC = {B_LOW};
   comp_CRC16((mb_pMt -> mb_frm_sz) - 2, mb_pMt -> mb_frm,
              poly,
              compCRC);
   if (compCRC[0] != *((mb_pMt -> mb_frm) + (mb_pMt -> mb_frm_sz) - 1) ||
       compCRC[1] != *((mb_pMt -> mb_frm) + (mb_pMt -> mb_frm_sz) - 2)) {
      mb_cd = mb_wrFCS;
      goto PARSE_EXIT;
   }
   // extracting an exception
   if (*((mb_pMt -> mb_frm) + 1) & MB_EXC_MASK) {
      mb_pMt -> mb_cd_exc = *((mb_pMt -> mb_frm) + 2);
      mb_cd = mb_exc;
      goto PARSE_EXIT;
   }
   // configuring the payload index
   mb_pMt -> mb_frm_pLoad_idx = 2;
   PARSE_EXIT:
   return mb_cd;
}

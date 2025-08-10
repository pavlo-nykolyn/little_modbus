/**************************************/
/* Author: Pavlo Nykolyn              */
/* Last modification date: 09/08/2025 */
/**************************************/

#ifndef MODBUS_H_INCLUDED
#define MODBUS_H_INCLUDED

#include "util_byte.h"

/* field and buffer sizes */
#define MB_SZ_FC         1U // function code
#define MB_SZ_PLOAD    252U // payload
#define MB_SZ_RTU_F      3U // additional size of the fields defined by the RTU mode
#define MB_SZ_APDU     ((MB_SZ_PLOAD) + (MB_SZ_FC)) // size of the MODBUS APDU
#define MB_SZ_FRM_RTU  ((MB_SZ_RTU_F) + (MB_SZ_APDU)) // size of the RTU frame
/* MODBUS exceptions */
#define MB_EXC_WR_FUNC_CD  (L_1) // wrong function code
#define MB_EXC_WR_ADDR     (L_2) // wrong value address
#define MB_EXC_WR_VAL      (L_3) // wrong value
#define MB_EXC_SLV_ERR     (L_4) // slave error
/* MODBUS public function codes */
// read values
#define MB_FC_R_C      (L_1) // coils
#define MB_FC_R_D_IN   (L_2) // discrete inputs
#define MB_FC_R_H_REG  (L_3) // holding registers
#define MB_FC_R_I_REG  (L_4) // input registers

/* enumerates the error codes */
enum mb_cdLst {mb_succ,       /**< successful operation */
               mb_invPrm,     /**< invalid input parameter */
               mb_wrFC,       /**< the function code is not supported */
               mb_wrSlvAddr,  /**< wrong slave address */
               mb_wrFCS,      /**< the received FCS is not correct */
               mb_invNumEls,  /**< the requested number of elements is not supported */
               mb_exc         /**< an exception has been triggered by the Slave entity */
              };

/** describes a Master entity */
typedef struct mb_master {
// data buffer
   b_t mb_frm[MB_SZ_FRM_RTU];
// slave address
   b_t mb_slvAddr;
// function code
   b_t mb_fc;
// current buffer length
   unsigned mb_frm_sz;
// payload index
   int mb_frm_pLoad_idx;
// last exception
   b_t mb_cd_exc;
} mb_Master;

/**
 * \brief prepares an RTU frame;
 * \param[in,out] mb_pMt references a Master entity;
 * \param[in] mb_initAddr initial address of an entity associated with the MODBUS data model;
 * \param[in] mb_numElem number of entities;
 * \return a code;
 * \attention this function cannot fail if the caller provides both a valid
 *            reference for \a mb_pEnt and a valid amount of entities defined by the
 *            MODBUS data model;
 * one of the following codes may be returned :
 * - \a mb_succ ;
 * - \a mb_invPrm ;
 * - \a mb_invNumEls
 */
enum mb_cdLst mb_PrepFrm_r(mb_Master* restrict mb_pMt,
                           const unsigned mb_initAddr,
                           const unsigned mb_numElem);

/**
 * \brief parses a received RTU frame;
 * \param[in,out] mb_pMt references a Master entity;
 * \return a code;
 * \attention this function can fail if one of the following conditions holds true :
 *            - the slave address is not the expected one;
 *            - the function code indicates an exception;
 *            - the received FCS is not correct;
 * one of the following codes may be returned :
 * - \a mb_succ ;
 * - \a mb_invPrm ;
 * - \a mb_wrFCS ;
 * - \a mb_exc ;
 */
enum mb_cdLst mb_ParseFrm_r(mb_Master* restrict mb_pMt);

#endif // MODBUS_H_INCLUDED

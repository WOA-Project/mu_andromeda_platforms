#ifndef _SCM_SIP_H_
#define _SCM_SIP_H_

/*----------------------------------------------------------------------------
 * Preprocessor Definitions and Constants
 * -------------------------------------------------------------------------*/
/** @name Helper Macros
@{ */
/** General helper macro to create a bitmask from bits low to high. */
#define TZ_MASK_BITS(h, l) ((0xffffffff >> (32 - ((h - l) + 1))) << l)

/**
   Macro used to define an SMC ID based on the owner ID,
   service ID, and function number.
*/
#define TZ_SYSCALL_CREATE_SMC_ID(o, s, f)                                      \
  ((UINT32) ((((o & 0x3f) << 24) | (s & 0xff) << 8) | (f & 0xff)))

#define TZ_SYSCALL_PARAM_NARGS_MASK TZ_MASK_BITS (3, 0)
#define TZ_SYSCALL_PARAM_TYPE_MASK TZ_MASK_BITS (1, 0)

#define _TZ_SYSCALL_CREATE_PARAM_ID(nargs, p1, p2, p3, p4, p5, p6, p7, p8, p9, \
                                    p10)                                       \
  ((nargs & TZ_SYSCALL_PARAM_NARGS_MASK) +                                     \
   ((p1 & TZ_SYSCALL_PARAM_TYPE_MASK) << 4) +                                  \
   ((p2 & TZ_SYSCALL_PARAM_TYPE_MASK) << 6) +                                  \
   ((p3 & TZ_SYSCALL_PARAM_TYPE_MASK) << 8) +                                  \
   ((p4 & TZ_SYSCALL_PARAM_TYPE_MASK) << 10) +                                 \
   ((p5 & TZ_SYSCALL_PARAM_TYPE_MASK) << 12) +                                 \
   ((p6 & TZ_SYSCALL_PARAM_TYPE_MASK) << 14) +                                 \
   ((p7 & TZ_SYSCALL_PARAM_TYPE_MASK) << 16) +                                 \
   ((p8 & TZ_SYSCALL_PARAM_TYPE_MASK) << 18) +                                 \
   ((p9 & TZ_SYSCALL_PARAM_TYPE_MASK) << 20) +                                 \
   ((p10 & TZ_SYSCALL_PARAM_TYPE_MASK) << 22))

/**
   Macros used to create the Parameter ID associated with the syscall
 */
#define TZ_SYSCALL_CREATE_PARAM_ID_1(p1)                                       \
  _TZ_SYSCALL_CREATE_PARAM_ID (1, p1, 0, 0, 0, 0, 0, 0, 0, 0, 0)
#define TZ_SYSCALL_CREATE_PARAM_ID_3(p1, p2, p3)                               \
  _TZ_SYSCALL_CREATE_PARAM_ID (3, p1, p2, p3, 0, 0, 0, 0, 0, 0, 0)

/** SIP service call groups */
#define TZ_SVC_INFO 6                       /* Misc. information services.    */

/** SIP service call ID */
#define TZ_OWNER_SIP 2

/*----------------------------------------------------------------------------
 * Parameter ID values
 * -------------------------------------------------------------------------*/
/** @name Parameter ID values
@{ */

/** A parameter of type value */
#define TZ_SYSCALL_PARAM_TYPE_VAL 0x0
/** A parameter of type buffer read-only */
#define TZ_SYSCALL_PARAM_TYPE_BUF_RO 0x1

/**
   @ingroup is_svc_avail

   Checks if a system call is available.

   @smc_id
     0x02000601

   @param_id
     0x00000001

   @sys_call_req_params{tz_info_is_svc_available_req_s}
     @table{weak__tz__info__is__svc__available__req__s}

   @sys_call_rsp_params{tz_info_is_svc_available_rsp_s}
     @table{weak__tz__info__is__svc__available__rsp__s}

   @return
     E_SUCCESS on success; an error code otherwise.
*/
#define TZ_INFO_IS_SVC_AVAILABLE_ID                                            \
  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, TZ_SVC_INFO, 0x01)

#define TZ_INFO_IS_SVC_AVAILABLE_ID_PARAM_ID                                   \
  TZ_SYSCALL_CREATE_PARAM_ID_1 (TZ_SYSCALL_PARAM_TYPE_VAL)


/**
   @ingroup ...

   ...

   @smc_id
     ...

   @param_id
     ...

   @sys_call_req_params{...}
     @table{...}

   @sys_call_rsp_params{...}
     @table{...}

   @return
     E_SUCCESS on success; an error code otherwise.
*/
#define RTIC_NOTIFY_DTB_ADDRESS                                   \
  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, 25, 0x1)

#define RTIC_NOTIFY_DTB_ADDRESS_PARAM_ID                                   \
  TZ_SYSCALL_CREATE_PARAM_ID_3 (TZ_SYSCALL_PARAM_TYPE_VAL, TZ_SYSCALL_PARAM_TYPE_BUF_RO, TZ_SYSCALL_PARAM_TYPE_VAL)


/**
   @ingroup ...

   ...

   @smc_id
     ...

   @param_id
     ...

   @sys_call_req_params{...}
     @table{...}

   @sys_call_rsp_params{...}
     @table{...}

   @return
     E_SUCCESS on success; an error code otherwise.
*/
#define RTIC_PROTECT_HLOS_MEM                                   \
  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, 25, 0x4)

#define RTIC_NOTIFY_ARG            0x40ULL

#endif
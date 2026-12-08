//******************************************************************************
// Copyright (c) 2018, The Regents of the University of California (Regents).
// All Rights Reserved. See LICENSE for license details.
//------------------------------------------------------------------------------
#ifndef _KEYSTONE_SBI_
#define _KEYSTONE_SBI_

#include "keystone_user.h"
#include "sm_call.h"

#include <asm/sbi.h>

/* SBI_SM_MAP_SHM_REGION returns the mapping's physical address in a2 and its
 * size in a3, in addition to the standard sbiret{error,value} (a0/a1).  The
 * generic sbi_ecall() wrapper only hands back a0/a1, so map_shm needs its own
 * ecall that also captures a2/a3 at the call site -- see sbi_sm_map_shm(). */
struct keystone_sbi_map_shm_ret {
  long error;
  unsigned long value;
  unsigned long pa;
  unsigned long size;
};

struct sbiret sbi_sm_create_enclave(struct keystone_sbi_create_t* args);
struct sbiret sbi_sm_destroy_enclave(unsigned long eid);
struct sbiret sbi_sm_run_enclave(unsigned long eid);
struct sbiret sbi_sm_resume_enclave(unsigned long eid);
struct sbiret sbi_sm_create_shm(unsigned long pa, unsigned long size);
struct keystone_sbi_map_shm_ret sbi_sm_map_shm(unsigned long rid);
struct sbiret sbi_sm_unmap_shm(unsigned long rid);
struct sbiret sbi_sm_change_shm(unsigned long rid, unsigned long perm);
struct sbiret sbi_sm_share_shm(unsigned long rid, unsigned long eid, unsigned long perm);

#endif

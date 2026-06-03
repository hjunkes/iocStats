/*************************************************************************\
* Copyright (c) 2009 Helmholtz-Zentrum Berlin fuer Materialien und Energie.
* Copyright (c) 2002 The University of Chicago, as Operator of Argonne
*     National Laboratory.
* Copyright (c) 2002 The Regents of the University of California, as
*     Operator of Los Alamos National Laboratory.
* EPICS BASE Versions 3.13.7
* and higher are distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution.
\*************************************************************************/

/* osdIFErrors.c - Network interface errors: RTEMS implementation */

/*
 * Modifications at LBNL:
 * -----------------
 * 	97-11-21	SRJ	Added reports of max free mem block,
 *				Channel Access connections and CA clients.
 *				Repaired "artificial load" function.
 *	98-01-28	SRJ	Changes per M. Kraimer's devVXStats of 97-11-19:
 *				explicitly reports file descriptors used;
 *				uses Kraimer's method for CPU load average;
 *				some code simplification and name changes.
 *
 * Modifications for SNS at ORNL:
 * -----------------
 *	03-01-29	CAL 	Add stringin device support.
 *	03-05-08	CAL	Add minMBuf
 *
 * Modifications for LCLS/SPEAR at SLAC:
 * ----------------
 *  2008-09-29  Stephanie Allison - moved os-specific parts to
 *              os/<os>/devIocStatsOSD.h and devIocStatsOSD.c.  Added reboot.
 *              Split into devIocStatsAnalog, devIocStatsString,
 *              devIocStatTest.
 *  2009-05-20  Ralph Lange (HZB/BESSY)
 *              Restructured OSD parts
 *
 */

#include <devIocStats.h>
#include <machine/rtems-bsd-kernel-space.h>
#include <net/if_var.h>
#include <machine/rtems-bsd-kernel-namespace.h>

typedef int (*_iocstats_foreach_cb_t)(if_t, void *);
extern int if_foreach(_iocstats_foreach_cb_t, void *);
extern uint64_t if_get_counter_default(if_t, ift_counter);

int devIocStatsInitIFErrors(void) { return 0; }

typedef struct {
  int ierrors;
  int oerrors;
} ifErrArg;

static int countIFErrors(if_t ifp, void *arg) {
  ifErrArg *a = (ifErrArg *)arg;
  a->ierrors += (int)if_get_counter_default(ifp, IFCOUNTER_IERRORS);
  a->oerrors += (int)if_get_counter_default(ifp, IFCOUNTER_OERRORS);
  return 0;
}

int devIocStatsGetIFErrors(ifErrInfo *pval) {
  ifErrArg arg = { 0, 0 };
  if_foreach((_iocstats_foreach_cb_t)countIFErrors, &arg);
  pval->ierrors = arg.ierrors;
  pval->oerrors = arg.oerrors;
  return 0;
}

#pragma once

/* Parameters for &mhost (zmk,behavior-mouse-host-toggle). */
#define MH_OFF 0    /* stop reconnecting / drop the mouse link, keep the bond */
#define MH_ON 1     /* reconnect to the bonded mouse */
#define MH_TOG 2    /* toggle OFF <-> ON */
#define MH_PAIR 3   /* forget bonded mouse, scan for a new one (turns ON) */
#define MH_UNPAIR 4 /* forget bonded mouse (turns OFF) */

//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <supp/tuc_define_KRNLIMP.h>

//! returns true is game is running in DEMO mode
extern KRNLIMP bool tucano_is_demo_mode();

//! resets idle timer
extern KRNLIMP void tucano_demo_reset_idle_timer();

//! updates idle timer
extern KRNLIMP void tucano_demo_update_idle_timer();

//! stops idle timer due to non-interactive state
extern KRNLIMP void tucano_demo_idle_timer_set_IS(bool interactive);

//! returns true when we need to quit game due to idle timeout
extern KRNLIMP bool tucano_demo_check_idle_timeout();

//! executes target-specific quite code for DEMO mode (auxLauncher is used only when game is not in DEMO mode)
extern KRNLIMP void tucano_demo_final_quit(const char *auxLauncher);


//! DEBUG: sets DEMO mode and idle timeout
extern KRNLIMP void tucano_force_demo_mode(bool demo, int timout_ms);


// set it in local project under #if DEMO
extern bool tucano_demo_mode;

#include <supp/tuc_undef_KRNLIMP.h>

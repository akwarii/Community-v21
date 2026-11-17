#ifndef __FLCRITICALSECTION_H__
#define __FLCRITICALSECTION_H__

#include "FLThreadCommon.h"

#include <mutex>

// The lock of the servers and the client: a std::recursive_mutex (the Win32
// CRITICAL_SECTION it replaces is recursive too, and several call paths
// re-enter a lock they already hold). It is a standard Lockable, so new code
// can use std::lock_guard / std::scoped_lock / std::unique_lock on it; Enter()
// and Leave() are the old names. Not copyable: keep it out of anything that is
// memcpy'd, zeroed or serialized.
class CMclCritSec : public std::recursive_mutex {
public:
  void Enter() { lock(); }
  void Leave() { unlock(); }
};

#endif

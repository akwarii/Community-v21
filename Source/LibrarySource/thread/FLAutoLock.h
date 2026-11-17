#ifndef __FLAUTOLOCK_H__
#define __FLAUTOLOCK_H__

#include "FLCriticalSection.h"

// Holds a CMclCritSec for the scope it lives in (a std::lock_guard).
class CMclAutoLock {
public:
  explicit CMclAutoLock(CMclCritSec &lock) : m_guard(lock) {}

  CMclAutoLock(const CMclAutoLock &) = delete;
  CMclAutoLock &operator=(const CMclAutoLock &) = delete;

private:
  std::lock_guard<std::recursive_mutex> m_guard;
};

#endif

#pragma once

#include <CppCore/Root.h>

#ifndef CPPCORE_NO_THREADING
namespace CppCore
{
    class LockGuard
    {
    private:
        CPPCORE_MUTEX_TYPE& mLock;

        LockGuard(const LockGuard&) = delete;
        LockGuard& operator=(const LockGuard&) = delete;

    public:
        INLINE explicit LockGuard(CPPCORE_MUTEX_TYPE& lock) :
            mLock(lock)
        {
            CPPCORE_MUTEX_LOCK(mLock);
        }

        INLINE ~LockGuard() noexcept
        {
            CPPCORE_MUTEX_UNLOCK(mLock);
        }
    };
}
#endif

#include "Windows/CriticalSection.hpp"
#include "Windows/Interlocked.hpp"

#include <cstdlib>
#include <pthread.h>

namespace ASL {
void* GetCurrentThreadHANDLE();
}

extern "C" {

// Linux Civ6 VA 0x2ce0c12
void InitializeCriticalSection(CRITICAL_SECTION* section) {
    section->DebugInfo = nullptr;
    section->LockCount = -1;
    section->RecursionCount = 0;
    section->OwningThread = nullptr;
    section->LockSemaphore = nullptr;
    section->SpinCount = 0;
    pthread_mutex_t* mutex = static_cast<pthread_mutex_t*>(malloc(sizeof(pthread_mutex_t)));
    pthread_mutexattr_t attributes;
    if (pthread_mutexattr_init(&attributes) == 0 && pthread_mutexattr_settype(&attributes, PTHREAD_MUTEX_RECURSIVE) == 0)
        pthread_mutex_init(mutex, &attributes);
    section->LockSemaphore = mutex;
    section->SpinCount = 150;
}

// Linux Civ6 VA 0x2ce0cc3
void DeleteCriticalSection(CRITICAL_SECTION* section) {
    if (pthread_mutex_t* mutex = static_cast<pthread_mutex_t*>(section->LockSemaphore)) {
        pthread_mutex_destroy(mutex);
        free(mutex);
    }
    *section = CRITICAL_SECTION();
}

// Linux Civ6 VA 0x2ce0cfd
void EnterCriticalSection(CRITICAL_SECTION* section) {
    _InterlockedIncrement(&section->LockCount);
    if (section->SpinCount) {
        for (int spin = static_cast<int>(section->SpinCount); spin != 0; --spin)
            if (pthread_mutex_trylock(static_cast<pthread_mutex_t*>(section->LockSemaphore)) == 0) goto locked;
    }
    pthread_mutex_lock(static_cast<pthread_mutex_t*>(section->LockSemaphore));
locked:
    if (section->RecursionCount++ == 0) section->OwningThread = ASL::GetCurrentThreadHANDLE();
}

// Linux Civ6 VA 0x2ce0d56
void LeaveCriticalSection(CRITICAL_SECTION* section) {
    if (--section->RecursionCount == 0) section->OwningThread = nullptr;
    _InterlockedDecrement(&section->LockCount);
    pthread_mutex_unlock(static_cast<pthread_mutex_t*>(section->LockSemaphore));
}

// Linux Civ6 VA 0x2ce0d7a
int TryEnterCriticalSection(CRITICAL_SECTION* section) {
    _InterlockedIncrement(&section->LockCount);
    const int error = pthread_mutex_trylock(static_cast<pthread_mutex_t*>(section->LockSemaphore));
    if (error != 0) {
        _InterlockedDecrement(&section->LockCount);
    } else if (section->RecursionCount++ == 0) {
        section->OwningThread = ASL::GetCurrentThreadHANDLE();
    }
    return error == 0;
}
}

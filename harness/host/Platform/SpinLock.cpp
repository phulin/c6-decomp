#include "Platform/SpinLock.inl"

namespace Platform {
namespace {
[[gnu::used]] void instantiate(SpinLock& lock) { ScopedSpinLock scope(lock); }
} // namespace
} // namespace Platform

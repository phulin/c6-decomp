#include "Platform/Memory.hpp"
#include "Platform/StaticTempAllocator.hpp"

namespace Platform {

template<int Pool, int Tag>
void* StaticTempAllocator<Pool, Tag>::StaticAlloc(size_t bytes, size_t) {
    return MallocTemp(bytes, "../../../CivTech/Libs/Platform/Common/Platform_Allocators.h", 194, Pool, Tag);
}

template<int Pool, int Tag>
void StaticTempAllocator<Pool, Tag>::StaticFree(void* data) {
    FreeTemp(data);
}

} // namespace Platform

#include "String/BasicT.inl"

namespace String {

extern template class Base<ASCII>;

using TempBase = BasicT<Platform::StaticTempAllocator<5, 0>, ASCII>;
using Basic = BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>;

// Linux Civ6 VA 0x2f7cc40
template TempBase::BasicT();
// Linux Civ6 VA 0x2f74d40
template TempBase::~BasicT();
// Linux Civ6 VA 0x2f74f10
template void TempBase::UpdateLength(size_t);
// Linux Civ6 VA 0x2f74f30
template const size_t TempBase::GetAllocSize() const;
// Linux Civ6 VA 0x2f74f40
template void TempBase::Free(const char*);
// Linux Civ6 VA 0x2f74f60
template char* TempBase::Alloc(size_t);
// Linux Civ6 VA 0x32bea00
template void TempBase::FormatV(const char*, va_list);
// Linux Civ6 VA 0x32521a0
template const Basic& Basic::operator+=(const Basic&);
// Linux Civ6 VA 0x3768420
template void Basic::AppendLiteral(const char (&)[2]);

} // namespace String

// Linux Civ6 VA 0x2f74f80
template void Platform::StaticTempAllocator<5, 0>::StaticFree(void*);
// Linux Civ6 VA 0x2f74f90
template void* Platform::StaticTempAllocator<5, 0>::StaticAlloc(size_t, size_t);

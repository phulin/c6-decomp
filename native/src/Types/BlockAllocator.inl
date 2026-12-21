#pragma once

#include "Types/BlockAllocator.hpp"
#include "Types/CustomBlockAllocator.inl"
#include "Platform/StaticHeapAllocator.inl"

namespace Types {

// Linux XP2 RVA 0x2a4ef00
// Linux XP2 RVA 0x2bfd430
template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
BlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::BlockAllocator(mem_hook kMemHook)
    : CustomBlockAllocator<DefaultBlockAllocatorElement<T>, BLOCK_BYTES, mem_hook, T_ALIGN>(kMemHook) {}

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
BlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::~BlockAllocator() = default;

} // namespace Types

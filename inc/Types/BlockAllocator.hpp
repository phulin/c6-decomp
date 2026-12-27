#pragma once

#include "Libraries.hpp"

#include "Types/CustomBlockAllocator.hpp"
#include "Types/DefaultBlockAllocatorElement.hpp"
#include "value_type.hpp"

namespace Types {

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
class BlockAllocator : protected ::Types::CustomBlockAllocator<::Types::DefaultBlockAllocatorElement<T>, BLOCK_BYTES, mem_hook, T_ALIGN> {
    using value_type = T;
    using element_type = ::Types::DefaultBlockAllocatorElement<T>;
public:
    static unsigned int BlockSizeInBytes();
    static unsigned int ElementsPerBlock();
    // XP2 declaration 0x2a4ef00
    // XP2 declaration 0x2bfd430
    BlockAllocator(mem_hook kMemHook);
    void SetMemHook(mem_hook);
    ~BlockAllocator();
    BlockAllocator::value_type * Alloc(const BlockAllocator::value_type &);
    // XP2 declaration 0x2a4ecc0
    // XP2 declaration 0x2bfcc20
    BlockAllocator::value_type * Alloc();
    BlockAllocator::value_type * AllocRaw();
    // XP2 declaration 0x2a4ec90
    // XP2 declaration 0x2bfdb60
    void Free(BlockAllocator::value_type * pVal);
    void FreeRaw(BlockAllocator::value_type *);
    void Delete(BlockAllocator::value_type *);
    // XP2 declaration 0x2bfde60
    unsigned int size() const;
    void Clear();
};

} // namespace Types

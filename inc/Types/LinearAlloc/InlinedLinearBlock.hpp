#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/LinearBlock.hpp"
#include "Types/ptr64.hpp"
#include "byte.hpp"
#include "capacity_type.hpp"
#include "size_type.hpp"

namespace Types::LinearAlloc {

template<class T, unsigned int BUFFER_ELEMENTS>
struct InlinedLinearBlock {
    using ALLOCATOR_BLOCK = ::Types::LinearAlloc::LinearBlock<T>;
protected:
    union {
        ::Types::ptr64<T> pBlock;
        byte aInlineBuffer[sizeof(T) * BUFFER_ELEMENTS];
    };
    capacity_type nElements;
    size_type nCurrSize;
public:
    // XP2 declaration 0x2a527c0
    InlinedLinearBlock();
    // XP2 declaration 0x2a52820
    T * data();
    // XP2 declaration 0x2a52b40
    unsigned int capacity() const;
    // XP2 declaration 0x2a53800
    unsigned int size() const;
    // XP2 declaration 0x2a52970
    void set_size(unsigned int nNewSize);
    // XP2 declaration 0x2a528b0
    void * release();
    // XP2 declaration 0x2a52df0
    bool needs_external_allocation(size_t nForNumElements) const;
    // XP2 declaration 0x2a52910
    bool has_external_allocation() const;
    // XP2 declaration 0x2a52e80
    void set_external_allocation(InlinedLinearBlock::ALLOCATOR_BLOCK kExternalBlock);
    // XP2 declaration 0x2a52840
    InlinedLinearBlock::ALLOCATOR_BLOCK get_external_allocation_block();
    // XP2 declaration 0x2a52e90
    InlinedLinearBlock::ALLOCATOR_BLOCK get_internal_allocation_block();
};

} // namespace Types::LinearAlloc

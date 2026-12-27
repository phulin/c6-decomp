#pragma once

#include "Libraries.hpp"

namespace Types {

template<class T>
struct DefaultBlockAllocatorElement {
    using this_type = DefaultBlockAllocatorElement;
private:
    union {
        char aPayload[sizeof(T)];
        DefaultBlockAllocatorElement::this_type * m_pNextElement;
    };
public:
    // XP2 declaration 0x2a4f310
    // XP2 declaration 0x2bfe4b0
    T * GetVal();
    const T * GetVal() const;
    // XP2 declaration 0x2a4f390
    // XP2 declaration 0x2bfe530
    DefaultBlockAllocatorElement::this_type * ALLOC_GetNext() const;
    // XP2 declaration 0x2a4f2c0
    // XP2 declaration 0x2bfe550
    void ALLOC_SetNext(DefaultBlockAllocatorElement::this_type * pElement);
};

} // namespace Types

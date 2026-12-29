#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace Data {

struct Variant {
    union {
        bool m_bValue;
        int32 m_iValue;
        uint32 m_uiValue;
        float m_fValue;
    };
    Variant(bool);
    Variant(int32);
    Variant(uint32);
    Variant(float);
    Variant();
};

} // namespace Data

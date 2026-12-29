#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/char16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Reporting {

class Value {
    uint m_uiKey;
    ::Data::TypedVariant m_kVariant;
public:
    // XP2 declaration 0x2d4c920
    ~Value();
    // XP2 declaration 0x2d4c970
    Value(uint key, bool bValue);
    // XP2 declaration 0x2d4c9b0
    Value(uint key, int32 iValue);
    // XP2 declaration 0x2d4c9f0
    Value(uint key, uint32 uiValue);
    // XP2 declaration 0x2d4ca30
    Value(uint key, float fValue);
    // XP2 declaration 0x2d4ca80
    Value(uint key, int64 iValue);
    // XP2 declaration 0x2d4cac0
    Value(uint key, uint64 uiValue);
    // XP2 declaration 0x2d4cb00
    Value(uint key, const char * pszString);
    // XP2 declaration 0x2d4cb40
    Value(uint key, const char16 * pszString);
    // XP2 declaration 0x2d4cb90
    Value(uint key, const bool * pbValue, uint uiElementCount);
    // XP2 declaration 0x2d4cbe0
    Value(uint key, const int32 * piValue, uint uiElementCount);
    // XP2 declaration 0x2d4cc30
    Value(uint key, const uint32 * puiValue, uint uiElementCount);
    // XP2 declaration 0x2d4cc80
    Value(uint key, const int64 * piValue, uint uiElementCount);
    // XP2 declaration 0x2d4ccd0
    Value(uint key, const uint64 * puiValue, uint uiElementCount);
    // XP2 declaration 0x2d4cd20
    Value(uint key, const float * pfValue, uint uiElementCount);
    // XP2 declaration 0x2d4ce30
    Value(uint key, const ::Data::TypedVariant & kVariant);
    // XP2 declaration 0x2d4cd70
    Value(uint key, const GameCore::Player::ComponentID & kValue);
    // XP2 declaration 0x2d4cdd0
    Value(uint key, const GameCore::PlotCoord & kValue);
    // XP2 declaration 0x2d4ce80
    Value(uint key, ::Data::TypedVariant * pkVariant);
    // XP2 declaration 0x2d4b2a0
    uint GetKey() const;
    void SetKey(uint);
    // XP2 declaration 0x2d4b2b0
    const ::Data::TypedVariant & GetValue() const;
    ::Data::TypedVariant & EditValue();
};

// Linux XP2 RVA 0x2d4b2a0
inline uint Value::GetKey() const {
    return m_uiKey;
}

// Linux XP2 RVA 0x2d4b2b0
inline const ::Data::TypedVariant& Value::GetValue() const { return m_kVariant; }

} // namespace GameCore::Reporting

#pragma once

#include "GameCore/Reporting/Value.hpp"

namespace GameCore::Reporting {

// Linux XP2 RVA 0x2d4b2a0
inline uint Value::GetKey() const {
    return m_uiKey;
}

// Linux XP2 RVA 0x2d4b2b0
inline const ::Data::TypedVariant& Value::GetValue() const { return m_kVariant; }

} // namespace GameCore::Reporting

#pragma once

#include "GameCore/District/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::District {

// Linux XP2 RVA 0x2420e20
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() { return m_kProperties.edit(); }

// Linux XP2 RVA 0x20bcfa0
inline bool Instance::IsMarkedForDelete() const {
    return m_MarkedForDelete;
}

} // namespace GameCore::District

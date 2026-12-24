#pragma once

#include "GameCore/Configuration/Player/Instance.hpp"

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x29fbd30
inline Data::TypedVariantMap& Instance::EditValues() {
    return *m_pkVariants;
}

// Linux XP2 RVA 0x29fbd40
inline const Data::TypedVariantMap& Instance::GetValues() const {
    return *m_pkVariants;
}

} // namespace GameCore::Configuration::Player

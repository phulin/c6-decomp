#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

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

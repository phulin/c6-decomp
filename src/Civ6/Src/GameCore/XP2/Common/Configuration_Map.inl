#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
namespace GameCore::Configuration::Map {
inline const Data::TypedVariantMap& Instance::GetValues() const {
    return *m_pkVariants;
}
}
namespace GameCore::Configuration::Map {
inline void Instance::Reset() {
    if (!m_pkVariants) return;
    m_pkVariants->Clear(nullptr);
    BindEntries();
}
}

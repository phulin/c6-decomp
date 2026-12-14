#pragma once

#include "XP2/Types.hpp"
#include "GameCore/UnitAbility/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fbbb0 (implicit default constructor)
// Linux XP2 RVA 0x27fc570 (implicit destructor)
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    GameCore::UnitAbility::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::UnitAbility::EventStream

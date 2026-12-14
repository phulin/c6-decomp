#pragma once

#include "XP2/Types.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

// Linux XP2 RVA 0x2803e60 (implicit default constructor)
// Linux XP2 RVA 0x2804820 (implicit destructor)
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    int m_id;  // 0x4
    GameCore::UnitGreatPerson::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::UnitGreatPerson::EventStream

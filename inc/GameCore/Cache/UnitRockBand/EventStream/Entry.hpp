#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"
#include "uint.hpp"

namespace GameCore::Cache::UnitRockBand::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::UnitRockBand::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitRockBand::EventStream

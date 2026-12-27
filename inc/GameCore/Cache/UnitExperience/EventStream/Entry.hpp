#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::UnitExperience::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::Unit::Experience::Values m_kValues;
};

} // namespace GameCore::Cache::UnitExperience::EventStream

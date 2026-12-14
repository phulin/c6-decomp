#pragma once

#include "GameCore/UnitArchaeology/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitArchaeology::EventStream {

struct Entry {
    PlayerTypes m_ePlayer;
    unsigned int m_id;
    GameCore::UnitArchaeology::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitArchaeology::EventStream

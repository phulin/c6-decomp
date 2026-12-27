#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    int m_id;
    GameCore::UnitGreatPerson::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitGreatPerson::EventStream

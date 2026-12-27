#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerGreatPeoplePoints/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

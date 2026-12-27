#pragma once

#include "Libraries.hpp"

#include "GameAttribute.hpp"
#include "GameCore/PlayerReligion/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerReligion::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerReligion::Reflection::Variants1 m_kVariants;
    GameAttribute m_FaithYield;
};

} // namespace GameCore::Cache::PlayerReligion::EventStream

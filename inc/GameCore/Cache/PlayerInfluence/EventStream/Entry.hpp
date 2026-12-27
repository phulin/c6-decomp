#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerInfluence/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerInfluence::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerInfluence::EventStream

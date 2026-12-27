#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/PlayerDiplomacy/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Diplomacy::Values m_kValues;
    GameCore::Cache::AI::Diplomatic::Values m_kAIValues;
};

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

#pragma once

#include "Libraries.hpp"

#include "GameCore/Diplomacy/SessionID.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Session {

// XP2 declaration 0x2917b60
GameCore::PlayerTypes GetPlayer1FromID(GameCore::Diplomacy::SessionID id);
// XP2 declaration 0x2917b70
GameCore::PlayerTypes GetPlayer2FromID(GameCore::Diplomacy::SessionID id);
// XP2 declaration 0x2917b40
GameCore::Diplomacy::SessionID MakeID(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);

} // namespace GameCore::Diplomacy::Session

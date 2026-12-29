#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Session {

// XP2 declaration 0x2917b60
GameCore::PlayerTypes GetPlayer1FromID(GameCore::Diplomacy::SessionID id);
// XP2 declaration 0x2917b70
GameCore::PlayerTypes GetPlayer2FromID(GameCore::Diplomacy::SessionID id);
// XP2 declaration 0x2917b40
GameCore::Diplomacy::SessionID MakeID(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);

} // namespace GameCore::Diplomacy::Session

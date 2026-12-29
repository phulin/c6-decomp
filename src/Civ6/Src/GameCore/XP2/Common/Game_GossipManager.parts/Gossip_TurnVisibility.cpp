#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "au/GameCore/Game/Gossip/TurnVisibility.cpp.h"

namespace GameCore::Game::Gossip {

} // namespace GameCore::Game::Gossip

// Linux XP2 RVA 0x29b2d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::TurnVisibility & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

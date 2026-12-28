#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "au/GameCore/Game/Gossip/TurnVisibility.cpp.h"

namespace GameCore::Game::Gossip {























} // namespace GameCore::Game::Gossip

// Linux XP2 RVA 0x29b2d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::TurnVisibility & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "GameEffects/Objects/Game.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb950
GameCore::Game::Instance * Game::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eb970
const GameCore::Game::Instance * Game::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eb920
bool GameEffects::Objects::Game::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eb930
GameEffects::GameSubType GameEffects::Objects::Game::GetGameSubType() const { return m_SubType; }

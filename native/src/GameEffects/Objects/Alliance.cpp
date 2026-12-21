#include "GameEffects/Objects/Alliance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8480
GameCore::Game::Instance * Alliance::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e84a0
const GameCore::Game::Instance * Alliance::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e8310
bool GameEffects::Objects::Alliance::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8460
const GameEffects::AllianceReference Alliance::GetAlliance() const {
    return m_Alliance;
}

} // namespace GameEffects::Objects

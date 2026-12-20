#include "GameEffects/Objects/ProposedCombat.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x23ef760
bool GameEffects::Objects::ProposedCombat::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ef680
GameCore::Game::Instance * ProposedCombat::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ef6a0
const GameCore::Game::Instance * ProposedCombat::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ef630
bool GameEffects::Objects::ProposedCombat::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ef640
GameEffects::ProposedCombat * GameEffects::Objects::ProposedCombat::EditCombat() { return &m_ProposedCombat; }

// Linux XP2 RVA 0x23ef660
const GameEffects::ProposedCombat * GameEffects::Objects::ProposedCombat::GetCombat() const { return &m_ProposedCombat; }

#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/Game.cpp.h"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb6a0
GameEffects::ModifierObjectReference Game::GetPrimaryObject() {
    return GameEffects::MakeGameObject(GameEffects::GameSubType::Base, 0);
}

// Linux XP2 RVA 0x23eb6c0
std::string Game::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_GAME";
}

// Linux XP2 RVA 0x23eb700
std::string Game::GetName() const {
    return "Game";
}

// Linux XP2 RVA 0x23eb950
GameCore::Game::Instance * Game::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eb970
const GameCore::Game::Instance * Game::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23eb7d0
std::string GameEffects::Objects::Game::ToString() const { return "Game"; }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eb920
bool GameEffects::Objects::Game::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb680
static const GameEffects::ModifierObjectTypeId Game_TypeId = {0xc7d95be2, 0x48e2, 0x443a, {0x87, 0x49, 0x6d, 0x91, 0xf9, 0x29, 0xce, 0xed}};
GameEffects::ModifierObjectTypeId Game::GetTypeId() const {
    return Game_TypeId;
}

// Linux XP2 RVA 0x23eb740
IModifierObjectInterface* Game::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Game::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb810
bool Game::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Game::GetTypeId()))
        return rhs.GetTypeId() < Game::GetTypeId();
    const auto& other = static_cast<const Game&>(rhs);
    return std::tie(m_SubType, m_SubValue) < std::tie(other.m_SubType, other.m_SubValue);
}

// Linux XP2 RVA 0x23eb8b0
bool Game::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Game::GetTypeId()))
        return false;
    const auto& other = static_cast<const Game&>(rhs);
    return m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

} // namespace GameEffects::Objects

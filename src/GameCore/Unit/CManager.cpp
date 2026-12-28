#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Unit/IInstanceType.inl"
#include "auto/GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Unit/CManager.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c15810
const Instance* CManager::GetUnit(const Player::ComponentID& kUnitID) {
    if (!kUnitID.IsValid()) return nullptr;
    const auto* player = Player::Manager::Get().GetValidPlayer(kUnitID.GetPlayer());
    return player ? player->GetUnits().Find(kUnitID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x2c15870
Instance* CManager::EditUnit(const Player::ComponentID& kUnitID) {
    if (!kUnitID.IsValid()) return nullptr;
    auto* player = Player::Manager::Edit().EditValidPlayer(kUnitID.GetPlayer());
    return player ? player->GetUnits().Find(kUnitID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x2c15a00
const char* CManager::GetOwnerCivilizationAdjective(const Instance* pkUnit) {
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    return player ? player->GetCivilizationAdjective() : "Unknown Civilization";
}

} // namespace GameCore::Unit

namespace GameCore::Unit {

} // namespace GameCore::Unit

namespace GameCore::Unit {

} // namespace GameCore::Unit

namespace GameCore::Unit {

} // namespace GameCore::Unit

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c159b0
const char * CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    if (kID.IsValid()) {
        auto& value = GameCore::Player::Manager::Get();
        auto* validPlayer = value.GetValidPlayer(kID.GetPlayer());
        if (validPlayer) return validPlayer->GetName();
        return "Unknown Owner";
    }
    return "Unknown Owner";
}

// Linux XP2 RVA 0x2c15960
const char * CManager::GetOwnerName(const GameCore::Unit::Instance * pkUnit) {
    auto& value = GameCore::Player::Manager::Get();
    auto* validPlayer = value.GetValidPlayer(pkUnit->GetOwner());
    if (validPlayer) return validPlayer->GetName();
    return "Unknown Owner";
}

// Linux XP2 RVA 0x2c15930
const char * CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    if (kID.IsValid()) return GetTypeName(GetUnit(kID));
    return "Unknown Unit Type";
}

// Linux XP2 RVA 0x2c158d0
const char * CManager::GetTypeName(const GameCore::Unit::Instance * pkUnit) {
    if (pkUnit) {
        auto& unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
        auto* at = unitDefinitions.At(static_cast<unsigned int>(pkUnit->GetType()));
        if (at) return at->GetName();
        return "Unknown Unit Type";
    }
    return "Invalid Unit";
}

} // namespace GameCore::Unit

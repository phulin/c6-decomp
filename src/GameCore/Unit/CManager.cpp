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

// Linux XP2 RVA 0x2c158d0
const char* CManager::GetTypeName(const Instance* pkUnit) {
    if (pkUnit) {
        const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
        return unit ? unit->GetName() : "Unknown Unit Type";
    }
    return "Invalid Unit";
}

// Linux XP2 RVA 0x2c15a00
const char* CManager::GetOwnerCivilizationAdjective(const Instance* pkUnit) {
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    return player ? player->GetCivilizationAdjective() : "Unknown Civilization";
}

} // namespace GameCore::Unit

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c159b0
const char * CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    if (kID.IsValid()) {
        auto* validPlayer = GameCore::Player::Manager::Get().GetValidPlayer(kID.GetPlayer());
        if (validPlayer) return validPlayer->GetName();
        return "Unknown Owner";
    }
    return "Unknown Owner";
}

// Linux XP2 RVA 0x2c15960
const char * CManager::GetOwnerName(const GameCore::Unit::Instance * pkUnit) {
    auto* validPlayer = GameCore::Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    if (validPlayer) return validPlayer->GetName();
    return "Unknown Owner";
}

// Linux XP2 RVA 0x2c15930
const char * CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    if (kID.IsValid()) return GetTypeName(GetUnit(kID));
    return "Unknown Unit Type";
}

} // namespace GameCore::Unit

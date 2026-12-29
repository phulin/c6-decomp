#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

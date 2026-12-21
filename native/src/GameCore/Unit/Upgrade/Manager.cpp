#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x2c48b90
void GameCore::Unit::Upgrade::Manager::Uninitialize() {
}

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48b70
Game::Instance& Manager::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2c48b80
void Manager::Initialize(Game::IInstance* pkParent) {
    if (pkParent) m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2c48bd0
UnitTypes Manager::GetUpgradeUnitType(const Instance* pkUnit) const {
    if (!pkUnit) return UnitTypes::NO_UNIT;
    const auto* definition = pkUnit->GetDefinition();
    if (!definition) return UnitTypes::NO_UNIT;
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    return player ? Rules::Units::Get().GetAvailableUpgrade(definition, player) : UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2c48c40
int Manager::GetUpgradeCost(const Instance* pkUnit) const {
    if (!pkUnit) return 0;
    const auto upgrade = GetUpgradeUnitType(pkUnit);
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    if (!player) return 0;
    auto& rules = Rules::Units::Get();
    const auto type = pkUnit->GetType();
    const auto discount = pkUnit->GetUpgradeDiscount();
    return rules.GetUpgradeCost(type, upgrade, player, discount, pkUnit->GetMilitaryFormation(), pkUnit);
}

// Linux XP2 RVA 0x2c49340
ResourceTypes Manager::ResourceForUpgrade(const Instance* pkUnit) const {
    if (!pkUnit) return ResourceTypes::NO_RESOURCE;
    const auto upgrade = GetUpgradeUnitType(pkUnit);
    if (upgrade == UnitTypes::NO_UNIT) return ResourceTypes::NO_RESOURCE;
    const auto* resource = Definitions::GetUnitDefinitions().At(static_cast<uint>(upgrade))->GetStrategicResourceReference();
    return resource ? static_cast<ResourceTypes>(resource->GetCollectionIndex()) : ResourceTypes::NO_RESOURCE;
}

// Linux XP2 RVA 0x2c48a20
const Upgrade::Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c48a40
Upgrade::Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c48a60
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2c48ae0
Upgrade::Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.cpp",
        42, 51, 0) Manager();
}

// Linux XP2 RVA 0x2c48ba0
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

} // namespace GameCore::Unit::Upgrade

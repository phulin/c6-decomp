#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "EASTL/algorithm.h"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c73a20
bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c73a30
bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c73a40
bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleAmounts() const {
    return true;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c72d70
// Linux XP2 RVA 0x2c72c40
Resources::~Resources() {
    Revoke();
}

// Linux XP2 RVA 0x2c72c80
void Resources::Revoke() {
    if (!Game::GetInstance().IsInitialized() || m_iEnactTurn < 0) return;
    if (GetDuration() > 0 && Player::Manager::GetInstance().IsValid(m_eFromPlayer) &&
        Player::Manager::GetInstance().IsValid(m_eToPlayer) && GetResource() != ResourceTypes::NO_RESOURCE) {
        auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
        auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
        from.EditResources().EndExportResource(GetResource(), m_iAmount);
        to.EditResources().EndImportResource(GetResource(), m_iAmount);
    }
    m_iEnactTurn = -1;
}

// Linux XP2 RVA 0x2c738e0
int Resources::GetMaxAmount() const {
    int available = GetRemainingResourceAmount(m_eFromPlayer, GetResource(), GetDeal());
    if (GetDeal()) available = static_cast<int>(static_cast<uint>(available) + GetAmount());

    const auto resource = GetResource();
    if (resource == ResourceTypes::NO_RESOURCE) return available;
    const auto* definition = Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
    if (!definition) return available;
    const auto* consumption = Definitions::GetResource_ConsumptionDefinitions().Find(definition->GetTypeHash());
    if (!consumption || !consumption->IsAccumulate()) return available;

    const auto& receiver = Context::Globals::GetPlayer(m_eToPlayer).GetResources();
    const int cap = receiver.GetResourceStockpileCap(GetResource());
    const int owned = receiver.GetResourceAmount(GetResource(), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    return eastl::min(available, static_cast<int>(static_cast<uint>(cap) - owned));
}

} // namespace GameCore::Diplomacy::Deal::Item

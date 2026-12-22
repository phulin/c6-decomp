#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "Data/TypedVariant.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Types/Functions.hpp"
#include "EASTL/algorithm.h"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

namespace Serialization {
IStream & operator>>(IStream &, GameCore::ResourceTypes &);
}

namespace Data {
Serialization::IStream & operator>>(Serialization::IStream &, TypedVariantMap &);
Serialization::OStream & operator<<(Serialization::OStream &, const TypedVariantMap &);
}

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

const int CurrentVersion = 2;
const int CurrentParameterVersion = 1;

// Linux XP2 RVA 0x2c72d70
// Linux XP2 RVA 0x2c72c40
Resources::~Resources() {
    Revoke();
}

// Linux XP2 RVA 0x2c72be0
void Resources::SetResource(ResourceTypes eResource) {
    SetValueType(ValueType(static_cast<int>(eResource)));
}

// Linux XP2 RVA 0x2c72db0
void Resources::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (GetDuration() > 0) {
        if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
            !Player::Manager::GetInstance().IsAlive(m_eToPlayer) ||
            GetResource() == ResourceTypes::NO_RESOURCE) return;
        auto & from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
        auto & to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
        from.EditResources().BeginExportResource(GetResource(), m_iAmount);
        to.EditResources().BeginImportResource(GetResource(), m_iAmount);
        return;
    }

    const auto * resource = Definitions::GetResourceDefinitions().At(static_cast<uint>(GetResource()));
    const auto * consumption = Definitions::GetResource_ConsumptionDefinitions().Find(resource->GetTypeHash());
    if (!consumption || !consumption->IsAccumulate()) return;

    auto & from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto & to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    from.EditResources().ChangeResourceAmount(
        GetResource(), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
        static_cast<int>(0u - static_cast<uint>(m_iAmount)));
    to.EditResources().ChangeResourceAmount(
        GetResource(), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, m_iAmount);
}

// Linux XP2 RVA 0x2c72fd0
GameCore::Diplomacy::Deal::ValidationResult Resources::IsValid(
    const GameCore::Diplomacy::Deal::Instance * pkDeal,
    GameCore::Diplomacy::Deal::ResultsType * pkResults) const {
    auto result = Instance::IsValid(pkDeal, pkResults);
    if (result == GameCore::Diplomacy::Deal::ValidationResult::VALID && !IsEnacted() && GetParentID() == 0) {
        bool valid;
        if (GetDuration() != 0) {
            if (pkDeal && GetDeal() != pkDeal) {
                valid = GetRemainingResourceAmount(m_eFromPlayer, GetResource(), pkDeal) >= m_iAmount;
            } else {
                valid = GetMaxAmount() >= m_iAmount;
            }
        } else {
            const auto & receiver = Context::Globals::GetPlayer(m_eToPlayer).GetResources();
            valid = receiver.GetResourceStockpileCap(GetResource()) >
                    receiver.GetResourceAmount(GetResource(), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
        }
        if (!valid) {
            result = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            if (pkResults) {
                Reporting::AddString(*pkResults, 0x87150719,
                                     Localization::Lookup("LOC_DEAL_RESOURCES_NOT_ENOUGH"));
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2c73110
int Resources::GetRemainingResourceAmount(GameCore::PlayerTypes eFromPlayer,
                                          GameCore::ResourceTypes eResource,
                                          const GameCore::Diplomacy::Deal::Instance * pkForDeal) {
    if (!Player::Manager::GetInstance().IsValid(eFromPlayer)) return 0;

    auto & player = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    int amount = player.GetResources().GetResourceAmount(
        eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    const int cap = player.GetResources().GetResourceStockpileCap(eResource);
    if (cap > 0 && amount > cap) amount = cap;

    if (pkForDeal) {
        const auto & items = pkForDeal->GetItems();
        auto item = items.begin();
        const auto itemEnd = items.end();
        for (; item != itemEnd; ++item) {
            const auto * instance = item->get();
            if (instance->GetType() != 0xc03f9783u) continue;
            if (instance->GetFromPlayer() != eFromPlayer) continue;
            const auto & resourceItem = static_cast<const Resources &>(*instance);
            if (resourceItem.GetResource() != eResource) continue;
            amount -= instance->GetAmount();
        }
    }
    return amount;
}

// Linux XP2 RVA 0x2c73270
void Resources::Read(Serialization::IStream & kLoadFrom) {
    Instance::Read(kLoadFrom);
    int version;
    kLoadFrom >> version;
    kLoadFrom >> m_iAmount;
    if (version == 1) {
        ResourceTypes resource;
        Serialization::operator>>(kLoadFrom, resource);
        SetResource(resource);
    }
}

// Linux XP2 RVA 0x2c732c0
void Resources::Write(Serialization::OStream & kSaveTo) {
    Instance::Write(kSaveTo);
    kSaveTo << CurrentVersion;
    kSaveTo << m_iAmount;
}

// Linux XP2 RVA 0x2c73300
void Resources::ReadParameters(Serialization::IStream & kLoadFrom) {
    int version;
    kLoadFrom >> version;
    kLoadFrom >> m_kParameters;
    SetValueType(ValueType(static_cast<int>(GameCore::Types::GetIndex(
        static_cast<ResourceTypes>(static_cast<int>(GetValueType()))))));
}

// Linux XP2 RVA 0x2c73390
void Resources::WriteParameters(Serialization::OStream & kSaveTo) {
    Data::TypedVariantMap parameters(m_kParameters);
    const int value = static_cast<int>(GetValueType());
    parameters.SetVariant(0x234988cfu,
                          static_cast<int>(GameCore::Types::GetHash(static_cast<ResourceTypes>(value))));
    kSaveTo << CurrentParameterVersion;
    kSaveTo << parameters;
}

// Linux XP2 RVA 0x2c73410
Resources * Resources::Create() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.cpp",
                0x103, 0x33, 0) Resources();
}

// Linux XP2 RVA 0x2c73480
void Resources::CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal,
                               GameCore::PlayerTypes eFromPlayer,
                               GameCore::PlayerTypes eToPlayer,
                               uint uiSubType,
                               GameCore::Diplomacy::Deal::ItemArray & kItems) {
    const auto * dealItem = Definitions::GetDealItemDefinitions().Find(0xc03f9783u);
    if (!dealItem || !dealItem->IsAllowDurationTrade()) return;
    if (!Player::Manager::GetInstance().IsAlive(eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsAlive(eToPlayer)) return;

    auto & from = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    const auto & consumptionDefinitions = Definitions::GetResource_ConsumptionDefinitions();
    const auto & resourceDefinitions = Definitions::GetResourceDefinitions();
    auto resource = resourceDefinitions.begin();
    const auto resourceEnd = resourceDefinitions.end();
    for (; resource != resourceEnd; ++resource) {
        const auto * definition = *resource;
        const auto eResource = static_cast<ResourceTypes>(definition->GetCollectionIndex());
        if (!CanTrade(eResource)) continue;
        const int amount = GetRemainingResourceAmount(from.GetID(), eResource, nullptr);
        if (amount <= 0) continue;

        Resources * item = Create();
        item->SetPlayers(eFromPlayer, eToPlayer);
        const auto * consumption = consumptionDefinitions.Find(definition->GetTypeHash());
        item->m_iDuration = consumption && consumption->IsAccumulate() ? 0 : 30;
        item->SetResource(eResource);
        item->m_iAmount = amount;
        std::unique_ptr<Instance> itemBase(item);
        kItems.push_back(std::move(itemBase));
    }
}

// Linux XP2 RVA 0x2c73650
bool Resources::CanTrade(GameCore::ResourceTypes eResource) {
    const int index = static_cast<int>(GameCore::Types::GetIndex(eResource));
    if (index == -1) return false;
    const auto * resource = Definitions::GetResourceDefinitions().At(static_cast<uint>(index));
    const uint resourceClass = resource->GetResourceClassTypeHash();
    return resourceClass == 0xa9f06a65u || resourceClass == 0xc163880au;
}

// Linux XP2 RVA 0x2c736a0
void Resources::SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer) {
    Instance::SetPossibleTableItems(L, aiPlayer);
    lua_pushinteger(L, static_cast<int>(GetResource()));
    lua_setfield(L, -2, "ForType");

    const int index = static_cast<int>(GameCore::Types::GetIndex(GetResource()));
    if (index != -1) {
        const auto * resource = Definitions::GetResourceDefinitions().At(static_cast<uint>(index));
        lua_pushstring(L, resource->GetName());
    } else {
        lua_pushnil(L);
    }
    lua_setfield(L, -2, "ForTypeName");
}

// Linux XP2 RVA 0x2c73730
void Resources::SetValueType(const Instance::ValueType & kValue) {
    const uint translated = TranslateValueType(
        GetSubType(), static_cast<uint>(static_cast<int>(kValue)));
    m_kParameters.SetVariant(0x234988cfu, static_cast<int>(translated));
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

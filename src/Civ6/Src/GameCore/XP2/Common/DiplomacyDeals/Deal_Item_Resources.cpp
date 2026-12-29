#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "EASTL/algorithm.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"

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
    auto eResult = Instance::IsValid(pkDeal, pkResults);
    if (eResult == ValidationResult::VALID) {
        if (!IsEnacted() && GetParentID() == 0) {
            if (GetDuration() != 0) {
                int iMaxAmount = !pkDeal || pkDeal == GetDeal()
                    ? GetMaxAmount()
                    : GetRemainingResourceAmount(m_eFromPlayer, GetResource(), pkDeal);
                if (iMaxAmount < m_iAmount) {
                    if (pkResults) {
                        Localization::String szString =
                            Localization::Lookup("LOC_DEAL_RESOURCES_NOT_ENOUGH");
                        Reporting::AddString(*pkResults, 0x87150719, szString);
                    }
                    return ValidationResult::INVALID;
                }
            } else {
                const auto& toPlayerResources = Context::Globals::GetPlayer(m_eToPlayer).GetResources();
                if (toPlayerResources.GetResourceStockpileCap(GetResource()) <=
                    toPlayerResources.GetResourceAmount(
                        GetResource(), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)) {
                    return ValidationResult::INVALID;
                }
            }
        }
    }
    return eResult;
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
        for (const auto & item : items) {
            if (item->GetType() != 0xc03f9783u) continue;
            if (item->GetFromPlayer() != eFromPlayer) continue;
            const auto & resourceItem = static_cast<const Resources &>(*item);
            if (resourceItem.GetResource() != eResource) continue;
            amount -= item->GetAmount();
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
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_Resources.cpp"),
                0x103, 0x33, 0) Resources();
}

// Linux XP2 RVA 0x2c73480
void Resources::CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal,
                               GameCore::PlayerTypes eFromPlayer,
                               GameCore::PlayerTypes eToPlayer,
                               uint uiSubType,
                               GameCore::Diplomacy::Deal::ItemArray & kItems) {
    const auto & resourceDealDefinition = Definitions::GetDealItemDefinitions().Find(0xc03f9783u);
    if (!resourceDealDefinition || !resourceDealDefinition->IsAllowDurationTrade()) return;
    if (!Player::Manager::GetInstance().IsAlive(eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsAlive(eToPlayer)) return;

    auto & kPlayer = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    const auto & kResourceConsumptions = Definitions::GetResource_ConsumptionDefinitions();
    const auto & resourceDefinitions = Definitions::GetResourceDefinitions();
    for (auto * const & kResource : resourceDefinitions) {
        const auto eResource = static_cast<ResourceTypes>(kResource->GetCollectionIndex());
        if (!CanTrade(eResource)) continue;
        const int amount = GetRemainingResourceAmount(kPlayer.GetID(), eResource, nullptr);
        if (amount <= 0) continue;

        Resources * item = Create();
        item->SetPlayers(eFromPlayer, eToPlayer);
        const auto * consumption = kResourceConsumptions.Find(kResource->GetTypeHash());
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
    if (index != -1) {
        const auto * resource = Definitions::GetResourceDefinitions().At(static_cast<uint>(index));
        const uint resourceClass = resource->GetResourceClassTypeHash();
        return resourceClass == 0xa9f06a65u || resourceClass == 0xc163880au;
    }
    return false;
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

// Linux XP2 RVA 0x2c73690
uint Resources::TranslateValueType(uint, uint eValueType) {
    return static_cast<uint>(GameCore::Types::GetIndex(static_cast<ResourceTypes>(eValueType)));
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
    if (GetDeal()) available += static_cast<uint>(GetAmount());

    const auto resource = GetResource();
    if (resource == ResourceTypes::NO_RESOURCE) return available;
    const auto* definition = Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
    if (!definition) return available;
    const auto* consumption = Definitions::GetResource_ConsumptionDefinitions().Find(definition->GetTypeHash());
    if (!consumption || !consumption->IsAccumulate()) return available;

    const auto& receiver = Context::Globals::GetPlayer(m_eToPlayer).GetResources();
    const int owned = receiver.GetResourceAmount(GetResource(), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    return eastl::min(available, static_cast<int>(static_cast<uint>(receiver.GetResourceStockpileCap(GetResource())) - owned));
}

// Linux XP2 RVA 0x2c72f50
const char* Resources::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const auto resource = GetResource();
        if (Definitions::GetResourceDefinitions().Find(static_cast<uint>(resource))) {
            Platform::strcpy_s(pszBuffer, uiBufferSize, Definitions::GetResourceDefinitions().Find(static_cast<uint>(resource))->GetResourceType());
        } else if (resource == ResourceTypes::NO_RESOURCE) {
            Platform::strcpy_s(pszBuffer, uiBufferSize, "No Resource");
        } else {
            Platform::snprintf(pszBuffer, uiBufferSize, "Invalid Resource (%d)", static_cast<int>(resource));
        }
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c73780
const char* Resources::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const char* pszName = GameCore::Types::GetName(GetResource());
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c737c0
const char* Resources::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const char* pszName = GameCore::Types::GetDisplayName(GetResource());
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x3c00534
uint Resources::ms_uiTypeHash = 0xc03f9783;

// Linux XP2 RVA 0x2c738c0
int Resources::GetAmount() const { return m_iAmount; }

// Linux XP2 RVA 0x2c738d0
void Resources::SetAmount(int iAmount) { m_iAmount = iAmount; }

// Linux XP2 RVA 0x2c73770
Types Resources::GetValueCategory() const { return Types::RESOURCES; }

// Linux XP2 RVA 0x2c72d90
void Resources::DoTurn(uint dealId) { if (IsExpired()) Revoke(); }

// Linux XP2 RVA 0x2c73800
bool Resources::IsEquivalent(const Instance& kItem) const {
    if (Instance::IsEquivalent(kItem) && GetResource() == static_cast<const Resources&>(kItem).GetResource() &&
           (GetDuration() != 0 || GetParentID() == kItem.GetParentID())) return true;
    return false;
}

// Linux XP2 RVA 0x2c73860
bool Resources::IsMutuallyExclusiveWith(const Instance& kItem) const {
    if (GetType() == kItem.GetType() && m_uiSubType == kItem.GetSubType() &&
        m_eFromPlayer == kItem.GetFromPlayer()) {
        if (m_eToPlayer == kItem.GetToPlayer()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c73220
Instance& Resources::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
        m_iAmount = static_cast<const Resources&>(rhs).m_iAmount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c72b90
Resources::Resources()
    : m_iAmount(0) { SetResource(ResourceTypes::NO_RESOURCE); }

} // namespace GameCore::Diplomacy::Deal::Item

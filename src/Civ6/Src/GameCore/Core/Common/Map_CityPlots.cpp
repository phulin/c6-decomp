#include "CivTech/Libs/Types/Types_SparseVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.parts/CityAttributeCache.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYields.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.inl"

namespace GameCore::Map {

static CityAttributeCache ms_kCityAttributeCache;

// Linux XP2 RVA 0x2a41830
CityPlots::CityPlots(IInstance* parent)
    : m_Initialized(false), m_pkParent(parent) {
    ms_kCityAttributeCache.Reserve(256);
}

// Linux XP2 RVA 0x2a41870
CityPlots::~CityPlots() {
    ms_kCityAttributeCache.destroy();
}

// Linux XP2 RVA 0x2a41890
const GameEffects::PlotYieldData* CityPlots::GetPlotYieldData(int index) const {
    const auto* plot = m_pkParent->GetPlot(index);
    if (plot) {
        auto* game = Context::Globals::GetGame();
        if (!game->GetGameEffects()) return nullptr;
        const auto& yields = game->GetGameEffects()->GetPlotYields();
        const auto handle = plot->GetCityAttributes().GetPlotYieldEffect();
        return handle ? yields.GetPlotYields(handle) : nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a41900
void CityPlots::RestorePlotYieldData() {
    auto& yields = Context::Globals::GetGame()->GetGameEffects()->GetPlotYields();
    const int count = m_pkParent->GetPlotCount();
    for (int i = 0; i < count; ++i) {
        const auto* plot = m_pkParent->GetPlot(i);
        if (!plot) continue;
        const auto id = plot->GetCityAttributes().GetWorkingCity();
        if (!id.IsValid()) continue;
        const auto* city = Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
        if (!city) continue;
        const auto handle = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
        m_pkParent->EditPlot(i)->EditCityAttributes().SetPlotYieldEffect(handle);
    }
}

// Linux XP2 RVA 0x2a41a10
void CityPlots::RestoreValidDomainData() {
    Context::Globals::GetGame();
    const int count = m_pkParent->GetPlotCount();
    for (int i = 0; i < count; ++i) {
        auto* plot = m_pkParent->EditPlot(i);
        if (plot && plot->HasCityAttributes()) SetValidDomains(plot);
    }
}

// Linux XP2 RVA 0x2a41a80
void CityPlots::SetValidDomains(Plot::Instance* plot) {
    auto& attributes = plot->EditCityAttributes();
    attributes.m_kValues.m_validDomains = 0;
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_SEA))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_SEA, true);
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_LAND))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_LAND, true);
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_HOVER))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_HOVER, true);
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_AIR))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_AIR, true);
}

// Linux XP2 RVA 0x2a41ca0
void CityPlots::SetWorkingCity(PlotCoord location, PlayerTypes player, int cityID) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(player, cityID);
}

// Linux XP2 RVA 0x2a41d20
const City::Instance* CityPlots::GetWorkingCity(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (plot) {
        const auto id = plot->GetCityAttributes().GetWorkingCity();
        if (!id.IsValid()) return nullptr;
        return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a41e20
GameCore::Player::CityID CityPlots::GetWorkingCityID(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (plot) return plot->GetCityAttributes().GetWorkingCity();
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a41e70
void CityPlots::SetPurchasedByCity(PlotCoord location, PlayerTypes player, int cityID) {
    auto* plot = m_pkParent->EditPlot(location.x, location.y);
    if (!plot) return;
    plot->SetOwner(player, static_cast<unsigned int>(cityID));
    auto* game = Context::Globals::GetGame();
    auto& players = GameCore::Player::Manager::GetInstance();
    if (!players.IsValid(player)) return;
    auto* city = game->GetPlayer(player).GetCities().Find(static_cast<unsigned int>(cityID));
    if (!city) return;
    auto& yields = game->GetGameEffects()->GetPlotYields();
    const auto effect = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
    auto& attributes = plot->EditCityAttributes();
    if (attributes.GetPlotYieldEffect())
        yields.RemovePlotYields(attributes.GetPlotYieldEffect());
    attributes.SetPlotYieldEffect(effect);
    SetValidDomains(plot);
}

// Linux XP2 RVA 0x2a41fc0
const City::Instance* CityPlots::GetPurchasedByCity(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (plot) {
        const auto id = plot->GetCityAttributes().GetOwningCity();
        if (!id.IsValid()) return nullptr;
        return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a420c0
GameCore::Player::CityID CityPlots::GetPurchasedByCityID(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (plot) return plot->GetCityAttributes().GetOwningCity();
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a42110
uint CityPlots::GetPurchasedPlots(const GameCore::Player::CityID& id, CityPlotArray& output) const {
    for (int i = m_pkParent->GetPlotCount(); i--;) {
        const auto* plot = m_pkParent->GetPlotUnchecked(i);
        if (plot->GetCityAttributes().GetOwningCity() == id) output.push_back(i);
    }
    return output.size();
}

// Linux XP2 RVA 0x2a421b0
void CityPlots::SetPurchasedPlots(const GameCore::Player::CityID& id, const CityPlotArray& plots) {
    auto* city = Context::Globals::GetGame()->GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
    if (!city) return;
    auto& yields = Context::Globals::GetGame()->GetGameEffects()->GetPlotYields();
    for (auto it = plots.begin(); it != plots.end(); ++it) {
        auto* plot = m_pkParent->EditPlot(*it);
        if (!plot) continue;
        if (plot->GetCityAttributes().GetOwningCity() != id) {
            plot->SetOwner(id.GetOwner(), id.GetID());
            plot->EditCityAttributes().SetWorkingCity(id.GetOwner(), id.GetID());
            const auto effect = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
            auto& attributes = plot->EditCityAttributes();
            if (attributes.GetPlotYieldEffect())
                yields.RemovePlotYields(attributes.GetPlotYieldEffect());
            attributes.SetPlotYieldEffect(effect);
            SetValidDomains(plot);
        }
    }
}

// Linux XP2 RVA 0x2a42400
void CityPlots::Clear(const GameCore::Player::CityID& id) {
    const int count = m_pkParent->GetPlotCount();
    int i = count - 1;
    if (count) do {
        auto* plot = m_pkParent->EditPlotUnchecked(i);
        if (plot->GetCityAttributes().GetOwningCity() == id) {
            RemovePlotYields(plot);
            plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
        }
    } while (i--);
}

// Linux XP2 RVA 0x2a42500
const Plot::CityAttributes& CityPlots::GetAttributes(uint index) {
    if (!ms_kCityAttributeCache.is_element_valid(index)) index = 0;
    return ms_kCityAttributeCache[index].data;
}

// Linux XP2 RVA 0x2a42540
Plot::CityAttributes& CityPlots::EditAttributes(uint index) {
    if (!ms_kCityAttributeCache.is_element_valid(index))
        index = ms_kCityAttributeCache.Alloc();
    return ms_kCityAttributeCache[index].data;
}

// Linux XP2 RVA 0x2a42580
uint CityPlots::AllocateAttributes() {
    return ms_kCityAttributeCache.Alloc();
}

// Linux XP2 RVA 0x2a42590
void CityPlots::DeallocateAttributes(uint index) {
    if (!index || !ms_kCityAttributeCache.is_element_valid(index)) return;
    const auto effect = ms_kCityAttributeCache[index].data.GetPlotYieldEffect();
    if (effect) {
        auto* game = Context::Globals::GetGame();
        auto* effects = game->GetGameEffects();
        if (effects) effects->GetPlotYields().RemovePlotYields(effect);
    }
    ms_kCityAttributeCache.Free(index);
}

// Linux XP2 RVA 0x2a41bb0
bool CityPlots::Initialize() {
    if (!m_Initialized) {
        ms_kCityAttributeCache.clear();
        ms_kCityAttributeCache.Alloc();
        for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
            m_pkParent->EditPlotUnchecked(i)->InitializeCityAttributes();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2a41c30
void CityPlots::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
        m_pkParent->EditPlotUnchecked(i)->ClearCityAttributes();
    ms_kCityAttributeCache.clear();
}

// Linux XP2 RVA 0x2a423a0
void CityPlots::Clear(const CityPlotArray& plots) {
    for (auto it = plots.begin(); it != plots.end(); ++it)
        if (auto* plot = m_pkParent->EditPlot(*it))
            plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}

// Linux XP2 RVA 0x2a41b40
bool CityPlots::IsValidForDomain(const Plot::Instance* plot, DomainTypes domain) const {
    switch (domain) {
    case DomainTypes::DOMAIN_SEA:
        if (!plot->IsWater() && (!plot->IsCity() || !plot->IsCoastalLand(1)))
            return false;
        return true;
    case DomainTypes::DOMAIN_LAND:
        return !plot->IsWater();
    case DomainTypes::DOMAIN_AIR:
    case DomainTypes::DOMAIN_HOVER:
        return true;
    default:
        return false;
    }
}

// Linux XP2 RVA 0x2a41da0
City::Instance* CityPlots::EditWorkingCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetWorkingCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a42040
City::Instance* CityPlots::EditPurchasedByCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetOwningCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a424a0
bool CityPlots::RemovePlotYields(Plot::Instance* plot) {
    auto& attributes = plot->EditCityAttributes();
    const auto effect = attributes.GetPlotYieldEffect();
    if (!effect) return false;
    auto* game = Context::Globals::GetGame();
    auto* effects = game->GetGameEffects();
    if (!effects) return false;
    effects->GetPlotYields().RemovePlotYields(effect);
    attributes.SetPlotYieldEffect(0);
    return true;
}

} // namespace GameCore::Map

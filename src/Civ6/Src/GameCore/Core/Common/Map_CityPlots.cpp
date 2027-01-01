#include "CivTech/Libs/Types/Types_SparseVector.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Map::Plot {

 class CityAttributes;

} // namespace GameCore::Map::Plot

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Map {

using CityAttributeCache = ::Types::SparseVector<::Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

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

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"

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
    const auto* pkPlot = m_pkParent->GetPlot(index);
    if (pkPlot) {
        auto* pGame = Context::Globals::GetGame();
        if (pGame->GetGameEffects()) {
            const auto& plotYields = pGame->GetGameEffects()->GetPlotYields();
            const uint32 uiPlotYieldEffectHandle = pkPlot->GetCityAttributes().GetPlotYieldEffect();
            if (uiPlotYieldEffectHandle != 0) {
                return plotYields.GetPlotYields(uiPlotYieldEffectHandle);
            }
        }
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

// Linux XP2 RVA 0x2a41ca0
void CityPlots::SetWorkingCity(PlotCoord location, PlayerTypes player, int cityID) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(player, cityID);
}

// Linux XP2 RVA 0x2a41d20
const City::Instance* CityPlots::GetWorkingCity(PlotCoord location) const {
    const auto* pkPlot = m_pkParent->GetPlot(location.x, location.y);
    if (pkPlot) {
        const auto kEntry = pkPlot->GetCityAttributes().GetWorkingCity();
        if (kEntry.IsValid()) {
            const auto& kPlayer = Context::Globals::GetPlayer(kEntry.GetOwner());
            return kPlayer.GetCities().Find(kEntry.GetID());
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a41da0
City::Instance* CityPlots::EditWorkingCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetWorkingCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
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
    const auto* pkPlot = m_pkParent->GetPlot(location.x, location.y);
    if (pkPlot) {
        const auto kEntry = pkPlot->GetCityAttributes().GetOwningCity();
        if (kEntry.IsValid()) {
            const auto& kPlayer = Context::Globals::GetPlayer(kEntry.GetOwner());
            return kPlayer.GetCities().Find(kEntry.GetID());
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a42040
City::Instance* CityPlots::EditPurchasedByCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetOwningCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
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
    auto* pGame = Context::Globals::GetGame();
    auto& player = pGame->GetPlayer(id.GetOwner());
    auto* city = player.GetCities().Find(id.GetID());
    if (!city) return;
    auto& yields = pGame->GetGameEffects()->GetPlotYields();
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

// Linux XP2 RVA 0x2a423a0
void CityPlots::Clear(const CityPlotArray& plots) {
    for (auto it = plots.begin(); it != plots.end(); ++it)
        if (auto* plot = m_pkParent->EditPlot(*it))
            plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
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

// Linux XP2 RVA 0x2a42500
const Plot::CityAttributes& CityPlots::GetAttributes(uint index) {
    if (ms_kCityAttributeCache.is_element_valid(index))
        return ms_kCityAttributeCache[index].data;
    return ms_kCityAttributeCache[0].data;
}

// Linux XP2 RVA 0x2a42540
Plot::CityAttributes& CityPlots::EditAttributes(uint index) {
    if (ms_kCityAttributeCache.is_element_valid(index)) {
        return ms_kCityAttributeCache[index].data;
    }
    index = ms_kCityAttributeCache.Alloc();
    return ms_kCityAttributeCache[index].data;
}

// Linux XP2 RVA 0x2a42580
uint CityPlots::AllocateAttributes() {
    return ms_kCityAttributeCache.Alloc();
}

// Linux XP2 RVA 0x2a42590
void CityPlots::DeallocateAttributes(uint index) {
    if (index != 0 && ms_kCityAttributeCache.is_element_valid(index)) {
        auto& kAttribs = ms_kCityAttributeCache[index].data;
        uint32 uiPlotYieldEffectHandle = kAttribs.GetPlotYieldEffect();
        if (uiPlotYieldEffectHandle != 0) {
            auto* pGame = Context::Globals::GetGame();
            auto* gameEffects = pGame->GetGameEffects();
            if (gameEffects) {
                auto& plotYields = gameEffects->GetPlotYields();
                plotYields.RemovePlotYields(uiPlotYieldEffectHandle);
            }
        }
        ms_kCityAttributeCache.Free(index);
    }
}

void CityPlots::SetWorkingCity(PlotCoord location, const GameCore::Player::CityID& id) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(id);
}

void CityPlots::SetPurchasedByCity(PlotCoord location, const GameCore::Player::CityID& id) {
    SetPurchasedByCity(location, id.GetOwner(), static_cast<int>(id.GetID()));
}

void CityPlots::Clear(int x, int) {
    if (auto* plot = m_pkParent->EditPlot(x, x))
        plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}

} // namespace GameCore::Map

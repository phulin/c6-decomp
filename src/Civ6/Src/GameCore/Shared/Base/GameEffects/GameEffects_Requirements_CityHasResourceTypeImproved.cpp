#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23767d0
const char* CityHasResourceTypeImproved::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED";
}

// Linux XP2 RVA 0x23767e0
void CityHasResourceTypeImproved::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23767f0
bool CityHasResourceTypeImproved::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_ResourceType = static_cast<GameCore::ResourceTypes>(arguments.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));

    // Linux XP2 RVA 0x23fe5d0
    const auto playerResourcesListener = [this](GameCore::Player::Instance* const& player, GameCore::ResourceTypes resource,
           GameCore::ResourceOwnershipTypes, int) {
        OnPlayerResourcesChanged(player, resource);
    };
    auto& gameEvents = parameters.GameEffects.GetSignals();
    m_OnPlayerResourcesChangedHandle = gameEvents.OnPlayerResourcesChanged.Subscribe(playerResourcesListener);

    // Linux XP2 RVA 0x23fe6d0
    const auto annexedListener = [this](GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance* plot,
           GameCore::Player::CityID) {
        OnPlotChanged(plot);
    };
    auto& plotAnnexedEvent = parameters.GameEffects.GetSignals().OnPlotAnnexed;
    m_OnPlotAnnexedHandle = plotAnnexedEvent.Subscribe(annexedListener);

    // Linux XP2 RVA 0x23fe7b0
    const auto builtListener = [this](GameCore::City::Instance* const& city, bool) {
        OnCityChanged(city);
    };
    auto& cityBuiltEvent = parameters.GameEffects.GetSignals().OnCityBuilt;
    m_OnCityBuiltHandle = cityBuiltEvent.Subscribe(builtListener);

    // Linux XP2 RVA 0x23fe890
    const auto destroyedListener = [this](GameCore::City::Instance* const& city) {
        OnCityChanged(city);
    };
    auto& cityDestroyedEvent = parameters.GameEffects.GetSignals().OnCityDestroyed;
    m_OnCityDestroyedHandle = cityDestroyedEvent.Subscribe(destroyedListener);

    // Linux XP2 RVA 0x23fe970
    const auto constructedListener = [this](const GameCore::Map::Plot::Instance* plot,
           const GameCore::ImprovementInitializationParameters& improvement) {
        OnImprovementConstructedOrDestroyed(plot, improvement.m_eType);
    };

    // Linux XP2 RVA 0x23fea50
    const auto improvementDestroyedListener = [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
           GameCore::ImprovementTypes improvement, bool) {
        OnImprovementConstructedOrDestroyed(plot, improvement);
    };

    // Linux XP2 RVA 0x23feb30
    const auto pillageRepairListener = [this](GameCore::Map::Plot::Instance* plot,
                                           GameCore::ImprovementTypes improvement) {
        OnImprovementConstructedOrDestroyed(plot, improvement);
    };

    m_ImprovementConstructedEventHandle = gameEvents.OnImprovementConstructed.Subscribe(constructedListener);
    m_ImprovementDestroyedEventHandle = gameEvents.OnImprovementDestroyed.Subscribe(improvementDestroyedListener);
    m_ImprovementPillagedEventHandle = gameEvents.OnImprovementPillaged.Subscribe(pillageRepairListener);
    m_ImprovementRepairedEventHandle = gameEvents.OnImprovementRepaired.Subscribe(pillageRepairListener);
    return true;
}

// Linux XP2 RVA 0x2376cc0
// Linux XP2 RVA 0x2376e30
CityHasResourceTypeImproved::~CityHasResourceTypeImproved() {
    m_OnPlayerResourcesChangedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2376e50
RequirementState CityHasResourceTypeImproved::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        if (const auto* city = view->GetCity()) {
            if (city->GetResources().CountLocalResourceTypes(m_ResourceType, true) > 0)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2376eb0
void CityHasResourceTypeImproved::OnPlayerResourcesChanged(
    const GameEffects::PlayerReference& player, GameCore::ResourceTypes resource) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return;
    const auto* city = view->GetCity();
    if (!city) return;
    const auto owner = city->GetOwner();
    const auto playerID = player->GetID();
    if (owner == playerID && m_ResourceType == resource) Invalidate();
}

// Linux XP2 RVA 0x2376f20
void CityHasResourceTypeImproved::OnCityChanged(const CityReference& city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view || !city) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2376f80
void CityHasResourceTypeImproved::OnPlotChanged(GameCore::Map::Plot::Instance* plot) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view && plot) {
        if (const auto* city = view->GetCity()) {
            const auto& player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto& map = GameCore::Map::GetInstance();
            const auto cityID = city->GetID();
            const GameCore::Player::CityID key(player.GetID(), cityID);
            const auto& cityPlots = map.GetCityPlots();
            eastl::vector<int> purchased;
            cityPlots.GetPurchasedPlots(key, purchased);
            for (const int plotIndex : purchased) {
                if (plot->GetIndex() == plotIndex) Invalidate();
            }
        }
    }
}

// Linux XP2 RVA 0x23770a0
void CityHasResourceTypeImproved::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!plot || !view) return;
    const auto* city = view->GetCity();
    if (!city) return;

    const auto& player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    const auto& map = GameCore::Map::GetInstance();
    const auto cityID = city->GetID();
    const GameCore::Player::CityID key(player.GetID(), cityID);
    const auto& cityPlots = map.GetCityPlots();
    eastl::vector<int> purchased;
    cityPlots.GetPurchasedPlots(key, purchased);
    for (auto plotIndex = purchased.begin(), end = purchased.end(); plotIndex != end; ++plotIndex) {
        const int index = *plotIndex;
        if (plot->GetIndex() == index) Invalidate();
    }
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasResourceTypeImproved>> autoregCityHasResourceTypeImproved;

} // namespace

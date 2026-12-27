#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/CityHasResourceTypeImproved.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23767e0
void CityHasResourceTypeImproved::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x23767d0
const char* CityHasResourceTypeImproved::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED";
}

// Linux XP2 RVA 0x23767f0
bool CityHasResourceTypeImproved::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_ResourceType = static_cast<GameCore::ResourceTypes>(arguments.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerResourcesChangedHandle = signals.OnPlayerResourcesChanged.Subscribe(
        // Linux XP2 RVA 0x23fe5d0
        [this](GameCore::Player::Instance* const& player, GameCore::ResourceTypes resource,
               GameCore::ResourceOwnershipTypes, int) {
            OnPlayerResourcesChanged(player, resource);
        });
    m_OnPlotAnnexedHandle = parameters.GameEffects.GetSignals().OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x23fe6d0
        [this](GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance* plot,
               GameCore::Player::CityID) {
            OnPlotChanged(plot);
        });
    m_OnCityBuiltHandle = parameters.GameEffects.GetSignals().OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x23fe7b0
        [this](GameCore::City::Instance* const& city, bool) {
            OnCityChanged(city);
        });
    m_OnCityDestroyedHandle = parameters.GameEffects.GetSignals().OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fe890
        [this](GameCore::City::Instance* const& city) {
            OnCityChanged(city);
        });
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x23fe970
        [this](const GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement.m_eType);
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fea50
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        });
    // Linux XP2 RVA 0x23feb30
    const auto improvementChanged = [this](GameCore::Map::Plot::Instance* plot,
                                           GameCore::ImprovementTypes improvement) {
        OnImprovementConstructedOrDestroyed(plot, improvement);
    };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(improvementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(improvementChanged);
    return true;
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

// Linux XP2 RVA 0x2376f20
void CityHasResourceTypeImproved::OnCityChanged(const CityReference& city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view || !city) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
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

// Linux XP2 RVA 0x2376f80
void CityHasResourceTypeImproved::OnPlotChanged(GameCore::Map::Plot::Instance* plot) {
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasResourceTypeImproved>> autoregCityHasResourceTypeImproved;
}

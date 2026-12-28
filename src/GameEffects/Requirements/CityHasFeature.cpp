#include "GameEffects/Requirements/CityHasFeature.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "au/GameEffects/Requirements/CityHasFeature.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375e20
const char * CityHasFeature::GetTypeName() { return "REQUIREMENT_CITY_HAS_FEATURE"; }

// Linux XP2 RVA 0x2375e30
void CityHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2376190
// Linux XP2 RVA 0x2376280
CityHasFeature::~CityHasFeature() {
    m_OnFeaturePlacedHandle.Unsubscribe();
    m_OnFeatureRemovedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2376410
void CityHasFeature::OnCityChanged(const CityReference& city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view || !city) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23762a0
RequirementState CityHasFeature::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            const auto& player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto& map = GameCore::Map::GetInstance();
            const auto id = city->GetID();
            const GameCore::Player::CityID key(player.GetID(), id);
            const auto& plots = map.GetCityPlots();
            eastl::vector<int> purchased;
            plots.GetPurchasedPlots(key, purchased);
            for (auto plotIndex = purchased.begin(), end = purchased.end(); plotIndex != end; ++plotIndex) {
                const int index = *plotIndex;
                const auto* plot = map.GetPlot(index);
                if (plot && m_FeatureType == plot->GetFeatureType())
                    return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2375e40
bool CityHasFeature::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_FeatureType = static_cast<GameCore::FeatureTypes>(arguments.GetDefinitionIndex(
        "FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));

    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnFeaturePlacedHandle = signals_.OnFeaturePlaced.Subscribe(
        // Linux XP2 RVA 0x23fe020
        [this](GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
            OnFeatureChanged(plot, feature);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnFeatureRemovedHandle = signals_.OnFeatureRemoved.Subscribe(
        // Linux XP2 RVA 0x23fe100
        [this](GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
            OnFeatureChanged(plot, feature);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnPlotAnnexedHandle = signals_.OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x23fe200
        [this](GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance* plot,
               GameCore::Player::CityID) {
            OnPlotChanged(plot);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals_.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x23fe2e0
        [this](GameCore::City::Instance* const& city, bool) {
            OnCityChanged(city);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCityDestroyedHandle = signals_.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fe3c0
        [this](GameCore::City::Instance* const& city) {
            OnCityChanged(city);
        });
    }
    return true;
}

// Linux XP2 RVA 0x23763d0
void CityHasFeature::OnFeatureChanged(
    GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (plot && view && m_FeatureType == feature) Invalidate();
}

// Linux XP2 RVA 0x2376470
void CityHasFeature::OnPlotChanged(GameCore::Map::Plot::Instance* plot) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!plot || !view) return;
    const auto* city = view->GetCity();
    if (!city) return;

    const auto& player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    const auto& map = GameCore::Map::GetInstance();
    const auto cityId = city->GetID();
    const GameCore::Player::CityID key(player.GetID(), cityId);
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
#include "GameEffects/Requirements/CityHasFeature.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFeature>> autoregCityHasFeature;
}

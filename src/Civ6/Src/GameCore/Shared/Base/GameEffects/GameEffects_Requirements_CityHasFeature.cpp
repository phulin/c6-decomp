#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasFeature.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375e20
const char * CityHasFeature::GetTypeName() { return "REQUIREMENT_CITY_HAS_FEATURE"; }

// Linux XP2 RVA 0x2375e30
void CityHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x2376190
// Linux XP2 RVA 0x2376280
CityHasFeature::~CityHasFeature() {
    m_OnFeaturePlacedHandle.Unsubscribe();
    m_OnFeatureRemovedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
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

// Linux XP2 RVA 0x23763d0
void CityHasFeature::OnFeatureChanged(
    GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view && plot && feature == m_FeatureType) Invalidate();
}

// Linux XP2 RVA 0x2376410
void CityHasFeature::OnCityChanged(const CityReference& city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view || !city) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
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

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFeature>> autoregCityHasFeature;

} // namespace

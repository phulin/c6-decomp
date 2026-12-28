#include "GameEffects/Requirements/PlayerHasFeature.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameEffects/Requirements/PlayerHasFeature.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2381a40
void PlayerHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2381cd0
// Linux XP2 RVA 0x2381d80
PlayerHasFeature::~PlayerHasFeature() {
    m_OnFeaturePlacedHandle.Unsubscribe();
    m_OnFeatureRemovedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2381a30
const char* PlayerHasFeature::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_FEATURE";
}

// Linux XP2 RVA 0x2381a50
bool PlayerHasFeature::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!subject) return false;

    GameEffects::ArgumentProcessor processor(parameters);
    m_PlayerId = subject->GetPlayer()->GetID();
    m_Feature = static_cast<GameCore::FeatureTypes>(processor.GetDefinitionIndex(
        "FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));

    if (m_Feature != GameCore::FeatureTypes::NO_FEATURE && m_PlayerId != GameCore::PlayerTypes::NO_PLAYER) {
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnFeaturePlacedHandle = signals_.OnFeaturePlaced.Subscribe(
            // Linux XP2 RVA 0x2402120
            [this](GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
                OnFeatureChanged(plot, feature);
            });
        }
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnFeatureRemovedHandle = signals_.OnFeatureRemoved.Subscribe(
            // Linux XP2 RVA 0x2402200
            [this](GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
                OnFeatureChanged(plot, feature);
            });
        }
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnPlotAnnexedHandle = signals_.OnPlotAnnexed.Subscribe(
            // Linux XP2 RVA 0x2402300
            [this](GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance* plot,
                   GameCore::Player::CityID) {
                OnFeatureChanged(plot, plot->GetFeatureType());
            });
        }
    }
    return true;
}

// Linux XP2 RVA 0x2381f40
void PlayerHasFeature::OnFeatureChanged(GameCore::Map::Plot::Instance* plot, GameCore::FeatureTypes feature) {
    if (feature != m_Feature) return;
    const auto playerId = m_PlayerId;
    if (playerId == plot->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x2381da0
RequirementState PlayerHasFeature::Test() {
    const auto* playerObject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!playerObject) return RequirementState::NotMet;
    const auto* player = playerObject->GetPlayer();
    auto* kMap = GameCore::Context::Globals::EditMap();
    auto& kMapCityPlots = kMap->GetCityPlots();
    for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
        GameCore::Map::CityPlotArray kPlots;
        kMapCityPlots.GetPurchasedPlots(city->GetComponentID(), kPlots);
        for (int kCityPlot : kPlots) {
            const auto* pkPlot = kMap->GetPlot(kCityPlot);
            if (pkPlot && pkPlot->GetFeatureType() == m_Feature) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasFeature.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasFeature>> autoregPlayerHasFeature;
}

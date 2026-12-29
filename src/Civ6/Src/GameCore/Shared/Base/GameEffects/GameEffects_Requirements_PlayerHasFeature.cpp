#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasFeature>> autoregPlayerHasFeature;
}

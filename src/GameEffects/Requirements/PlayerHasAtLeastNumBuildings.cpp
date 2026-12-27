#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerHasAtLeastNumBuildings.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f540
void PlayerHasAtLeastNumBuildings::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237f7e0
// Linux XP2 RVA 0x237f890
PlayerHasAtLeastNumBuildings::~PlayerHasAtLeastNumBuildings() {
    m_OnBuildingConstructed.Unsubscribe();
    m_OnBuildingDestroyed.Unsubscribe();
    m_OnBuildingPillageChanged.Unsubscribe();
}

// Linux XP2 RVA 0x237f530
const char* PlayerHasAtLeastNumBuildings::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS";
}

// Linux XP2 RVA 0x237f8b0
RequirementState PlayerHasAtLeastNumBuildings::Test() {
    if (const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()) {
        if (player->GetStats().GetNumBuildingsOfType(m_eBuilding) >= m_Amount)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237f550
bool PlayerHasAtLeastNumBuildings::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Amount = arguments.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
    m_eBuilding = GameCore::BuildingTypes(
        arguments.GetDefinitionIndex("BuildingType", buildingDefinitions, -1));

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructed = signals.OnBuildingConstructed.Subscribe(
        // Linux XP2 RVA 0x2400eb0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingChanged(city, building);
        });
    m_OnBuildingDestroyed = signals.OnBuildingDestroyed.Subscribe(
        // Linux XP2 RVA 0x2400f90
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingChanged(city, building);
        });
    m_OnBuildingPillageChanged = signals.OnBuildingPillageChanged.Subscribe(
        // Linux XP2 RVA 0x2401070
        [this](const GameCore::City::Instance* city, GameCore::BuildingTypes building, bool) {
            OnBuildingChanged(city, building);
        });
    return true;
}

// Linux XP2 RVA 0x237f900
void PlayerHasAtLeastNumBuildings::OnBuildingChanged(
    const GameCore::City::Instance* city,
    GameCore::BuildingTypes) {
    if (city) {
        const auto* player = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
        if (player && player->GetID() == city->GetOwner()) Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>> autoregPlayerHasAtLeastNumBuildings;
}

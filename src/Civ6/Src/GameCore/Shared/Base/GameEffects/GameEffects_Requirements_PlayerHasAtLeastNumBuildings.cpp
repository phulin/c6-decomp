#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasAtLeastNumBuildings.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>> autoregPlayerHasAtLeastNumBuildings;
}

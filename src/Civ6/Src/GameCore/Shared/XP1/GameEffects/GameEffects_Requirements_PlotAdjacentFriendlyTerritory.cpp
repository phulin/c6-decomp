#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentFriendlyTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlotAdjacentFriendlyTerritory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c4af0
void PlotAdjacentFriendlyTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c4a60
// Linux XP2 RVA 0x23c4ac0
PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory() {
    m_PlotAnnexedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c4ae0
const char* PlotAdjacentFriendlyTerritory::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_TERRITORY";
}

// Linux XP2 RVA 0x23c4b00
bool PlotAdjacentFriendlyTerritory::AdjacentPlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_PlotAnnexedEventHandle = signals.OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x2417150
        [this](
            GameCore::PlayerTypes,
            GameCore::City::Instance*,
            GameCore::Map::Plot::Instance* pkPlot,
            GameCore::Player::CityID) {
            OnPlotAnnexed(pkPlot);
        });
    return true;
}

// Linux XP2 RVA 0x23c4bb0
void PlotAdjacentFriendlyTerritory::OnPlotAnnexed(GameCore::Map::Plot::Instance * plot) {
    if (plot) SetState(true);
}

// Linux XP2 RVA 0x23c4bc0
RequirementState PlotAdjacentFriendlyTerritory::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    const auto* ownerUnitInterface = GetContext()->TryQueryInterface<IUnitInterface>();
    if (ownerUnitInterface) {
        const auto* pkUnit = ownerUnitInterface->GetUnit();
        if (pkUnit && GameCore::Rules::Movement::Get().GetDiplomaticTerritory(pkUnit->GetOwner(), plot) ==
                          GameCore::TerritoryTypes::FRIENDLY_TERRITORY)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>> autoregPlotAdjacentFriendlyTerritory;
}

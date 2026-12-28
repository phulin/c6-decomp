#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Requirements/PlotAdjacentFriendlyTerritory.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/TerritoryTypes.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentFriendlyTerritory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>> autoregPlotAdjacentFriendlyTerritory;
}

#include "GameCore/City/Founding.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/Operation/OperationConditionFunctions.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x21018b0
OperationConditionFunctions::~OperationConditionFunctions() = default;

// Linux XP2 RVA 0x215dfc0
bool OperationConditionFunctions::MeetsCondition(unsigned conditionHash, const Operation* operation) {
    if (m_operationConditionFunctions.find(conditionHash) == m_operationConditionFunctions.end())
        return false;
    return m_operationConditionFunctions[conditionHash](operation);
}

// Linux XP2 RVA 0x215e070
OperationConditionFunctions::OperationConditionFunctions() = default;

// Linux XP2 RVA 0x215e0a0
void OperationConditionFunctions::Initialize() {
    auto slot = Message::Slot(this, &OperationConditionFunctions::IsCoastalTarget);
    m_operationConditionFunctions[Utilities::MakeHash("IsCoastalTarget")] = std::move(slot);
}

// Linux XP2 RVA 0x215e110
bool OperationConditionFunctions::IsCoastalTarget(const Operation* op) {
    if (!op) return false;
    const auto target = Simulation::PlotCoord::Copy(op->GetTargetPoint());
    if (const auto* map = Context::Globals::GetMap()) {
        const auto* plot = map->grid.GetPlot(target);
        return plot && map->GetImprovementBuilder().game.IsCoastalLand(*plot, -1);
    }
    // The standalone turn driver can bind the same grid and placement
    // through the player roster without constructing a Map::Instance.
    const auto* owner = op->GetOwner();
    if (!owner || !owner->game || !owner->game->map) return false;
    const auto* plot = owner->game->map->GetPlot(target);
    if (!plot) return false;
    if (!owner->roster) throw std::logic_error("operation requires coastal plot data");
    return owner->roster->player.world.cities.IsCoastalLand(*plot, -1);
}

// Linux XP2 RVA 0x215e170
void OperationConditionFunctions::Uninitialize() {
    m_operationConditionFunctions.clear();
}

} // namespace GameCore::AI::Operation

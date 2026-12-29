#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"

#include <cassert>

using namespace GameCore;
using namespace GameCore::AI;
using namespace GameCore::AI::Operation;

int main() {
    OperationTeam team;
    assert(!team.MeetsMinimumRequirements() && !team.HasEnemiesInArea());
    assert(team.GetNeededUnit() == UnitTypes::NO_UNIT);
    for (int i = 0; i < NUM_OP_POSITIONS; ++i)
        assert(!team.GetOpPosition(static_cast<OPERATION_POINTS>(i)).IsValid());

    team.SetRallyPoint(PlotCoord{5, -2});
    team.SetTargetPoint(PlotCoord{9, 11});
    const auto& rally = team.GetOpPosition(OP_RALLY_POSITION);
    const auto& target = team.GetOpPosition(OP_TARGET_POSITION);
    assert(rally.x == 5 && rally.y == -2 && target.x == 9 && target.y == 11);
    assert(!team.GetOpPosition(OP_RETREAT_POSITION).IsValid());

    assert(!team.HasUnitListLocation(0));
    assert(team.AddUnitList() == 1);
    assert(team.HasUnitListLocation(0) && team.HasUnitListLocation(1));
    assert(!team.HasUnitListLocation(2) && !team.GetUnitListLocation(1).IsValid());
    team.GetUnitListLocation(99) = rally;
    team.GetUnitListLocation(1) = target;
    assert(team.AddUnitList() == 2);
    const auto& view = team;
    assert(view.GetUnitListLocation(0).x == 5 && view.GetUnitListLocation(1).y == 11);
    assert(&view.GetUnitListLocation(UINT32_MAX) == &view.GetUnitListLocation(0));
    assert(!view.GetUnitListLocation(2).IsValid());

    AiTarget observed;
    assert(observed.TargetType == AiTargetType::NO_AI_TARGET && !observed.Location.IsValid());
    assert(!observed.TargetRange && !observed.TargetPriority);
    assert(!observed.RefreshLocation && !observed.RefreshPriority && observed.IsCurrentlyVisible);
    OperationTarget pending;
    assert(pending.Enemy == PlayerTypes::NO_PLAYER && pending.TargetType == AiTargetType::NO_AI_TARGET);
    assert(!pending.Location.IsValid() && !pending.Rally.IsValid());
    CivKnowledge::ArmyUnitInfo unit(UnitTypes{3}, rally);
    team.SetRallyPoint(target);
    assert(unit.UnitType == UnitTypes{3} && unit.Num == 1 && unit.Location.x == 5);
}

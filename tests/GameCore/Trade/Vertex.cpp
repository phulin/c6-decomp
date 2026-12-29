#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
#include <cassert>

int main() {
    GameCore::Trade::Vertex empty;
    assert(!empty.IsValid());
    auto& shared = GameCore::Trade::Movement::GetInstance();
    assert(&shared == &GameCore::Trade::Movement::Edit());
    shared.SetMaxPathFinders(4);
    assert(GameCore::Trade::Movement::Edit().GetMaxPathFinders() == 4);
    GameCore::Trade::Movement movement;
    assert(movement.GetMaxPathFinders() == 1);
    movement.SetMaxPathFinders(7);
    assert(movement.GetMaxPathFinders() == 7);
    movement.SetMaxPathFinders(0);
    assert(movement.GetMaxPathFinders() == 1);
    assert(movement.PathDestValid(2, -1, nullptr, nullptr) == 1);
    movement.Uninitialize();
    assert(shared.GetMaxPathFinders() == 4);
    shared.SetMaxPathFinders(1);
}

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include <cassert>
#include <cstring>

int main() {
    using namespace GameCore;
    Player::DiplomaticModifierTracker tracker;
    assert(!tracker.IsActive() && tracker.Value() == FixedPoint(0));
    assert(std::strcmp(tracker.GetName().c_str(), "Unknown") == 0);
    const auto visibility = DiplomaticVisibilityTypes(1);
    assert(tracker.Initialize(2, 5, -4, 2, 2, 3, "Bonus", visibility));
    tracker.Activate();
    assert(tracker.IsActive() && tracker.Value() == FixedPoint(2));
    tracker.Update();
    tracker.Activate();
    assert(tracker.Value() == FixedPoint(2));
    tracker.Update();
    assert(tracker.Value() == FixedPoint(5));
    tracker.Deactivate();
    tracker.Update();
    tracker.Deactivate();
    assert(!tracker.IsActive() && tracker.Value() == FixedPoint(5));
    tracker.Update();
    assert(tracker.Value() == FixedPoint(2));
    tracker.Update();
    tracker.Update();
    assert(tracker.Value() == FixedPoint(0));

    assert(tracker.Initialize(-3, -6, 2, 2, 0, -1, "Penalty", visibility));
    tracker.Activate();
    assert(tracker.Value() == FixedPoint(-3));
    tracker.Update();
    tracker.Update();
    assert(tracker.Value() == FixedPoint(-5));
    assert(tracker.Initialize(-2, -8, 1, 1, 0, 1, "Immediate", visibility));
    assert(tracker.Value() == FixedPoint(-8));
    tracker.Deactivate();
    assert(tracker.Value() == FixedPoint(0));

    GameEffects::ImprovementReference a;
    a.PlotIndex = 7;
    a.CityId = Player::CityID(PlayerTypes(1), 3);
    a.eImprovement = ImprovementTypes(4);
    a.ePlayerId = PlayerTypes(2);
    auto b = a;
    assert(a == b && !(a < b) && !(b < a));
    b.ePlayerId = PlayerTypes(3);
    assert(!(a == b) && a < b);
    b.CityId.SetID(2);
    assert(b < a && !(a < b));
    b.eImprovement = ImprovementTypes(5);
    assert(a < b);
    b.PlotIndex = -1;
    assert(b < a);
}

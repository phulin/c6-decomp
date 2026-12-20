#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/EmergencySignal.hpp"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include <cassert>

int main() {
    using namespace GameCore;
    Emergency::Instance emergency{};
    const auto other = PlayerTypes{1};
    assert(emergency.GetNumMembers() == 0);
    assert(emergency.begin() == emergency.end());
    assert(emergency.GetMemberPlayers() == emergency.GetMemberPlayersEnd());
    assert(emergency.GetNumGoals() == 0 && emergency.IsGoalCompleted());
    assert(emergency.ContainsPlayerID(emergency.GetTarget()));
    assert(!emergency.ContainsPlayerID(other));
    assert(emergency.HasPlayerExamined(other));
    assert(!emergency.IsPlayerInFirstPlace(other));
    assert(emergency.GetPlayerScore(other) == 0);
    assert(emergency.GetPlayerScore(PlayerTypes::NO_PLAYER) == 0);
    assert(emergency.IsActive());
    Emergency::EmergencySignal signal(other, &emergency, Events::EventTypes{});
    assert(signal.ePlayer == other && signal.eTarget == emergency.GetTarget());
    assert(signal.eEmergency == emergency.GetType() && signal.iStartingTurn == emergency.GetStartingTurn());
}

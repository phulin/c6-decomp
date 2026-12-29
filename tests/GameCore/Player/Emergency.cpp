#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_EmergencyManager_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include <cassert>

int main() {
    using namespace GameCore;
    Emergency::Reflection::Status1 source{};
    source.m_bGoalCompleted.push_back(true);
    source.m_iPlayerScores.push_back(63);
    source.m_iPlayerTiers.push_back(2);
    source.m_bSuccess = true;
    source.turnsleft = 7;
    Emergency::Reflection::Status1 snapshot{};
    snapshot.m_iPlayerScores.push_back(0);
    snapshot = source;
    source.m_iPlayerScores[0] = 12;
    assert(snapshot.m_iPlayerScores.size() == 1 && snapshot.m_iPlayerScores[0] == 63);
    assert(snapshot.m_bGoalCompleted[0] && snapshot.m_iPlayerTiers[0] == 2);
    assert(snapshot.m_bSuccess && snapshot.turnsleft == 7);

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

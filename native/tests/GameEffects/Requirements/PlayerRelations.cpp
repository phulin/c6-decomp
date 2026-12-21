#include "GameEffects/Requirements/PlayerHasEnvoyWithEmergencyPlayer.hpp"
#include "GameEffects/Requirements/PlayerHasHighestRankInAnyVictory.hpp"
#include "GameEffects/Requirements/PlayerInJointEmergency.hpp"
#include "GameEffects/Requirements/PlayerIsSameSex.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderCollection.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include <cassert>
#include <string_view>

int main() {
    using namespace GameCore;
    using namespace GameEffects::Requirements;
    using namespace std::string_view_literals;

    assert(PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() ==
           "REQUIREMENT_PLAYER_HAS_ENVOY_WITH_EMERGENCY_DATA_PLAYER"sv);
    assert(PlayerHasHighestRankInAnyVictory::GetTypeName() == "REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY"sv);
    assert(PlayerInJointEmergency::GetTypeName() == "REQUIREMENT_PLAYER_IN_JOINT_EMERGENCY"sv);
    assert(PlayerIsSameSex::GetTypeName() == "REQUIREMENT_PLAYER_IS_SAME_SEX"sv);

    Types::Vector<unsigned, Types::LinearAlloc::Default<1, 0>> plots;
    plots.push_back(7u);
    plots.push_back(19u);
    assert(*plots.get_iterator_const(1) == 19u);
    assert(plots.get_iterator_const(2) == plots.end());

    // The target passes the membership query, so joint participation must exclude it separately.
    Emergency::Instance emergency{};
    assert(emergency.GetData(Emergency::Instance::CITY_ID) == emergency.GetDataEnd());
    assert(emergency.GetMemberPlayers() == emergency.GetMemberPlayersEnd());
    assert(emergency.ContainsPlayerID(emergency.GetTarget()));
    assert(!emergency.ContainsPlayerID(PlayerTypes{1}));

    const Definition::LeaderCollection leaders;
    assert(!leaders.Find(1u));
    assert(!leaders.Find(static_cast<unsigned>(-1)));

    Unit::GreatPerson person;
    const auto copy = person;
    assert(!copy.IsGreatPerson());
    assert(copy.GetIndividual() == GreatPersonIndividualTypes{-1});
}

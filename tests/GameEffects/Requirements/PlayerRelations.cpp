#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasEnvoyWithEmergencyPlayer.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasHighestRankInAnyVictory.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerInJointEmergency.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSameSex.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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

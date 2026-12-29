#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include <cassert>
#include <climits>

int main() {
    using namespace GameCore;
    Congress::Resolution ballot;
    const auto first = PlayerTypes{0};
    const auto last = PlayerTypes{63};
    assert(ballot.GetResolutionType() == ResolutionTypes::NO_RESOLUTION);
    assert(ballot.GetWinningPlayer() == PlayerTypes::NO_PLAYER);
    assert(!ballot.GetResolutionTypeString());
    assert(!ballot.DidPlayerChooseWinningTarget(first));
    assert(ballot.GetSelectedOption() == -1);
    assert(ballot.GetTotalVotes() == 0);
    for (int i = 0; i < 64; ++i) {
        assert(ballot.GetSelectedOption(PlayerTypes{i}) == -1);
        assert(ballot.GetPlayerVotes(PlayerTypes{i}) == 0);
    }
    for (auto invalid : {PlayerTypes::NO_PLAYER, PlayerTypes::MAX_PLAYERS, PlayerTypes::OBSERVER_ID}) {
        assert(!ballot.SetPlayerVotes(invalid, 5));
        assert(ballot.GetPlayerVotes(invalid) == 0);
        ballot.SubmitTargetAndOption(invalid, BuildingTypes{1}, 3);
        assert(ballot.GetSelectedOption(invalid) == -1);
    }
    ballot.SubmitTargetAndOption(first, UnitPromotionClassTypes::NO_PROMOTION_CLASS, 2);
    ballot.SubmitTargetAndOption(last, BuildingTypes{1}, 1);
    assert(ballot.GetSelectedOption(first) == 2 && ballot.GetSelectedOption(last) == 1);
    assert(ballot.SetPlayerVotes(first, INT_MAX));
    assert(ballot.SetPlayerVotes(last, 1));
    assert(ballot.GetTotalVotes() == INT_MIN);
    assert(ballot.SetPlayerVotes(first, -3));
    assert(ballot.GetTotalVotes() == 1);
    Congress::Resolution copy;
    copy.Copy(ballot);
    ballot.Reset(true);
    assert(ballot.GetTotalVotes() == -64 && ballot.GetPlayerVotes(last) == -1);
    assert(ballot.GetSelectedOption(first) == 2);
    assert(copy.GetTotalVotes() == 1 && copy.GetSelectedOption(last) == 1);
    ballot.Reset(false);
    assert(ballot.GetTotalVotes() == 0);
}

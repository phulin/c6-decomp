#include "AutoVariableString.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Phase/Processor.hpp"
#include "Types/Vector.inl"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

#include <algorithm>

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e3c0
Discussion::Discussion() {
    eProposingPlayer = PlayerTypes::NO_PLAYER;
    vPossibleDiscussions.clear();
    eDiscussionPoint = DiscussionTypes::NO_DISCUSSION;
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x280cec0
GameCore::PlayerTypes GameCore::Congress::Discussion::GetRequestingPlayer() const { return eProposingPlayer; }

// Linux XP2 RVA 0x2038dc0
GameCore::DiscussionTypes GameCore::Congress::Discussion::GetDiscussionType() const { return eDiscussionPoint; }

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e410
Discussion::Discussion(PlayerTypes target, PlayerTypes proposer) {
    iActivatedTurn = -1;
    eProposingPlayer = proposer;
    eTargetItem = static_cast<int>(target);
    vPossibleDiscussions.clear();
    eDiscussionPoint = DiscussionTypes::NO_DISCUSSION;
}

// Linux XP2 RVA 0x2c4e480
bool Discussion::IsDiscussionAvailable(DiscussionTypes type) const {
    return std::find(vPossibleDiscussions.begin(), vPossibleDiscussions.end(), type) != vPossibleDiscussions.end();
}

// Linux XP2 RVA 0x2c4e570
bool Discussion::IsVotingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
           Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

// Linux XP2 RVA 0x2c4fed0
CongressPolicyTypes Discussion::GetPolicyType() const { return CongressPolicyTypes::DISCUSSION; }

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e4d0
void Discussion::LogVotes(Interfaces::ILogFile1* log, PlayerTypes player, int numVotes) {
    if (log && log->IsEnabled())
        log->Message("%d, DISCUSSION VOTES, %s, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetDiscussionDefinitions().Find(uint(eDiscussionPoint))->GetDiscussionType(), player,
                     numVotes);
}

// Linux XP2 RVA 0x2c4fec0
void Discussion::LogOptionsChosen(Interfaces::ILogFile1*, PlayerTypes, int, int) {}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2c49c90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Discussion & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Congress Discussion");
    return saveTo;
}

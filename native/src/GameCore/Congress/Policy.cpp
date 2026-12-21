#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Congress/Policy.hpp"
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

// Linux XP2 RVA 0x2c4e2a0
Policy::Policy() : iActivatedTurn(-1), eTargetItem(-1), ePassed(-1) {
    (void)Player::Manager::GetInstance();
    if (Player::Manager::HasInstance())
        std::fill(iPlayerVotes.begin(), iPlayerVotes.end(), 0);
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2038df0
int GameCore::Congress::Policy::GetTarget() const { return eTargetItem; }

// Linux XP2 RVA 0x2c4fef0
bool GameCore::Congress::Policy::IsVotingAllowed() const { return false; }

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e310
bool Policy::HasPlayerInteractedWith(PlayerTypes player) const {
    if (!IsVotingAllowed()) return true;
    const int index = static_cast<int>(player);
    if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return false;
    return iPlayerVotes[index] != 0;
}

// Linux XP2 RVA 0x2c4e360
bool Policy::IsNew() const {
    return iActivatedTurn == static_cast<int>(static_cast<uint>(Game::GetInstance().GetCurrentGameTurn()) - 1);
}

// Linux XP2 RVA 0x280cf20
int Policy::GetPlayerVotes(PlayerTypes player) const {
    const int index = static_cast<int>(player);
    if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return 0;
    return iPlayerVotes[index];
}

// Linux XP2 RVA 0x2c4e380
bool Policy::SetPlayerVotes(PlayerTypes voter, int votes) {
    const int index = static_cast<int>(voter);
    if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return false;
    iPlayerVotes[index] = votes;
    return true;
}

// Linux XP2 RVA 0x2c4fee0
CongressPolicyTypes Policy::GetPolicyType() const { return CongressPolicyTypes::NO_POLICYTYPE; }

} // namespace GameCore::Congress

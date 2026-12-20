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

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e3c0
Discussion::Discussion() = default;

} // namespace GameCore::Congress

// Linux XP2 RVA 0x280cec0
GameCore::PlayerTypes GameCore::Congress::Discussion::GetRequestingPlayer() const { return eProposingPlayer; }

// Linux XP2 RVA 0x2038dc0
GameCore::DiscussionTypes GameCore::Congress::Discussion::GetDiscussionType() const { return eDiscussionPoint; }

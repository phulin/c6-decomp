#include "GameCore/Reporting/Notification/DecisionExpiry.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"

#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Processor.hpp"

#include "GameCore/Game/Religion.hpp"
#include <stdexcept>

namespace Simulation {
namespace {

template<class T>
const T& require(const T* component) {
    if (!component) throw std::invalid_argument("missing notification decision component");
    return *component;
}

} // namespace

}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2cd0660
bool Instance::IsTargetValid() const {
    return (promotion ? promotion->GetTarget() : target).IsValid();
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

void NotificationEffects::RequestSession(std::int32_t, std::uint32_t) {
    throw std::logic_error("missing defeat diplomacy session handler");
}

}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d314a0
void Instance::ActivateDefeat(std::int32_t player, Simulation::NotificationEffects& effects) {
    if (defeat_expired) return;
    defeat_expired = true;
    if (request_defeat_session && defeated_player != -1)
        effects.RequestSession(defeated_player, 0x07ad627c);
    Dismiss(player, effects);
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

namespace Decisions {

// Linux XP2 RVA 0x2d28e60
bool AcknowledgeEmergencyExpired(const PlayerDecisions& p) {
    const auto& congress = require(require(p.sources).congress);
    std::int32_t target, type;
    return !require(congress.emergency_manager).GetNextEmergencyThatNeedsPlayerAttention(p.player, target, type);
}

// Linux XP2 RVA 0x2d293f0
bool ChooseArtifactPlayerExpired(const PlayerDecisions& p) {
    for (const auto& unit : require(p.sources).archaeology) {
        if (unit.GetHomeBuilding() != -1 && unit.IsChoosingArtifact()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d29630
bool ChooseBeliefExpired(const PlayerDecisions& p) {
    const auto& sources = require(p.sources);
    const auto* created = require(sources.religions).GetReligionCreatedByPlayer(p.player);
    return !created || !p.human || require(sources.religion).GetNumBeliefsEarned() <= created->GetNumBeliefs();
}

// Linux XP2 RVA 0x2d29c40
bool ChooseDragnetPriorityExpired(const PlayerDecisions& p) {
    if (p.human) {
        const auto& sources = require(p.sources);
        // XP2 overwrites the query result with true on the common return path.
        (void)require(sources.espionage).IsTrackingSpy(sources.major_units);
    }
    return true;
}

// Linux XP2 RVA 0x2d29dd0
bool ChooseEscapeRouteExpired(const PlayerDecisions& p) {
    if (!p.human) return true;
    const auto& sources = require(p.sources);
    return !require(sources.espionage).HasEscapingSpy(sources.own_units);
}

// Linux XP2 RVA 0x2d29f70
bool ChoosePantheonExpired(const PlayerDecisions& p) {
    if (!p.human) return true;
    const auto& sources = require(p.sources);
    const auto& world = require(sources.faith);
    return world.players.at(p.player).HasCreatedPantheon() ||
           !require(sources.religion).CanCreatePantheon(true, require(sources.religions), world);
}

// Linux XP2 RVA 0x2d2a120
bool ChooseReligionExpired(const PlayerDecisions& p) {
    const auto& sources = require(p.sources);
    const auto& game = require(sources.religions);
    const auto* created = game.GetReligionCreatedByPlayer(p.player);
    if (!p.human || created) return true;
    const auto& player = require(sources.religion);
    if (player.GetNumBeliefsEarned() <= 0) return true;
    if (player.GetReligionTypeCreated(game) <= 0) return false;
    // Both lookups use the founder under stable game state. Preserve the
    // second lookup and comparison for the positive type branch.
    const auto& again = require(game.GetReligionCreatedByPlayer(p.player));
    return again.GetNumBeliefs() >= player.GetNumBeliefsEarned();
}

// Linux XP2 RVA 0x2d2a860
bool ClaimGreatPersonExpired(const PlayerDecisions& p) {
    return !p.human || require(require(p.sources).people).GetNumActiveClaims(p.player) <= 0;
}

// Linux XP2 RVA 0x2d2ae50
bool CongressInSessionExpired(const PlayerDecisions& p) {
    const auto& congress = require(require(p.sources).congress);
    return congress.players.at(p.player).GetCongressCompletedTurn() == p.turn || !congress.IsInSession();
}

// Linux XP2 RVA 0x2d2aff0
bool CongressResultsExpired() {
    return false;
}

// Linux XP2 RVA 0x2d2b100
bool ConsiderCongressExpired(const PlayerDecisions& p) {
    const auto& sources = require(p.sources);
    const auto& congress = require(sources.congress);
    if (congress.players.at(p.player).GetLastTurnConsideredCongress() == p.turn) return true;
    std::vector<Congress::Hash> types, reasons;
    std::vector<Congress::Int> targets;
    return !congress.GetDiscussionsToDecideOn(types, targets, reasons, p.player, require(sources.sessions));
}

// Linux XP2 RVA 0x2d2b350
bool ConsiderDisloyalCityExpired(const PlayerDecisions& p) {
    for (const auto& city : p.cities) {
        if (require(city.activation).GetJustRebelledFrom() != -1) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2cb40
bool ForeignCityBecameFreeCityExpired(const GameCore::Reporting::Notification::Instance& record, const PlayerDecisions& p) {
    if (record.BaseExpired(p) || !record.IsTargetValid() || record.target.GetType() != 2) return true;
    const auto& lookup = require(p.sources).city;
    if (!lookup) throw std::invalid_argument("missing notification city lookup");
    const auto city = lookup(record.target);
    return !city || city->delayed_death || city->location != record.location;
}

// Linux XP2 RVA 0x2d2cd20
bool GiveInfluenceTokenExpired(const PlayerDecisions& p) {
    if (!p.human) return true;
    const auto& sources = require(p.sources);
    const auto& state = require(sources.influence);
    return state.GetTokensToGive() <= 0 ||
           !Influence::CanGiveTokensToAnyPlayer(require(sources.sender), sources.recipients) ||
           state.IsGivingTokensConsidered();
}

// Linux XP2 RVA 0x2d2d0a0
bool GovernorIdleExpired(const PlayerDecisions& p) {
    if (!p.human) return true;
    const auto& state = require(require(p.sources).governors);
    return !state.HaveIdleGovernors() || state.HasTitleBeenConsidered();
}

// Linux XP2 RVA 0x2d2d250
bool GovernorOpportunityExpired(const PlayerDecisions& p) {
    if (!p.human) return true;
    const auto& state = require(require(p.sources).governors);
    return state.GetGovernorPoints() <= state.GetGovernorPointsSpent() || state.HasTitleBeenConsidered();
}

// Linux XP2 RVA 0x2d2d410
bool GovernorPromotionExpired(const PlayerDecisions& p) {
    if (!p.human) return true;
    const auto& state = require(require(p.sources).governors);
    return state.GetGovernorPoints() <= state.GetGovernorPointsSpent() || state.HasTitleBeenConsidered();
}

// Linux XP2 RVA 0x2d31420
bool PlayerDefeatedExpired(const GameCore::Reporting::Notification::Instance& record) {
    return record.defeat_expired;
}

// Linux XP2 RVA 0x2d31890
bool PromoteUnitExpired(const GameCore::Reporting::Notification::PromoteUnit& record) {
    return record.units.empty();
}

} // namespace Decisions
} // namespace Simulation

#include "c6/decision_expiry.hpp"

#include "c6/emergency.hpp"
#include "c6/espionage.hpp"
#include "c6/governors.hpp"
#include "c6/great_people.hpp"
#include "c6/influence.hpp"
#include "c6/player_operations.hpp"
#include "c6/religion.hpp"
#include "c6/turn.hpp"

#include <stdexcept>

namespace c6 {
namespace {

template<class T>
const T& require(const T* component) {
    if (!component) throw std::invalid_argument("missing notification decision component");
    return *component;
}

} // namespace

// Linux XP2 RVA 0x2cd0660
bool Notification::IsTargetValid() const {
    return (promotion ? promotion->GetTarget() : target).IsValid();
}

void NotificationEffects::RequestSession(std::int32_t, std::uint32_t) {
    throw std::logic_error("missing defeat diplomacy session handler");
}

// Linux XP2 RVA 0x2d314a0
void Notification::ActivateDefeat(std::int32_t player, NotificationEffects& effects) {
    if (defeat_expired) return;
    defeat_expired = true;
    if (request_defeat_session && defeated_player != -1)
        effects.RequestSession(defeated_player, 0x07ad627c);
    Dismiss(player, effects);
}

namespace decisions {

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
    std::vector<congress::Hash> types, reasons;
    std::vector<congress::Int> targets;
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
bool ForeignCityBecameFreeCityExpired(const Notification& record, const PlayerDecisions& p) {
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
           !influence::CanGiveTokensToAnyPlayer(require(sources.sender), sources.recipients) ||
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
bool PlayerDefeatedExpired(const Notification& record) {
    return record.defeat_expired;
}

// Linux XP2 RVA 0x2d31890
bool PromoteUnitExpired(const PromoteUnit& record) {
    return record.units.empty();
}

} // namespace decisions
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ForeignCityBecameFreeCity
// XP2 pending 0x2d2ccb0
GameCore::Reporting::Notification::ForeignCityBecameFreeCity::~ForeignCityBecameFreeCity() {
    throw "TODO: reconstruct 0x2d2ccb0";
}
// XP2 pending 0x2d2cb20
GameCore::Reporting::Notification::ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() {
    throw "TODO: reconstruct 0x2d2cb20";
}
// XP2 pending 0x2d2cbd0
void GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Register() {
    throw "TODO: reconstruct 0x2d2cbd0";
}
// XP2 pending 0x2d2cc20
void GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Unregister() {
    throw "TODO: reconstruct 0x2d2cc20";
}
// XP2 pending 0x2d2cc00
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2cc00";
}
#endif // XP2 scaffold

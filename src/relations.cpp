#include "c6/relations.hpp"

#include "c6/city_transfer.hpp"
#include "c6/civics.hpp"
#include "c6/congress.hpp"
#include "c6/governors.hpp"
#include "c6/player_effects.hpp"
#include "c6/production.hpp"
#include "c6/tourism.hpp"
#include "c6/trade.hpp"
#include "c6/treaty_terms.hpp"
#include "c6/visibility.hpp"
#include "tourism_sort.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::diplomacy {

// Linux XP2 RVA 0x2be2670
DiplomacyRules* DiplomacyRules::Get(const components::RuleManager& rules) {
    return dynamic_cast<DiplomacyRules*>(rules.GetRules(initialization::MakeHash("DIPLOMACY")));
}

// Linux XP2 RVA 0x2992700
GrievanceLogItem::GrievanceLogItem() = default;

// Linux XP2 RVA 0x298a490
GrievanceLogItem::GrievanceLogItem(const GrievanceLogItem&) = default;

// Linux XP2 RVA 0x298a560
GrievanceLogItem::GrievanceLogItem(GrievanceLogItem&&) noexcept = default;

namespace {

Int add(Int a, Int b) { return static_cast<Int>(static_cast<Id>(a) + static_cast<Id>(b)); }
Int negate(Int value) { return static_cast<Int>(0u - static_cast<Id>(value)); }

void signal(const RelationEffects& e, RelationSignal type, Int a, Int b, Int value) {
    if (e.signal) e.signal(type, a, b, value);
    if (type == RelationSignal::alliance_started) e.alliance_declared.Emit(a, b, value);
    if (type == RelationSignal::alliance_ended) e.alliance_ended.Emit(a, b, value);
    if (type == RelationSignal::alliance_level) e.alliance_leveled.Emit(a, b, value);
}

void share(const RelationEffects& e, Int a, Int b, bool add) {
    if (e.sight) {
        if (add) {
            e.sight->AddOutgoingVisibility(a, b);
            e.sight->AddOutgoingVisibility(b, a);
        } else {
            e.sight->RemoveOutgoingVisibility(a, b);
            e.sight->RemoveOutgoingVisibility(b, a);
        }
    } else if (e.visibility) {
        e.visibility(a, b, add);
        e.visibility(b, a, add);
    }
}

void notify(const RelationEffects& e, Id type, Int a, Int b) {
    if (e.notify) {
        e.notify(type, b, a);
        e.notify(type, a, b);
    }
}

template<class Apply>
void established(const RelationSources& src, Int foreign_capital, Apply apply) {
    if (!src.governors) return;
    for (const auto& [slot, g] : src.governors->instances) {
        const auto* site = g.GetAssignedCity(*src.governors);
        if (!site || (foreign_capital != -1 &&
            (site->identity.owner != foreign_capital || !site->identity.capital))) continue;
        const auto* assigned = src.governors->GetAssignedGovernor(*site);
        if (assigned && assigned->IsEstablished()) apply(*assigned);
    }
}

} // namespace

// Linux XP2 RVA 0x2be26b0
DiplomacyRules::DiplomacyRules() : last_read_version(0) {}

// Linux XP2 RVA 0x2be2700
void DiplomacyRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2be2710
void DiplomacyRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2be2750
bool DiplomacyRules::AlliesShareVisibility() const { return game_value(0x4c8f8e79); }

// Linux XP2 RVA 0x2be2ae0
Int DiplomacyRules::GetWorldCongressTurnsBetweenSessions() const {
    return speed.AdjustForGameSpeed(max_time_between_meetings, 0xafc894aa);
}

// Linux XP2 RVA 0x2be2b10
Int DiplomacyRules::GetWorldCongressTurnsBetweenSpecialSessions() const {
    return speed.AdjustForGameSpeed(min_time_between_special_sessions, 0xafc894aa);
}

// Linux XP2 RVA 0x2987dd0
AllianceRelationship::AllianceRelationship() : alliance_turn(-1) {}

namespace {
void initialize_pairs(DiplomaticRelations& game, Int slots) {
    game.player_count = slots;
    game.allies_share_vis_flag = true;
    const auto count = slots * (slots - 1) / 2;
    game.pairs.assign(count, Relationship{});
    game.war_types.assign(count, -1);
    game.alliance_types.assign(count, -1);
    game.permanent.assign(count, false);
    game.grievance_log.clear();
}
} // namespace

// Linux XP2 RVA 0x2980f10
const DiplomaticRelations* DiplomaticRelations::Get(const components::Game& game) {
    return dynamic_cast<const DiplomaticRelations*>(game.GetComponentByIndex(game.relations_index));
}

// Linux XP2 RVA 0x2980f30
DiplomaticRelations* DiplomaticRelations::Edit(components::Game& game) {
    return dynamic_cast<DiplomaticRelations*>(game.EditComponentByIndex(game.relations_index));
}

// Linux XP2 RVA 0x2980f50
void DiplomaticRelations::RegisterComponent(components::Game& game, const char* name, components::Factory create) {
    game.relations_index = game.RegisterComponent(name, std::move(create));
    game.relations_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2980fd0
std::unique_ptr<DiplomaticRelations> DiplomaticRelations::CreateComponent() {
    return std::make_unique<DiplomaticRelations>(Uninitialized{});
}

// Linux XP2 RVA 0x2981040
DiplomaticRelations::DiplomaticRelations(Uninitialized) : allies_share_vis_flag(false) {}

// Standalone fixtures may use a smaller already initialized player table.
DiplomaticRelations::DiplomaticRelations(Int slots) : DiplomaticRelations(Uninitialized{}) {
    if (slots < 0 || slots > 64) throw std::out_of_range("invalid diplomacy slot count");
    initialize_pairs(*this, slots);
}

// Player components initialize their own views separately. Subscriptions
// used solely by the diplomacy log are omitted.
// Linux XP2 RVA 0x29819d0
void DiplomaticRelations::Initialize() {
    archive_id = NotificationTarget{-1, 6, 0}.GetBits();
    initialize_pairs(*this, 64);
}

// Linux XP2 RVA 0x2982610
void DiplomaticRelations::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2982690
void DiplomaticRelations::Reset() {}

// Linux XP2 RVA 0x2cb7a20
void DiplomaticRelations::SetAlliesShareVisFlag(bool enabled) { allies_share_vis_flag = enabled; }

// Linux XP2 RVA 0x24290f0
bool DiplomaticRelations::GetAlliesShareVisFlag() const { return allies_share_vis_flag; }

std::size_t DiplomaticRelations::index(Int a, Int b) const {
    const auto [lo, hi] = std::minmax(a, b);
    if (lo < 0 || hi >= player_count || lo == hi) throw std::out_of_range("invalid diplomatic pair");
    return pairs.size() - hi * (hi + 1) / 2 + lo;
}

bool DiplomaticRelations::valid(Int id) const {
    return id >= 0 && id < player_count && players.at(id);
}

PlayerDiplomacy& DiplomaticRelations::player(Int id) const {
    if (!valid(id)) throw std::invalid_argument("missing player diplomacy");
    return *players[id];
}

// Linux XP2 RVA 0x2986760
Int DiplomaticRelations::GetLastTurnPlayerWasOfferedDeal(Int target, std::span<const Int> living) const {
    for (Int other : living)
        if (other != target) (void)player(other).GetLastTurnOfferedDeal(target);
    return 0;
}

// Linux XP2 RVA 0x2983bc0
bool DiplomaticRelations::HasMet(Int a, Int b) const {
    return a == b || player(std::min(a, b)).met.at(std::max(a, b));
}

// Linux XP2 RVA 0x2983c70
void DiplomaticRelations::SetHasMet(Int a, Int b, Int turn) {
    auto& pair = pairs.at(index(a, b));
    player(a).met.at(b) = player(b).met.at(a) = true;
    pair.met_turn = turn;
}

// Linux XP2 RVA 0x2983e70
Int DiplomaticRelations::GetMetTurn(Int a, Int b) const {
    return a != b && valid(a) && valid(b) ? pairs.at(index(a, b)).met_turn : -1;
}

// Linux XP2 RVA 0x29838a0
bool DiplomaticRelations::HasDeclaredFriendship(Int a, Int b) const {
    return a != b && pairs.at(index(a, b)).friendship;
}

// Linux XP2 RVA 0x29838c0
Int DiplomaticRelations::GetDeclaredFriendshipTurn(Int a, Int b) const {
    return a != b && valid(a) && valid(b) ? pairs.at(index(a, b)).friendship_turn : -1;
}

// Linux XP2 RVA 0x29838e0
void DiplomaticRelations::SetHasDeclaredFriendship(Int a, Int b, bool value, Int turn) {
    auto& pair = pairs.at(index(a, b));
    pair.friendship = value;
    pair.friendship_turn = turn;
    signal(effects, RelationSignal::friendship, a, b, value);
    if (effects.report) effects.report(0x8654469f, a, b, pair.friendship);
}

// Linux XP2 RVA 0x2984670
bool DiplomaticRelations::IsInDefensivePact(Int a, Int b) const {
    return a != b && pairs.at(index(a, b)).defensive_pact;
}

// Linux XP2 RVA 0x2984270
void DiplomaticRelations::SetIsInDefensivePact(Int a, Int b, bool value, Int turn) {
    auto& pair = pairs.at(index(a, b));
    pair.defensive_pact = value;
    pair.pact_turn = turn;
    signal(effects, RelationSignal::pact, a, b, value);
}

// Linux XP2 RVA 0x2984690
void DiplomaticRelations::SetResearchAgreementTech(Int a, Int b, Int tech, Int turn) {
    auto& pair = pairs.at(index(a, b));
    pair.research_tech = tech;
    pair.research_turn = turn;
    signal(effects, tech == -1 ? RelationSignal::research_ended : RelationSignal::research_started,
           a, b, tech);
}

// Linux XP2 RVA 0x2984840
Int DiplomaticRelations::GetResearchAgreementTech(Int a, Int b) const {
    return a == b ? -1 : pairs.at(index(a, b)).research_tech;
}

// Linux XP2 RVA 0x2980ec0
void DiplomaticRelations::SetJointWarTarget(Int a, Int b, Int target, Int turn) {
    // Revocation passes -1 for the second participant. GetSymmetricDeal
    // (0x29885a0) still computes the triangular offset for this sentinel.
    std::size_t slot;
    if (b == -1) {
        const auto offset = std::int64_t{a} * (a + 1LL) / 2 + 1;
        if (a < 0 || offset > std::int64_t(pairs.size())) return;
        slot = pairs.size() - offset;
    } else {
        slot = index(a, b);
    }
    auto& pair = pairs.at(slot);
    pair.joint_target = target;
    pair.joint_turn = turn;
}

// Linux XP2 RVA 0x2984ed0
Int DiplomaticRelations::GetJointWarTarget(Int a, Int b) const {
    return pairs.at(index(a, b)).joint_target;
}

// Linux XP2 RVA 0x2984e60
bool DiplomaticRelations::StartedWarWith(Int a, Int b) const {
    return a != b && pairs.at(index(a, b)).aggressor == a;
}

// Linux XP2 RVA 0x2980ea0
Int DiplomaticRelations::GetWarType(Int a, Int b) const {
    return a == b ? -1 : war_types.at(index(a, b));
}

// Linux XP2 RVA 0x2984e80
Int DiplomaticRelations::GetWarChangedTurn(Int a, Int b) const {
    return a == b ? -1 : pairs.at(index(a, b)).war_turn;
}

// Linux XP2 RVA 0x2984ea0
Int& DiplomaticRelations::EditWarChangedTurn(Int a, Int b) {
    return pairs.at(index(a, b)).war_turn;
}

// Linux XP2 RVA 0x2984ee0
void DiplomaticRelations::SetSharesSuzerain(Int a, Int b, bool value, Int turn) {
    auto& pair = pairs.at(index(a, b));
    pair.shares_suzerain = value;
    pair.shared_turn = turn;
}

// Linux XP2 RVA 0x2985010
bool DiplomaticRelations::SharesSuzerain(Int a, Int b) const {
    return a == b || pairs.at(index(a, b)).shares_suzerain;
}

// Linux XP2 RVA 0x2985030
Int DiplomaticRelations::GetSharesSuzerainTurn(Int a, Int b) const {
    return a == b ? -1 : pairs.at(index(a, b)).shared_turn;
}

// Linux XP2 RVA 0x2983b80
Int DiplomaticRelations::GetAllianceType(Int a, Int b) const {
    return a == b ? -1 : alliance_types.at(index(a, b));
}

// Linux XP2 RVA 0x2983b60
Int DiplomaticRelations::GetDeclaredAllianceTurn(Int a, Int b) const {
    return a != b && valid(a) && valid(b) ? pairs.at(index(a, b)).alliance_turn : -1;
}

// Linux XP2 RVA 0x2983e90
void DiplomaticRelations::SetIsAllied(Int a, Int b, Int type, Int turn) {
    const auto i = index(a, b);
    const auto previous = alliance_types.at(i);
    if (type == previous && pairs[i].alliance_turn == turn) return;
    alliance_types[i] = type;
    pairs[i].alliance_turn = turn;
    player(a).allied[b] = player(b).allied[a] = type != -1;
    if (type != -1) {
        signal(effects, RelationSignal::alliance_started, a, b, type);
    } else {
        signal(effects, RelationSignal::alliance_ended, a, b, previous);
        if (effects.report) effects.report(0x068c17ef, a, b, previous);
    }
    SetIsInDefensivePact(a, b, type != -1, turn);
    // The event tests the stored enum against zero, including on removal.
    if (effects.report) effects.report(0x450c5dde, a, b, alliance_types[i] != 0);
    if ((player(a).IsAlliancesProvideSharedVis() || player(b).IsAlliancesProvideSharedVis()) && (type == -1) != (previous == -1))
        share(effects, a, b, type != -1);
}

// Linux XP2 RVA 0x2984420
void DiplomaticRelations::ResetAllianceDuration(Int a, Int b, Int turn) {
    const auto i = index(a, b);
    if (alliance_types[i] != -1) pairs[i].alliance_turn = turn;
}

// Linux XP2 RVA 0x2984470
void DiplomaticRelations::SetPermanentAlliance(Int a, Int b, Int turn) {
    SetHasDeclaredFriendship(a, b, true, turn);
    const auto i = index(a, b);
    permanent[i] = true;
    pairs[i].permanent_turn = turn;
    signal(effects, RelationSignal::alliance_started, a, b, -1);
    if (effects.report) effects.report(0x450c5dde, a, b, 1);
    if (rules ? rules->AlliesShareVisibility() : allies_share_visibility) share(effects, a, b, true);
}

// Linux XP2 RVA 0x2aaa150
void PlayerDiplomacy::SetHasOpenBordersFrom(Int other, bool open, DiplomaticRelations& game, Int turn) {
    auto& count = open_borders_from.at(other);
    count = std::max(0, add(count, open ? 1 : -1));
    const auto& e = game.effects;
    if (count == 0) {
        borders_closed_turn[other] = turn;
        if (e.expel) e.expel(player, other); // ExpelFromTerritory(other, 1, nullptr)
        signal(e, RelationSignal::borders, player, other, false);
    } else if (count == 1 && open) {
        signal(e, RelationSignal::borders, player, other, true);
    }
    if (e.report) e.report(0x52e2805c, player, -1, open);
}

// Linux XP2 RVA 0x2aaaec0
void PlayerDiplomacy::IndividualSetHasAllied(Int other, Int type, DiplomaticRelations& game, Int turn) {
    if (!game.valid(other)) return;
    const Int previous = GetAllianceType(other, game);
    if (previous == type) return;
    game.SetIsAllied(player, other, type, turn);
    if (!HasPermanentAlliance(other, game) && (type == -1) != (previous == -1)) {
        SetHasOpenBordersFrom(other, type != -1, game, turn);
        game.player(other).SetHasOpenBordersFrom(player, type != -1, game, turn);
    }
    const auto& e = game.effects;
    auto displace = [&](Int owner, Int visitor) {
        const auto& src = game.sources.at(owner);
        if (!src.cities || !e.displace_spies) return;
        if (src.roster) {
            for (Int id : src.roster->city_order)
                e.displace_spies(src.cities->cities.at(id).key, visitor);
        } else {
            for (const auto& [id, city] : src.cities->cities) e.displace_spies(city.key, visitor);
        }
    };
    displace(player, other);
    displace(other, player);
    if (e.recheck_visibility) e.recheck_visibility(player, other);
}

// Linux XP2 RVA 0x2aaae80
void PlayerDiplomacy::SetHasAllied(Int other, Int type, DiplomaticRelations& game, Int turn) {
    // The two team lookups do not gate or expand the individual call.
    IndividualSetHasAllied(other, type, game, turn);
}

// Linux XP2 RVA 0x2aab2d0
Int PlayerDiplomacy::GetAlliancePointsWithPlayer(Int other) const {
    return static_cast<Id>(other) < alliance_points.size() ? alliance_points[other] : 0;
}

// Linux XP2 RVA 0x2aab310
void PlayerDiplomacy::ChangeAlliancePointsWithPlayer(Int other, Int delta) {
    if (static_cast<Id>(other) < alliance_points.size())
        alliance_points[other] = add(alliance_points[other], delta);
}

// Linux XP2 RVA 0x2aab250
Int PlayerDiplomacy::GetAllianceLevelWithPlayer(Int other, const DiplomaticRelations& game) const {
    const auto points = GetAlliancePointsWithPlayer(other);
    const Economic economic{game.speed.cost_percent.value_or(100)};
    Int level = points >= 0;
    level += points >= AdjustWholeForGameSpeed(economic, game.level_two);
    level += points >= AdjustWholeForGameSpeed(economic, game.level_three);
    return level;
}

// Linux XP2 RVA 0x2988100
Int PlayerDiplomacy::GetAllianceResearchTurns() const {
    return alliance_research_turns;
}

// Linux XP2 RVA 0x2c0b740
Int CountOutgoingRoutesTo(const trade::Manager& game, Int owner, Int other) {
    Int count = 0;
    for (const auto& from : game.cities)
        if (from.key.owner == owner) count += game.CountOutgoingRoutesTo(from.key, other);
    return count;
}

// Linux XP2 RVA 0x2983190
Int DiplomaticRelations::GetAlliancePointsPerTurn(Int a, Int b, std::span<const Int> living) const {
    const auto& first = player(a);
    const auto& second = player(b);
    Int points = points_multiplier;
    auto trading = [&](Int from, Int to) {
        if (trade && CountOutgoingRoutesTo(*trade, from, to)) {
            const Int bonus = add(first.GetAlliancePointsForTradeModifier(), second.GetAlliancePointsForTradeModifier());
            points = add(points, add(points_trade, bonus));
        }
    };
    trading(a, b);
    trading(b, a);
    const Int common = add(first.GetAlliancePointsForCommonEnemyModifier(),
                           second.GetAlliancePointsForCommonEnemyModifier());
    if (common) {
        for (const auto enemy : living) {
            if (IsAtWar(a, enemy) && IsAtWar(b, enemy)) {
                points = add(points, common);
                break;
            }
        }
    }
    if (effects.same_society && effects.same_society(a, b) != -1) points = add(points, points_society);
    points = add(add(points, first.GetAlliancePointsModifier()), second.GetAlliancePointsModifier());
    for (Int owner : {a, b})
        established(sources.at(owner), -1, [&](const governors::Instance& g) {
            if (const Int bonus = g.GetAlliancePoints(); bonus > 0) points = add(points, bonus);
        });
    return points;
}

// Linux XP2 RVA 0x2b8d710
Int DiplomaticRelations::FindBestTechtoStealFromPlayer(Int owner, Int other) const {
    if (other == -1) return -1;
    const auto* self = sources.at(owner).techs;
    const auto* partner = sources.at(other).techs;
    if (!technologies || !self || !partner) throw std::invalid_argument("missing alliance research state");
    const auto& game = *technologies;
    Int critical = -1, ordinary = -1;
    for (Int tech : game) {
        const auto* definition = game.FindTechnology(tech);
        if (!definition) continue;
        if (!partner->HasTech(game, tech) && !partner->HasBoostBeenTriggered(game, tech)) continue;
        if (self->HasTech(game, tech) || self->HasBoostBeenTriggered(game, tech)) continue;
        if (definition->repeatable) continue;
        if (critical_techs.contains(tech)) critical = tech;
        else ordinary = tech;
    }
    return critical != -1 ? critical : ordinary;
}

// Linux XP2 RVA 0x2985b00
Int DiplomaticRelations::GetGrievanceScore(Int a, Int b) const {
    if (a == b) return 0;
    const auto& pair = pairs.at(index(a, b));
    if (pair.holder == -1) return 0;
    return pair.holder == a ? pair.grievance : negate(pair.grievance);
}

// Linux XP2 RVA 0x2985b70
Int DiplomaticRelations::GetTensionScore(Int a, Int b) const {
    return a == b ? 0 : pairs.at(index(a, b)).tension;
}

// Linux XP2 RVA 0x2985b90
Int DiplomaticRelations::GetLastTensionIncreaseTurn(Int a, Int b) const {
    return a != b && valid(a) && valid(b) ? pairs.at(index(a, b)).tension_turn : -1;
}

// Linux XP2 RVA 0x2985120
void DiplomaticRelations::ChangeGrievanceScore(Int a, Int b, Int delta, Int turn) {
    auto& pair = pairs.at(index(a, b));
    pair.grievance_turn = turn;
    if (pair.holder == -1) pair.holder = a;
    const bool first = pair.holder == a;
    pair.grievance = add(pair.grievance, first ? delta : negate(delta));
    if (pair.grievance < 0) {
        pair.holder = first ? b : a;
        pair.grievance = negate(pair.grievance);
    }
}

// Linux XP2 RVA 0x29851e0
void DiplomaticRelations::ChangeTensionScore(Int a, Int b, Int delta, Int turn) {
    auto& pair = pairs.at(index(a, b));
    if (delta > 0) pair.tension_turn = turn;
    pair.tension = std::max(0, add(pair.tension, delta));
}

// Linux XP2 RVA 0x29850e0
void DiplomaticRelations::ChangeGrievanceAndTension(Int a, Int b, Int delta, Int turn) {
    ChangeGrievanceScore(a, b, delta, turn);
    ChangeTensionScore(a, b, delta < 0 ? negate(delta) : delta, turn);
}

// Linux XP2 RVA 0x2aac370
bool RelationSources::IsOccupyingOriginalCapital(Int other) const {
    if (cities) {
        for (const auto& [id, city] : cities->cities)
            if (city.original_capital && city.identity.original_owner == other) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2985240
Int DiplomaticRelations::ComputeGrievanceChangePerTurn(Int a, Int b, Int turn) const {
    if (IsAtWar(a, b)) return 0;
    const auto& pair = pairs.at(index(a, b));
    const auto other = pair.holder == a ? b : a;
    if (player(other).IsGrievanceDecayDisabled()) return 0;
    Int change = pair.grievance ? negate(grievance_decay_rate) : 0;
    if (pair.holder == a || pair.holder == b) {
        established(sources.at(other), pair.holder, [&](const governors::Instance& g) {
            change = add(change, negate(g.GetModifiedGrievancePointsCalculated(turn)));
        });
    }
    auto occupation = [&](Int occupier, Int original) {
        const auto& src = sources.at(occupier);
        if (src.IsOccupyingOriginalCapital(original)) return possess_capital;
        return src.occupation && src.occupation->IsOccupyingOriginalCity(original) ? possess_city : 0;
    };
    const Int first = occupation(a, b);
    change = add(change, pair.holder == b ? first : negate(first));
    const Int second = occupation(b, a);
    change = add(change, pair.holder == b ? negate(second) : second);
    if (pair.holder != -1) {
        const Int modifier = player(pair.holder).GetGrievanceDecayModifier();
        if (modifier > 0)
            change = static_cast<Int>(static_cast<Id>(change) * (100u + static_cast<Id>(modifier))) / 100;
    }
    return change;
}

// Linux XP2 RVA 0x2983be0
void DiplomaticRelations::DecayGrievanceScore(Int a, Int b, Int turn) {
    auto& pair = pairs.at(index(a, b));
    const Int delta = ComputeGrievanceChangePerTurn(a, b, turn);
    pair.grievance = std::max(0, add(pair.grievance, delta));
    if (pair.grievance == 0) pair.holder = -1;
}

// Linux XP2 RVA 0x29826a0
void DiplomaticRelations::DoTurn(Int turn, std::span<const Int> living) {
    for (Int a : living) for (Int b : living) {
        if (a >= b || !IsAllied(a, b)) continue;
        auto& first = player(a);
        auto& second = player(b);
        const Int points = GetAlliancePointsPerTurn(a, b, living);
        const Int before = first.GetAllianceLevelWithPlayer(b, *this);
        first.ChangeAlliancePointsWithPlayer(b, points);
        second.ChangeAlliancePointsWithPlayer(a, points);
        const Int after = first.GetAllianceLevelWithPlayer(b, *this);
        if (after != before) {
            signal(effects, RelationSignal::alliance_level, a, b, after);
            notify(effects, 0x26f5feec, a, b);
        }
    }

    const Int friends = speed.AdjustForGameSpeed(friendship_limit, 0xafc894aa);
    const Int allies = speed.AdjustForGameSpeed(alliance_limit, 0xafc894aa);
    // The friendship cutoff gates this entire pass. Expiry follows roster
    // order, while research checks only the orientation with the lower ID first.
    if (turn > friends) {
        for (Int a : living) for (Int b : living) {
            if (!IsAllied(a, b) && !IsPermanentlyAllied(a, b) && HasDeclaredFriendship(a, b) &&
                GetDeclaredFriendshipTurn(a, b) < add(turn, negate(friends))) {
                SetHasDeclaredFriendship(a, b, false, turn);
                notify(effects, 0x8090125a, a, b);
            }
            if (IsAllied(a, b) && GetDeclaredAllianceTurn(a, b) < add(turn, negate(allies))) {
                player(a).SetHasAllied(b, -1, *this, turn);
                if (!IsPermanentlyAllied(a, b)) SetHasDeclaredFriendship(a, b, false, turn);
                notify(effects, 0xff0932c7, a, b);
            }
            if (!research_alliance || GetAllianceType(a, b) != *research_alliance || a >= b) continue;
            const Int interval = player(a).GetAllianceResearchTurns();
            if (!interval) continue;
            const Int duration = add(turn, negate(GetDeclaredAllianceTurn(a, b)));
            if (duration <= 0 || duration % interval) continue;
            auto boost = [&](Int owner, Int partner) {
                const Int tech = FindBestTechtoStealFromPlayer(owner, partner);
                if (tech == -1) return;
                auto& src = sources.at(owner);
                src.techs->TriggerBoost(*technologies, tech, 5, src.research_effects);
            };
            boost(a, b);
            boost(b, a);
        }
    }
    for (Int a : ever_alive_majors) for (Int b : ever_alive_majors)
        if (a < b && !IsAtWar(a, b) && HasMet(a, b)) DecayGrievanceScore(a, b, turn);
}

// Linux XP2 RVA 0x242d6e0
void PlayerDiplomacy::ChangeFavorPerDelegation(Int amount) {
    favor_per_delegation = add(favor_per_delegation, amount);
}

// Linux XP2 RVA 0x242d710
void PlayerDiplomacy::ChangeFavorPerEmbassy(Int amount) {
    favor_per_embassy = add(favor_per_embassy, amount);
}

// Linux XP2 RVA 0x2ab8ad0
Int PlayerDiplomacy::GetFavorPerDelegation() const { return favor_per_delegation; }

// Linux XP2 RVA 0x2ab8ae0
Int PlayerDiplomacy::GetFavorPerEmbassy() const { return favor_per_embassy; }

// Linux XP2 RVA 0x2ab0e90
Int PlayerDiplomacy::CalculateFavorPerDelegation(const DiplomaticRelations& game,
                                                std::span<const Int> living) const {
    const auto rate = GetFavorPerDelegation();
    if (rate <= 0) return 0;
    Id count = 0;
    for (Int other : living)
        if (other != player && game.player(other).HasDelegationAt(player)) ++count;
    return static_cast<Int>(count * rate);
}

// Linux XP2 RVA 0x2ab0f50
Int PlayerDiplomacy::CalculateFavorPerEmbassy(const DiplomaticRelations& game,
                                             std::span<const Int> living) const {
    const auto rate = GetFavorPerEmbassy();
    if (rate <= 0) return 0;
    Id count = 0;
    for (Int other : living)
        if (other != player && game.player(other).HasEmbassyAt(player)) ++count;
    return static_cast<Int>(count * rate);
}

// Linux XP2 RVA 0x2aaf8e0
Int PlayerDiplomacy::CalcFavorPerTurnFromAlliances(const DiplomaticRelations& game, std::span<const Int> living,
                                                 const congress::Player& owner, Int rate) const {
    Id levels = 0;
    for (Int other : living)
        if (HasAllied(other, game)) levels += GetAllianceLevelWithPlayer(other, game);
    // XP2 divides the low unsigned 32 bits of the product, once for all allies.
    const Id percent = 100u + owner.GetAllianceFavorMultiplier();
    return static_cast<Int>(levels * rate * percent / 100u);
}

// Linux XP2 RVA 0x23dd500
bool PlayerAdjustFavorFromDelegations::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23dd580
bool PlayerAdjustFavorFromDelegations::Apply(PlayerDiplomacy& owner) const {
    owner.ChangeFavorPerDelegation(amount);
    return true;
}

// Linux XP2 RVA 0x23dd5a0
bool PlayerAdjustFavorFromDelegations::Remove(PlayerDiplomacy& owner) const {
    owner.ChangeFavorPerDelegation(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23dd5e0
bool PlayerAdjustFavorFromEmbassies::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23dd660
bool PlayerAdjustFavorFromEmbassies::Apply(PlayerDiplomacy& owner) const {
    owner.ChangeFavorPerEmbassy(amount);
    return true;
}

// Linux XP2 RVA 0x23dd680
bool PlayerAdjustFavorFromEmbassies::Remove(PlayerDiplomacy& owner) const {
    owner.ChangeFavorPerEmbassy(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2aac4e0
Int PlayerDiplomacy::GetGrievancesFromPlayer(Int other, const DiplomaticRelations& game) const {
    return game.GetGrievanceScore(player, other);
}

// Linux XP2 RVA 0x2421510
void PlayerDiplomacy::ChangeAlliedWarWarmongerDiscount(Int delta) {
    allied_war_discount = add(allied_war_discount, delta);
}

// Linux XP2 RVA 0x24216e0
void PlayerDiplomacy::ChangeJointWarExperienceRange(Int delta) {
    joint_experience_range = add(joint_experience_range, delta);
}

// Linux XP2 RVA 0x2ab8a90
Int PlayerDiplomacy::GetJointWarExperienceRange() const {
    return joint_experience_range;
}

// Linux XP2 RVA 0x2421710
void PlayerDiplomacy::ChangeJointWarPlunderMultiplier(Int delta) {
    joint_plunder_multiplier = add(joint_plunder_multiplier, delta);
}

// Linux XP2 RVA 0x2ab8aa0
Int PlayerDiplomacy::GetJointWarPlunderMultiplier() const {
    return joint_plunder_multiplier;
}

// Linux XP2 RVA 0x2423240
void PlayerDiplomacy::ChangeEnemyWarWearinessMultiplier(Int delta) {
    enemy_weariness = add(enemy_weariness, delta);
}

// Linux XP2 RVA 0x28e12a0
Int PlayerDiplomacy::GetEnemyWarWearinessMultiplier() const {
    return enemy_weariness;
}

// Linux XP2 RVA 0x2423260
void PlayerDiplomacy::ChangeDomesticWarWearinessMultiplier(Int delta) {
    domestic_weariness = add(domestic_weariness, delta);
}

// Linux XP2 RVA 0x28e12b0
Int PlayerDiplomacy::GetDomesticWarWearinessMultiplier() const {
    return domestic_weariness;
}

// Linux XP2 RVA 0x2423280
void PlayerDiplomacy::ChangeOverallWarWearinessMultiplier(Int delta) {
    overall_weariness = add(overall_weariness, delta);
}

// Linux XP2 RVA 0x28e1290
Int PlayerDiplomacy::GetOverallWarWearinessMultiplier() const {
    return overall_weariness;
}

// Linux XP2 RVA 0x24289f0
void PlayerDiplomacy::ChangeAlliancePointsForCommonEnemyModifier(Int delta) {
    common_enemy_modifier = add(common_enemy_modifier, delta);
}

// Linux XP2 RVA 0x29887a0
Int PlayerDiplomacy::GetAlliancePointsForCommonEnemyModifier() const {
    return common_enemy_modifier;
}

// Linux XP2 RVA 0x2428a20
void PlayerDiplomacy::ChangeAlliancePointsModifier(Int delta) {
    alliance_modifier = add(alliance_modifier, delta);
}

// Linux XP2 RVA 0x29887c0
Int PlayerDiplomacy::GetAlliancePointsModifier() const {
    return alliance_modifier;
}

// Linux XP2 RVA 0x2428a50
void PlayerDiplomacy::ChangeAlliancePointsForTradeModifier(Int delta) {
    trade_modifier = add(trade_modifier, delta);
}

// Linux XP2 RVA 0x2988790
Int PlayerDiplomacy::GetAlliancePointsForTradeModifier() const {
    return trade_modifier;
}

// Linux XP2 RVA 0x242bd80
void PlayerDiplomacy::ChangeGrievanceDecayModifier(Int delta) {
    grievance_decay_modifier = add(grievance_decay_modifier, delta);
}

// Linux XP2 RVA 0x2988a10
Int PlayerDiplomacy::GetGrievanceDecayModifier() const {
    return grievance_decay_modifier;
}

// Linux XP2 RVA 0x242bdb0
void PlayerDiplomacy::ChangeGrievanceGenerationModifier(Int delta) {
    grievance_generation_modifier = add(grievance_generation_modifier, delta);
}

// Linux XP2 RVA 0x2ab7400
Int PlayerDiplomacy::GetGrievanceGenerationModifier() const {
    return grievance_generation_modifier;
}

// Linux XP2 RVA 0x2425080
Int PlayerDiplomacy::GetNumTilesCultureBombed(Int other) const {
    return tiles_culture_bombed.at(other);
}

// Linux XP2 RVA 0x2be5b50
void PlayerDiplomacy::ChangeNumTilesCultureBombed(Int other, Int delta) {
    auto& count = tiles_culture_bombed.at(other);
    count = add(count, delta);
}

// Linux XP2 RVA 0x2421750
void PlayerDiplomacy::SetMaxWarmongerPercent(Int value) {
    max_warmonger_percent = value;
}

// Linux XP2 RVA 0x2ab7420
Int PlayerDiplomacy::GetMaxWarmongerPercent() const {
    return max_warmonger_percent;
}

// Linux XP2 RVA 0x2426310
Int PlayerDiplomacy::GetWarmongerModifierWith(Int other, const DiplomaticRelations& game) const {
    return GetGrievancesFromPlayer(other, game);
}

// Linux XP2 RVA 0x2428a80
void PlayerDiplomacy::SetAlliancesProvideSharedVis(bool value) {
    shared_visibility = value;
}

// Linux XP2 RVA 0x2988420
bool PlayerDiplomacy::IsAlliancesProvideSharedVis() const {
    return shared_visibility;
}

// Linux XP2 RVA 0x242d3e0
void PlayerDiplomacy::SetGrievanceDecayDisabled(bool value) {
    grievance_decay_disabled = value;
}

// Linux XP2 RVA 0x2988960
bool PlayerDiplomacy::IsGrievanceDecayDisabled() const {
    return grievance_decay_disabled;
}

// Linux XP2 RVA 0x234e5d0
bool AdjustPlayerEnforceBorders::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x234e640
bool AdjustPlayerEnforceBorders::Apply(PlayerDiplomacy& target) const {
    target.SetCanEnforceBorders(enable);
    return true;
}

// Linux XP2 RVA 0x234e660
bool AdjustPlayerEnforceBorders::Remove(PlayerDiplomacy& target) const {
    target.SetCanEnforceBorders(!enable);
    return true;
}

// Linux XP2 RVA 0x23ce0d0
bool AdjustBlockEntryUnitType::Initialize(Int unit) {
    unit_type = unit;
    return true;
}

// Linux XP2 RVA 0x23ce140
bool AdjustBlockEntryUnitType::Apply(PlayerDiplomacy& target) const {
    target.SetBlockedEntry(unit_type, true);
    return true;
}

// Linux XP2 RVA 0x23ce160
bool AdjustBlockEntryUnitType::Remove(PlayerDiplomacy& target) const {
    target.SetBlockedEntry(unit_type, false);
    return true;
}

// Linux XP2 RVA 0x23ce180
bool AdjustBlockEntryUnitType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f690
bool AdjustPlayerOtherGovernmentIntolerance::Initialize(Int multiplier_q8, Int flat_bonus_q8) {
    multiplier = player_effects::AsInt(multiplier_q8);
    flat_bonus = player_effects::AsInt(flat_bonus_q8);
    return true;
}

// Linux XP2 RVA 0x234f760
bool AdjustPlayerOtherGovernmentIntolerance::Apply(civics::PlayerCulture& target) const {
    target.ChangeOtherGovernmentIntoleranceMultiplier(multiplier);
    target.ChangeOtherGovernmentIntoleranceModifier(flat_bonus);
    return true;
}

// Linux XP2 RVA 0x234f7a0
bool AdjustPlayerOtherGovernmentIntolerance::Remove(civics::PlayerCulture& target) const {
    target.ChangeOtherGovernmentIntoleranceMultiplier(negate(multiplier));
    target.ChangeOtherGovernmentIntoleranceModifier(negate(flat_bonus));
    return true;
}

// Linux XP2 RVA 0x25911e0
AdjustPlayerWarmongerMultiplier::AdjustPlayerWarmongerMultiplier() : amount_q8(0) {}

// Linux XP2 RVA 0x23a83e0
bool AdjustPlayerWarmongerMultiplier::Initialize(Int value_q8) {
    // AsFloat followed by assignment from float rounds to binary32. The
    // powers of two cancel, but 0x7fffffff rounds up and wraps on assignment.
    amount_q8 = Int(std::int64_t(static_cast<float>(value_q8)));
    return true;
}

// Linux XP2 RVA 0x23a8470
bool AdjustPlayerWarmongerMultiplier::Apply(PlayerDiplomacy& target) const {
    target.SetWarmongerScalingMultiplier(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a84b0
bool AdjustPlayerWarmongerMultiplier::Remove(PlayerDiplomacy&) const { return false; }

// Linux XP2 RVA 0x23a84c0
bool AdjustPlayerWarmongerMultiplier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234dfe0
bool AdjustPlayerAlliedWarWarmongerDiscount::Initialize(Int discount_q8) {
    discount = player_effects::AsInt(discount_q8);
    return true;
}

// Linux XP2 RVA 0x234e060
bool AdjustPlayerAlliedWarWarmongerDiscount::Apply(PlayerDiplomacy& target) const {
    target.ChangeAlliedWarWarmongerDiscount(discount);
    return true;
}

// Linux XP2 RVA 0x234e080
bool AdjustPlayerAlliedWarWarmongerDiscount::Remove(PlayerDiplomacy& target) const {
    target.ChangeAlliedWarWarmongerDiscount(negate(discount));
    return true;
}

// Linux XP2 RVA 0x234f1a0
bool AdjustPlayerJointWarExperience::Initialize(Int range_q8) {
    range = player_effects::AsInt(range_q8);
    return true;
}

// Linux XP2 RVA 0x234f220
bool AdjustPlayerJointWarExperience::Apply(PlayerDiplomacy& target) const {
    target.ChangeJointWarExperienceRange(range);
    return true;
}

// Linux XP2 RVA 0x234f240
bool AdjustPlayerJointWarExperience::Remove(PlayerDiplomacy& target) const {
    target.ChangeJointWarExperienceRange(negate(range));
    return true;
}

// Linux XP2 RVA 0x234f280
bool AdjustPlayerJointWarPlunder::Initialize(Int multiplier_q8) {
    multiplier = player_effects::AsInt(multiplier_q8);
    return true;
}

// Linux XP2 RVA 0x234f300
bool AdjustPlayerJointWarPlunder::Apply(PlayerDiplomacy& target) const {
    target.ChangeJointWarPlunderMultiplier(multiplier);
    return true;
}

// Linux XP2 RVA 0x234f320
bool AdjustPlayerJointWarPlunder::Remove(PlayerDiplomacy& target) const {
    target.ChangeJointWarPlunderMultiplier(negate(multiplier));
    return true;
}

// Linux XP2 RVA 0x234f440
bool AdjustPlayerMaxWarmongerPercent::Initialize(Int max_percent_q8) {
    max_percent = player_effects::AsInt(max_percent_q8);
    return true;
}

// Linux XP2 RVA 0x234f4c0
bool AdjustPlayerMaxWarmongerPercent::Apply(PlayerDiplomacy& target) const {
    target.SetMaxWarmongerPercent(max_percent);
    return true;
}

// Linux XP2 RVA 0x234f4e0
bool AdjustPlayerMaxWarmongerPercent::Remove(PlayerDiplomacy& target) const {
    target.SetMaxWarmongerPercent(0);
    return true;
}

// Linux XP2 RVA 0x235c460
bool AdjustWarWeariness::Initialize(Int amount_q8, bool vs_enemy, bool at_home, bool everywhere) {
    enemy = vs_enemy;
    domestic = at_home;
    overall = everywhere;
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x235c560
bool AdjustWarWeariness::Apply(PlayerDiplomacy& target) const {
    if (enemy) target.ChangeEnemyWarWearinessMultiplier(amount);
    else if (domestic) target.ChangeDomesticWarWearinessMultiplier(amount);
    else if (overall) target.ChangeOverallWarWearinessMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x235c5c0
bool AdjustWarWeariness::Remove(PlayerDiplomacy& target) const {
    if (enemy) target.ChangeEnemyWarWearinessMultiplier(negate(amount));
    else if (domestic) target.ChangeDomesticWarWearinessMultiplier(negate(amount));
    else if (overall) target.ChangeOverallWarWearinessMultiplier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a5720
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Initialize(Int amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a57a0
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Apply(PlayerDiplomacy& target) const {
    target.ChangeAlliancePointsForCommonEnemyModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a57c0
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Remove(PlayerDiplomacy& target) const {
    target.ChangeAlliancePointsForCommonEnemyModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a5800
bool AdjustPlayerAlliancePointsForModifier::Initialize(Int amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a5880
bool AdjustPlayerAlliancePointsForModifier::Apply(PlayerDiplomacy& target) const {
    target.ChangeAlliancePointsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a58a0
bool AdjustPlayerAlliancePointsForModifier::Remove(PlayerDiplomacy& target) const {
    target.ChangeAlliancePointsModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a58e0
bool AdjustPlayerAlliancePointsForTradeModifier::Initialize(Int amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a5960
bool AdjustPlayerAlliancePointsForTradeModifier::Apply(PlayerDiplomacy& target) const {
    target.ChangeAlliancePointsForTradeModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a5980
bool AdjustPlayerAlliancePointsForTradeModifier::Remove(PlayerDiplomacy& target) const {
    target.ChangeAlliancePointsForTradeModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d1510
bool AdjustGrievanceDecay::Initialize(Int amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d1590
bool AdjustGrievanceDecay::Apply(PlayerDiplomacy& target) const {
    target.ChangeGrievanceDecayModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d15b0
bool AdjustGrievanceDecay::Remove(PlayerDiplomacy& target) const {
    target.ChangeGrievanceDecayModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d15d0
bool AdjustGrievanceDecay::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d1620
bool AdjustGrievanceGeneration::Initialize(Int amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d16a0
bool AdjustGrievanceGeneration::Apply(PlayerDiplomacy& target) const {
    target.ChangeGrievanceGenerationModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d16c0
bool AdjustGrievanceGeneration::Remove(PlayerDiplomacy& target) const {
    target.ChangeGrievanceGenerationModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d16e0
bool AdjustGrievanceGeneration::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dc750
bool DisableGrievanceDecay::Initialize(bool value) {
    disable = value;
    return true;
}

// Linux XP2 RVA 0x23dc7c0
bool DisableGrievanceDecay::Apply(PlayerDiplomacy& target) const {
    target.SetGrievanceDecayDisabled(disable);
    return true;
}

// Linux XP2 RVA 0x23dc7e0
bool DisableGrievanceDecay::Remove(PlayerDiplomacy& target) const {
    target.SetGrievanceDecayDisabled(!disable);
    return true;
}

// Linux XP2 RVA 0x23dc810
bool DisableGrievanceDecay::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x2aa7860
bool PlayerDiplomacy::HasDeclaredFriendship(Int other, const DiplomaticRelations& game) const {
    return game.HasDeclaredFriendship(player, other);
}

// Linux XP2 RVA 0x2aace40
Int PlayerDiplomacy::GetDeclaredFriendshipTurn(Int other, const DiplomaticRelations& game) const {
    return game.GetDeclaredFriendshipTurn(player, other);
}

// Linux XP2 RVA 0x2aa78e0
bool PlayerDiplomacy::HasPermanentAlliance(Int other, const DiplomaticRelations& game) const {
    return game.IsPermanentlyAllied(player, other);
}

// Linux XP2 RVA 0x2aab180
void PlayerDiplomacy::SetPermanentAlliance(Int other, DiplomaticRelations& game, Int turn) {
    game.SetPermanentAlliance(player, other, turn);
}

// Linux XP2 RVA 0x2aab100
Int PlayerDiplomacy::GetAllianceType(Int other, const DiplomaticRelations& game) const {
    return game.GetAllianceType(player, other);
}

// Linux XP2 RVA 0x2aa87c0
Int PlayerDiplomacy::GetAllianceTurnsUntilEnd(Int other, const DiplomaticRelations& game, Int turn) const {
    const Int limit = game.speed.AdjustForGameSpeed(game.alliance_limit, 0xafc894aa);
    return add(add(limit, negate(turn)), game.GetDeclaredAllianceTurn(player, other));
}

// Linux XP2 RVA 0x2aab9e0
void PlayerDiplomacy::SetHasDefensivePact(Int other, bool value, DiplomaticRelations& game, Int turn) {
    game.SetIsInDefensivePact(player, other, value, turn);
}

// Linux XP2 RVA 0x2aa8780
Int PlayerDiplomacy::GetResearchAgreementTech(Int other, const DiplomaticRelations& game) const {
    return game.GetResearchAgreementTech(player, other);
}

// Linux XP2 RVA 0x2aabbc0
void PlayerDiplomacy::SetResearchAgreementTech(Int other, Int tech, DiplomaticRelations& game, Int turn) {
    game.SetResearchAgreementTech(player, other, tech, turn);
}

// Linux XP2 RVA 0x2aabb30
void PlayerDiplomacy::SetFightingJointWar(Int target, Int partner, DiplomaticRelations& game, Int turn) {
    game.SetJointWarTarget(player, partner, target, turn);
}

// Linux XP2 RVA 0x2aa4d40
Int PlayerDiplomacy::NumMajorCivWars(const DiplomaticRelations& game) const {
    Int count = 0;
    for (Int other : alive_majors)
        if (other != player && game.IsAtWar(player, other)) ++count;
    return count;
}

// Linux XP2 RVA 0x2985050
void DiplomaticRelations::SetAllianceModifierAmount(Int a, Int b, Int type, Int value) {
    auto& pair = pairs.at(index(a, b));
    pair.modifier_type = type;
    pair.modifier_amount = value;
}

// Linux XP2 RVA 0x29850a0
Int DiplomaticRelations::GetAllianceModifierAmount(Int a, Int b) const {
    return a == b ? 0 : pairs.at(index(a, b)).modifier_amount;
}

// Linux XP2 RVA 0x29850c0
Int DiplomaticRelations::GetAllianceModifierType(Int a, Int b) const {
    return a == b ? -1 : pairs.at(index(a, b)).modifier_type;
}

// Linux XP2 RVA 0x2985bd0
const GrievanceLogItem* DiplomaticRelations::GetGrievanceLogEntryByIndex(Int index) const {
    return index < GetNumGrievanceLogEntries() ? &grievance_log.at(index) : nullptr;
}

// Linux XP2 RVA 0x2985c00
Int DiplomaticRelations::GetNumGrievanceLogEntries() const { return Int(grievance_log.size()); }

// Linux XP2 RVA 0x2985c10
Int DiplomaticRelations::GetGrievanceChangePerTurn(Int a, Int b, Int turn) const {
    return ComputeGrievanceChangePerTurn(a, b, turn);
}

// Linux XP2 RVA 0x2985bb0
void DiplomaticRelations::AddGrievanceLogEntry(const GrievanceLogItem& entry, bool) {
    grievance_log.push_back(entry);
}

namespace {
Int scaled_grievance(const PlayerDiplomacy& owner, const PlayerDiplomacy& other, Int amount) {
    const Int rate = add(100, add(owner.GetGrievanceGenerationModifier(), other.GetGrievanceGenerationModifier()));
    const Int product = static_cast<Int>(static_cast<Id>(amount) * static_cast<Id>(rate));
    return static_cast<Int>(double(product) * 0.01);
}
} // namespace

// Linux XP2 RVA 0x2aaacc0
void PlayerDiplomacy::ApplyGrievancesFromPlayer(Int other, Int amount, DiplomaticRelations& game, Int turn,
                                               const char* reason, const char* detail, bool flag) {
    if (!amount) return;
    const Int delta = scaled_grievance(*this, game.player(other), amount);
    game.ChangeGrievanceAndTension(player, other, delta, turn);
    if (game.effects.report) game.effects.report(0x7989583f, player, other, 0);
    game.AddGrievanceLogEntry({player, other, turn, delta, reason, detail ? detail : ""}, flag);
}

// Linux XP2 RVA 0x2aac520
void PlayerDiplomacy::ForgiveGrievancesFromPlayer(Int other, Int amount, DiplomaticRelations& game, Int turn,
                                                 const char* reason, const char* detail, bool flag) {
    const Int scaled = scaled_grievance(*this, game.player(other), amount);
    const Int delta = std::min(scaled, game.GetGrievanceScore(player, other));
    if (delta <= 0) return;
    game.ChangeGrievanceScore(player, other, negate(delta), turn);
    game.AddGrievanceLogEntry({player, other, turn, negate(delta), reason, detail ? detail : ""}, flag);
}

// Linux XP2 RVA 0x2429110
void PlayerDiplomacy::SetAllianceCultureMultiplier(Int value) {
    alliance_culture = value;
}

// Linux XP2 RVA 0x23aa1f0
bool AlliancePlayerCultureSharingWithAlly::Initialize(Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa2d0
bool AlliancePlayerCultureSharingWithAlly::Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceCultureMultiplier(amount);
    second.SetAllianceCultureMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23aa310
bool AlliancePlayerCultureSharingWithAlly::Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceCultureMultiplier(0);
    second.SetAllianceCultureMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x2429140
void PlayerDiplomacy::SetAllianceEnvoysIncrease(Int value) {
    alliance_envoys = value;
}

// Linux XP2 RVA 0x23aa360
bool AlliancePlayerEnvoyPointsPerAllyTributary::Initialize(Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa440
bool AlliancePlayerEnvoyPointsPerAllyTributary::Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceEnvoysIncrease(amount);
    second.SetAllianceEnvoysIncrease(amount);
    return true;
}

// Linux XP2 RVA 0x23aa480
bool AlliancePlayerEnvoyPointsPerAllyTributary::Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceEnvoysIncrease(0);
    second.SetAllianceEnvoysIncrease(0);
    return true;
}

// Linux XP2 RVA 0x2429170
void PlayerDiplomacy::SetAllianceReligiousPressureIncrease(Int value) {
    alliance_pressure = value;
}

// Linux XP2 RVA 0x23aa4d0
bool AlliancePlayerReligiousPressure::Initialize(Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa5b0
bool AlliancePlayerReligiousPressure::Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceReligiousPressureIncrease(amount);
    second.SetAllianceReligiousPressureIncrease(amount);
    return true;
}

// Linux XP2 RVA 0x23aa5f0
bool AlliancePlayerReligiousPressure::Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceReligiousPressureIncrease(0);
    second.SetAllianceReligiousPressureIncrease(0);
    return true;
}

// Linux XP2 RVA 0x24291a0
void PlayerDiplomacy::SetAllianceResearchTurns(Int value) {
    alliance_research_turns = value;
}

// Linux XP2 RVA 0x23aa640
bool AlliancePlayerResearchAgreement::Initialize(const eras::Speed& speed, Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = speed.AdjustForGameSpeed(player_effects::AsInt(amount_q8), 0xafc894aa);
    return true;
}

// Linux XP2 RVA 0x23aa730
bool AlliancePlayerResearchAgreement::Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceResearchTurns(amount);
    second.SetAllianceResearchTurns(amount);
    return true;
}

// Linux XP2 RVA 0x23aa770
bool AlliancePlayerResearchAgreement::Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceResearchTurns(0);
    second.SetAllianceResearchTurns(0);
    return true;
}

// Linux XP2 RVA 0x24291d0
void PlayerDiplomacy::SetAllianceScienceMultiplier(Int value) {
    alliance_science = value;
}

// Linux XP2 RVA 0x23aa7c0
bool AlliancePlayerScienceForAllyTechs::Initialize(Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa8a0
bool AlliancePlayerScienceForAllyTechs::Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceScienceMultiplier(amount);
    second.SetAllianceScienceMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23aa8e0
bool AlliancePlayerScienceForAllyTechs::Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceScienceMultiplier(0);
    second.SetAllianceScienceMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x23aa930
bool AlliancePlayerTourismSharingWithAlly::Initialize(Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aaa10
bool AlliancePlayerTourismSharingWithAlly::Apply(tourism::Player& first, tourism::Player& second) const {
    first.SetAllianceTourismMultiplier(amount);
    second.SetAllianceTourismMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23aaa50
bool AlliancePlayerTourismSharingWithAlly::Remove(tourism::Player& first, tourism::Player& second) const {
    first.SetAllianceTourismMultiplier(0);
    second.SetAllianceTourismMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x2429230
void PlayerDiplomacy::SetAllianceFaithFromCitizens(Int value) {
    alliance_faith = value;
}

// Linux XP2 RVA 0x23aaaa0
bool AlliancePlayerFaithIncomeFromAllyReligion::Initialize(Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aab80
bool AlliancePlayerFaithIncomeFromAllyReligion::Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceFaithFromCitizens(amount);
    second.SetAllianceFaithFromCitizens(amount);
    return true;
}

// Linux XP2 RVA 0x23aabc0
bool AlliancePlayerFaithIncomeFromAllyReligion::Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const {
    first.SetAllianceFaithFromCitizens(0);
    second.SetAllianceFaithFromCitizens(0);
    return true;
}

namespace {
Int q8(Int value) {
    return Int(Id(value) << 8);
}

template<class Visit>
void visit_cities(const RelationSources& source, Visit visit) {
    if (!source.cities) throw std::invalid_argument("missing alliance city roster");
    if (source.roster) {
        for (Id id : source.roster->city_order) visit(id, source.cities->cities.at(id));
    } else {
        for (const auto& [id, city] : source.cities->cities) visit(id, city);
    }
}
} // namespace

// Linux XP2 RVA 0x2aab350
Int PlayerDiplomacy::GetScienceMultiplierFromAlliances(const deals::Treaties& terms) const {
    const Int other = terms.GetPlayerWithAllianceType(player, terms.AllianceIndex(0xd22c5d65));
    const auto& game = terms.relations;
    if (other == -1 || !alliance_science || !game.valid(other)) return 0;
    const auto* partner = game.sources[other].techs;
    const auto* self = game.sources[player].techs;
    if (!partner || !self || !game.technologies) throw std::invalid_argument("missing alliance research state");
    const Int tech = self->GetResearchingTech();
    if (tech != -1 && partner->HasTech(*game.technologies, tech)) return q8(alliance_science);
    const Int theirs = partner->GetResearchingTech();
    // Equality includes two empty queues.
    if (theirs == tech || (theirs != -1 && self->HasTech(*game.technologies, theirs)))
        return q8(alliance_science);
    return 0;
}

// Linux XP2 RVA 0x2aab5b0
Int PlayerDiplomacy::GetCultureFromAlliances(const deals::Treaties& terms) const {
    const Int other = terms.GetPlayerWithAllianceType(player, terms.AllianceIndex(0x40c39831));
    if (other == -1 || !alliance_culture || !terms.relations.valid(other)) return 0;
    const Int fraction = q8(alliance_culture) / 100;
    const auto& source = terms.relations.sources[other];
    Int total = 0;
    visit_cities(source, [&](Id id, const auto&) {
        const auto yield = source.culture_yield_q8(id);
        total = add(total, Int((std::int64_t{yield} * fraction) >> 8));
    });
    return total;
}

// Linux XP2 RVA 0x2aab710
Int PlayerDiplomacy::GetFaithBonusFromAlliances(const deals::Treaties& terms,
                                                const religion::GameReligion& faith) const {
    const Int other = terms.GetPlayerWithAllianceType(player, terms.AllianceIndex(0xd71225de));
    if (other == -1 || !alliance_faith) return 0;
    const auto* founded = faith.GetReligionCreatedByPlayer(other);
    if (!founded) return 0;
    Int total = 0;
    visit_cities(terms.relations.sources.at(player), [&](Id, const auto& city) {
        const auto followers = q8(city.faith.GetNumFollowers(founded->type));
        total = add(total, Int((std::int64_t{followers} * q8(alliance_faith)) >> 8));
    });
    return total;
}

// Linux XP2 RVA 0x2aab860
Int PlayerDiplomacy::GetReligiousPressureIncreaseFromAlliances(const religion::CityReligion& city,
        const deals::Treaties& terms, const religion::GameReligion& faith) const {
    const Int other = terms.GetPlayerWithAllianceType(player, terms.AllianceIndex(0xd71225de));
    if (other == -1 || !alliance_pressure) return 0;
    const auto* founded = faith.GetReligionCreatedByPlayer(other);
    return founded && !city.GetNumFollowers(founded->type) ? q8(alliance_pressure) / 100 : 0;
}

// Linux XP2 RVA 0x2ab1c60
bool WearinessDistribution::HigherEnemyWeariness(const PlayerDiplomacy& owner, Int a, Int b) {
    return owner.GetWarWearinessFrom(a) > owner.GetWarWearinessFrom(b);
}

// Linux XP2 RVA 0x2ab2320
bool WearinessDistribution::HigherPeacefulWeariness(const PlayerDiplomacy& owner, Int a, Int b) {
    return owner.GetWarWearinessFrom(a) > owner.GetWarWearinessFrom(b);
}

namespace {
Int population(const RelationSources& source, Id city) {
    return source.cities->cities.at(city).city.GetPopulation();
}
} // namespace

// Linux XP2 RVA 0x2ab29e0
bool WearinessDistribution::LargerEnemyCity(const RelationSources& source, Id a, Id b) {
    return population(source, a) > population(source, b);
}

// Linux XP2 RVA 0x2ab30d0
bool WearinessDistribution::LargerPeacefulCity(const RelationSources& source, Id a, Id b) {
    return population(source, a) > population(source, b);
}

// Linux XP2 RVA 0x2ab37c0
bool WearinessDistribution::LargerForeignCity(const RelationSources& source, Id a, Id b) {
    return population(source, a) > population(source, b);
}

// Linux XP2 RVA 0x2ab3eb0
bool WearinessDistribution::LargerFoundedCity(const RelationSources& source, Id a, Id b) {
    return population(source, a) > population(source, b);
}

// Linux XP2 RVA 0x2aa2f80
void WearinessDistribution::ApplyWarWeariness(const PlayerDiplomacy& owner, const RelationSources& source) {
    losses.entries.clear();
    if (points_per_loss <= 0) return;

    // The two player sorts and four city sorts use the same descending
    // comparison and 28-element insertion threshold as the tourism sort.
    std::vector<Int> enemies, peaceful;
    std::array<bool, 64> included{};
    for (Int other : owner.alive_majors) {
        if (other == owner.player) continue;
        const Int points = owner.GetWarWearinessFrom(other);
        if (points <= 0) continue;
        included.at(other) = true;
        (owner.at_war.at(other) ? enemies : peaceful).push_back(other);
    }
    detail::SortTourismEntries<Int>(enemies, [&](Int a, Int b) { return HigherEnemyWeariness(owner, a, b); });
    detail::SortTourismEntries<Int>(peaceful, [&](Int a, Int b) { return HigherPeacefulWeariness(owner, a, b); });

    const auto distribute = [&](Int remaining, Int extra, auto larger, auto include) {
        std::vector<Id> cities;
        visit_cities(source, [&](Id id, const auto& city) {
            if (include(city.identity.original_owner)) cities.push_back(id);
        });
        detail::SortTourismEntries<Id>(cities, [&](Id a, Id b) { return larger(source, a, b); });
        for (Id city : cities) {
            const Int required = economic.GetAmenitiesNeeded(population(source, city));
            if (required <= 0) continue;
            const Int assigned = std::min(remaining, add(required, extra));
            losses.entries.push_back({city, assigned});
            remaining = add(remaining, negate(assigned));
            if (remaining <= 0) break;
        }
        return remaining;
    };

    Int pooled = 0;
    const auto charge = [&](const std::vector<Int>& players, Int extra, auto larger) {
        for (Int other : players) {
            const Int loss = owner.GetWarWearinessFrom(other) / points_per_loss;
            if (loss <= 0) continue;
            pooled = add(pooled, distribute(loss, extra, larger,
                [other](Int original) { return original == other; }));
        }
    };
    charge(enemies, extra_at_war, LargerEnemyCity);
    charge(peaceful, extra_nonfounded, LargerPeacefulCity);
    if (pooled <= 0) return;
    // A founder with even one point was on a player list, including when
    // the division above produced zero losses.
    pooled = distribute(pooled, extra_nonfounded, LargerForeignCity, [&](Int original) {
        return original != owner.player && (Id(original) >= included.size() || !included[original]);
    });
    if (pooled > 0)
        distribute(pooled, extra_founded, LargerFoundedCity, [&](Int original) { return original == owner.player; });
}

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelations
// XP2 pending 0x2981860
c6::diplomacy::DiplomaticRelations::~DiplomaticRelations() {
    /* XP2 assembly
    0x2981860: push   rbx
    0x2981861: mov    rbx,rdi
    0x2981864: mov    rax,QWORD PTR [rip+0x118a75d]        # 3b0bfc8 <vtable for GameCore::Game::DiplomaticRelations+0x43228>
    0x298186b: add    rax,0x10
    0x298186f: mov    QWORD PTR [rbx],rax
    0x2981872: lea    rdi,[rbx+0x3a8]
    0x2981879: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x298187e: lea    rdi,[rbx+0x398]
    0x2981885: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x298188a: lea    rdi,[rbx+0x388]
    0x2981891: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2981896: lea    rdi,[rbx+0x378]
    0x298189d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818a2: lea    rdi,[rbx+0x368]
    0x29818a9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818ae: lea    rdi,[rbx+0x358]
    0x29818b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818ba: lea    rdi,[rbx+0x348]
    0x29818c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818c6: lea    rdi,[rbx+0x338]
    0x29818cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818d2: lea    rdi,[rbx+0x320]
    0x29818d9: call   1f20570 <FAutoVariable<bool, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x29818de: lea    rdi,[rbx+0x2f8]
    0x29818e5: call   1ebfd60 <FAutoVariable<Types::Vector<GameCore::Game::GrievanceLogItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x29818ea: lea    rdi,[rbx+0x2d0]
    0x29818f1: call   1dff000 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x29818f6: lea    rdi,[rbx+0x2a8]
    0x29818fd: call   1f22900 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981902: lea    rdi,[rbx+0x280]
    0x2981909: call   1dff000 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298190e: lea    rdi,[rbx+0x258]
    0x2981915: call   1e4ad10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298191a: lea    rdi,[rbx+0x230]
    0x2981921: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981926: lea    rdi,[rbx+0x208]
    0x298192d: call   1e4ad10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981932: lea    rdi,[rbx+0x1e0]
    0x2981939: call   1f22900 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298193e: lea    rdi,[rbx+0x1b8]
    0x2981945: call   1f22900 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298194a: lea    rdi,[rbx+0x190]
    0x2981951: call   1e3bc50 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981956: lea    rdi,[rbx+0x168]
    0x298195d: call   1e735b0 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981962: lea    rdi,[rbx+0x140]
    0x2981969: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298196e: lea    rdi,[rbx+0x118]
    0x2981975: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298197a: lea    rdi,[rbx+0xf0]
    0x2981981: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981986: lea    rdi,[rbx+0xc8]
    0x298198d: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981992: lea    rdi,[rbx+0xb0]
    0x2981999: call   1f7f250 <FAutoVariable<int, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298199e: lea    rdi,[rbx+0x18]
    0x29819a2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x29819a7: mov    rdi,rbx
    0x29819aa: pop    rbx
    0x29819ab: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2981860";
}
// XP2 pending 0x29819b0
c6::diplomacy::DiplomaticRelations::~DiplomaticRelations() {
    /* XP2 assembly
    0x29819b0: push   rbx
    0x29819b1: mov    rbx,rdi
    0x29819b4: call   1f09a70 <GameCore::Game::DiplomaticRelations::~DiplomaticRelations()@plt>
    0x29819b9: mov    rdi,rbx
    0x29819bc: pop    rbx
    0x29819bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29819b0";
}
// XP2 pending 0x29820f0
void c6::diplomacy::DiplomaticRelations::LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance) {
    /* XP2 assembly
    0x29820f0: push   rbp
    0x29820f1: push   r14
    0x29820f3: push   rbx
    0x29820f4: sub    rsp,0x10
    0x29820f8: mov    ebx,ecx
    0x29820fa: mov    rbp,rdx
    0x29820fd: cmp    ebx,0xffffffff
    0x2982100: je     298215e
    0x2982102: mov    rdi,rsi
    0x2982105: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x298210a: mov    r14d,eax
    0x298210d: mov    rdi,rbp
    0x2982110: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2982115: mov    ebp,eax
    0x2982117: lea    rsi,[rip+0x5b6135]        # 2f38253 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6b3>
    0x298211e: lea    rdi,[rsp+0x8]
    0x2982123: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2982128: mov    edi,ebx
    0x298212a: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x298212f: mov    rdi,rsp
    0x2982132: mov    rsi,rax
    0x2982135: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298213a: lea    rcx,[rsp+0x8]
    0x298213f: mov    r8,rsp
    0x2982142: mov    esi,r14d
    0x2982145: mov    edx,ebp
    0x2982147: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x298214c: mov    rdi,rsp
    0x298214f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982154: lea    rdi,[rsp+0x8]
    0x2982159: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298215e: add    rsp,0x10
    0x2982162: pop    rbx
    0x2982163: pop    r14
    0x2982165: pop    rbp
    0x2982166: ret
    0x2982167: mov    rbx,rax
    0x298216a: mov    rdi,rsp
    0x298216d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982172: jmp    2982177
    0x2982174: mov    rbx,rax
    0x2982177: lea    rdi,[rsp+0x8]
    0x298217c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982181: mov    rdi,rbx
    0x2982184: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29820f0";
}
// XP2 pending 0x2982190
void c6::diplomacy::DiplomaticRelations::LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance) {
    /* XP2 assembly
    0x2982190: push   rbp
    0x2982191: push   r14
    0x2982193: push   rbx
    0x2982194: sub    rsp,0x10
    0x2982198: mov    ebx,ecx
    0x298219a: mov    rbp,rdx
    0x298219d: cmp    ebx,0xffffffff
    0x29821a0: je     29821fe
    0x29821a2: mov    rdi,rsi
    0x29821a5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29821aa: mov    r14d,eax
    0x29821ad: mov    rdi,rbp
    0x29821b0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29821b5: mov    ebp,eax
    0x29821b7: lea    rsi,[rip+0x5b5d13]        # 2f37ed1 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x331>
    0x29821be: lea    rdi,[rsp+0x8]
    0x29821c3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29821c8: mov    edi,ebx
    0x29821ca: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x29821cf: mov    rdi,rsp
    0x29821d2: mov    rsi,rax
    0x29821d5: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29821da: lea    rcx,[rsp+0x8]
    0x29821df: mov    r8,rsp
    0x29821e2: mov    esi,r14d
    0x29821e5: mov    edx,ebp
    0x29821e7: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x29821ec: mov    rdi,rsp
    0x29821ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29821f4: lea    rdi,[rsp+0x8]
    0x29821f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29821fe: add    rsp,0x10
    0x2982202: pop    rbx
    0x2982203: pop    r14
    0x2982205: pop    rbp
    0x2982206: ret
    0x2982207: mov    rbx,rax
    0x298220a: mov    rdi,rsp
    0x298220d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982212: jmp    2982217
    0x2982214: mov    rbx,rax
    0x2982217: lea    rdi,[rsp+0x8]
    0x298221c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982221: mov    rdi,rbx
    0x2982224: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2982190";
}
// XP2 pending 0x2985c70
void c6::diplomacy::DiplomaticRelations::LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens) {
    /* XP2 assembly
    0x2985c70: push   rbp
    0x2985c71: push   rbx
    0x2985c72: sub    rsp,0x18
    0x2985c76: mov    rbp,rdx
    0x2985c79: test   ecx,ecx
    0x2985c7b: jle    2985cda
    0x2985c7d: mov    rdi,rsi
    0x2985c80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985c85: mov    ebx,eax
    0x2985c87: mov    rdi,rbp
    0x2985c8a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985c8f: mov    ebp,eax
    0x2985c91: lea    rsi,[rip+0x5b25cb]        # 2f38263 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6c3>
    0x2985c98: lea    rdi,[rsp+0x10]
    0x2985c9d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985ca2: lea    rsi,[rip+0x4770a9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985ca9: lea    rdi,[rsp+0x8]
    0x2985cae: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985cb3: lea    rcx,[rsp+0x10]
    0x2985cb8: lea    r8,[rsp+0x8]
    0x2985cbd: mov    esi,ebx
    0x2985cbf: mov    edx,ebp
    0x2985cc1: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985cc6: lea    rdi,[rsp+0x8]
    0x2985ccb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cd0: lea    rdi,[rsp+0x10]
    0x2985cd5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cda: add    rsp,0x18
    0x2985cde: pop    rbx
    0x2985cdf: pop    rbp
    0x2985ce0: ret
    0x2985ce1: mov    rbx,rax
    0x2985ce4: lea    rdi,[rsp+0x8]
    0x2985ce9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cee: jmp    2985cf3
    0x2985cf0: mov    rbx,rax
    0x2985cf3: lea    rdi,[rsp+0x10]
    0x2985cf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cfd: mov    rdi,rbx
    0x2985d00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985c70";
}
// XP2 pending 0x2982250
void c6::diplomacy::DiplomaticRelations::LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal) {
    /* XP2 assembly
    0x2982250: push   rbp
    0x2982251: push   r15
    0x2982253: push   r14
    0x2982255: push   r13
    0x2982257: push   r12
    0x2982259: push   rbx
    0x298225a: sub    rsp,0x168
    0x2982261: mov    r14,r8
    0x2982264: mov    ebp,ecx
    0x2982266: mov    r15,rdx
    0x2982269: mov    rbx,rsi
    0x298226c: lea    rsi,[rip+0x5b5fff]        # 2f38272 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6d2>
    0x2982273: lea    rdi,[rsp+0x8]
    0x2982278: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298227d: lea    eax,[rbp-0x1]
    0x2982280: cmp    eax,0xb
    0x2982283: ja     29822fa
    0x2982285: lea    rcx,[rip+0x5b5424]        # 2f376b0 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::GreatWork, eastl::allocator>, GameCore::Game::Culture>+0x60>
    0x298228c: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2982290: add    rax,rcx
    0x2982293: jmp    rax
    0x2982295: lea    rsi,[rip+0x5b6030]        # 2f382cc <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x72c>
    0x298229c: lea    rdi,[rsp+0x8]
    0x29822a1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822a6: jmp    2982348
    0x29822ab: lea    rsi,[rip+0x5b5fe7]        # 2f38299 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6f9>
    0x29822b2: lea    rdi,[rsp+0x8]
    0x29822b7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822bc: jmp    2982348
    0x29822c1: lea    rsi,[rip+0x5b5ff6]        # 2f382be <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x71e>
    0x29822c8: lea    rdi,[rsp+0x8]
    0x29822cd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822d2: jmp    2982348
    0x29822d4: lea    rsi,[rip+0x5b5fa2]        # 2f3827d <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6dd>
    0x29822db: lea    rdi,[rsp+0x8]
    0x29822e0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822e5: jmp    2982348
    0x29822e7: lea    rsi,[rip+0x5b5f9d]        # 2f3828b <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6eb>
    0x29822ee: lea    rdi,[rsp+0x8]
    0x29822f3: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822f8: jmp    2982348
    0x29822fa: lea    rsi,[rip+0x5b5ff1]        # 2f382f2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x752>
    0x2982301: lea    rdi,[rsp+0x8]
    0x2982306: xor    eax,eax
    0x2982308: mov    edx,ebp
    0x298230a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x298230f: jmp    2982348
    0x2982311: lea    rsi,[rip+0x5b5fc2]        # 2f382da <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x73a>
    0x2982318: lea    rdi,[rsp+0x8]
    0x298231d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2982322: jmp    2982348
    0x2982324: lea    rsi,[rip+0x5b5fbb]        # 2f382e6 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x746>
    0x298232b: lea    rdi,[rsp+0x8]
    0x2982330: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2982335: jmp    2982348
    0x2982337: lea    rsi,[rip+0x5b5f69]        # 2f382a7 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x707>
    0x298233e: lea    rdi,[rsp+0x8]
    0x2982343: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2982348: mov    QWORD PTR [rsp+0x48],rbx
    0x298234d: lea    rdi,[rsp+0x18]
    0x2982352: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2982357: mov    QWORD PTR [rsp+0x40],r15
    0x298235c: lea    rdi,[rsp+0x10]
    0x2982361: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2982366: mov    rdi,r14
    0x2982369: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x298236e: mov    rbp,rax
    0x2982371: mov    rdi,rbp
    0x2982374: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2982379: mov    rbx,rax
    0x298237c: mov    rdi,rbp
    0x298237f: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2982384: mov    QWORD PTR [rsp+0x50],rax
    0x2982389: cmp    rbx,rax
    0x298238c: je     298247c
    0x2982392: lea    r13,[rsp+0x58]
    0x2982397: lea    r14,[rsp+0x30]
    0x298239c: nop    DWORD PTR [rax+0x0]
    0x29823a0: cmp    QWORD PTR [rbx],0x0
    0x29823a4: je     298246d
    0x29823aa: mov    rdi,r13
    0x29823ad: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29823b2: mov    rbp,QWORD PTR [rbx]
    0x29823b5: mov    rax,QWORD PTR [rbp+0x0]
    0x29823b9: mov    r15,QWORD PTR [rax+0xb0]
    0x29823c0: mov    rdi,r14
    0x29823c3: mov    rsi,r13
    0x29823c6: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x29823cb: lea    r12,[rsp+0x30]
    0x29823d0: mov    rdi,r12
    0x29823d3: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29823d8: mov    r14,rax
    0x29823db: mov    rdi,r13
    0x29823de: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29823e3: mov    rdi,rbp
    0x29823e6: mov    rsi,r14
    0x29823e9: mov    rdx,rax
    0x29823ec: call   r15
    0x29823ef: mov    rdi,r12
    0x29823f2: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x29823f7: mov    rdi,QWORD PTR [rbx]
    0x29823fa: mov    rax,QWORD PTR [rdi]
    0x29823fd: call   QWORD PTR [rax+0x38]
    0x2982400: mov    r14d,eax
    0x2982403: mov    rdi,r13
    0x2982406: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x298240b: mov    r15,rax
    0x298240e: mov    rdi,QWORD PTR [rbx]
    0x2982411: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2982416: mov    DWORD PTR [rsp+0x3c],eax
    0x298241a: mov    rdi,QWORD PTR [rbx]
    0x298241d: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2982422: mov    r12d,eax
    0x2982425: mov    rdi,QWORD PTR [rbx]
    0x2982428: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x298242d: mov    DWORD PTR [rsp],eax
    0x2982430: xor    eax,eax
    0x2982432: lea    rdi,[rsp+0x10]
    0x2982437: mov    r8d,DWORD PTR [rsp+0x3c]
    0x298243c: lea    rsi,[rip+0x5b5ebe]        # 2f38301 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x761>
    0x2982443: mov    edx,r14d
    0x2982446: mov    rcx,r15
    0x2982449: mov    r9d,r12d
    0x298244c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2982451: lea    rdi,[rsp+0x18]
    0x2982456: lea    rsi,[rsp+0x10]
    0x298245b: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2982460: mov    rdi,r13
    0x2982463: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2982468: lea    r14,[rsp+0x30]
    0x298246d: add    rbx,0x8
    0x2982471: cmp    QWORD PTR [rsp+0x50],rbx
    0x2982476: jne    29823a0
    0x298247c: mov    rdi,QWORD PTR [rsp+0x48]
    0x2982481: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2982486: mov    ebx,eax
    0x2982488: mov    rdi,QWORD PTR [rsp+0x40]
    0x298248d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2982492: mov    ebp,eax
    0x2982494: lea    rdi,[rsp+0x28]
    0x2982499: lea    rsi,[rsp+0x8]
    0x298249e: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29824a3: lea    rdi,[rsp+0x20]
    0x29824a8: lea    rsi,[rsp+0x18]
    0x29824ad: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29824b2: lea    rcx,[rsp+0x28]
    0x29824b7: lea    r8,[rsp+0x20]
    0x29824bc: mov    esi,ebx
    0x29824be: mov    edx,ebp
    0x29824c0: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x29824c5: lea    rdi,[rsp+0x20]
    0x29824ca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824cf: lea    rdi,[rsp+0x28]
    0x29824d4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824d9: lea    rdi,[rsp+0x10]
    0x29824de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824e3: lea    rdi,[rsp+0x18]
    0x29824e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824ed: lea    rdi,[rsp+0x8]
    0x29824f2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824f7: add    rsp,0x168
    0x29824fe: pop    rbx
    0x29824ff: pop    r12
    0x2982501: pop    r13
    0x2982503: pop    r14
    0x2982505: pop    r15
    0x2982507: pop    rbp
    0x2982508: ret
    0x2982509: mov    rbx,rax
    0x298250c: lea    rdi,[rsp+0x20]
    0x2982511: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982516: jmp    298251b
    0x2982518: mov    rbx,rax
    0x298251b: lea    rdi,[rsp+0x28]
    0x2982520: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982525: jmp    298255c
    0x2982527: mov    rbx,rax
    0x298252a: jmp    2982566
    0x298252c: mov    rbx,rax
    0x298252f: jmp    2982570
    0x2982531: mov    rbx,rax
    0x2982534: jmp    2982570
    0x2982536: mov    rbx,rax
    0x2982539: jmp    298255c
    0x298253b: mov    rbx,rax
    0x298253e: lea    rdi,[rsp+0x30]
    0x2982543: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2982548: jmp    2982552
    0x298254a: mov    rbx,rax
    0x298254d: jmp    298255c
    0x298254f: mov    rbx,rax
    0x2982552: lea    rdi,[rsp+0x58]
    0x2982557: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x298255c: lea    rdi,[rsp+0x10]
    0x2982561: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982566: lea    rdi,[rsp+0x18]
    0x298256b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982570: lea    rdi,[rsp+0x8]
    0x2982575: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298257a: mov    rdi,rbx
    0x298257d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2982250";
}
// XP2 pending 0x2985d10
void c6::diplomacy::DiplomaticRelations::LogDenouncement(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2985d10: push   rbp
    0x2985d11: push   rbx
    0x2985d12: sub    rsp,0x18
    0x2985d16: mov    rbp,rdx
    0x2985d19: mov    rdi,rsi
    0x2985d1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985d21: mov    ebx,eax
    0x2985d23: mov    rdi,rbp
    0x2985d26: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985d2b: mov    ebp,eax
    0x2985d2d: lea    rsi,[rip+0x5d3e7e]        # 2f59bb2 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x122>
    0x2985d34: lea    rdi,[rsp+0x10]
    0x2985d39: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985d3e: lea    rsi,[rip+0x47700d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985d45: lea    rdi,[rsp+0x8]
    0x2985d4a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985d4f: lea    rcx,[rsp+0x10]
    0x2985d54: lea    r8,[rsp+0x8]
    0x2985d59: mov    esi,ebx
    0x2985d5b: mov    edx,ebp
    0x2985d5d: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985d62: lea    rdi,[rsp+0x8]
    0x2985d67: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d6c: lea    rdi,[rsp+0x10]
    0x2985d71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d76: add    rsp,0x18
    0x2985d7a: pop    rbx
    0x2985d7b: pop    rbp
    0x2985d7c: ret
    0x2985d7d: mov    rbx,rax
    0x2985d80: lea    rdi,[rsp+0x8]
    0x2985d85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d8a: jmp    2985d8f
    0x2985d8c: mov    rbx,rax
    0x2985d8f: lea    rdi,[rsp+0x10]
    0x2985d94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d99: mov    rdi,rbx
    0x2985d9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985d10";
}
// XP2 pending 0x2985db0
void c6::diplomacy::DiplomaticRelations::LogCityConquered(GameCore::PlayerTypes ePrevOwner, const GameCore::City::Instance * pkNewCity) {
    /* XP2 assembly
    0x2985db0: push   rbp
    0x2985db1: push   r14
    0x2985db3: push   rbx
    0x2985db4: sub    rsp,0x10
    0x2985db8: mov    rbx,rdx
    0x2985dbb: mov    r14d,esi
    0x2985dbe: mov    rdi,rbx
    0x2985dc1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2985dc6: mov    ebp,eax
    0x2985dc8: lea    rsi,[rip+0x5b2555]        # 2f38324 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x784>
    0x2985dcf: lea    rdi,[rsp+0x8]
    0x2985dd4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985dd9: mov    rax,QWORD PTR [rbx]
    0x2985ddc: mov    rdi,rbx
    0x2985ddf: call   QWORD PTR [rax+0x30]
    0x2985de2: mov    rdi,rsp
    0x2985de5: mov    rsi,rax
    0x2985de8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985ded: lea    rcx,[rsp+0x8]
    0x2985df2: mov    r8,rsp
    0x2985df5: mov    esi,ebp
    0x2985df7: mov    edx,r14d
    0x2985dfa: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985dff: mov    rdi,rsp
    0x2985e02: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e07: lea    rdi,[rsp+0x8]
    0x2985e0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e11: add    rsp,0x10
    0x2985e15: pop    rbx
    0x2985e16: pop    r14
    0x2985e18: pop    rbp
    0x2985e19: ret
    0x2985e1a: mov    rbx,rax
    0x2985e1d: mov    rdi,rsp
    0x2985e20: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e25: jmp    2985e2a
    0x2985e27: mov    rbx,rax
    0x2985e2a: lea    rdi,[rsp+0x8]
    0x2985e2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e34: mov    rdi,rbx
    0x2985e37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985db0";
}
// XP2 pending 0x2985e40
void c6::diplomacy::DiplomaticRelations::LogDelegation(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2985e40: push   rbp
    0x2985e41: push   rbx
    0x2985e42: sub    rsp,0x18
    0x2985e46: mov    rbp,rdx
    0x2985e49: mov    rdi,rsi
    0x2985e4c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985e51: mov    ebx,eax
    0x2985e53: mov    rdi,rbp
    0x2985e56: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985e5b: mov    ebp,eax
    0x2985e5d: lea    rsi,[rip+0x5d3e1f]        # 2f59c83 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x1f3>
    0x2985e64: lea    rdi,[rsp+0x10]
    0x2985e69: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985e6e: lea    rsi,[rip+0x476edd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985e75: lea    rdi,[rsp+0x8]
    0x2985e7a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985e7f: lea    rcx,[rsp+0x10]
    0x2985e84: lea    r8,[rsp+0x8]
    0x2985e89: mov    esi,ebx
    0x2985e8b: mov    edx,ebp
    0x2985e8d: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985e92: lea    rdi,[rsp+0x8]
    0x2985e97: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e9c: lea    rdi,[rsp+0x10]
    0x2985ea1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985ea6: add    rsp,0x18
    0x2985eaa: pop    rbx
    0x2985eab: pop    rbp
    0x2985eac: ret
    0x2985ead: mov    rbx,rax
    0x2985eb0: lea    rdi,[rsp+0x8]
    0x2985eb5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985eba: jmp    2985ebf
    0x2985ebc: mov    rbx,rax
    0x2985ebf: lea    rdi,[rsp+0x10]
    0x2985ec4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985ec9: mov    rdi,rbx
    0x2985ecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985e40";
}
// XP2 pending 0x2985ee0
void c6::diplomacy::DiplomaticRelations::LogEmbassy(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2985ee0: push   rbp
    0x2985ee1: push   rbx
    0x2985ee2: sub    rsp,0x18
    0x2985ee6: mov    rbp,rdx
    0x2985ee9: mov    rdi,rsi
    0x2985eec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985ef1: mov    ebx,eax
    0x2985ef3: mov    rdi,rbp
    0x2985ef6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985efb: mov    ebp,eax
    0x2985efd: lea    rsi,[rip+0x5d3d95]        # 2f59c99 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x209>
    0x2985f04: lea    rdi,[rsp+0x10]
    0x2985f09: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985f0e: lea    rsi,[rip+0x476e3d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985f15: lea    rdi,[rsp+0x8]
    0x2985f1a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985f1f: lea    rcx,[rsp+0x10]
    0x2985f24: lea    r8,[rsp+0x8]
    0x2985f29: mov    esi,ebx
    0x2985f2b: mov    edx,ebp
    0x2985f2d: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985f32: lea    rdi,[rsp+0x8]
    0x2985f37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f3c: lea    rdi,[rsp+0x10]
    0x2985f41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f46: add    rsp,0x18
    0x2985f4a: pop    rbx
    0x2985f4b: pop    rbp
    0x2985f4c: ret
    0x2985f4d: mov    rbx,rax
    0x2985f50: lea    rdi,[rsp+0x8]
    0x2985f55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f5a: jmp    2985f5f
    0x2985f5c: mov    rbx,rax
    0x2985f5f: lea    rdi,[rsp+0x10]
    0x2985f64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f69: mov    rdi,rbx
    0x2985f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985ee0";
}
// XP2 pending 0x2985f80
void c6::diplomacy::DiplomaticRelations::LogPromiseMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2985f80: push   rbp
    0x2985f81: push   r15
    0x2985f83: push   r14
    0x2985f85: push   rbx
    0x2985f86: sub    rsp,0x18
    0x2985f8a: mov    r14,rdx
    0x2985f8d: lea    r15,[rip+0x476dbe]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985f94: cmp    ecx,0xfadf5054
    0x2985f9a: jg     2985fb5
    0x2985f9c: cmp    ecx,0xc298a89c
    0x2985fa2: je     2985fce
    0x2985fa4: cmp    ecx,0xef5ea8c1
    0x2985faa: jne    2985fde
    0x2985fac: lea    r15,[rip+0x5b237e]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x2985fb3: jmp    2985fde
    0x2985fb5: cmp    ecx,0xfadf5055
    0x2985fbb: je     2985fd7
    0x2985fbd: cmp    ecx,0x1347b09f
    0x2985fc3: jne    2985fde
    0x2985fc5: lea    r15,[rip+0x5b2374]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x2985fcc: jmp    2985fde
    0x2985fce: lea    r15,[rip+0x58aea6]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x2985fd5: jmp    2985fde
    0x2985fd7: lea    r15,[rip+0x57e788]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x2985fde: mov    rdi,rsi
    0x2985fe1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985fe6: mov    ebp,eax
    0x2985fe8: mov    rdi,r14
    0x2985feb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985ff0: mov    ebx,eax
    0x2985ff2: lea    rsi,[rip+0x5b2351]        # 2f3834a <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7aa>
    0x2985ff9: lea    rdi,[rsp+0x10]
    0x2985ffe: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986003: lea    rdi,[rsp+0x8]
    0x2986008: mov    rsi,r15
    0x298600b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986010: lea    rcx,[rsp+0x10]
    0x2986015: lea    r8,[rsp+0x8]
    0x298601a: mov    esi,ebp
    0x298601c: mov    edx,ebx
    0x298601e: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986023: lea    rdi,[rsp+0x8]
    0x2986028: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298602d: lea    rdi,[rsp+0x10]
    0x2986032: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986037: add    rsp,0x18
    0x298603b: pop    rbx
    0x298603c: pop    r14
    0x298603e: pop    r15
    0x2986040: pop    rbp
    0x2986041: ret
    0x2986042: mov    rbx,rax
    0x2986045: lea    rdi,[rsp+0x8]
    0x298604a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298604f: jmp    2986054
    0x2986051: mov    rbx,rax
    0x2986054: lea    rdi,[rsp+0x10]
    0x2986059: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298605e: mov    rdi,rbx
    0x2986061: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985f80";
}
// XP2 pending 0x2986070
void c6::diplomacy::DiplomaticRelations::LogPromiseRefused(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2986070: push   rbp
    0x2986071: push   r15
    0x2986073: push   r14
    0x2986075: push   rbx
    0x2986076: sub    rsp,0x18
    0x298607a: mov    r14,rdx
    0x298607d: lea    r15,[rip+0x476cce]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986084: cmp    ecx,0xfadf5054
    0x298608a: jg     29860a5
    0x298608c: cmp    ecx,0xc298a89c
    0x2986092: je     29860be
    0x2986094: cmp    ecx,0xef5ea8c1
    0x298609a: jne    29860ce
    0x298609c: lea    r15,[rip+0x5b228e]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x29860a3: jmp    29860ce
    0x29860a5: cmp    ecx,0xfadf5055
    0x29860ab: je     29860c7
    0x29860ad: cmp    ecx,0x1347b09f
    0x29860b3: jne    29860ce
    0x29860b5: lea    r15,[rip+0x5b2284]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x29860bc: jmp    29860ce
    0x29860be: lea    r15,[rip+0x58adb6]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x29860c5: jmp    29860ce
    0x29860c7: lea    r15,[rip+0x57e698]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x29860ce: mov    rdi,rsi
    0x29860d1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29860d6: mov    ebp,eax
    0x29860d8: mov    rdi,r14
    0x29860db: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29860e0: mov    ebx,eax
    0x29860e2: lea    rsi,[rip+0x5b226e]        # 2f38357 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7b7>
    0x29860e9: lea    rdi,[rsp+0x10]
    0x29860ee: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29860f3: lea    rdi,[rsp+0x8]
    0x29860f8: mov    rsi,r15
    0x29860fb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986100: lea    rcx,[rsp+0x10]
    0x2986105: lea    r8,[rsp+0x8]
    0x298610a: mov    esi,ebp
    0x298610c: mov    edx,ebx
    0x298610e: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986113: lea    rdi,[rsp+0x8]
    0x2986118: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298611d: lea    rdi,[rsp+0x10]
    0x2986122: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986127: add    rsp,0x18
    0x298612b: pop    rbx
    0x298612c: pop    r14
    0x298612e: pop    r15
    0x2986130: pop    rbp
    0x2986131: ret
    0x2986132: mov    rbx,rax
    0x2986135: lea    rdi,[rsp+0x8]
    0x298613a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298613f: jmp    2986144
    0x2986141: mov    rbx,rax
    0x2986144: lea    rdi,[rsp+0x10]
    0x2986149: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298614e: mov    rdi,rbx
    0x2986151: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2986070";
}
// XP2 pending 0x2986160
void c6::diplomacy::DiplomaticRelations::LogPromiseKept(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2986160: push   rbp
    0x2986161: push   r15
    0x2986163: push   r14
    0x2986165: push   rbx
    0x2986166: sub    rsp,0x18
    0x298616a: mov    r14,rdx
    0x298616d: lea    r15,[rip+0x476bde]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986174: cmp    ecx,0xfadf5054
    0x298617a: jg     2986195
    0x298617c: cmp    ecx,0xc298a89c
    0x2986182: je     29861ae
    0x2986184: cmp    ecx,0xef5ea8c1
    0x298618a: jne    29861be
    0x298618c: lea    r15,[rip+0x5b219e]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x2986193: jmp    29861be
    0x2986195: cmp    ecx,0xfadf5055
    0x298619b: je     29861b7
    0x298619d: cmp    ecx,0x1347b09f
    0x29861a3: jne    29861be
    0x29861a5: lea    r15,[rip+0x5b2194]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x29861ac: jmp    29861be
    0x29861ae: lea    r15,[rip+0x58acc6]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x29861b5: jmp    29861be
    0x29861b7: lea    r15,[rip+0x57e5a8]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x29861be: mov    rdi,rsi
    0x29861c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29861c6: mov    ebp,eax
    0x29861c8: mov    rdi,r14
    0x29861cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29861d0: mov    ebx,eax
    0x29861d2: lea    rsi,[rip+0x5b218e]        # 2f38367 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7c7>
    0x29861d9: lea    rdi,[rsp+0x10]
    0x29861de: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29861e3: lea    rdi,[rsp+0x8]
    0x29861e8: mov    rsi,r15
    0x29861eb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29861f0: lea    rcx,[rsp+0x10]
    0x29861f5: lea    r8,[rsp+0x8]
    0x29861fa: mov    esi,ebp
    0x29861fc: mov    edx,ebx
    0x29861fe: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986203: lea    rdi,[rsp+0x8]
    0x2986208: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298620d: lea    rdi,[rsp+0x10]
    0x2986212: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986217: add    rsp,0x18
    0x298621b: pop    rbx
    0x298621c: pop    r14
    0x298621e: pop    r15
    0x2986220: pop    rbp
    0x2986221: ret
    0x2986222: mov    rbx,rax
    0x2986225: lea    rdi,[rsp+0x8]
    0x298622a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298622f: jmp    2986234
    0x2986231: mov    rbx,rax
    0x2986234: lea    rdi,[rsp+0x10]
    0x2986239: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298623e: mov    rdi,rbx
    0x2986241: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2986160";
}
// XP2 pending 0x2986250
void c6::diplomacy::DiplomaticRelations::LogPromiseBroken(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise, bool bPromiseMade) {
    /* XP2 assembly
    0x2986250: push   rbp
    0x2986251: push   r15
    0x2986253: push   r14
    0x2986255: push   rbx
    0x2986256: sub    rsp,0x28
    0x298625a: mov    r14d,r8d
    0x298625d: mov    rbp,rdx
    0x2986260: lea    rbx,[rip+0x476aeb]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986267: cmp    ecx,0xfadf5054
    0x298626d: jg     2986288
    0x298626f: cmp    ecx,0xc298a89c
    0x2986275: je     29862a1
    0x2986277: cmp    ecx,0xef5ea8c1
    0x298627d: jne    29862b1
    0x298627f: lea    rbx,[rip+0x5b20ab]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x2986286: jmp    29862b1
    0x2986288: cmp    ecx,0xfadf5055
    0x298628e: je     29862aa
    0x2986290: cmp    ecx,0x1347b09f
    0x2986296: jne    29862b1
    0x2986298: lea    rbx,[rip+0x5b20a1]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x298629f: jmp    29862b1
    0x29862a1: lea    rbx,[rip+0x58abd3]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x29862a8: jmp    29862b1
    0x29862aa: lea    rbx,[rip+0x57e4b5]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x29862b1: mov    rdi,rsi
    0x29862b4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29862b9: mov    r15d,eax
    0x29862bc: mov    rdi,rbp
    0x29862bf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29862c4: mov    ebp,eax
    0x29862c6: test   r14b,r14b
    0x29862c9: je     298630e
    0x29862cb: lea    rsi,[rip+0x5b20a2]        # 2f38374 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7d4>
    0x29862d2: lea    rdi,[rsp+0x20]
    0x29862d7: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29862dc: lea    rdi,[rsp+0x18]
    0x29862e1: mov    rsi,rbx
    0x29862e4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29862e9: lea    rcx,[rsp+0x20]
    0x29862ee: lea    r8,[rsp+0x18]
    0x29862f3: mov    esi,r15d
    0x29862f6: mov    edx,ebp
    0x29862f8: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x29862fd: lea    rdi,[rsp+0x18]
    0x2986302: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986307: lea    rdi,[rsp+0x20]
    0x298630c: jmp    298634f
    0x298630e: lea    rsi,[rip+0x5b206e]        # 2f38383 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7e3>
    0x2986315: lea    rdi,[rsp+0x10]
    0x298631a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298631f: lea    rdi,[rsp+0x8]
    0x2986324: mov    rsi,rbx
    0x2986327: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298632c: lea    rcx,[rsp+0x10]
    0x2986331: lea    r8,[rsp+0x8]
    0x2986336: mov    esi,r15d
    0x2986339: mov    edx,ebp
    0x298633b: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986340: lea    rdi,[rsp+0x8]
    0x2986345: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298634a: lea    rdi,[rsp+0x10]
    0x298634f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986354: add    rsp,0x28
    0x2986358: pop    rbx
    0x2986359: pop    r14
    0x298635b: pop    r15
    0x298635d: pop    rbp
    0x298635e: ret
    0x298635f: mov    rbx,rax
    0x2986362: lea    rdi,[rsp+0x8]
    0x2986367: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298636c: jmp    2986371
    0x298636e: mov    rbx,rax
    0x2986371: lea    rdi,[rsp+0x10]
    0x2986376: jmp    298638f
    0x2986378: mov    rbx,rax
    0x298637b: lea    rdi,[rsp+0x18]
    0x2986380: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986385: jmp    298638a
    0x2986387: mov    rbx,rax
    0x298638a: lea    rdi,[rsp+0x20]
    0x298638f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986394: mov    rdi,rbx
    0x2986397: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2986250";
}
// XP2 pending 0x29863a0
void c6::diplomacy::DiplomaticRelations::LogTeamWarDeclaration(const GameCore::Player::Instance * initiator, GameCore::TeamTypes eTargetTeam, GameCore::WarTypes warType, bool start) const {
    /* XP2 assembly
    0x29863a0: push   rbp
    0x29863a1: push   r15
    0x29863a3: push   r14
    0x29863a5: push   r13
    0x29863a7: push   r12
    0x29863a9: push   rbx
    0x29863aa: sub    rsp,0x18
    0x29863ae: mov    r12d,r8d
    0x29863b1: mov    ebp,ecx
    0x29863b3: mov    r14d,edx
    0x29863b6: mov    r13,rsi
    0x29863b9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29863be: mov    rcx,QWORD PTR [rax]
    0x29863c1: mov    esi,0xb9fc3e2e
    0x29863c6: mov    rdi,rax
    0x29863c9: call   QWORD PTR [rcx+0x48]
    0x29863cc: mov    rbx,rax
    0x29863cf: test   rbx,rbx
    0x29863d2: je     29864c4
    0x29863d8: mov    rax,QWORD PTR [rbx]
    0x29863db: mov    rdi,rbx
    0x29863de: call   QWORD PTR [rax+0x38]
    0x29863e1: test   al,al
    0x29863e3: je     29864c4
    0x29863e9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29863ee: mov    rdi,rax
    0x29863f1: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29863f6: mov    r15d,eax
    0x29863f9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29863fe: mov    rdi,rax
    0x2986401: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2986406: mov    rdi,rax
    0x2986409: call   1e92730 <GameCore::AI::GlobalAi::GetMayhemTracker()@plt>
    0x298640e: mov    rdi,rax
    0x2986411: call   1f0ea20 <GameCore::AI::MayhemTracker::GetMayhem() const@plt>
    0x2986416: movss  DWORD PTR [rsp+0x14],xmm0
    0x298641c: lea    rdi,[rsp+0x8]
    0x2986421: mov    edx,ebp
    0x2986423: call   1e61af0 <GameCore::Game::DiplomaticRelations::GetWarTypeString(GameCore::WarTypes) const@plt>
    0x2986428: lea    rsi,[rip+0x476923]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x298642f: mov    rdi,rsp
    0x2986432: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986437: mov    rdi,r13
    0x298643a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x298643f: mov    r13d,eax
    0x2986442: lea    rdi,[rsp+0x8]
    0x2986447: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x298644c: mov    r10,rax
    0x298644f: lea    rax,[rip+0x5b8067]        # 2f3e4bd <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x33fd>
    0x2986456: lea    rbp,[rip+0x5159ee]        # 2e9be4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x671b>
    0x298645d: test   r12b,r12b
    0x2986460: cmovne rbp,rax
    0x2986464: movss  xmm0,DWORD PTR [rsp+0x14]
    0x298646a: cvtss2sd xmm0,xmm0
    0x298646e: lea    rsi,[rip+0x5b1f35]        # 2f383aa <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x80a>
    0x2986475: lea    r9,[rip+0x5b1f50]        # 2f383cc <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x82c>
    0x298647c: mov    rdi,rsp
    0x298647f: mov    al,0x1
    0x2986481: mov    edx,r15d
    0x2986484: mov    ecx,r13d
    0x2986487: mov    r8d,r14d
    0x298648a: push   r10
    0x298648c: push   rbp
    0x298648d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2986492: add    rsp,0x10
    0x2986496: mov    rax,QWORD PTR [rbx]
    0x2986499: mov    rbp,QWORD PTR [rax+0x10]
    0x298649d: mov    rdi,rsp
    0x29864a0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29864a5: mov    rcx,rax
    0x29864a8: xor    eax,eax
    0x29864aa: mov    rdi,rbx
    0x29864ad: mov    rsi,rcx
    0x29864b0: call   rbp
    0x29864b2: mov    rdi,rsp
    0x29864b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864ba: lea    rdi,[rsp+0x8]
    0x29864bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864c4: add    rsp,0x18
    0x29864c8: pop    rbx
    0x29864c9: pop    r12
    0x29864cb: pop    r13
    0x29864cd: pop    r14
    0x29864cf: pop    r15
    0x29864d1: pop    rbp
    0x29864d2: ret
    0x29864d3: mov    rbx,rax
    0x29864d6: jmp    29864e3
    0x29864d8: mov    rbx,rax
    0x29864db: mov    rdi,rsp
    0x29864de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864e3: lea    rdi,[rsp+0x8]
    0x29864e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864ed: mov    rdi,rbx
    0x29864f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29863a0";
}
// XP2 pending 0x2985c20
String::Basic c6::diplomacy::DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    /* XP2 assembly
    0x2985c20: push   rbp
    0x2985c21: push   r15
    0x2985c23: push   r14
    0x2985c25: push   rbx
    0x2985c26: push   rax
    0x2985c27: mov    r14d,ecx
    0x2985c2a: mov    r15d,edx
    0x2985c2d: mov    rbp,rsi
    0x2985c30: mov    rbx,rdi
    0x2985c33: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2985c38: mov    rdi,rbp
    0x2985c3b: mov    esi,r15d
    0x2985c3e: mov    edx,r14d
    0x2985c41: mov    rcx,rbx
    0x2985c44: call   1f49740 <GameCore::Game::DiplomaticRelations::ComputeGrievanceChangePerTurn(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>*)@plt>
    0x2985c49: mov    rax,rbx
    0x2985c4c: add    rsp,0x8
    0x2985c50: pop    rbx
    0x2985c51: pop    r14
    0x2985c53: pop    r15
    0x2985c55: pop    rbp
    0x2985c56: ret
    0x2985c57: mov    rbp,rax
    0x2985c5a: mov    rdi,rbx
    0x2985c5d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985c62: mov    rdi,rbp
    0x2985c65: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2985c20";
}
// XP2 pending 0x2986500
void c6::diplomacy::DiplomaticRelations::GetAllianceTypeLevelEffectText(String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const {
    /* XP2 assembly
    0x2986500: push   rbp
    0x2986501: push   r15
    0x2986503: push   r14
    0x2986505: push   r13
    0x2986507: push   r12
    0x2986509: push   rbx
    0x298650a: sub    rsp,0xd8
    0x2986511: mov    r12d,r8d
    0x2986514: mov    r13d,ecx
    0x2986517: mov    ebx,edx
    0x2986519: mov    r14,rsi
    0x298651c: lea    rsi,[rip+0x47682f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986523: mov    rdi,r14
    0x2986526: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x298652b: cmp    ebx,0xffffffff
    0x298652e: je     29866fe
    0x2986534: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2986539: mov    rbp,rax
    0x298653c: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2986541: mov    rdi,rax
    0x2986544: mov    esi,ebx
    0x2986546: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x298654b: mov    rbx,rax
    0x298654e: test   rbp,rbp
    0x2986551: je     29866fe
    0x2986557: test   rbx,rbx
    0x298655a: je     29866fe
    0x2986560: mov    rdi,rbp
    0x2986563: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2986568: mov    rbp,rax
    0x298656b: test   rbp,rbp
    0x298656e: je     29866fe
    0x2986574: mov    rdi,rbp
    0x2986577: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x298657c: mov    QWORD PTR [rsp+0x30],rax
    0x2986581: mov    rdi,rbp
    0x2986584: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x2986589: mov    r15,rax
    0x298658c: lea    rdi,[rsp+0x20]
    0x2986591: xorps  xmm0,xmm0
    0x2986594: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2986599: mov    QWORD PTR [rsp+0x20],0x0
    0x29865a2: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x29865a7: lea    eax,[r13-0x1]
    0x29865ab: lea    rdx,[rip+0x5adfea]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x29865b2: lea    rdi,[rsp+0xe]
    0x29865b7: mov    esi,0x2
    0x29865bc: cmp    eax,0x8
    0x29865bf: ja     29865c8
    0x29865c1: xor    eax,eax
    0x29865c3: mov    ecx,r13d
    0x29865c6: jmp    29865cc
    0x29865c8: xor    ecx,ecx
    0x29865ca: xor    eax,eax
    0x29865cc: call   1e51ba0 <snprintf@plt>
    0x29865d1: test   r12b,r12b
    0x29865d4: je     2986600
    0x29865d6: call   1f82dd0 <GameEffects::DatabaseUtility::GetAllianceModifiersSql()@plt>
    0x29865db: mov    rbp,rax
    0x29865de: mov    rdi,rbx
    0x29865e1: call   1eefa70 <GameCore::Definition::Alliance::GetAllianceType() const@plt>
    0x29865e6: lea    rdi,[rsp+0x58]
    0x29865eb: lea    r8,[rsp+0xe]
    0x29865f0: mov    rsi,r15
    0x29865f3: mov    rdx,rbp
    0x29865f6: mov    rcx,rax
    0x29865f9: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x29865fe: jmp    2986628
    0x2986600: call   1e8e870 <GameEffects::DatabaseUtility::GetAllianceModifiersSingleLevelSql()@plt>
    0x2986605: mov    rbp,rax
    0x2986608: mov    rdi,rbx
    0x298660b: call   1eefa70 <GameCore::Definition::Alliance::GetAllianceType() const@plt>
    0x2986610: lea    rdi,[rsp+0x58]
    0x2986615: lea    r8,[rsp+0xe]
    0x298661a: mov    rsi,r15
    0x298661d: mov    rdx,rbp
    0x2986620: mov    rcx,rax
    0x2986623: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x2986628: lea    rdi,[rsp+0x10]
    0x298662d: lea    rbx,[rsp+0x58]
    0x2986632: mov    rsi,rbx
    0x2986635: call   1e8f820 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__move_assign(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >&, std::__1::integral_constant<bool, false>)@plt>
    0x298663a: mov    rdi,rbx
    0x298663d: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2986642: mov    rbx,QWORD PTR [rsp+0x10]
    0x2986647: mov    rbp,QWORD PTR [rsp+0x18]
    0x298664c: cmp    rbx,rbp
    0x298664f: je     29866f4
    0x2986655: lea    r15,[rsp+0x40]
    0x298665a: lea    r12,[rsp+0x58]
    0x298665f: lea    r13,[rsp+0x38]
    0x2986664: mov    rdi,QWORD PTR [rbx]
    0x2986667: mov    rax,QWORD PTR [rdi]
    0x298666a: call   QWORD PTR [rax+0x10]
    0x298666d: mov    rdi,r15
    0x2986670: mov    rsi,rax
    0x2986673: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2986678: mov    rdi,r12
    0x298667b: mov    rsi,QWORD PTR [rsp+0x30]
    0x2986680: mov    rdx,r15
    0x2986683: call   1edf810 <GameEffects::TextProvider::GetSummary(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >) const@plt>
    0x2986688: mov    rdi,r12
    0x298668b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2986690: mov    rdi,r13
    0x2986693: mov    rsi,rax
    0x2986696: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298669b: mov    rdi,r12
    0x298669e: call   1e2f960 <Localization::String::~String()@plt>
    0x29866a3: mov    rdi,r15
    0x29866a6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x29866ab: mov    rdi,r13
    0x29866ae: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29866b3: test   rax,rax
    0x29866b6: je     29866df
    0x29866b8: mov    rdi,r14
    0x29866bb: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29866c0: test   rax,rax
    0x29866c3: je     29866d4
    0x29866c5: mov    rdi,r14
    0x29866c8: lea    rsi,[rip+0x58171d]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x29866cf: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29866d4: mov    rdi,r14
    0x29866d7: mov    rsi,r13
    0x29866da: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29866df: mov    rdi,r13
    0x29866e2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29866e7: add    rbx,0x10
    0x29866eb: cmp    rbp,rbx
    0x29866ee: jne    2986664
    0x29866f4: lea    rdi,[rsp+0x10]
    0x29866f9: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29866fe: add    rsp,0xd8
    0x2986705: pop    rbx
    0x2986706: pop    r12
    0x2986708: pop    r13
    0x298670a: pop    r14
    0x298670c: pop    r15
    0x298670e: pop    rbp
    0x298670f: ret
    0x2986710: jmp    2986732
    0x2986712: jmp    2986732
    0x2986714: mov    rbx,rax
    0x2986717: jmp    2986726
    0x2986719: mov    rbx,rax
    0x298671c: lea    rdi,[rsp+0x58]
    0x2986721: call   1e2f960 <Localization::String::~String()@plt>
    0x2986726: lea    rdi,[rsp+0x40]
    0x298672b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2986730: jmp    2986744
    0x2986732: mov    rbx,rax
    0x2986735: jmp    2986744
    0x2986737: mov    rbx,rax
    0x298673a: lea    rdi,[rsp+0x38]
    0x298673f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986744: lea    rdi,[rsp+0x10]
    0x2986749: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x298674e: mov    rdi,rbx
    0x2986751: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2986500";
}
// XP2 pending 0x2983d30
void c6::diplomacy::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, String::Basic szEvent, String::Basic szDetails) {
    /* XP2 assembly
    0x2983d30: push   rbp
    0x2983d31: push   r15
    0x2983d33: push   r14
    0x2983d35: push   r13
    0x2983d37: push   r12
    0x2983d39: push   rbx
    0x2983d3a: sub    rsp,0x18
    0x2983d3e: mov    r15,r8
    0x2983d41: mov    rbp,rcx
    0x2983d44: mov    r14d,edx
    0x2983d47: mov    r12d,esi
    0x2983d4a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2983d4f: mov    rcx,QWORD PTR [rax]
    0x2983d52: mov    esi,0xb9fc3e2e
    0x2983d57: mov    rdi,rax
    0x2983d5a: call   QWORD PTR [rcx+0x48]
    0x2983d5d: mov    rbx,rax
    0x2983d60: test   rbx,rbx
    0x2983d63: je     2983e48
    0x2983d69: mov    rax,QWORD PTR [rbx]
    0x2983d6c: mov    rdi,rbx
    0x2983d6f: call   QWORD PTR [rax+0x38]
    0x2983d72: test   al,al
    0x2983d74: je     2983e48
    0x2983d7a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2983d7f: mov    rdi,rax
    0x2983d82: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2983d87: mov    DWORD PTR [rsp+0xc],eax
    0x2983d8b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2983d90: mov    rdi,rax
    0x2983d93: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2983d98: mov    rdi,rax
    0x2983d9b: call   1e92730 <GameCore::AI::GlobalAi::GetMayhemTracker()@plt>
    0x2983da0: mov    rdi,rax
    0x2983da3: call   1f0ea20 <GameCore::AI::MayhemTracker::GetMayhem() const@plt>
    0x2983da8: movss  DWORD PTR [rsp+0x8],xmm0
    0x2983dae: mov    edi,r12d
    0x2983db1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2983db6: mov    rdi,rax
    0x2983db9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2983dbe: mov    rdi,rax
    0x2983dc1: mov    esi,r14d
    0x2983dc4: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x2983dc9: mov    QWORD PTR [rsp+0x10],rax
    0x2983dce: lea    rsi,[rip+0x478f7d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2983dd5: mov    rdi,rsp
    0x2983dd8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2983ddd: mov    rdi,rbp
    0x2983de0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2983de5: mov    r13,rax
    0x2983de8: mov    rdi,r15
    0x2983deb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2983df0: mov    rbp,rax
    0x2983df3: movss  xmm0,DWORD PTR [rsp+0x8]
    0x2983df9: cvtss2sd xmm0,xmm0
    0x2983dfd: lea    rsi,[rip+0x5b45e9]        # 2f383ed <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x84d>
    0x2983e04: mov    rdi,rsp
    0x2983e07: mov    al,0x1
    0x2983e09: mov    edx,DWORD PTR [rsp+0xc]
    0x2983e0d: mov    ecx,r12d
    0x2983e10: mov    r8d,r14d
    0x2983e13: mov    r9,r13
    0x2983e16: push   QWORD PTR [rsp+0x10]
    0x2983e1a: push   rbp
    0x2983e1b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2983e20: add    rsp,0x10
    0x2983e24: mov    rax,QWORD PTR [rbx]
    0x2983e27: mov    rbp,QWORD PTR [rax+0x10]
    0x2983e2b: mov    rdi,rsp
    0x2983e2e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2983e33: mov    rcx,rax
    0x2983e36: xor    eax,eax
    0x2983e38: mov    rdi,rbx
    0x2983e3b: mov    rsi,rcx
    0x2983e3e: call   rbp
    0x2983e40: mov    rdi,rsp
    0x2983e43: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2983e48: add    rsp,0x18
    0x2983e4c: pop    rbx
    0x2983e4d: pop    r12
    0x2983e4f: pop    r13
    0x2983e51: pop    r14
    0x2983e53: pop    r15
    0x2983e55: pop    rbp
    0x2983e56: ret
    0x2983e57: mov    rbx,rax
    0x2983e5a: mov    rdi,rsp
    0x2983e5d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2983e62: mov    rdi,rbx
    0x2983e65: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2983d30";
}
// XP2 pending 0x2984c20
String::Basic c6::diplomacy::DiplomaticRelations::GetWarTypeString(GameCore::WarTypes war) const {
    /* XP2 assembly
    0x2984c20: push   rbp
    0x2984c21: push   rbx
    0x2984c22: push   rax
    0x2984c23: mov    ebp,edx
    0x2984c25: mov    rbx,rdi
    0x2984c28: lea    rsi,[rip+0x478123]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2984c2f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2984c34: cmp    ebp,0x1d3fe968
    0x2984c3a: jle    2984c7c
    0x2984c3c: cmp    ebp,0x4599ae3e
    0x2984c42: jg     2984cbc
    0x2984c44: cmp    ebp,0x38eb3ceb
    0x2984c4a: jg     2984d2c
    0x2984c50: cmp    ebp,0x1d3fe969
    0x2984c56: je     2984db0
    0x2984c5c: cmp    ebp,0x21d37fe8
    0x2984c62: jne    2984e36
    0x2984c68: lea    rsi,[rip+0x5b37cb]        # 2f3843a <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x89a>
    0x2984c6f: mov    rdi,rbx
    0x2984c72: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984c77: jmp    2984e36
    0x2984c7c: cmp    ebp,0xfff75c0d
    0x2984c82: jle    2984cf4
    0x2984c84: cmp    ebp,0x9e5f2ad
    0x2984c8a: jg     2984d58
    0x2984c90: cmp    ebp,0xfff75c0e
    0x2984c96: je     2984dc1
    0x2984c9c: cmp    ebp,0x1f4de45
    0x2984ca2: jne    2984e36
    0x2984ca8: lea    rsi,[rip+0x5b37cf]        # 2f3847e <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8de>
    0x2984caf: mov    rdi,rbx
    0x2984cb2: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984cb7: jmp    2984e36
    0x2984cbc: cmp    ebp,0x73b8c965
    0x2984cc2: jg     2984d84
    0x2984cc8: cmp    ebp,0x4599ae3f
    0x2984cce: je     2984dd2
    0x2984cd4: cmp    ebp,0x5064ce64
    0x2984cda: jne    2984e36
    0x2984ce0: lea    rsi,[rip+0x5b377b]        # 2f38462 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8c2>
    0x2984ce7: mov    rdi,rbx
    0x2984cea: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984cef: jmp    2984e36
    0x2984cf4: cmp    ebp,0xab59e8ec
    0x2984cfa: je     2984de3
    0x2984d00: cmp    ebp,0xd75800ed
    0x2984d06: je     2984df4
    0x2984d0c: cmp    ebp,0xfb189687
    0x2984d12: jne    2984e36
    0x2984d18: lea    rsi,[rip+0x5b31d3]        # 2f37ef2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x352>
    0x2984d1f: mov    rdi,rbx
    0x2984d22: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984d27: jmp    2984e36
    0x2984d2c: cmp    ebp,0x38eb3cec
    0x2984d32: je     2984e05
    0x2984d38: cmp    ebp,0x4396d725
    0x2984d3e: jne    2984e36
    0x2984d44: lea    rsi,[rip+0x5b3704]        # 2f3844f <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8af>
    0x2984d4b: mov    rdi,rbx
    0x2984d4e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984d53: jmp    2984e36
    0x2984d58: cmp    ebp,0x9e5f2ae
    0x2984d5e: je     2984e16
    0x2984d64: cmp    ebp,0x114b1c94
    0x2984d6a: jne    2984e36
    0x2984d70: lea    rsi,[rip+0x5b36b6]        # 2f3842d <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x88d>
    0x2984d77: mov    rdi,rbx
    0x2984d7a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984d7f: jmp    2984e36
    0x2984d84: cmp    ebp,0x75729ccc
    0x2984d8a: je     2984e27
    0x2984d90: cmp    ebp,0x73b8c966
    0x2984d96: jne    2984e36
    0x2984d9c: lea    rsi,[rip+0x5b3668]        # 2f3840b <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x86b>
    0x2984da3: mov    rdi,rbx
    0x2984da6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984dab: jmp    2984e36
    0x2984db0: lea    rsi,[rip+0x5b36a1]        # 2f38458 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8b8>
    0x2984db7: mov    rdi,rbx
    0x2984dba: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984dbf: jmp    2984e36
    0x2984dc1: lea    rsi,[rip+0x5b364f]        # 2f38417 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x877>
    0x2984dc8: mov    rdi,rbx
    0x2984dcb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984dd0: jmp    2984e36
    0x2984dd2: lea    rsi,[rip+0x5b366a]        # 2f38443 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8a3>
    0x2984dd9: mov    rdi,rbx
    0x2984ddc: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984de1: jmp    2984e36
    0x2984de3: lea    rsi,[rip+0x5b36b5]        # 2f3849f <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8ff>
    0x2984dea: mov    rdi,rbx
    0x2984ded: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984df2: jmp    2984e36
    0x2984df4: lea    rsi,[rip+0x5b3674]        # 2f3846f <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8cf>
    0x2984dfb: mov    rdi,rbx
    0x2984dfe: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e03: jmp    2984e36
    0x2984e05: lea    rsi,[rip+0x5b3680]        # 2f3848c <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8ec>
    0x2984e0c: mov    rdi,rbx
    0x2984e0f: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e14: jmp    2984e36
    0x2984e16: lea    rsi,[rip+0x5b35f5]        # 2f38412 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x872>
    0x2984e1d: mov    rdi,rbx
    0x2984e20: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e25: jmp    2984e36
    0x2984e27: lea    rsi,[rip+0x5b35f4]        # 2f38422 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x882>
    0x2984e2e: mov    rdi,rbx
    0x2984e31: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e36: mov    rax,rbx
    0x2984e39: add    rsp,0x8
    0x2984e3d: pop    rbx
    0x2984e3e: pop    rbp
    0x2984e3f: ret
    0x2984e40: mov    rbp,rax
    0x2984e43: mov    rdi,rbx
    0x2984e46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2984e4b: mov    rdi,rbp
    0x2984e4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2984c20";
}
// XP2 pending 0x2988140
const bool c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988140: push   rax
    0x2988141: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988147: lea    edi,[rax-0x1]
    0x298814a: imul   edi,eax
    0x298814d: sar    edi,1
    0x298814f: cmp    esi,edx
    0x2988151: mov    eax,esi
    0x2988153: cmovl  eax,edx
    0x2988156: cmovle edx,esi
    0x2988159: lea    esi,[rax+0x1]
    0x298815c: imul   esi,eax
    0x298815f: sar    esi,1
    0x2988161: sub    edx,esi
    0x2988163: add    edx,edi
    0x2988165: movsxd rsi,edx
    0x2988168: mov    rdi,rcx
    0x298816b: call   1f7e9a0 <Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988170: mov    al,BYTE PTR [rax]
    0x2988172: pop    rcx
    0x2988173: ret
    */
    throw "TODO: reconstruct 0x2988140";
}
// XP2 pending 0x2988430
const GameCore::AllianceTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988430: push   rax
    0x2988431: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988437: lea    edi,[rax-0x1]
    0x298843a: imul   edi,eax
    0x298843d: sar    edi,1
    0x298843f: cmp    esi,edx
    0x2988441: mov    eax,esi
    0x2988443: cmovl  eax,edx
    0x2988446: cmovle edx,esi
    0x2988449: lea    esi,[rax+0x1]
    0x298844c: imul   esi,eax
    0x298844f: sar    esi,1
    0x2988451: sub    edx,esi
    0x2988453: add    edx,edi
    0x2988455: movsxd rsi,edx
    0x2988458: mov    rdi,rcx
    0x298845b: call   1eece80 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988460: mov    eax,DWORD PTR [rax]
    0x2988462: pop    rcx
    0x2988463: ret
    */
    throw "TODO: reconstruct 0x2988430";
}
// XP2 pending 0x2988530
const GameCore::TechTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988530: push   rax
    0x2988531: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988537: lea    edi,[rax-0x1]
    0x298853a: imul   edi,eax
    0x298853d: sar    edi,1
    0x298853f: cmp    esi,edx
    0x2988541: mov    eax,esi
    0x2988543: cmovl  eax,edx
    0x2988546: cmovle edx,esi
    0x2988549: lea    esi,[rax+0x1]
    0x298854c: imul   esi,eax
    0x298854f: sar    esi,1
    0x2988551: sub    edx,esi
    0x2988553: add    edx,edi
    0x2988555: movsxd rsi,edx
    0x2988558: mov    rdi,rcx
    0x298855b: call   1f27210 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988560: mov    eax,DWORD PTR [rax]
    0x2988562: pop    rcx
    0x2988563: ret
    */
    throw "TODO: reconstruct 0x2988530";
}
// XP2 pending 0x29885d0
const GameCore::WarTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x29885d0: push   rax
    0x29885d1: mov    eax,DWORD PTR [rdi+0xc0]
    0x29885d7: lea    edi,[rax-0x1]
    0x29885da: imul   edi,eax
    0x29885dd: sar    edi,1
    0x29885df: cmp    esi,edx
    0x29885e1: mov    eax,esi
    0x29885e3: cmovl  eax,edx
    0x29885e6: cmovle edx,esi
    0x29885e9: lea    esi,[rax+0x1]
    0x29885ec: imul   esi,eax
    0x29885ef: sar    esi,1
    0x29885f1: sub    edx,esi
    0x29885f3: add    edx,edi
    0x29885f5: movsxd rsi,edx
    0x29885f8: mov    rdi,rcx
    0x29885fb: call   1fac360 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988600: mov    eax,DWORD PTR [rax]
    0x2988602: pop    rcx
    0x2988603: ret
    */
    throw "TODO: reconstruct 0x29885d0";
}
// XP2 pending 0x2988610
const GameCore::PlayerTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988610: push   rax
    0x2988611: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988617: lea    edi,[rax-0x1]
    0x298861a: imul   edi,eax
    0x298861d: sar    edi,1
    0x298861f: cmp    esi,edx
    0x2988621: mov    eax,esi
    0x2988623: cmovl  eax,edx
    0x2988626: cmovle edx,esi
    0x2988629: lea    esi,[rax+0x1]
    0x298862c: imul   esi,eax
    0x298862f: sar    esi,1
    0x2988631: sub    edx,esi
    0x2988633: add    edx,edi
    0x2988635: movsxd rsi,edx
    0x2988638: mov    rdi,rcx
    0x298863b: call   1ed6f20 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988640: mov    eax,DWORD PTR [rax]
    0x2988642: pop    rcx
    0x2988643: ret
    */
    throw "TODO: reconstruct 0x2988610";
}
// XP2 pending 0x2988810
const int c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988810: push   rax
    0x2988811: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988817: lea    edi,[rax-0x1]
    0x298881a: imul   edi,eax
    0x298881d: sar    edi,1
    0x298881f: cmp    esi,edx
    0x2988821: mov    eax,esi
    0x2988823: cmovl  eax,edx
    0x2988826: cmovle edx,esi
    0x2988829: lea    esi,[rax+0x1]
    0x298882c: imul   esi,eax
    0x298882f: sar    esi,1
    0x2988831: sub    edx,esi
    0x2988833: add    edx,edi
    0x2988835: movsxd rsi,edx
    0x2988838: mov    rdi,rcx
    0x298883b: call   1e30780 <Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988840: mov    eax,DWORD PTR [rax]
    0x2988842: pop    rcx
    0x2988843: ret
    */
    throw "TODO: reconstruct 0x2988810";
}
// XP2 pending 0x2988180
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988180: push   rbp
    0x2988181: push   r15
    0x2988183: push   r14
    0x2988185: push   r12
    0x2988187: push   rbx
    0x2988188: mov    r14,rcx
    0x298818b: mov    r15d,edx
    0x298818e: mov    ebx,esi
    0x2988190: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988197: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298819c: mov    rdi,rax
    0x298819f: mov    esi,ebx
    0x29881a1: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29881a6: mov    ebp,0xffffffff
    0x29881ab: test   al,al
    0x29881ad: je     2988202
    0x29881af: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29881b4: mov    rdi,rax
    0x29881b7: mov    esi,r15d
    0x29881ba: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29881bf: test   al,al
    0x29881c1: je     2988202
    0x29881c3: lea    eax,[r12-0x1]
    0x29881c8: imul   eax,r12d
    0x29881cc: sar    eax,1
    0x29881ce: cmp    ebx,r15d
    0x29881d1: jge    29881e6
    0x29881d3: lea    ecx,[r15+0x1]
    0x29881d7: imul   ecx,r15d
    0x29881db: sar    ecx,1
    0x29881dd: sub    ebx,ecx
    0x29881df: add    ebx,eax
    0x29881e1: movsxd rsi,ebx
    0x29881e4: jmp    29881f7
    0x29881e6: lea    ecx,[rbx+0x1]
    0x29881e9: imul   ecx,ebx
    0x29881ec: sar    ecx,1
    0x29881ee: sub    r15d,ecx
    0x29881f1: add    r15d,eax
    0x29881f4: movsxd rsi,r15d
    0x29881f7: mov    rdi,r14
    0x29881fa: call   1f7e9a0 <Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29881ff: mov    ebp,DWORD PTR [rax+0x4]
    0x2988202: mov    eax,ebp
    0x2988204: pop    rbx
    0x2988205: pop    r12
    0x2988207: pop    r14
    0x2988209: pop    r15
    0x298820b: pop    rbp
    0x298820c: ret
    */
    throw "TODO: reconstruct 0x2988180";
}
// XP2 pending 0x2988470
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988470: push   rbp
    0x2988471: push   r15
    0x2988473: push   r14
    0x2988475: push   r12
    0x2988477: push   rbx
    0x2988478: mov    r14,rcx
    0x298847b: mov    r15d,edx
    0x298847e: mov    ebx,esi
    0x2988480: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988487: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298848c: mov    rdi,rax
    0x298848f: mov    esi,ebx
    0x2988491: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988496: mov    ebp,0xffffffff
    0x298849b: test   al,al
    0x298849d: je     29884f2
    0x298849f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29884a4: mov    rdi,rax
    0x29884a7: mov    esi,r15d
    0x29884aa: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29884af: test   al,al
    0x29884b1: je     29884f2
    0x29884b3: lea    eax,[r12-0x1]
    0x29884b8: imul   eax,r12d
    0x29884bc: sar    eax,1
    0x29884be: cmp    ebx,r15d
    0x29884c1: jge    29884d6
    0x29884c3: lea    ecx,[r15+0x1]
    0x29884c7: imul   ecx,r15d
    0x29884cb: sar    ecx,1
    0x29884cd: sub    ebx,ecx
    0x29884cf: add    ebx,eax
    0x29884d1: movsxd rsi,ebx
    0x29884d4: jmp    29884e7
    0x29884d6: lea    ecx,[rbx+0x1]
    0x29884d9: imul   ecx,ebx
    0x29884dc: sar    ecx,1
    0x29884de: sub    r15d,ecx
    0x29884e1: add    r15d,eax
    0x29884e4: movsxd rsi,r15d
    0x29884e7: mov    rdi,r14
    0x29884ea: call   1eece80 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29884ef: mov    ebp,DWORD PTR [rax+0x4]
    0x29884f2: mov    eax,ebp
    0x29884f4: pop    rbx
    0x29884f5: pop    r12
    0x29884f7: pop    r14
    0x29884f9: pop    r15
    0x29884fb: pop    rbp
    0x29884fc: ret
    */
    throw "TODO: reconstruct 0x2988470";
}
// XP2 pending 0x2988650
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988650: push   rbp
    0x2988651: push   r15
    0x2988653: push   r14
    0x2988655: push   r12
    0x2988657: push   rbx
    0x2988658: mov    r14,rcx
    0x298865b: mov    r15d,edx
    0x298865e: mov    ebx,esi
    0x2988660: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988667: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298866c: mov    rdi,rax
    0x298866f: mov    esi,ebx
    0x2988671: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988676: mov    ebp,0xffffffff
    0x298867b: test   al,al
    0x298867d: je     29886d2
    0x298867f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2988684: mov    rdi,rax
    0x2988687: mov    esi,r15d
    0x298868a: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x298868f: test   al,al
    0x2988691: je     29886d2
    0x2988693: lea    eax,[r12-0x1]
    0x2988698: imul   eax,r12d
    0x298869c: sar    eax,1
    0x298869e: cmp    ebx,r15d
    0x29886a1: jge    29886b6
    0x29886a3: lea    ecx,[r15+0x1]
    0x29886a7: imul   ecx,r15d
    0x29886ab: sar    ecx,1
    0x29886ad: sub    ebx,ecx
    0x29886af: add    ebx,eax
    0x29886b1: movsxd rsi,ebx
    0x29886b4: jmp    29886c7
    0x29886b6: lea    ecx,[rbx+0x1]
    0x29886b9: imul   ecx,ebx
    0x29886bc: sar    ecx,1
    0x29886be: sub    r15d,ecx
    0x29886c1: add    r15d,eax
    0x29886c4: movsxd rsi,r15d
    0x29886c7: mov    rdi,r14
    0x29886ca: call   1fac360 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29886cf: mov    ebp,DWORD PTR [rax+0x4]
    0x29886d2: mov    eax,ebp
    0x29886d4: pop    rbx
    0x29886d5: pop    r12
    0x29886d7: pop    r14
    0x29886d9: pop    r15
    0x29886db: pop    rbp
    0x29886dc: ret
    */
    throw "TODO: reconstruct 0x2988650";
}
// XP2 pending 0x2988850
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    /* XP2 assembly
    0x2988850: push   rbp
    0x2988851: push   r15
    0x2988853: push   r14
    0x2988855: push   r12
    0x2988857: push   rbx
    0x2988858: mov    r14,rcx
    0x298885b: mov    r15d,edx
    0x298885e: mov    ebx,esi
    0x2988860: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988867: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298886c: mov    rdi,rax
    0x298886f: mov    esi,ebx
    0x2988871: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988876: mov    ebp,0xffffffff
    0x298887b: test   al,al
    0x298887d: je     29888d2
    0x298887f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2988884: mov    rdi,rax
    0x2988887: mov    esi,r15d
    0x298888a: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x298888f: test   al,al
    0x2988891: je     29888d2
    0x2988893: lea    eax,[r12-0x1]
    0x2988898: imul   eax,r12d
    0x298889c: sar    eax,1
    0x298889e: cmp    ebx,r15d
    0x29888a1: jge    29888b6
    0x29888a3: lea    ecx,[r15+0x1]
    0x29888a7: imul   ecx,r15d
    0x29888ab: sar    ecx,1
    0x29888ad: sub    ebx,ecx
    0x29888af: add    ebx,eax
    0x29888b1: movsxd rsi,ebx
    0x29888b4: jmp    29888c7
    0x29888b6: lea    ecx,[rbx+0x1]
    0x29888b9: imul   ecx,ebx
    0x29888bc: sar    ecx,1
    0x29888be: sub    r15d,ecx
    0x29888c1: add    r15d,eax
    0x29888c4: movsxd rsi,r15d
    0x29888c7: mov    rdi,r14
    0x29888ca: call   1e30780 <Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29888cf: mov    ebp,DWORD PTR [rax+0x4]
    0x29888d2: mov    eax,ebp
    0x29888d4: pop    rbx
    0x29888d5: pop    r12
    0x29888d7: pop    r14
    0x29888d9: pop    r15
    0x29888db: pop    rbp
    0x29888dc: ret
    */
    throw "TODO: reconstruct 0x2988850";
}
// XP2 pending 0x29886e0
int & c6::diplomacy::DiplomaticRelations::EditSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x29886e0: push   r15
    0x29886e2: push   r14
    0x29886e4: push   r12
    0x29886e6: push   rbx
    0x29886e7: push   rax
    0x29886e8: mov    r14,rcx
    0x29886eb: mov    r15d,edx
    0x29886ee: mov    ebx,esi
    0x29886f0: mov    r12d,DWORD PTR [rdi+0xc0]
    0x29886f7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29886fc: mov    rdi,rax
    0x29886ff: mov    esi,ebx
    0x2988701: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988706: test   al,al
    0x2988708: je     2988741
    0x298870a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298870f: mov    rdi,rax
    0x2988712: mov    esi,r15d
    0x2988715: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x298871a: test   al,al
    0x298871c: je     2988741
    0x298871e: lea    eax,[r12-0x1]
    0x2988723: imul   eax,r12d
    0x2988727: sar    eax,1
    0x2988729: cmp    ebx,r15d
    0x298872c: jge    298875b
    0x298872e: lea    ecx,[r15+0x1]
    0x2988732: imul   ecx,r15d
    0x2988736: sar    ecx,1
    0x2988738: sub    ebx,ecx
    0x298873a: add    ebx,eax
    0x298873c: movsxd rsi,ebx
    0x298873f: jmp    2988743
    0x2988741: xor    esi,esi
    0x2988743: mov    rdi,r14
    0x2988746: call   1e4e9e0 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x298874b: add    rax,0x4
    0x298874f: add    rsp,0x8
    0x2988753: pop    rbx
    0x2988754: pop    r12
    0x2988756: pop    r14
    0x2988758: pop    r15
    0x298875a: ret
    0x298875b: lea    ecx,[rbx+0x1]
    0x298875e: imul   ecx,ebx
    0x2988761: sar    ecx,1
    0x2988763: sub    r15d,ecx
    0x2988766: add    r15d,eax
    0x2988769: movsxd rsi,r15d
    0x298876c: jmp    2988743
    */
    throw "TODO: reconstruct 0x29886e0";
}
// XP2 pending 0x2988110
GameCore::Game::DiplomaticRelationship<bool> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x2988110: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988116: lea    edi,[rax-0x1]
    0x2988119: imul   edi,eax
    0x298811c: sar    edi,1
    0x298811e: cmp    esi,edx
    0x2988120: mov    eax,esi
    0x2988122: cmovl  eax,edx
    0x2988125: cmovle edx,esi
    0x2988128: lea    esi,[rax+0x1]
    0x298812b: imul   esi,eax
    0x298812e: sar    esi,1
    0x2988130: sub    edx,esi
    0x2988132: add    edx,edi
    0x2988134: movsxd rsi,edx
    0x2988137: mov    rdi,rcx
    0x298813a: jmp    1e39ea0 <Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2988110";
}
// XP2 pending 0x2988350
GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x2988350: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988356: lea    edi,[rax-0x1]
    0x2988359: imul   edi,eax
    0x298835c: sar    edi,1
    0x298835e: cmp    esi,edx
    0x2988360: mov    eax,esi
    0x2988362: cmovl  eax,edx
    0x2988365: cmovle edx,esi
    0x2988368: lea    esi,[rax+0x1]
    0x298836b: imul   esi,eax
    0x298836e: sar    esi,1
    0x2988370: sub    edx,esi
    0x2988372: add    edx,edi
    0x2988374: movsxd rsi,edx
    0x2988377: mov    rdi,rcx
    0x298837a: jmp    1e9f8f0 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2988350";
}
// XP2 pending 0x2988500
GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x2988500: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988506: lea    edi,[rax-0x1]
    0x2988509: imul   edi,eax
    0x298850c: sar    edi,1
    0x298850e: cmp    esi,edx
    0x2988510: mov    eax,esi
    0x2988512: cmovl  eax,edx
    0x2988515: cmovle edx,esi
    0x2988518: lea    esi,[rax+0x1]
    0x298851b: imul   esi,eax
    0x298851e: sar    esi,1
    0x2988520: sub    edx,esi
    0x2988522: add    edx,edi
    0x2988524: movsxd rsi,edx
    0x2988527: mov    rdi,rcx
    0x298852a: jmp    1f8fa10 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2988500";
}
// XP2 pending 0x2988570
GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x2988570: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988576: lea    edi,[rax-0x1]
    0x2988579: imul   edi,eax
    0x298857c: sar    edi,1
    0x298857e: cmp    esi,edx
    0x2988580: mov    eax,esi
    0x2988582: cmovl  eax,edx
    0x2988585: cmovle edx,esi
    0x2988588: lea    esi,[rax+0x1]
    0x298858b: imul   esi,eax
    0x298858e: sar    esi,1
    0x2988590: sub    edx,esi
    0x2988592: add    edx,edi
    0x2988594: movsxd rsi,edx
    0x2988597: mov    rdi,rcx
    0x298859a: jmp    1e4e9e0 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2988570";
}
// XP2 pending 0x29885a0
GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x29885a0: mov    eax,DWORD PTR [rdi+0xc0]
    0x29885a6: lea    edi,[rax-0x1]
    0x29885a9: imul   edi,eax
    0x29885ac: sar    edi,1
    0x29885ae: cmp    esi,edx
    0x29885b0: mov    eax,esi
    0x29885b2: cmovl  eax,edx
    0x29885b5: cmovle edx,esi
    0x29885b8: lea    esi,[rax+0x1]
    0x29885bb: imul   esi,eax
    0x29885be: sar    esi,1
    0x29885c0: sub    edx,esi
    0x29885c2: add    edx,edi
    0x29885c4: movsxd rsi,edx
    0x29885c7: mov    rdi,rcx
    0x29885ca: jmp    1e00320 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x29885a0";
}
// XP2 pending 0x29887e0
GameCore::Game::DiplomaticRelationship<int> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) {
    /* XP2 assembly
    0x29887e0: mov    eax,DWORD PTR [rdi+0xc0]
    0x29887e6: lea    edi,[rax-0x1]
    0x29887e9: imul   edi,eax
    0x29887ec: sar    edi,1
    0x29887ee: cmp    esi,edx
    0x29887f0: mov    eax,esi
    0x29887f2: cmovl  eax,edx
    0x29887f5: cmovle edx,esi
    0x29887f8: lea    esi,[rax+0x1]
    0x29887fb: imul   esi,eax
    0x29887fe: sar    esi,1
    0x2988800: sub    edx,esi
    0x2988802: add    edx,edi
    0x2988804: movsxd rsi,edx
    0x2988807: mov    rdi,rcx
    0x298880a: jmp    1e83310 <Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x29887e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Diplomacy::Instance
// XP2 pending 0x2be2b60
c6::diplomacy::DiplomacyRules::~DiplomacyRules() {
    /* XP2 assembly
    0x2be2b60: push   rbx
    0x2be2b61: mov    rbx,rdi
    0x2be2b64: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be2b69: mov    rdi,rbx
    0x2be2b6c: pop    rbx
    0x2be2b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2be2b60";
}
// XP2 pending 0x2be2680
bool c6::diplomacy::DiplomacyRules::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be2680: mov    al,0x1
    0x2be2682: cmp    esi,0xfc731e25
    0x2be2688: je     2be268e
    0x2be268a: test   esi,esi
    0x2be268c: jne    2be268f
    0x2be268e: ret
    0x2be268f: xor    eax,eax
    0x2be2691: ret
    */
    throw "TODO: reconstruct 0x2be2680";
}
// XP2 pending 0x2be26a0
bool c6::diplomacy::DiplomacyRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be26a0: cmp    esi,0xfc731e25
    0x2be26a6: sete   al
    0x2be26a9: ret
    */
    throw "TODO: reconstruct 0x2be26a0";
}
// XP2 pending 0x2be2b80
uint c6::diplomacy::DiplomacyRules::GetID() const {
    /* XP2 assembly
    0x2be2b80: mov    eax,0xfc731e25
    0x2be2b85: ret
    */
    throw "TODO: reconstruct 0x2be2b80";
}
// XP2 pending 0x2be2720
void c6::diplomacy::DiplomacyRules::Uninitialize() {
    /* XP2 assembly
    0x2be2720: mov    rdi,QWORD PTR [rip+0x1024041]        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be2727: test   rdi,rdi
    0x2be272a: je     2be2737
    0x2be272c: push   rax
    0x2be272d: mov    rax,QWORD PTR [rdi]
    0x2be2730: call   QWORD PTR [rax+0x8]
    0x2be2733: add    rsp,0x8
    0x2be2737: mov    QWORD PTR [rip+0x1024026],0x0        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be2742: ret
    */
    throw "TODO: reconstruct 0x2be2720";
}
// XP2 pending 0x2be26e0
void c6::diplomacy::DiplomacyRules::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be26e0: lea    rax,[rdi+0x8]
    0x2be26e4: mov    rdi,rsi
    0x2be26e7: mov    rsi,rax
    0x2be26ea: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2be26e0";
}
// XP2 pending 0x2be26f0
void c6::diplomacy::DiplomacyRules::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be26f0: ret
    */
    throw "TODO: reconstruct 0x2be26f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBlockEntryUnitType
// XP2 pending 0x24374f0
c6::diplomacy::AdjustBlockEntryUnitType::~AdjustBlockEntryUnitType() {
    /* XP2 assembly
    0x24374f0: push   rbx
    0x24374f1: mov    rbx,rdi
    0x24374f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24374f9: mov    rdi,rbx
    0x24374fc: pop    rbx
    0x24374fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24374f0";
}
// XP2 pending 0x25e7480
c6::diplomacy::AdjustBlockEntryUnitType::AdjustBlockEntryUnitType() {
    /* XP2 assembly
    0x25e7480: push   rbx
    0x25e7481: mov    rbx,rdi
    0x25e7484: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e7489: mov    rax,QWORD PTR [rip+0x1528418]        # 3b0f8a8 <vtable for GameEffects::Effects::AdjustBlockEntryUnitType+0xb73c0>
    0x25e7490: add    rax,0x10
    0x25e7494: mov    QWORD PTR [rbx],rax
    0x25e7497: pop    rbx
    0x25e7498: ret
    */
    throw "TODO: reconstruct 0x25e7480";
}
// XP2 pending 0x23ce080
const char * c6::diplomacy::AdjustBlockEntryUnitType::GetTypeName() {
    /* XP2 assembly
    0x23ce080: lea    rax,[rip+0xa4480a]        # 2e12891 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xde1>
    0x23ce087: ret
    */
    throw "TODO: reconstruct 0x23ce080";
}
// XP2 pending 0x23ce090
void c6::diplomacy::AdjustBlockEntryUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce090: push   rax
    0x23ce091: lea    rsi,[rip+0xb3b9e2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23ce098: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ce09d: lea    rsi,[rip+0xaca639]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23ce0a4: mov    rdi,rax
    0x23ce0a7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ce0ac: lea    rsi,[rip+0xacd266]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x23ce0b3: mov    rdi,rax
    0x23ce0b6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23ce0bb: mov    rdi,rax
    0x23ce0be: pop    rax
    0x23ce0bf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23ce090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceDecay
// XP2 pending 0x2437a80
c6::diplomacy::AdjustGrievanceDecay::~AdjustGrievanceDecay() {
    /* XP2 assembly
    0x2437a80: push   rbx
    0x2437a81: mov    rbx,rdi
    0x2437a84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a89: mov    rdi,rbx
    0x2437a8c: pop    rbx
    0x2437a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437a80";
}
// XP2 pending 0x25f5dd0
c6::diplomacy::AdjustGrievanceDecay::AdjustGrievanceDecay() {
    /* XP2 assembly
    0x25f5dd0: push   rbx
    0x25f5dd1: mov    rbx,rdi
    0x25f5dd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f5dd9: mov    rax,QWORD PTR [rip+0x1519780]        # 3b0f560 <vtable for GameEffects::Effects::AdjustGrievanceDecay+0xb55b8>
    0x25f5de0: add    rax,0x10
    0x25f5de4: mov    QWORD PTR [rbx],rax
    0x25f5de7: pop    rbx
    0x25f5de8: ret
    */
    throw "TODO: reconstruct 0x25f5dd0";
}
// XP2 pending 0x23d14d0
const char * c6::diplomacy::AdjustGrievanceDecay::GetTypeName() {
    /* XP2 assembly
    0x23d14d0: lea    rax,[rip+0xad1712]        # 2ea2be9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4b9>
    0x23d14d7: ret
    */
    throw "TODO: reconstruct 0x23d14d0";
}
// XP2 pending 0x23d14e0
void c6::diplomacy::AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d14e0: push   rax
    0x23d14e1: lea    rsi,[rip+0xac76ce]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d14e8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d14ed: lea    rsi,[rip+0xbaeff8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d14f4: mov    rdi,rax
    0x23d14f7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d14fc: mov    rdi,rax
    0x23d14ff: pop    rax
    0x23d1500: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23d14e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceGeneration
// XP2 pending 0x2437aa0
c6::diplomacy::AdjustGrievanceGeneration::~AdjustGrievanceGeneration() {
    /* XP2 assembly
    0x2437aa0: push   rbx
    0x2437aa1: mov    rbx,rdi
    0x2437aa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437aa9: mov    rdi,rbx
    0x2437aac: pop    rbx
    0x2437aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437aa0";
}
// XP2 pending 0x25f6330
c6::diplomacy::AdjustGrievanceGeneration::AdjustGrievanceGeneration() {
    /* XP2 assembly
    0x25f6330: push   rbx
    0x25f6331: mov    rbx,rdi
    0x25f6334: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f6339: mov    rax,QWORD PTR [rip+0x151cad8]        # 3b12e18 <vtable for GameEffects::Effects::AdjustGrievanceGeneration+0xb8dd0>
    0x25f6340: add    rax,0x10
    0x25f6344: mov    QWORD PTR [rbx],rax
    0x25f6347: pop    rbx
    0x25f6348: ret
    */
    throw "TODO: reconstruct 0x25f6330";
}
// XP2 pending 0x23d15e0
const char * c6::diplomacy::AdjustGrievanceGeneration::GetTypeName() {
    /* XP2 assembly
    0x23d15e0: lea    rax,[rip+0xa41409]        # 2e129f0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf40>
    0x23d15e7: ret
    */
    throw "TODO: reconstruct 0x23d15e0";
}
// XP2 pending 0x23d15f0
void c6::diplomacy::AdjustGrievanceGeneration::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d15f0: push   rax
    0x23d15f1: lea    rsi,[rip+0xac75be]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d15f8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d15fd: lea    rsi,[rip+0xbaeee8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d1604: mov    rdi,rax
    0x23d1607: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d160c: mov    rdi,rax
    0x23d160f: pop    rax
    0x23d1610: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23d15f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier
// XP2 pending 0x2435f10
c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::~AdjustPlayerAlliancePointsForCommonEnemyModifier() {
    /* XP2 assembly
    0x2435f10: push   rbx
    0x2435f11: mov    rbx,rdi
    0x2435f14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f19: mov    rdi,rbx
    0x2435f1c: pop    rbx
    0x2435f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435f10";
}
// XP2 pending 0x2584a90
c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::AdjustPlayerAlliancePointsForCommonEnemyModifier() {
    /* XP2 assembly
    0x2584a90: push   rbx
    0x2584a91: mov    rbx,rdi
    0x2584a94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2584a99: mov    rax,QWORD PTR [rip+0x15828f0]        # 3b07390 <vtable for GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier+0xb55f8>
    0x2584aa0: add    rax,0x10
    0x2584aa4: mov    QWORD PTR [rbx],rax
    0x2584aa7: pop    rbx
    0x2584aa8: ret
    */
    throw "TODO: reconstruct 0x2584a90";
}
// XP2 pending 0x23a5700
const char * c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeName() {
    /* XP2 assembly
    0x23a5700: lea    rax,[rip+0xaf8cff]        # 2e9e406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8cd6>
    0x23a5707: ret
    */
    throw "TODO: reconstruct 0x23a5700";
}
// XP2 pending 0x23a5710
void c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5710: ret
    */
    throw "TODO: reconstruct 0x23a5710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForModifier
// XP2 pending 0x2435f30
c6::diplomacy::AdjustPlayerAlliancePointsForModifier::~AdjustPlayerAlliancePointsForModifier() {
    /* XP2 assembly
    0x2435f30: push   rbx
    0x2435f31: mov    rbx,rdi
    0x2435f34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f39: mov    rdi,rbx
    0x2435f3c: pop    rbx
    0x2435f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435f30";
}
// XP2 pending 0x2584ff0
c6::diplomacy::AdjustPlayerAlliancePointsForModifier::AdjustPlayerAlliancePointsForModifier() {
    /* XP2 assembly
    0x2584ff0: push   rbx
    0x2584ff1: mov    rbx,rdi
    0x2584ff4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2584ff9: mov    rax,QWORD PTR [rip+0x158bf60]        # 3b10f60 <vtable for GameEffects::Effects::AdjustPlayerAlliancePointsForModifier+0xbf128>
    0x2585000: add    rax,0x10
    0x2585004: mov    QWORD PTR [rbx],rax
    0x2585007: pop    rbx
    0x2585008: ret
    */
    throw "TODO: reconstruct 0x2584ff0";
}
// XP2 pending 0x23a57e0
const char * c6::diplomacy::AdjustPlayerAlliancePointsForModifier::GetTypeName() {
    /* XP2 assembly
    0x23a57e0: lea    rax,[rip+0xaf8c57]        # 2e9e43e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d0e>
    0x23a57e7: ret
    */
    throw "TODO: reconstruct 0x23a57e0";
}
// XP2 pending 0x23a57f0
void c6::diplomacy::AdjustPlayerAlliancePointsForModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a57f0: ret
    */
    throw "TODO: reconstruct 0x23a57f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier
// XP2 pending 0x2435f50
c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::~AdjustPlayerAlliancePointsForTradeModifier() {
    /* XP2 assembly
    0x2435f50: push   rbx
    0x2435f51: mov    rbx,rdi
    0x2435f54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f59: mov    rdi,rbx
    0x2435f5c: pop    rbx
    0x2435f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435f50";
}
// XP2 pending 0x2585550
c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::AdjustPlayerAlliancePointsForTradeModifier() {
    /* XP2 assembly
    0x2585550: push   rbx
    0x2585551: mov    rbx,rdi
    0x2585554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2585559: mov    rax,QWORD PTR [rip+0x158a7e0]        # 3b0fd40 <vtable for GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier+0xbde68>
    0x2585560: add    rax,0x10
    0x2585564: mov    QWORD PTR [rbx],rax
    0x2585567: pop    rbx
    0x2585568: ret
    */
    throw "TODO: reconstruct 0x2585550";
}
// XP2 pending 0x23a58c0
const char * c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::GetTypeName() {
    /* XP2 assembly
    0x23a58c0: lea    rax,[rip+0xaf8ba2]        # 2e9e469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d39>
    0x23a58c7: ret
    */
    throw "TODO: reconstruct 0x23a58c0";
}
// XP2 pending 0x23a58d0
void c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a58d0: ret
    */
    throw "TODO: reconstruct 0x23a58d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount
// XP2 pending 0x2431f80
c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::~AdjustPlayerAlliedWarWarmongerDiscount() {
    /* XP2 assembly
    0x2431f80: push   rbx
    0x2431f81: mov    rbx,rdi
    0x2431f84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f89: mov    rdi,rbx
    0x2431f8c: pop    rbx
    0x2431f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431f80";
}
// XP2 pending 0x24926a0
c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::AdjustPlayerAlliedWarWarmongerDiscount() {
    /* XP2 assembly
    0x24926a0: push   rbx
    0x24926a1: mov    rbx,rdi
    0x24926a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24926a9: mov    rax,QWORD PTR [rip+0x1679e80]        # 3b0c530 <vtable for GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount+0xcdf18>
    0x24926b0: add    rax,0x10
    0x24926b4: mov    QWORD PTR [rbx],rax
    0x24926b7: pop    rbx
    0x24926b8: ret
    */
    throw "TODO: reconstruct 0x24926a0";
}
// XP2 pending 0x234dfc0
const char * c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() {
    /* XP2 assembly
    0x234dfc0: lea    rax,[rip+0xb49e95]        # 2e97e5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x272c>
    0x234dfc7: ret
    */
    throw "TODO: reconstruct 0x234dfc0";
}
// XP2 pending 0x234dfd0
void c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234dfd0: ret
    */
    throw "TODO: reconstruct 0x234dfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEnforceBorders
// XP2 pending 0x2432040
c6::diplomacy::AdjustPlayerEnforceBorders::~AdjustPlayerEnforceBorders() {
    /* XP2 assembly
    0x2432040: push   rbx
    0x2432041: mov    rbx,rdi
    0x2432044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432049: mov    rdi,rbx
    0x243204c: pop    rbx
    0x243204d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432040";
}
// XP2 pending 0x24946e0
c6::diplomacy::AdjustPlayerEnforceBorders::AdjustPlayerEnforceBorders() {
    /* XP2 assembly
    0x24946e0: push   rbx
    0x24946e1: mov    rbx,rdi
    0x24946e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24946e9: mov    rax,QWORD PTR [rip+0x1677338]        # 3b0ba28 <vtable for GameEffects::Effects::AdjustPlayerEnforceBorders+0xcd050>
    0x24946f0: add    rax,0x10
    0x24946f4: mov    QWORD PTR [rbx],rax
    0x24946f7: pop    rbx
    0x24946f8: ret
    */
    throw "TODO: reconstruct 0x24946e0";
}
// XP2 pending 0x234e5b0
const char * c6::diplomacy::AdjustPlayerEnforceBorders::GetTypeName() {
    /* XP2 assembly
    0x234e5b0: lea    rax,[rip+0xb49980]        # 2e97f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2807>
    0x234e5b7: ret
    */
    throw "TODO: reconstruct 0x234e5b0";
}
// XP2 pending 0x234e5c0
void c6::diplomacy::AdjustPlayerEnforceBorders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e5c0: ret
    */
    throw "TODO: reconstruct 0x234e5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarExperience
// XP2 pending 0x2432190
c6::diplomacy::AdjustPlayerJointWarExperience::~AdjustPlayerJointWarExperience() {
    /* XP2 assembly
    0x2432190: push   rbx
    0x2432191: mov    rbx,rdi
    0x2432194: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432199: mov    rdi,rbx
    0x243219c: pop    rbx
    0x243219d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432190";
}
// XP2 pending 0x2497820
c6::diplomacy::AdjustPlayerJointWarExperience::AdjustPlayerJointWarExperience() {
    /* XP2 assembly
    0x2497820: push   rbx
    0x2497821: mov    rbx,rdi
    0x2497824: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2497829: mov    rax,QWORD PTR [rip+0x168a0c0]        # 3b218f0 <vtable for GameEffects::Effects::AdjustPlayerJointWarExperience+0xe2978>
    0x2497830: add    rax,0x10
    0x2497834: mov    QWORD PTR [rbx],rax
    0x2497837: pop    rbx
    0x2497838: ret
    */
    throw "TODO: reconstruct 0x2497820";
}
// XP2 pending 0x234f180
const char * c6::diplomacy::AdjustPlayerJointWarExperience::GetTypeName() {
    /* XP2 assembly
    0x234f180: lea    rax,[rip+0xb48f48]        # 2e980cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x299f>
    0x234f187: ret
    */
    throw "TODO: reconstruct 0x234f180";
}
// XP2 pending 0x234f190
void c6::diplomacy::AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f190: ret
    */
    throw "TODO: reconstruct 0x234f190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarPlunder
// XP2 pending 0x24321b0
c6::diplomacy::AdjustPlayerJointWarPlunder::~AdjustPlayerJointWarPlunder() {
    /* XP2 assembly
    0x24321b0: push   rbx
    0x24321b1: mov    rbx,rdi
    0x24321b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24321b9: mov    rdi,rbx
    0x24321bc: pop    rbx
    0x24321bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24321b0";
}
// XP2 pending 0x2497d80
c6::diplomacy::AdjustPlayerJointWarPlunder::AdjustPlayerJointWarPlunder() {
    /* XP2 assembly
    0x2497d80: push   rbx
    0x2497d81: mov    rbx,rdi
    0x2497d84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2497d89: mov    rax,QWORD PTR [rip+0x16772d0]        # 3b0f060 <vtable for GameEffects::Effects::AdjustPlayerJointWarPlunder+0xd0048>
    0x2497d90: add    rax,0x10
    0x2497d94: mov    QWORD PTR [rbx],rax
    0x2497d97: pop    rbx
    0x2497d98: ret
    */
    throw "TODO: reconstruct 0x2497d80";
}
// XP2 pending 0x234f260
const char * c6::diplomacy::AdjustPlayerJointWarPlunder::GetTypeName() {
    /* XP2 assembly
    0x234f260: lea    rax,[rip+0xb48e91]        # 2e980f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29c8>
    0x234f267: ret
    */
    throw "TODO: reconstruct 0x234f260";
}
// XP2 pending 0x234f270
void c6::diplomacy::AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f270: ret
    */
    throw "TODO: reconstruct 0x234f270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerMaxWarmongerPercent
// XP2 pending 0x24321f0
c6::diplomacy::AdjustPlayerMaxWarmongerPercent::~AdjustPlayerMaxWarmongerPercent() {
    /* XP2 assembly
    0x24321f0: push   rbx
    0x24321f1: mov    rbx,rdi
    0x24321f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24321f9: mov    rdi,rbx
    0x24321fc: pop    rbx
    0x24321fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24321f0";
}
// XP2 pending 0x2498840
c6::diplomacy::AdjustPlayerMaxWarmongerPercent::AdjustPlayerMaxWarmongerPercent() {
    /* XP2 assembly
    0x2498840: push   rbx
    0x2498841: mov    rbx,rdi
    0x2498844: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2498849: mov    rax,QWORD PTR [rip+0x1688f38]        # 3b21788 <vtable for GameEffects::Effects::AdjustPlayerMaxWarmongerPercent+0xe2630>
    0x2498850: add    rax,0x10
    0x2498854: mov    QWORD PTR [rbx],rax
    0x2498857: pop    rbx
    0x2498858: ret
    */
    throw "TODO: reconstruct 0x2498840";
}
// XP2 pending 0x234f420
const char * c6::diplomacy::AdjustPlayerMaxWarmongerPercent::GetTypeName() {
    /* XP2 assembly
    0x234f420: lea    rax,[rip+0xb48d22]        # 2e98149 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a19>
    0x234f427: ret
    */
    throw "TODO: reconstruct 0x234f420";
}
// XP2 pending 0x234f430
void c6::diplomacy::AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f430: ret
    */
    throw "TODO: reconstruct 0x234f430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance
// XP2 pending 0x2432250
c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::~AdjustPlayerOtherGovernmentIntolerance() {
    /* XP2 assembly
    0x2432250: push   rbx
    0x2432251: mov    rbx,rdi
    0x2432254: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432259: mov    rdi,rbx
    0x243225c: pop    rbx
    0x243225d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432250";
}
// XP2 pending 0x2499860
c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::AdjustPlayerOtherGovernmentIntolerance() {
    /* XP2 assembly
    0x2499860: push   rbx
    0x2499861: mov    rbx,rdi
    0x2499864: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499869: mov    rax,QWORD PTR [rip+0x167c220]        # 3b15a90 <vtable for GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance+0xd6758>
    0x2499870: add    rax,0x10
    0x2499874: mov    QWORD PTR [rbx],rax
    0x2499877: pop    rbx
    0x2499878: ret
    */
    throw "TODO: reconstruct 0x2499860";
}
// XP2 pending 0x234f670
const char * c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::GetTypeName() {
    /* XP2 assembly
    0x234f670: lea    rax,[rip+0xb48b41]        # 2e981b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a88>
    0x234f677: ret
    */
    throw "TODO: reconstruct 0x234f670";
}
// XP2 pending 0x234f680
void c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f680: ret
    */
    throw "TODO: reconstruct 0x234f680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerWarmongerMultiplier
// XP2 pending 0x24363b0
c6::diplomacy::AdjustPlayerWarmongerMultiplier::~AdjustPlayerWarmongerMultiplier() {
    /* XP2 assembly
    0x24363b0: push   rbx
    0x24363b1: mov    rbx,rdi
    0x24363b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24363b9: mov    rdi,rbx
    0x24363bc: pop    rbx
    0x24363bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24363b0";
}
// XP2 pending 0x23a83c0
const char * c6::diplomacy::AdjustPlayerWarmongerMultiplier::GetTypeName() {
    /* XP2 assembly
    0x23a83c0: lea    rax,[rip+0xaf693c]        # 2e9ed03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95d3>
    0x23a83c7: ret
    */
    throw "TODO: reconstruct 0x23a83c0";
}
// XP2 pending 0x23a83d0
void c6::diplomacy::AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a83d0: ret
    */
    throw "TODO: reconstruct 0x23a83d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWarWeariness
// XP2 pending 0x2433880
c6::diplomacy::AdjustWarWeariness::~AdjustWarWeariness() {
    /* XP2 assembly
    0x2433880: push   rbx
    0x2433881: mov    rbx,rdi
    0x2433884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433889: mov    rdi,rbx
    0x243388c: pop    rbx
    0x243388d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433880";
}
// XP2 pending 0x24ccba0
c6::diplomacy::AdjustWarWeariness::AdjustWarWeariness() {
    /* XP2 assembly
    0x24ccba0: push   rbx
    0x24ccba1: mov    rbx,rdi
    0x24ccba4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ccba9: mov    rax,QWORD PTR [rip+0x1645a60]        # 3b12610 <vtable for GameEffects::Effects::AdjustWarWeariness+0xcd568>
    0x24ccbb0: add    rax,0x10
    0x24ccbb4: mov    QWORD PTR [rbx],rax
    0x24ccbb7: pop    rbx
    0x24ccbb8: ret
    */
    throw "TODO: reconstruct 0x24ccba0";
}
// XP2 pending 0x235c440
const char * c6::diplomacy::AdjustWarWeariness::GetTypeName() {
    /* XP2 assembly
    0x235c440: lea    rax,[rip+0xab7163]        # 2e135aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1afa>
    0x235c447: ret
    */
    throw "TODO: reconstruct 0x235c440";
}
// XP2 pending 0x235c450
void c6::diplomacy::AdjustWarWeariness::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c450: ret
    */
    throw "TODO: reconstruct 0x235c450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerCultureSharingWithAlly
// XP2 pending 0x2436700
c6::diplomacy::AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly() {
    /* XP2 assembly
    0x2436700: push   rbx
    0x2436701: mov    rbx,rdi
    0x2436704: mov    rax,QWORD PTR [rip+0x16d8dfd]        # 3b0f508 <vtable for GameEffects::Effects::AlliancePlayerCultureSharingWithAlly+0xbb330>
    0x243670b: add    rax,0x10
    0x243670f: mov    QWORD PTR [rbx],rax
    0x2436712: lea    rdi,[rbx+0x8]
    0x2436716: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243671b: mov    rdi,rbx
    0x243671e: pop    rbx
    0x243671f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436700";
}
// XP2 pending 0x2436730
c6::diplomacy::AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly() {
    /* XP2 assembly
    0x2436730: push   rbx
    0x2436731: mov    rbx,rdi
    0x2436734: call   1f40f40 <GameEffects::Effects::AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly()@plt>
    0x2436739: mov    rdi,rbx
    0x243673c: pop    rbx
    0x243673d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436730";
}
// XP2 pending 0x2597e90
c6::diplomacy::AlliancePlayerCultureSharingWithAlly::AlliancePlayerCultureSharingWithAlly() {
    /* XP2 assembly
    0x2597e90: push   rbx
    0x2597e91: mov    rbx,rdi
    0x2597e94: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2597e99: mov    rax,QWORD PTR [rip+0x1577668]        # 3b0f508 <vtable for GameEffects::Effects::AlliancePlayerCultureSharingWithAlly+0xbb330>
    0x2597ea0: add    rax,0x10
    0x2597ea4: mov    QWORD PTR [rbx],rax
    0x2597ea7: xorps  xmm0,xmm0
    0x2597eaa: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2597eae: pop    rbx
    0x2597eaf: ret
    */
    throw "TODO: reconstruct 0x2597e90";
}
// XP2 pending 0x23aa1d0
const char * c6::diplomacy::AlliancePlayerCultureSharingWithAlly::GetTypeName() {
    /* XP2 assembly
    0x23aa1d0: lea    rax,[rip+0xaf4e20]        # 2e9eff7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98c7>
    0x23aa1d7: ret
    */
    throw "TODO: reconstruct 0x23aa1d0";
}
// XP2 pending 0x23aa1e0
void c6::diplomacy::AlliancePlayerCultureSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa1e0: ret
    */
    throw "TODO: reconstruct 0x23aa1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary
// XP2 pending 0x2436750
c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary() {
    /* XP2 assembly
    0x2436750: push   rbx
    0x2436751: mov    rbx,rdi
    0x2436754: mov    rax,QWORD PTR [rip+0x16d1955]        # 3b080b0 <vtable for GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary+0xb3e38>
    0x243675b: add    rax,0x10
    0x243675f: mov    QWORD PTR [rbx],rax
    0x2436762: lea    rdi,[rbx+0x8]
    0x2436766: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243676b: mov    rdi,rbx
    0x243676e: pop    rbx
    0x243676f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436750";
}
// XP2 pending 0x2436780
c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary() {
    /* XP2 assembly
    0x2436780: push   rbx
    0x2436781: mov    rbx,rdi
    0x2436784: call   1ed2840 <GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary()@plt>
    0x2436789: mov    rdi,rbx
    0x243678c: pop    rbx
    0x243678d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436780";
}
// XP2 pending 0x25983f0
c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::AlliancePlayerEnvoyPointsPerAllyTributary() {
    /* XP2 assembly
    0x25983f0: push   rbx
    0x25983f1: mov    rbx,rdi
    0x25983f4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x25983f9: mov    rax,QWORD PTR [rip+0x156fcb0]        # 3b080b0 <vtable for GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary+0xb3e38>
    0x2598400: add    rax,0x10
    0x2598404: mov    QWORD PTR [rbx],rax
    0x2598407: xorps  xmm0,xmm0
    0x259840a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259840e: pop    rbx
    0x259840f: ret
    */
    throw "TODO: reconstruct 0x25983f0";
}
// XP2 pending 0x23aa340
const char * c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeName() {
    /* XP2 assembly
    0x23aa340: lea    rax,[rip+0xa6927f]        # 2e135c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b16>
    0x23aa347: ret
    */
    throw "TODO: reconstruct 0x23aa340";
}
// XP2 pending 0x23aa350
void c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa350: ret
    */
    throw "TODO: reconstruct 0x23aa350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion
// XP2 pending 0x24368e0
c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion() {
    /* XP2 assembly
    0x24368e0: push   rbx
    0x24368e1: mov    rbx,rdi
    0x24368e4: mov    rax,QWORD PTR [rip+0x16d8955]        # 3b0f240 <vtable for GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion+0xbaca8>
    0x24368eb: add    rax,0x10
    0x24368ef: mov    QWORD PTR [rbx],rax
    0x24368f2: lea    rdi,[rbx+0x8]
    0x24368f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24368fb: mov    rdi,rbx
    0x24368fe: pop    rbx
    0x24368ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24368e0";
}
// XP2 pending 0x2436910
c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion() {
    /* XP2 assembly
    0x2436910: push   rbx
    0x2436911: mov    rbx,rdi
    0x2436914: call   1eff4e0 <GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion()@plt>
    0x2436919: mov    rdi,rbx
    0x243691c: pop    rbx
    0x243691d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436910";
}
// XP2 pending 0x2599ed0
c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::AlliancePlayerFaithIncomeFromAllyReligion() {
    /* XP2 assembly
    0x2599ed0: push   rbx
    0x2599ed1: mov    rbx,rdi
    0x2599ed4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599ed9: mov    rax,QWORD PTR [rip+0x1575360]        # 3b0f240 <vtable for GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion+0xbaca8>
    0x2599ee0: add    rax,0x10
    0x2599ee4: mov    QWORD PTR [rbx],rax
    0x2599ee7: xorps  xmm0,xmm0
    0x2599eea: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2599eee: pop    rbx
    0x2599eef: ret
    */
    throw "TODO: reconstruct 0x2599ed0";
}
// XP2 pending 0x23aaa80
const char * c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() {
    /* XP2 assembly
    0x23aaa80: lea    rax,[rip+0xa68c05]        # 2e1368c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bdc>
    0x23aaa87: ret
    */
    throw "TODO: reconstruct 0x23aaa80";
}
// XP2 pending 0x23aaa90
void c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aaa90: ret
    */
    throw "TODO: reconstruct 0x23aaa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerReligiousPressure
// XP2 pending 0x24367a0
c6::diplomacy::AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure() {
    /* XP2 assembly
    0x24367a0: push   rbx
    0x24367a1: mov    rbx,rdi
    0x24367a4: mov    rax,QWORD PTR [rip+0x16dd585]        # 3b13d30 <vtable for GameEffects::Effects::AlliancePlayerReligiousPressure+0xbfa18>
    0x24367ab: add    rax,0x10
    0x24367af: mov    QWORD PTR [rbx],rax
    0x24367b2: lea    rdi,[rbx+0x8]
    0x24367b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24367bb: mov    rdi,rbx
    0x24367be: pop    rbx
    0x24367bf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24367a0";
}
// XP2 pending 0x24367d0
c6::diplomacy::AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure() {
    /* XP2 assembly
    0x24367d0: push   rbx
    0x24367d1: mov    rbx,rdi
    0x24367d4: call   1f19ad0 <GameEffects::Effects::AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure()@plt>
    0x24367d9: mov    rdi,rbx
    0x24367dc: pop    rbx
    0x24367dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24367d0";
}
// XP2 pending 0x2598950
c6::diplomacy::AlliancePlayerReligiousPressure::AlliancePlayerReligiousPressure() {
    /* XP2 assembly
    0x2598950: push   rbx
    0x2598951: mov    rbx,rdi
    0x2598954: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2598959: mov    rax,QWORD PTR [rip+0x157b3d0]        # 3b13d30 <vtable for GameEffects::Effects::AlliancePlayerReligiousPressure+0xbfa18>
    0x2598960: add    rax,0x10
    0x2598964: mov    QWORD PTR [rbx],rax
    0x2598967: xorps  xmm0,xmm0
    0x259896a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259896e: pop    rbx
    0x259896f: ret
    */
    throw "TODO: reconstruct 0x2598950";
}
// XP2 pending 0x23aa4b0
const char * c6::diplomacy::AlliancePlayerReligiousPressure::GetTypeName() {
    /* XP2 assembly
    0x23aa4b0: lea    rax,[rip+0xaf4b60]        # 2e9f017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98e7>
    0x23aa4b7: ret
    */
    throw "TODO: reconstruct 0x23aa4b0";
}
// XP2 pending 0x23aa4c0
void c6::diplomacy::AlliancePlayerReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa4c0: ret
    */
    throw "TODO: reconstruct 0x23aa4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerResearchAgreement
// XP2 pending 0x24367f0
c6::diplomacy::AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement() {
    /* XP2 assembly
    0x24367f0: push   rbx
    0x24367f1: mov    rbx,rdi
    0x24367f4: mov    rax,QWORD PTR [rip+0x16e72cd]        # 3b1dac8 <vtable for GameEffects::Effects::AlliancePlayerResearchAgreement+0xc9710>
    0x24367fb: add    rax,0x10
    0x24367ff: mov    QWORD PTR [rbx],rax
    0x2436802: lea    rdi,[rbx+0x8]
    0x2436806: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243680b: mov    rdi,rbx
    0x243680e: pop    rbx
    0x243680f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24367f0";
}
// XP2 pending 0x2436820
c6::diplomacy::AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement() {
    /* XP2 assembly
    0x2436820: push   rbx
    0x2436821: mov    rbx,rdi
    0x2436824: call   1ec3960 <GameEffects::Effects::AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement()@plt>
    0x2436829: mov    rdi,rbx
    0x243682c: pop    rbx
    0x243682d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436820";
}
// XP2 pending 0x2598eb0
c6::diplomacy::AlliancePlayerResearchAgreement::AlliancePlayerResearchAgreement() {
    /* XP2 assembly
    0x2598eb0: push   rbx
    0x2598eb1: mov    rbx,rdi
    0x2598eb4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2598eb9: mov    rax,QWORD PTR [rip+0x1584c08]        # 3b1dac8 <vtable for GameEffects::Effects::AlliancePlayerResearchAgreement+0xc9710>
    0x2598ec0: add    rax,0x10
    0x2598ec4: mov    QWORD PTR [rbx],rax
    0x2598ec7: xorps  xmm0,xmm0
    0x2598eca: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2598ece: pop    rbx
    0x2598ecf: ret
    */
    throw "TODO: reconstruct 0x2598eb0";
}
// XP2 pending 0x23aa620
const char * c6::diplomacy::AlliancePlayerResearchAgreement::GetTypeName() {
    /* XP2 assembly
    0x23aa620: lea    rax,[rip+0xa69002]        # 2e13629 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b79>
    0x23aa627: ret
    */
    throw "TODO: reconstruct 0x23aa620";
}
// XP2 pending 0x23aa630
void c6::diplomacy::AlliancePlayerResearchAgreement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa630: ret
    */
    throw "TODO: reconstruct 0x23aa630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerScienceForAllyTechs
// XP2 pending 0x2436840
c6::diplomacy::AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs() {
    /* XP2 assembly
    0x2436840: push   rbx
    0x2436841: mov    rbx,rdi
    0x2436844: mov    rax,QWORD PTR [rip+0x16e5a2d]        # 3b1c278 <vtable for GameEffects::Effects::AlliancePlayerScienceForAllyTechs+0xc7e20>
    0x243684b: add    rax,0x10
    0x243684f: mov    QWORD PTR [rbx],rax
    0x2436852: lea    rdi,[rbx+0x8]
    0x2436856: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243685b: mov    rdi,rbx
    0x243685e: pop    rbx
    0x243685f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436840";
}
// XP2 pending 0x2436870
c6::diplomacy::AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs() {
    /* XP2 assembly
    0x2436870: push   rbx
    0x2436871: mov    rbx,rdi
    0x2436874: call   1ef8a60 <GameEffects::Effects::AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs()@plt>
    0x2436879: mov    rdi,rbx
    0x243687c: pop    rbx
    0x243687d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436870";
}
// XP2 pending 0x2599410
c6::diplomacy::AlliancePlayerScienceForAllyTechs::AlliancePlayerScienceForAllyTechs() {
    /* XP2 assembly
    0x2599410: push   rbx
    0x2599411: mov    rbx,rdi
    0x2599414: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599419: mov    rax,QWORD PTR [rip+0x1582e58]        # 3b1c278 <vtable for GameEffects::Effects::AlliancePlayerScienceForAllyTechs+0xc7e20>
    0x2599420: add    rax,0x10
    0x2599424: mov    QWORD PTR [rbx],rax
    0x2599427: xorps  xmm0,xmm0
    0x259942a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259942e: pop    rbx
    0x259942f: ret
    */
    throw "TODO: reconstruct 0x2599410";
}
// XP2 pending 0x23aa7a0
const char * c6::diplomacy::AlliancePlayerScienceForAllyTechs::GetTypeName() {
    /* XP2 assembly
    0x23aa7a0: lea    rax,[rip+0xa68ea5]        # 2e1364c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b9c>
    0x23aa7a7: ret
    */
    throw "TODO: reconstruct 0x23aa7a0";
}
// XP2 pending 0x23aa7b0
void c6::diplomacy::AlliancePlayerScienceForAllyTechs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa7b0: ret
    */
    throw "TODO: reconstruct 0x23aa7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerTourismSharingWithAlly
// XP2 pending 0x2436890
c6::diplomacy::AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly() {
    /* XP2 assembly
    0x2436890: push   rbx
    0x2436891: mov    rbx,rdi
    0x2436894: mov    rax,QWORD PTR [rip+0x16e38e5]        # 3b1a180 <vtable for GameEffects::Effects::AlliancePlayerTourismSharingWithAlly+0xc5c88>
    0x243689b: add    rax,0x10
    0x243689f: mov    QWORD PTR [rbx],rax
    0x24368a2: lea    rdi,[rbx+0x8]
    0x24368a6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24368ab: mov    rdi,rbx
    0x24368ae: pop    rbx
    0x24368af: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436890";
}
// XP2 pending 0x24368c0
c6::diplomacy::AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly() {
    /* XP2 assembly
    0x24368c0: push   rbx
    0x24368c1: mov    rbx,rdi
    0x24368c4: call   1e4b2f0 <GameEffects::Effects::AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly()@plt>
    0x24368c9: mov    rdi,rbx
    0x24368cc: pop    rbx
    0x24368cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24368c0";
}
// XP2 pending 0x2599970
c6::diplomacy::AlliancePlayerTourismSharingWithAlly::AlliancePlayerTourismSharingWithAlly() {
    /* XP2 assembly
    0x2599970: push   rbx
    0x2599971: mov    rbx,rdi
    0x2599974: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599979: mov    rax,QWORD PTR [rip+0x1580800]        # 3b1a180 <vtable for GameEffects::Effects::AlliancePlayerTourismSharingWithAlly+0xc5c88>
    0x2599980: add    rax,0x10
    0x2599984: mov    QWORD PTR [rbx],rax
    0x2599987: xorps  xmm0,xmm0
    0x259998a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259998e: pop    rbx
    0x259998f: ret
    */
    throw "TODO: reconstruct 0x2599970";
}
// XP2 pending 0x23aa910
const char * c6::diplomacy::AlliancePlayerTourismSharingWithAlly::GetTypeName() {
    /* XP2 assembly
    0x23aa910: lea    rax,[rip+0xa68d55]        # 2e1366c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bbc>
    0x23aa917: ret
    */
    throw "TODO: reconstruct 0x23aa910";
}
// XP2 pending 0x23aa920
void c6::diplomacy::AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa920: ret
    */
    throw "TODO: reconstruct 0x23aa920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DisableGrievanceDecay
// XP2 pending 0x2438ae0
c6::diplomacy::DisableGrievanceDecay::~DisableGrievanceDecay() {
    /* XP2 assembly
    0x2438ae0: push   rbx
    0x2438ae1: mov    rbx,rdi
    0x2438ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438ae9: mov    rdi,rbx
    0x2438aec: pop    rbx
    0x2438aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438ae0";
}
// XP2 pending 0x261d500
c6::diplomacy::DisableGrievanceDecay::DisableGrievanceDecay() {
    /* XP2 assembly
    0x261d500: push   rbx
    0x261d501: mov    rbx,rdi
    0x261d504: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261d509: mov    rax,QWORD PTR [rip+0x14f0ca8]        # 3b0e1b8 <vtable for GameEffects::Effects::DisableGrievanceDecay+0xaf800>
    0x261d510: add    rax,0x10
    0x261d514: mov    QWORD PTR [rbx],rax
    0x261d517: pop    rbx
    0x261d518: ret
    */
    throw "TODO: reconstruct 0x261d500";
}
// XP2 pending 0x23dc710
const char * c6::diplomacy::DisableGrievanceDecay::GetTypeName() {
    /* XP2 assembly
    0x23dc710: lea    rax,[rip+0xa3706f]        # 2e13786 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cd6>
    0x23dc717: ret
    */
    throw "TODO: reconstruct 0x23dc710";
}
// XP2 pending 0x23dc720
void c6::diplomacy::DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc720: push   rax
    0x23dc721: lea    rsi,[rip+0xa2e835]        # 2e0af5d <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1bd>
    0x23dc728: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dc72d: lea    rsi,[rip+0xabb8af]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23dc734: mov    rdi,rax
    0x23dc737: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dc73c: mov    rdi,rax
    0x23dc73f: pop    rax
    0x23dc740: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23dc720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromDelegations
// XP2 pending 0x2438c00
c6::diplomacy::PlayerAdjustFavorFromDelegations::~PlayerAdjustFavorFromDelegations() {
    /* XP2 assembly
    0x2438c00: push   rbx
    0x2438c01: mov    rbx,rdi
    0x2438c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c09: mov    rdi,rbx
    0x2438c0c: pop    rbx
    0x2438c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438c00";
}
// XP2 pending 0x26206c0
c6::diplomacy::PlayerAdjustFavorFromDelegations::PlayerAdjustFavorFromDelegations() {
    /* XP2 assembly
    0x26206c0: push   rbx
    0x26206c1: mov    rbx,rdi
    0x26206c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26206c9: mov    rax,QWORD PTR [rip+0x14eee20]        # 3b0f4f0 <vtable for GameEffects::Effects::PlayerAdjustFavorFromDelegations+0xb05a8>
    0x26206d0: add    rax,0x10
    0x26206d4: mov    QWORD PTR [rbx],rax
    0x26206d7: pop    rbx
    0x26206d8: ret
    */
    throw "TODO: reconstruct 0x26206c0";
}
// XP2 pending 0x23dd4e0
const char * c6::diplomacy::PlayerAdjustFavorFromDelegations::GetTypeName() {
    /* XP2 assembly
    0x23dd4e0: lea    rax,[rip+0xac70a7]        # 2ea458e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee5e>
    0x23dd4e7: ret
    */
    throw "TODO: reconstruct 0x23dd4e0";
}
// XP2 pending 0x23dd4f0
void c6::diplomacy::PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd4f0: ret
    */
    throw "TODO: reconstruct 0x23dd4f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromEmbassies
// XP2 pending 0x2438c20
c6::diplomacy::PlayerAdjustFavorFromEmbassies::~PlayerAdjustFavorFromEmbassies() {
    /* XP2 assembly
    0x2438c20: push   rbx
    0x2438c21: mov    rbx,rdi
    0x2438c24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c29: mov    rdi,rbx
    0x2438c2c: pop    rbx
    0x2438c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438c20";
}
// XP2 pending 0x2620c20
c6::diplomacy::PlayerAdjustFavorFromEmbassies::PlayerAdjustFavorFromEmbassies() {
    /* XP2 assembly
    0x2620c20: push   rbx
    0x2620c21: mov    rbx,rdi
    0x2620c24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2620c29: mov    rax,QWORD PTR [rip+0x14ecc58]        # 3b0d888 <vtable for GameEffects::Effects::PlayerAdjustFavorFromEmbassies+0xae8a0>
    0x2620c30: add    rax,0x10
    0x2620c34: mov    QWORD PTR [rbx],rax
    0x2620c37: pop    rbx
    0x2620c38: ret
    */
    throw "TODO: reconstruct 0x2620c20";
}
// XP2 pending 0x23dd5c0
const char * c6::diplomacy::PlayerAdjustFavorFromEmbassies::GetTypeName() {
    /* XP2 assembly
    0x23dd5c0: lea    rax,[rip+0xac6ff3]        # 2ea45ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee8a>
    0x23dd5c7: ret
    */
    throw "TODO: reconstruct 0x23dd5c0";
}
// XP2 pending 0x23dd5d0
void c6::diplomacy::PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd5d0: ret
    */
    throw "TODO: reconstruct 0x23dd5d0";
}
#endif // XP2 scaffold

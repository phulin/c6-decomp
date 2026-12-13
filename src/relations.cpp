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
    throw "TODO: reconstruct 0x2981860";
}
// XP2 pending 0x29819b0
c6::diplomacy::DiplomaticRelations::~DiplomaticRelations() {
    throw "TODO: reconstruct 0x29819b0";
}
// XP2 pending 0x29820f0
void c6::diplomacy::DiplomaticRelations::LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance) {
    throw "TODO: reconstruct 0x29820f0";
}
// XP2 pending 0x2982190
void c6::diplomacy::DiplomaticRelations::LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance) {
    throw "TODO: reconstruct 0x2982190";
}
// XP2 pending 0x2985c70
void c6::diplomacy::DiplomaticRelations::LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens) {
    throw "TODO: reconstruct 0x2985c70";
}
// XP2 pending 0x2982250
void c6::diplomacy::DiplomaticRelations::LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal) {
    throw "TODO: reconstruct 0x2982250";
}
// XP2 pending 0x2985d10
void c6::diplomacy::DiplomaticRelations::LogDenouncement(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    throw "TODO: reconstruct 0x2985d10";
}
// XP2 pending 0x2985db0
void c6::diplomacy::DiplomaticRelations::LogCityConquered(GameCore::PlayerTypes ePrevOwner, const GameCore::City::Instance * pkNewCity) {
    throw "TODO: reconstruct 0x2985db0";
}
// XP2 pending 0x2985e40
void c6::diplomacy::DiplomaticRelations::LogDelegation(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    throw "TODO: reconstruct 0x2985e40";
}
// XP2 pending 0x2985ee0
void c6::diplomacy::DiplomaticRelations::LogEmbassy(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    throw "TODO: reconstruct 0x2985ee0";
}
// XP2 pending 0x2985f80
void c6::diplomacy::DiplomaticRelations::LogPromiseMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    throw "TODO: reconstruct 0x2985f80";
}
// XP2 pending 0x2986070
void c6::diplomacy::DiplomaticRelations::LogPromiseRefused(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    throw "TODO: reconstruct 0x2986070";
}
// XP2 pending 0x2986160
void c6::diplomacy::DiplomaticRelations::LogPromiseKept(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    throw "TODO: reconstruct 0x2986160";
}
// XP2 pending 0x2986250
void c6::diplomacy::DiplomaticRelations::LogPromiseBroken(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise, bool bPromiseMade) {
    throw "TODO: reconstruct 0x2986250";
}
// XP2 pending 0x29863a0
void c6::diplomacy::DiplomaticRelations::LogTeamWarDeclaration(const GameCore::Player::Instance * initiator, GameCore::TeamTypes eTargetTeam, GameCore::WarTypes warType, bool start) const {
    throw "TODO: reconstruct 0x29863a0";
}
// XP2 pending 0x2985c20
String::Basic c6::diplomacy::DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    throw "TODO: reconstruct 0x2985c20";
}
// XP2 pending 0x2986500
void c6::diplomacy::DiplomaticRelations::GetAllianceTypeLevelEffectText(String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const {
    throw "TODO: reconstruct 0x2986500";
}
// XP2 pending 0x2983d30
void c6::diplomacy::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, String::Basic szEvent, String::Basic szDetails) {
    throw "TODO: reconstruct 0x2983d30";
}
// XP2 pending 0x2984c20
String::Basic c6::diplomacy::DiplomaticRelations::GetWarTypeString(GameCore::WarTypes war) const {
    throw "TODO: reconstruct 0x2984c20";
}
// XP2 pending 0x2988140
const bool c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988140";
}
// XP2 pending 0x2988430
const GameCore::AllianceTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988430";
}
// XP2 pending 0x2988530
const GameCore::TechTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988530";
}
// XP2 pending 0x29885d0
const GameCore::WarTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x29885d0";
}
// XP2 pending 0x2988610
const GameCore::PlayerTypes c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988610";
}
// XP2 pending 0x2988810
const int c6::diplomacy::DiplomaticRelations::GetSymmetricDealValue<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988810";
}
// XP2 pending 0x2988180
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988180";
}
// XP2 pending 0x2988470
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988470";
}
// XP2 pending 0x2988650
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988650";
}
// XP2 pending 0x2988850
int c6::diplomacy::DiplomaticRelations::GetSymmetricDealGameTurn<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const {
    throw "TODO: reconstruct 0x2988850";
}
// XP2 pending 0x29886e0
int & c6::diplomacy::DiplomaticRelations::EditSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x29886e0";
}
// XP2 pending 0x2988110
GameCore::Game::DiplomaticRelationship<bool> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x2988110";
}
// XP2 pending 0x2988350
GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x2988350";
}
// XP2 pending 0x2988500
GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x2988500";
}
// XP2 pending 0x2988570
GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x2988570";
}
// XP2 pending 0x29885a0
GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x29885a0";
}
// XP2 pending 0x29887e0
GameCore::Game::DiplomaticRelationship<int> & c6::diplomacy::DiplomaticRelations::GetSymmetricDeal<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) {
    throw "TODO: reconstruct 0x29887e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Diplomacy::Instance
// XP2 pending 0x2be2b60
c6::diplomacy::DiplomacyRules::~DiplomacyRules() {
    throw "TODO: reconstruct 0x2be2b60";
}
// XP2 pending 0x2be2680
bool c6::diplomacy::DiplomacyRules::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2680";
}
// XP2 pending 0x2be26a0
bool c6::diplomacy::DiplomacyRules::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be26a0";
}
// XP2 pending 0x2be2b80
uint c6::diplomacy::DiplomacyRules::GetID() const {
    throw "TODO: reconstruct 0x2be2b80";
}
// XP2 pending 0x2be2720
void c6::diplomacy::DiplomacyRules::Uninitialize() {
    throw "TODO: reconstruct 0x2be2720";
}
// XP2 pending 0x2be26e0
void c6::diplomacy::DiplomacyRules::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2be26e0";
}
// XP2 pending 0x2be26f0
void c6::diplomacy::DiplomacyRules::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2be26f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBlockEntryUnitType
// XP2 pending 0x24374f0
c6::diplomacy::AdjustBlockEntryUnitType::~AdjustBlockEntryUnitType() {
    throw "TODO: reconstruct 0x24374f0";
}
// XP2 pending 0x25e7480
c6::diplomacy::AdjustBlockEntryUnitType::AdjustBlockEntryUnitType() {
    throw "TODO: reconstruct 0x25e7480";
}
// XP2 pending 0x23ce080
const char * c6::diplomacy::AdjustBlockEntryUnitType::GetTypeName() {
    throw "TODO: reconstruct 0x23ce080";
}
// XP2 pending 0x23ce090
void c6::diplomacy::AdjustBlockEntryUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceDecay
// XP2 pending 0x2437a80
c6::diplomacy::AdjustGrievanceDecay::~AdjustGrievanceDecay() {
    throw "TODO: reconstruct 0x2437a80";
}
// XP2 pending 0x25f5dd0
c6::diplomacy::AdjustGrievanceDecay::AdjustGrievanceDecay() {
    throw "TODO: reconstruct 0x25f5dd0";
}
// XP2 pending 0x23d14d0
const char * c6::diplomacy::AdjustGrievanceDecay::GetTypeName() {
    throw "TODO: reconstruct 0x23d14d0";
}
// XP2 pending 0x23d14e0
void c6::diplomacy::AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d14e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceGeneration
// XP2 pending 0x2437aa0
c6::diplomacy::AdjustGrievanceGeneration::~AdjustGrievanceGeneration() {
    throw "TODO: reconstruct 0x2437aa0";
}
// XP2 pending 0x25f6330
c6::diplomacy::AdjustGrievanceGeneration::AdjustGrievanceGeneration() {
    throw "TODO: reconstruct 0x25f6330";
}
// XP2 pending 0x23d15e0
const char * c6::diplomacy::AdjustGrievanceGeneration::GetTypeName() {
    throw "TODO: reconstruct 0x23d15e0";
}
// XP2 pending 0x23d15f0
void c6::diplomacy::AdjustGrievanceGeneration::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d15f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier
// XP2 pending 0x2435f10
c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::~AdjustPlayerAlliancePointsForCommonEnemyModifier() {
    throw "TODO: reconstruct 0x2435f10";
}
// XP2 pending 0x2584a90
c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::AdjustPlayerAlliancePointsForCommonEnemyModifier() {
    throw "TODO: reconstruct 0x2584a90";
}
// XP2 pending 0x23a5700
const char * c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a5700";
}
// XP2 pending 0x23a5710
void c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForModifier
// XP2 pending 0x2435f30
c6::diplomacy::AdjustPlayerAlliancePointsForModifier::~AdjustPlayerAlliancePointsForModifier() {
    throw "TODO: reconstruct 0x2435f30";
}
// XP2 pending 0x2584ff0
c6::diplomacy::AdjustPlayerAlliancePointsForModifier::AdjustPlayerAlliancePointsForModifier() {
    throw "TODO: reconstruct 0x2584ff0";
}
// XP2 pending 0x23a57e0
const char * c6::diplomacy::AdjustPlayerAlliancePointsForModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a57e0";
}
// XP2 pending 0x23a57f0
void c6::diplomacy::AdjustPlayerAlliancePointsForModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a57f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier
// XP2 pending 0x2435f50
c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::~AdjustPlayerAlliancePointsForTradeModifier() {
    throw "TODO: reconstruct 0x2435f50";
}
// XP2 pending 0x2585550
c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::AdjustPlayerAlliancePointsForTradeModifier() {
    throw "TODO: reconstruct 0x2585550";
}
// XP2 pending 0x23a58c0
const char * c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a58c0";
}
// XP2 pending 0x23a58d0
void c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a58d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount
// XP2 pending 0x2431f80
c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::~AdjustPlayerAlliedWarWarmongerDiscount() {
    throw "TODO: reconstruct 0x2431f80";
}
// XP2 pending 0x24926a0
c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::AdjustPlayerAlliedWarWarmongerDiscount() {
    throw "TODO: reconstruct 0x24926a0";
}
// XP2 pending 0x234dfc0
const char * c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() {
    throw "TODO: reconstruct 0x234dfc0";
}
// XP2 pending 0x234dfd0
void c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234dfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEnforceBorders
// XP2 pending 0x2432040
c6::diplomacy::AdjustPlayerEnforceBorders::~AdjustPlayerEnforceBorders() {
    throw "TODO: reconstruct 0x2432040";
}
// XP2 pending 0x24946e0
c6::diplomacy::AdjustPlayerEnforceBorders::AdjustPlayerEnforceBorders() {
    throw "TODO: reconstruct 0x24946e0";
}
// XP2 pending 0x234e5b0
const char * c6::diplomacy::AdjustPlayerEnforceBorders::GetTypeName() {
    throw "TODO: reconstruct 0x234e5b0";
}
// XP2 pending 0x234e5c0
void c6::diplomacy::AdjustPlayerEnforceBorders::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarExperience
// XP2 pending 0x2432190
c6::diplomacy::AdjustPlayerJointWarExperience::~AdjustPlayerJointWarExperience() {
    throw "TODO: reconstruct 0x2432190";
}
// XP2 pending 0x2497820
c6::diplomacy::AdjustPlayerJointWarExperience::AdjustPlayerJointWarExperience() {
    throw "TODO: reconstruct 0x2497820";
}
// XP2 pending 0x234f180
const char * c6::diplomacy::AdjustPlayerJointWarExperience::GetTypeName() {
    throw "TODO: reconstruct 0x234f180";
}
// XP2 pending 0x234f190
void c6::diplomacy::AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarPlunder
// XP2 pending 0x24321b0
c6::diplomacy::AdjustPlayerJointWarPlunder::~AdjustPlayerJointWarPlunder() {
    throw "TODO: reconstruct 0x24321b0";
}
// XP2 pending 0x2497d80
c6::diplomacy::AdjustPlayerJointWarPlunder::AdjustPlayerJointWarPlunder() {
    throw "TODO: reconstruct 0x2497d80";
}
// XP2 pending 0x234f260
const char * c6::diplomacy::AdjustPlayerJointWarPlunder::GetTypeName() {
    throw "TODO: reconstruct 0x234f260";
}
// XP2 pending 0x234f270
void c6::diplomacy::AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerMaxWarmongerPercent
// XP2 pending 0x24321f0
c6::diplomacy::AdjustPlayerMaxWarmongerPercent::~AdjustPlayerMaxWarmongerPercent() {
    throw "TODO: reconstruct 0x24321f0";
}
// XP2 pending 0x2498840
c6::diplomacy::AdjustPlayerMaxWarmongerPercent::AdjustPlayerMaxWarmongerPercent() {
    throw "TODO: reconstruct 0x2498840";
}
// XP2 pending 0x234f420
const char * c6::diplomacy::AdjustPlayerMaxWarmongerPercent::GetTypeName() {
    throw "TODO: reconstruct 0x234f420";
}
// XP2 pending 0x234f430
void c6::diplomacy::AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance
// XP2 pending 0x2432250
c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::~AdjustPlayerOtherGovernmentIntolerance() {
    throw "TODO: reconstruct 0x2432250";
}
// XP2 pending 0x2499860
c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::AdjustPlayerOtherGovernmentIntolerance() {
    throw "TODO: reconstruct 0x2499860";
}
// XP2 pending 0x234f670
const char * c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::GetTypeName() {
    throw "TODO: reconstruct 0x234f670";
}
// XP2 pending 0x234f680
void c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerWarmongerMultiplier
// XP2 pending 0x24363b0
c6::diplomacy::AdjustPlayerWarmongerMultiplier::~AdjustPlayerWarmongerMultiplier() {
    throw "TODO: reconstruct 0x24363b0";
}
// XP2 pending 0x23a83c0
const char * c6::diplomacy::AdjustPlayerWarmongerMultiplier::GetTypeName() {
    throw "TODO: reconstruct 0x23a83c0";
}
// XP2 pending 0x23a83d0
void c6::diplomacy::AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a83d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWarWeariness
// XP2 pending 0x2433880
c6::diplomacy::AdjustWarWeariness::~AdjustWarWeariness() {
    throw "TODO: reconstruct 0x2433880";
}
// XP2 pending 0x24ccba0
c6::diplomacy::AdjustWarWeariness::AdjustWarWeariness() {
    throw "TODO: reconstruct 0x24ccba0";
}
// XP2 pending 0x235c440
const char * c6::diplomacy::AdjustWarWeariness::GetTypeName() {
    throw "TODO: reconstruct 0x235c440";
}
// XP2 pending 0x235c450
void c6::diplomacy::AdjustWarWeariness::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235c450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerCultureSharingWithAlly
// XP2 pending 0x2436700
c6::diplomacy::AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly() {
    throw "TODO: reconstruct 0x2436700";
}
// XP2 pending 0x2436730
c6::diplomacy::AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly() {
    throw "TODO: reconstruct 0x2436730";
}
// XP2 pending 0x2597e90
c6::diplomacy::AlliancePlayerCultureSharingWithAlly::AlliancePlayerCultureSharingWithAlly() {
    throw "TODO: reconstruct 0x2597e90";
}
// XP2 pending 0x23aa1d0
const char * c6::diplomacy::AlliancePlayerCultureSharingWithAlly::GetTypeName() {
    throw "TODO: reconstruct 0x23aa1d0";
}
// XP2 pending 0x23aa1e0
void c6::diplomacy::AlliancePlayerCultureSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary
// XP2 pending 0x2436750
c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary() {
    throw "TODO: reconstruct 0x2436750";
}
// XP2 pending 0x2436780
c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary() {
    throw "TODO: reconstruct 0x2436780";
}
// XP2 pending 0x25983f0
c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::AlliancePlayerEnvoyPointsPerAllyTributary() {
    throw "TODO: reconstruct 0x25983f0";
}
// XP2 pending 0x23aa340
const char * c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeName() {
    throw "TODO: reconstruct 0x23aa340";
}
// XP2 pending 0x23aa350
void c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion
// XP2 pending 0x24368e0
c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion() {
    throw "TODO: reconstruct 0x24368e0";
}
// XP2 pending 0x2436910
c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::~AlliancePlayerFaithIncomeFromAllyReligion() {
    throw "TODO: reconstruct 0x2436910";
}
// XP2 pending 0x2599ed0
c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::AlliancePlayerFaithIncomeFromAllyReligion() {
    throw "TODO: reconstruct 0x2599ed0";
}
// XP2 pending 0x23aaa80
const char * c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() {
    throw "TODO: reconstruct 0x23aaa80";
}
// XP2 pending 0x23aaa90
void c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aaa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerReligiousPressure
// XP2 pending 0x24367a0
c6::diplomacy::AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure() {
    throw "TODO: reconstruct 0x24367a0";
}
// XP2 pending 0x24367d0
c6::diplomacy::AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure() {
    throw "TODO: reconstruct 0x24367d0";
}
// XP2 pending 0x2598950
c6::diplomacy::AlliancePlayerReligiousPressure::AlliancePlayerReligiousPressure() {
    throw "TODO: reconstruct 0x2598950";
}
// XP2 pending 0x23aa4b0
const char * c6::diplomacy::AlliancePlayerReligiousPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23aa4b0";
}
// XP2 pending 0x23aa4c0
void c6::diplomacy::AlliancePlayerReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerResearchAgreement
// XP2 pending 0x24367f0
c6::diplomacy::AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement() {
    throw "TODO: reconstruct 0x24367f0";
}
// XP2 pending 0x2436820
c6::diplomacy::AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement() {
    throw "TODO: reconstruct 0x2436820";
}
// XP2 pending 0x2598eb0
c6::diplomacy::AlliancePlayerResearchAgreement::AlliancePlayerResearchAgreement() {
    throw "TODO: reconstruct 0x2598eb0";
}
// XP2 pending 0x23aa620
const char * c6::diplomacy::AlliancePlayerResearchAgreement::GetTypeName() {
    throw "TODO: reconstruct 0x23aa620";
}
// XP2 pending 0x23aa630
void c6::diplomacy::AlliancePlayerResearchAgreement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerScienceForAllyTechs
// XP2 pending 0x2436840
c6::diplomacy::AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs() {
    throw "TODO: reconstruct 0x2436840";
}
// XP2 pending 0x2436870
c6::diplomacy::AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs() {
    throw "TODO: reconstruct 0x2436870";
}
// XP2 pending 0x2599410
c6::diplomacy::AlliancePlayerScienceForAllyTechs::AlliancePlayerScienceForAllyTechs() {
    throw "TODO: reconstruct 0x2599410";
}
// XP2 pending 0x23aa7a0
const char * c6::diplomacy::AlliancePlayerScienceForAllyTechs::GetTypeName() {
    throw "TODO: reconstruct 0x23aa7a0";
}
// XP2 pending 0x23aa7b0
void c6::diplomacy::AlliancePlayerScienceForAllyTechs::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerTourismSharingWithAlly
// XP2 pending 0x2436890
c6::diplomacy::AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly() {
    throw "TODO: reconstruct 0x2436890";
}
// XP2 pending 0x24368c0
c6::diplomacy::AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly() {
    throw "TODO: reconstruct 0x24368c0";
}
// XP2 pending 0x2599970
c6::diplomacy::AlliancePlayerTourismSharingWithAlly::AlliancePlayerTourismSharingWithAlly() {
    throw "TODO: reconstruct 0x2599970";
}
// XP2 pending 0x23aa910
const char * c6::diplomacy::AlliancePlayerTourismSharingWithAlly::GetTypeName() {
    throw "TODO: reconstruct 0x23aa910";
}
// XP2 pending 0x23aa920
void c6::diplomacy::AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aa920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DisableGrievanceDecay
// XP2 pending 0x2438ae0
c6::diplomacy::DisableGrievanceDecay::~DisableGrievanceDecay() {
    throw "TODO: reconstruct 0x2438ae0";
}
// XP2 pending 0x261d500
c6::diplomacy::DisableGrievanceDecay::DisableGrievanceDecay() {
    throw "TODO: reconstruct 0x261d500";
}
// XP2 pending 0x23dc710
const char * c6::diplomacy::DisableGrievanceDecay::GetTypeName() {
    throw "TODO: reconstruct 0x23dc710";
}
// XP2 pending 0x23dc720
void c6::diplomacy::DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dc720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromDelegations
// XP2 pending 0x2438c00
c6::diplomacy::PlayerAdjustFavorFromDelegations::~PlayerAdjustFavorFromDelegations() {
    throw "TODO: reconstruct 0x2438c00";
}
// XP2 pending 0x26206c0
c6::diplomacy::PlayerAdjustFavorFromDelegations::PlayerAdjustFavorFromDelegations() {
    throw "TODO: reconstruct 0x26206c0";
}
// XP2 pending 0x23dd4e0
const char * c6::diplomacy::PlayerAdjustFavorFromDelegations::GetTypeName() {
    throw "TODO: reconstruct 0x23dd4e0";
}
// XP2 pending 0x23dd4f0
void c6::diplomacy::PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dd4f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromEmbassies
// XP2 pending 0x2438c20
c6::diplomacy::PlayerAdjustFavorFromEmbassies::~PlayerAdjustFavorFromEmbassies() {
    throw "TODO: reconstruct 0x2438c20";
}
// XP2 pending 0x2620c20
c6::diplomacy::PlayerAdjustFavorFromEmbassies::PlayerAdjustFavorFromEmbassies() {
    throw "TODO: reconstruct 0x2620c20";
}
// XP2 pending 0x23dd5c0
const char * c6::diplomacy::PlayerAdjustFavorFromEmbassies::GetTypeName() {
    throw "TODO: reconstruct 0x23dd5c0";
}
// XP2 pending 0x23dd5d0
void c6::diplomacy::PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dd5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
// XP2 pending 0x2be2670
GameCore::Rules::Diplomacy::Instance & GameCore::Rules::Diplomacy::Get() {
    throw "TODO: reconstruct 0x2be2670";
}
#endif // XP2 scaffold

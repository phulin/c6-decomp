#include "c6/relations.hpp"

#include "c6/city_transfer.hpp"
#include "c6/governors.hpp"
#include "c6/production.hpp"
#include "c6/trade.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::diplomacy {
namespace {

Int add(Int a, Int b) { return static_cast<Int>(static_cast<Id>(a) + static_cast<Id>(b)); }
Int negate(Int value) { return static_cast<Int>(0u - static_cast<Id>(value)); }

void signal(const RelationEffects& e, RelationSignal type, Int a, Int b, Int value) {
    if (e.signal) e.signal(type, a, b, value);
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
        if (!assigned || !assigned->established) continue;
        const auto it = src.modifiers.find(assigned->id);
        if (it != src.modifiers.end()) apply(it->second);
    }
}

} // namespace

DiplomaticRelations::DiplomaticRelations(Int slots) {
    if (slots < 0 || slots > 64) throw std::out_of_range("invalid diplomacy slot count");
    player_count = slots;
    pairs.resize(slots * (slots - 1) / 2);
    war_types.assign(pairs.size(), -1);
    alliance_types.assign(pairs.size(), -1);
    permanent.resize(pairs.size());
}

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
    if ((player(a).shared_visibility || player(b).shared_visibility) && (type == -1) != (previous == -1))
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
    if (allies_share_visibility) share(effects, a, b, true);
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
    const Int previous = game.GetAllianceType(player, other);
    if (previous == type) return;
    game.SetIsAllied(player, other, type, turn);
    if (!game.IsPermanentlyAllied(player, other) && (type == -1) != (previous == -1)) {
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
        if (trade && CountOutgoingRoutesTo(*trade, from, to))
            points = add(points, add(points_trade, add(first.trade_modifier, second.trade_modifier)));
    };
    trading(a, b);
    trading(b, a);
    const Int common = add(first.common_enemy_modifier, second.common_enemy_modifier);
    if (common) {
        for (const auto enemy : living) {
            if (IsAtWar(a, enemy) && IsAtWar(b, enemy)) {
                points = add(points, common);
                break;
            }
        }
    }
    if (effects.same_society && effects.same_society(a, b) != -1) points = add(points, points_society);
    points = add(add(points, first.alliance_modifier), second.alliance_modifier);
    for (Int owner : {a, b})
        established(sources.at(owner), -1, [&](const GovernorModifiers& m) {
            if (m.alliance_points > 0) points = add(points, m.alliance_points);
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
    for (Int tech : game.iteration) {
        if (static_cast<Id>(tech) >= game.definitions.size()) continue;
        if (!partner->HasTech(game, tech) && !partner->HasBoostBeenTriggered(game, tech)) continue;
        if (self->HasTech(game, tech) || self->HasBoostBeenTriggered(game, tech)) continue;
        if (game.definitions[tech].repeatable) continue;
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

// Linux XP2 RVA 0x2a376b0
Int GovernorModifiers::GetModifiedGrievancePointsCalculated(Int turn) const {
    Int total = 0;
    for (const auto& [amount, interval] : grievances) {
        if (interval == 0) throw std::invalid_argument("zero governor grievance interval");
        if (std::int64_t{turn} % interval == 0) total = add(total, amount);
    }
    return total;
}

// Linux XP2 RVA 0x2985240
Int DiplomaticRelations::ComputeGrievanceChangePerTurn(Int a, Int b, Int turn) const {
    if (IsAtWar(a, b)) return 0;
    const auto& pair = pairs.at(index(a, b));
    const auto other = pair.holder == a ? b : a;
    if (player(other).grievance_decay_disabled) return 0;
    Int change = pair.grievance ? negate(grievance_decay_rate) : 0;
    if (pair.holder == a || pair.holder == b) {
        established(sources.at(other), pair.holder, [&](const GovernorModifiers& m) {
            change = add(change, negate(m.GetModifiedGrievancePointsCalculated(turn)));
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
        const Int modifier = player(pair.holder).grievance_decay_modifier;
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

// Linux XP2 RVA 0x2aac4e0
Int PlayerDiplomacy::GetGrievancesFromPlayer(Int other, const DiplomaticRelations& game) const {
    return game.GetGrievanceScore(player, other);
}

} // namespace c6::diplomacy

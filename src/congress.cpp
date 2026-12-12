#include "c6/congress.hpp"

#include "c6/emergency.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6::congress {
namespace {
using world::Congress;

// Native integer instructions discard the high bits before any division.
Int add(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
Int sub(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) - b); }
Int mul(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) * b); }
Int magnitude(Int n) { return n < 0 ? sub(0, n) : n; }
bool in_range(Int player) { return player >= 0 && player < 64; }

Int lookup(const std::map<Int, Int>& amounts, Int key) {
    const auto it = amounts.find(key);
    return it == amounts.end() ? 0 : it->second;
}

Int penalty(Int balance, Penalty rules) {
    if (!rules.divisor) throw std::invalid_argument("zero favor divisor");
    const auto value = static_cast<Int>(std::int64_t{balance} / rules.divisor);
    return std::min(std::max(value, rules.minimum), rules.maximum);
}

void emit(Manager& manager, Signal signal, Int value = -1) {
    if (manager.signal) manager.signal(signal, value);
}

template<class T>
const T* find_definition(const std::vector<T>& definitions, Int id) {
    for (const auto& d : definitions) if (d.id == id) return &d;
    for (const auto& d : definitions) if (d.hash == static_cast<Hash>(id)) return &d;
    return nullptr;
}
} // namespace

// Linux XP2 RVA 0x2a66690
void Player::DoTurn() {
    const auto delta = sub(victory_points_q8 >> 8, reported_points);
    if (!delta) return;
    if (notify_points) notify_points(id, delta);
    reported_points = add(reported_points, delta);
}

// Linux XP2 RVA 0x2a667f0
void Player::ChangeDiplomaticFavor(Int amount, Int reason) {
    favor = std::max(0, add(favor, amount));
    if (amount > 0) favor_earned = add(favor_earned, amount);
    if (favor_changed) favor_changed(id, amount, reason);
}

// Linux XP2 RVA 0x2c4f0d0
void Player::StoreDiplomaticFavorEnteringCongress() {
    entering_favor = favor;
}

// Linux XP2 RVA 0x2c4ad00
void Manager::StoreFavorEnteringCongress() {
    for (Int id : alive_majors) players.at(id).StoreDiplomaticFavorEnteringCongress();
}

// Linux XP2 RVA 0x2c4a980
Int Manager::CalculateSuzerainFavor(Int id) const {
    const auto& p = players.at(id);
    Int total = 0;
    for (const auto& minor : alive_influence) {
        if (minor.suzerain != id) continue;
        auto percent = add(100, p.suzerain_multiplier);
        if (minor.bonus != -1) percent = add(percent, lookup(p.bonus_percent, minor.bonus));
        total = add(total, mul(percent, rules.suzerain) / 100);
    }
    return total;
}

// Linux XP2 RVA 0x2c4aa80
Int Manager::CalculateGrievancesFavor(Int id) const {
    Int balance = rules.grievances_start;
    for (Int other : alive_majors) {
        if (other != id) balance = sub(balance, lookup(players.at(other).grievances_from, id));
    }
    return penalty(balance, rules.grievances);
}

// Linux XP2 RVA 0x2c4ab50
Int Manager::CalculateCO2Favor(Int id) const {
    const auto& p = players.at(id);
    return penalty(add(sub(average_last_co2, p.this_co2), p.last_co2), rules.co2);
}

// Linux XP2 RVA 0x2c4abd0
Int Manager::CalculateOriginalCapitalFavor(Int id) const {
    Int count = 0;
    for (const auto& c : players.at(id).cities) {
        if (c.original_capital && c.original_owner != id && c.original_major) ++count;
    }
    return mul(count, rules.owned_capital);
}

// Linux XP2 RVA 0x2a668c0
Favor Player::GetDiplomaticFavorPerTurn(const Manager& manager, bool detailed) const {
    Favor result;
    auto step = [&](Source source, Int amount) {
        const Int q8 = mul(amount, 256);
        result.value_q8 = add(result.value_q8, q8);
        if (detailed) result.steps_q8.emplace_back(source, q8);
    };
    step(Source::baseline, manager.rules.baseline);
    step(Source::extra, extra_favor);
    step(Source::suzerain, manager.CalculateSuzerainFavor(id));
    step(Source::tourism, tourism);
    step(Source::policies, policies);
    step(Source::buildings, buildings);
    step(Source::co2, manager.CalculateCO2Favor(id));
    step(Source::grievances, manager.CalculateGrievancesFavor(id));
    step(Source::capitals, manager.CalculateOriginalCapitalFavor(id));
    if (government != -1 && !anarchy) {
        Int amount = government_favor;
        for (const auto& [slot, rate] : slot_favor) {
            if (rate > 0) amount = add(amount, mul(rate, lookup(slot_counts, slot)));
        }
        if (amount > 0) step(Source::government, amount);
    }
    step(Source::trade, trade);
    step(Source::alliances, alliances);
    step(Source::delegation, delegation);
    step(Source::embassy, embassy);
    return result;
}

// Linux XP2 RVA 0x2a66e60
Int Player::GetResolutionEffectRefundPercent(Int resolution, Int option) const {
    Int total = 0;
    for (const auto& row : refunds) {
        if (row.resolution == resolution && row.option == option) total = add(total, row.percent);
    }
    return std::clamp(total, 0, 100);
}

// Linux XP2 RVA 0x2a66ed0
void Player::ChangeResolutionEffectRefundPercent(Int resolution, Int option, Int amount) {
    for (auto& row : refunds) {
        if (row.resolution == resolution && row.option == option) {
            row.percent = add(row.percent, amount);
            return;
        }
    }
    refunds.push_back({resolution, option, amount});
}

// Linux XP2 RVA 0x2be5250
Int Rules::GetFavorCostOfVotes(Int votes) const {
    const auto n = magnitude(votes);
    return mul(mul(economic.AdjustForGameSpeed(5 * 256) >> 8, n), sub(n, 1));
}

// Linux XP2 RVA 0x2be5280
Int Rules::GetMaxVoteswithFavor(Int favor) const {
    if (favor <= 0) return 1;
    const float cost = economic.AdjustForGameSpeed(5 * 256) >> 8;
    return static_cast<Int>((std::sqrt(4.0f * favor / cost + 1.0f) + 1.0f) * 0.5f);
}

// Linux XP2 RVA 0x2c58550
void PlayerTarget::FindResolutionOptions(const std::vector<Int>& alive) {
    for (auto id : alive) {
        possible.at(id) = alive;
        chosen.at(id) = -1;
    }
}

// Linux XP2 RVA 0x2c587b0
void PlayerTarget::SetPlayerChoiceToDefault(Int player) {
    chosen.at(player) = possible.at(player).at(0);
}

// Linux XP2 RVA 0x2c587a0
void PlayerTarget::SetFinalTarget(Hash index) {
    final_target = static_cast<Int>(index);
}

// Partial. Only player targets are constructed.
// Linux XP2 RVA 0x2c565d0
Resolution::Resolution(Int id) : type(id) {
    options.fill(-1);
    if (id != -1) target = std::make_shared<PlayerTarget>();
}

// Linux XP2 RVA 0x2c566d0
void Resolution::Copy(const Resolution& other) {
    *this = other;
}

// Linux XP2 RVA 0x2c58360
void Resolution::Reset(bool inactive) {
    votes.fill(inactive ? -1 : 0);
}

// Linux XP2 RVA 0x2c58340
bool Resolution::IsVotingAllowed(Hash segment) const {
    return segment == Congress::regular;
}

// Linux XP2 RVA 0x2c56cf0
Int Resolution::GetPlayerVotes(Int player) const {
    return in_range(player) ? votes[player] : 0;
}

// Linux XP2 RVA 0x2c56d10
bool Resolution::SetPlayerVotes(Int player, Int amount) {
    if (!in_range(player)) return false;
    votes[player] = std::max(amount, 0);
    return true;
}

// Linux XP2 RVA 0x2c56d40
Int Resolution::GetTotalVotes() const {
    Int total = 0;
    for (auto count : votes) total = add(total, count);
    return total;
}

// Linux XP2 RVA 0x280cd40
Int Resolution::GetSelectedOption() const {
    return in_range(winner) ? options[winner] : -1;
}

// Linux XP2 RVA 0x280d040
Int Resolution::GetSelectedOption(Int player) const {
    return in_range(player) ? options[player] : -1;
}

// Linux XP2 RVA 0x2c583c0
bool Resolution::DidPlayerChooseWinningTarget(Int player) const {
    return in_range(player) && target && target->chosen[player] == target->final_target;
}

// Partial. Only the player-target implementation is available.
// Linux XP2 RVA 0x2c56970
void Resolution::FindResolutionOptions(const Manager& manager, const ResolutionDefinition& d) {
    if (!d.player_target) throw std::logic_error("unsupported resolution target kind");
    if (target) target->FindResolutionOptions(manager.alive_majors);
    if (!d.check_targets) return;
    if (!target || !manager.validate_targets) throw std::logic_error("missing resolution validator");
    for (auto player : manager.alive_majors) {
        auto& choices = target->possible.at(player);
        if (auto result = manager.validate_targets(type, player, choices)) choices = std::move(*result);
    }
}

namespace {
struct Option {
    Int total = 0, maximum = 0;
    std::vector<Int> voters;
    Slots per_target{};

    Int winning_target(const Resolution& r, const Manager& m, const std::vector<Int>& supporters) {
        maximum = *std::max_element(per_target.begin(), per_target.end());
        if (!maximum) return -1;
        std::vector<Int> tied;
        for (Int i = 0; i < 64; ++i) if (per_target[i] == maximum) tied.push_back(i);
        if (tied.size() == 1) return tied.front();

        Slots spent{}, balance{};
        std::array<float, 64> fraction{};
        for (auto t : tied) {
            for (auto id : supporters) {
                if (r.target->chosen[id] != t) continue;
                spent[t] = add(spent[t], m.rules.GetFavorCostOfVotes(r.votes[id]));
                // Each voter contributes the running target cost plus current favor.
                balance[t] = add(balance[t], add(spent[t], m.players.at(id).favor));
            }
            if (balance[t]) fraction[t] = static_cast<float>(spent[t]) / balance[t];
        }
        const auto best = *std::max_element(fraction.begin(), fraction.end());
        std::erase_if(tied, [&](Int t) {
            if (fraction[t] == best) return false;
            spent[t] = 0;
            return true;
        });
        if (tied.size() > 1) {
            const auto cost = *std::max_element(spent.begin(), spent.end());
            std::erase_if(tied, [&](Int t) { return spent[t] != cost; });
        }
        if (tied.size() > 1) {
            const auto least = *std::min_element(tied.begin(), tied.end(),
                [&](Int a, Int b) { return balance[a] < balance[b]; });
            std::erase_if(tied, [&](Int t) { return balance[t] != balance[least]; });
        }
        return tied.at(0);
    }
};
} // namespace

// Linux XP2 RVA 0x2c56d90
Int Resolution::CalculateWinningPlayer(const Manager& manager) {
    if (!target) throw std::logic_error("missing resolution target");
    for (auto id : manager.alive_majors) {
        if (votes.at(id) != 0) continue;
        votes[id] = 1;
        options[id] = 1;
        target->SetPlayerChoiceToDefault(id);
    }
    Option first, second;
    for (Int i = 0; i < 64; ++i) {
        if (options[i] != 1 && options[i] != 2) continue;
        auto& side = options[i] == 1 ? first : second;
        side.voters.push_back(i);
        side.total = add(side.total, votes[i]);
        auto& count = side.per_target.at(target->chosen[i]);
        count = add(count, votes[i]);
    }
    const auto a = first.winning_target(*this, manager, first.voters);
    // Both tie passes use the option-one supporter list at stack offset 0x108.
    const auto b = second.winning_target(*this, manager, first.voters);
    bool choose_first = first.total > second.total;
    if (first.total == second.total) {
        choose_first = first.maximum == second.maximum
            ? first.voters.at(0) < second.voters.at(0) : first.maximum > second.maximum;
    }
    winner = (choose_first ? first : second).voters.at(0);
    target->SetFinalTarget(choose_first ? a : b);
    return winner;
}

// Linux XP2 RVA 0x2c4e570
bool Discussion::IsVotingAllowed(Hash segment) const {
    return segment == Congress::regular || segment == Congress::special;
}

// Linux XP2 RVA 0x2c4e310
bool Discussion::HasPlayerInteractedWith(Int player, Hash segment) const {
    return !IsVotingAllowed(segment) || (in_range(player) && votes[player] != 0);
}

// Linux XP2 RVA 0x280cf20
Int Discussion::GetPlayerVotes(Int player) const {
    return in_range(player) ? votes[player] : 0;
}

// Linux XP2 RVA 0x2c4e380
bool Discussion::SetPlayerVotes(Int player, Int amount) {
    if (!in_range(player)) return false;
    votes[player] = amount;
    return true;
}

// Linux XP2 RVA 0x2c4c250
const Emergency* Manager::DiscussionToEmergency(const Discussion& d) const {
    const auto* def = find_definition(discussion_definitions, d.type);
    if (!def || def->emergency == -1) return nullptr;
    return emergencies.GetEmergency(d.target, def->emergency);
}

// Linux XP2 RVA 0x2c4a900
bool Manager::GetWorldCongressHasDiscussions() const {
    for (const auto& d : discussions) {
        const auto* e = DiscussionToEmergency(d);
        if (e && !e->expired && e->end == -1 && e->target != -1 && d.passed == -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4db40
bool Manager::CanCallSpecialSession(const Congress& world) const {
    return (sub(current_turn, last_special) > rules.minimum_special_interval ||
            current_turn == last_special) && world.era >= world.initial_era;
}

// Linux XP2 RVA 0x2c4e060
Int Manager::GetTurnsUntilNextNormalSession(const Congress& world) const {
    const Int interval = world.turns_between_sessions;
    if (last_regular == current_turn && last_regular != -1) return 0;
    return std::max(0, sub(interval, last_regular == -1 ? world.elapsed : sub(current_turn, last_regular)));
}

// Linux XP2 RVA 0x2c4e240
bool Manager::IsInSession() const {
    return segment == Congress::regular || segment == Congress::special;
}

// Linux XP2 RVA 0x2c4d370
bool Manager::GetResolutionsToDecideOn(std::vector<Int>& result, Int player) const {
    result.clear();
    if (segment != Congress::resolution) return false;
    for (const auto& r : resolutions) if (r.winner == player) result.push_back(r.type);
    return true;
}

// Linux XP2 RVA 0x2c4d420
bool Manager::GetResolutionsToVoteOn(std::vector<Int>& result, Int) const {
    result.clear();
    if (segment != Congress::regular) return false;
    for (const auto& r : resolutions) result.push_back(r.type);
    return true;
}

// Linux XP2 RVA 0x2c4d4c0
bool Manager::GetActiveResolutions(std::vector<Int>& result) const {
    result.clear();
    if (IsInSession() || segment == Congress::resolution) return false;
    for (const auto& r : resolutions) result.push_back(r.type);
    return true;
}

// Linux XP2 RVA 0x2c4d010
bool Manager::SubmitResolutionVotes(Int player, Int resolution, Int requested) {
    if (const auto* d = find_definition(definitions, resolution)) resolution = d->id;
    auto r = std::ranges::find(resolutions, resolution, &Resolution::type);
    if (r == resolutions.end() || !has_player_manager || !players.contains(player)) return false;
    auto& p = players.at(player);
    const Int count = std::min<Hash>(rules.GetMaxVoteswithFavor(p.favor), magnitude(requested));
    if (!r->IsVotingAllowed(segment) || !r->SetPlayerVotes(player, requested < 0 ? -count : count))
        return false;
    p.ChangeDiplomaticFavor(sub(0, rules.GetFavorCostOfVotes(count)), 1);
    return true;
}

// Linux XP2 RVA 0x2c4d1b0
bool Manager::SubmitVotes(Int player, const Discussion& policy, Int requested) {
    auto d = std::ranges::find_if(discussions, [&](auto& item) { return &item == &policy; });
    if (d == discussions.end() || !has_player_manager || !players.contains(player)) return false;
    auto& p = players.at(player);
    const Int count = std::min(rules.GetMaxVoteswithFavor(p.favor), magnitude(requested));
    if (!d->IsVotingAllowed(segment) || !d->SetPlayerVotes(player, requested < 0 ? sub(0, count) : count))
        return false;
    p.ChangeDiplomaticFavor(sub(0, rules.GetFavorCostOfVotes(count)), 2);
    return true;
}

// Linux XP2 RVA 0x2c4da20
bool Manager::SubmitDiscussionDecision(Int player, Int target, Int discussion, const Congress& world) {
    if (!CanCallSpecialSession(world)) return false;
    const auto* d = find_definition(discussion_definitions, discussion);
    if (!d) return false;
    auto& p = players.at(player);
    discussions.push_back({target, player, d->id, {d->id}});
    p.ChangeDiplomaticFavor(sub(0, std::min(p.favor, rules.emergency_cost)), 2);
    return true;
}

// Linux XP2 RVA 0x2c4dbc0
const Discussion* Manager::FindDiscussion(Int player, Int target) const {
    for (const auto& d : discussions) if (d.proposer == player && d.target == target) return &d;
    return nullptr;
}

// Linux XP2 RVA 0x2c4dc20
bool Manager::GetDiscussionsToVoteOn(std::vector<const Discussion*>& result,
                                     std::vector<Hash>& reasons, Int player) const {
    result.clear(); // The original only clears the discussion vector.
    if (!IsInSession()) return false;
    for (const auto& d : discussions) {
        const auto* e = DiscussionToEmergency(d);
        if (!e || e->expired || e->end != -1) continue;
        Hash reason = 0x16032d43u;
        if (segment == Congress::regular) {
            if (e->target != -1) continue;
        } else {
            if (e->target == -1 || !e->hostile) continue;
            if (!players.at(player).met.contains(e->target) && player != e->target)
                reason = 0x132c85afu;
            else if (*e->hostile && player == e->target)
                reason = 0xe828215bu;
            else if (std::ranges::find(e->members, player) == e->members.end())
                reason = 0x3b9d34a2u;
            else if (!*e->hostile && player == e->target)
                reason = 0x40aeebb6u;
        }
        result.push_back(&d);
        reasons.push_back(reason);
    }
    return true;
}

// Linux XP2 RVA 0x2c4f3e0
Int RemoveAtRandom(std::vector<Int>& pool, Random& gameplay) {
    const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
    const auto value = pool.at(index);
    pool.erase(pool.begin() + index);
    return value;
}

// Linux XP2 RVA 0x2c4c2c0
void Manager::FindDiscussionInjections(Random& gameplay) {
    Discussion d;
    for (const auto& def : discussion_definitions) {
        if (def.emergency == -1) continue;
        const auto* e = emergencies.GetEmergency(-1, def.emergency);
        if (e && e->target == -1 && e->end == -1)
            d.choices.push_back(static_cast<Int>(def.hash));
    }
    if (!d.choices.empty()) {
        auto pool = d.choices;
        d.type = RemoveAtRandom(pool, gameplay);
        discussions.push_back(std::move(d));
    }
}

// Linux XP2 RVA 0x2c4c480
void Manager::FindResolutionOptions() {
    for (auto& r : resolutions) {
        const auto* d = find_definition(definitions, r.type);
        if (!d) throw std::logic_error("missing resolution definition");
        r.FindResolutionOptions(*this, *d);
    }
}

// Partial. Regular sessions reject non-player resolution targets.
// Linux XP2 RVA 0x2c4b460
void Manager::OnNewPhaseStarted(Int previous, Random& gameplay) {
    if (!has_player_manager) return;
    if (segment == Congress::regular) {
        last_regular = current_turn;
        emit(*this, Signal::regular_start);
        std::set<Int> prior;
        for (const auto& r : resolutions) {
            prior.insert(r.type);
            history[r.type].Copy(r);
        }
        resolutions.clear();

        std::vector<Hash> candidates;
        for (const auto& d : definitions) {
            if (d.earliest && *d.earliest > chronology) continue;
            if (d.latest && *d.latest < chronology) continue;
            candidates.push_back(d.hash);
        }
        // The engine starts with all bits set. Only a successful processor call
        // replaces that mask with the returned hashes, even for an empty result.
        const auto allowed = validate_resolutions ? validate_resolutions(candidates) : std::nullopt;
        std::vector<Int> pool, injections;
        for (const auto& d : definitions) {
            if (allowed && std::ranges::find(*allowed, d.hash) == allowed->end()) continue;
            (d.injection ? injections : pool).push_back(d.id);
        }
        const auto count = std::min<std::size_t>(2, pool.size());
        const auto draws = std::min(count + 1, pool.size());
        std::vector<Int> drawn;
        for (std::size_t i = 0; i < draws; ++i) drawn.push_back(RemoveAtRandom(pool, gameplay));
        auto append = [&](Int type) {
            const auto* d = find_definition(definitions, type);
            if (!d || !d->player_target) throw std::logic_error("unsupported resolution target kind");
            resolutions.emplace_back(type).Reset(false);
        };
        for (std::size_t i = 0; i < draws && resolutions.size() < count; ++i) {
            if (i == 0 && draws > count && prior.contains(drawn[i])) continue;
            append(drawn[i]);
        }
        if (!injections.empty()) append(RemoveAtRandom(injections, gameplay));

        auto old = std::move(discussions);
        discussions.clear();
        for (auto& d : old) {
            const auto* e = DiscussionToEmergency(d);
            if (e && !e->expired && !e->complete && e->target != -1 && d.passed != 0)
                discussions.push_back(std::move(d));
        }
        FindDiscussionInjections(gameplay);
        FindResolutionOptions();
        StoreFavorEnteringCongress();
        emit(*this, Signal::regular_ready);
    } else if (segment == Congress::special) {
        last_special = current_turn;
        emit(*this, Signal::special_start);
        emit(*this, Signal::special_event);
        auto old = std::move(discussions);
        discussions.clear();
        for (auto& d : old) {
            const auto same = [&](const Discussion& saved) {
                return saved.target == d.target && saved.type == d.type;
            };
            if (std::ranges::none_of(discussions, same)) discussions.push_back(std::move(d));
        }
        for (const auto& d : discussions) {
            const auto* e = DiscussionToEmergency(d);
            if (!e || e->end != -1 || e->expired) continue;
            if (emergency_manager) emergency_manager->PrepareEmergencyForCongress(e->target, e->type);
            else if (prepare_emergency) prepare_emergency(e->target, e->type);
        }
        StoreFavorEnteringCongress();
        emit(*this, Signal::special_ready);
    } else if (static_cast<Hash>(previous) == Congress::regular ||
               static_cast<Hash>(previous) == Congress::special) {
        emit(*this, Signal::closed);
        for (auto id : alive_majors) emit(*this, Signal::notify_results, id);
    }
}

// Linux XP2 RVA 0x2c4cbd0
void Manager::GetDiscussionsToApplyThisTurn(std::vector<Discussion*>& result) {
    result.clear();
    for (auto& d : discussions) {
        const auto* e = DiscussionToEmergency(d);
        if (e && !e->expired && e->end == -1) result.push_back(&d);
    }
}

// Linux XP2 RVA 0x2c4cd30
void Manager::ApplyDiscussion(Discussion& d) {
    d.applied_turn = current_turn;
    Int total = 0, member_support = 0;
    for (auto n : d.votes) total = add(total, n);
    const auto* found = DiscussionToEmergency(d);
    if (found) {
        for (auto id : found->members) member_support = add(member_support, std::max(0, d.votes.at(id)));
    }
    d.passed = total > 0 && member_support != 0;
    if (!found) return;
    auto& e = *emergencies.EditEmergency(found->target, found->type);
    if (d.passed) {
        for (Int i = 0; i < 64; ++i) {
            if (d.votes[i] > 0) continue;
            if (emergency_manager) emergency_manager->RejectEmergency(i, d.target, e.type);
            else if (reject_emergency) reject_emergency(i, d.target, e.type);
        }
        if (e.adjusted_duration) {
            e.start = current_turn;
            e.end = add(add(current_turn, *e.adjusted_duration), 1);
        }
    } else {
        e.complete = true;
        e.end = e.start;
    }
}

// Linux XP2 RVA 0x2c4cf40
void Manager::RefundVotes(const Discussion& d) {
    for (Int id : alive_majors) {
        const auto count = d.GetPlayerVotes(id);
        if (d.passed ? count > 0 : count < 0) continue;
        players.at(id).ChangeDiplomaticFavor(rules.GetFavorCostOfVotes(count), 9);
    }
}

// Linux XP2 RVA 0x2c4c9b0
void Manager::RefundVotes(const Resolution& r) {
    for (Int id : alive_majors) {
        auto& p = players.at(id);
        auto cost = [&] { return rules.GetFavorCostOfVotes(r.GetPlayerVotes(id)); };
        if (r.GetSelectedOption(id) != r.GetSelectedOption()) {
            p.ChangeDiplomaticFavor(cost(), 9);
        } else if (!r.DidPlayerChooseWinningTarget(id)) {
            p.ChangeDiplomaticFavor(cost() / 2, 9);
        } else {
            const Int percent = p.GetResolutionEffectRefundPercent(r.type, r.GetSelectedOption());
            if (percent) p.ChangeDiplomaticFavor(mul(cost(), percent) / 100, 9);
            if (change_victory_points) change_victory_points(p, 1);
            else p.victory_points_q8 = add(p.victory_points_q8, 256);
        }
    }
}

// Linux XP2 RVA 0x2c4c750
void Manager::ApplyResolution(const Resolution& r) {
    const auto* def = find_definition(definitions, r.type);
    if (!def || !def->player_target || !r.target)
        throw std::logic_error("missing resolution effect target");
    const Int target = r.target->final_target;
    for (const auto& effect : def->effects) {
        if (r.GetSelectedOption() == effect.option && attach_modifier)
            attach_modifier(effect.modifier, target, true);
    }
}

// Linux XP2 RVA 0x2c4c4d0
void Manager::OnPhaseEnded() {
    if (!IsInSession()) return;
    if (segment == Congress::regular) {
        emit(*this, Signal::remove_effects);
        for (auto& r : resolutions) r.CalculateWinningPlayer(*this);
        for (auto& r : resolutions) {
            emit(*this, Signal::resolved, r.type);
            emit(*this, Signal::apply_resolution, r.type);
            ApplyResolution(r);
            RefundVotes(r);
        }
    }
    std::vector<Discussion*> pending;
    GetDiscussionsToApplyThisTurn(pending);
    for (auto* d : pending) {
        if (segment == Congress::regular) {
            const auto* e = DiscussionToEmergency(*d);
            if (!e || e->target != -1) continue;
            for (Int id : e->members) if (d->votes.at(id) == 0) d->votes[id] = -1;
        }
        ApplyDiscussion(*d);
        RefundVotes(*d);
    }
}

} // namespace c6::congress

#include "c6/emergency.hpp"

#include "c6/city_transfer.hpp"
#include "c6/stats.hpp"
#include "c6/fortify.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::congress {
namespace {
std::vector<Int> ranked(const Emergency& e) {
    std::vector<Int> order;
    for (auto id : e.members) if (e.scores.at(id) > 0) order.push_back(id);
    const auto higher = [&](Int a, Int b) { return e.scores[a] > e.scores[b]; };
    // The order of ties is observable at either bracket boundary. At most
    // 64 members participate. XP2 partitions spans above 32 before the
    // stable insertion pass, sampling nine scores for spans above 41.
    const auto partition = [&](auto&& self, std::span<Int> ids) -> void {
        const auto n = ids.size();
        if (n <= 32) return;
        const auto median = [&](std::size_t a, std::size_t b, std::size_t c) {
            if (higher(ids[b], ids[a])) std::swap(ids[a], ids[b]);
            if (higher(ids[c], ids[b])) std::swap(ids[b], ids[c]);
            if (higher(ids[b], ids[a])) std::swap(ids[a], ids[b]);
        };
        const auto mid = n / 2;
        if (n > 41) {
            const auto step = n / 8;
            median(0, step, 2 * step);
            median(mid - step, mid, mid + step);
            median(n - 1 - 2 * step, n - 1 - step, n - 1);
            median(step, mid, n - 1 - step);
        } else {
            median(0, mid, n - 1);
        }
        const auto pivot = e.scores[ids[mid]];
        auto first = mid, last = mid + 1;
        auto left = first, right = last;
        // Gather scores equal to the pivot in [first, last). Once one
        // scan finishes, rotate this block to make room for the other.
        for (;;) {
            while (right < n && e.scores[ids[right]] <= pivot) {
                if (e.scores[ids[right]] == pivot) std::swap(ids[last++], ids[right]);
                ++right;
            }
            while (left && e.scores[ids[left - 1]] >= pivot) {
                --left;
                if (e.scores[ids[left]] == pivot) std::swap(ids[--first], ids[left]);
            }
            if (!left && right == n) break;
            if (!left) {
                if (right != last) std::swap(ids[first], ids[last]);
                ++last;
                std::swap(ids[first++], ids[right++]);
            } else if (right == n) {
                if (left != first) std::swap(ids[left - 1], ids[first - 1]);
                --left;
                std::swap(ids[--first], ids[--last]);
            } else {
                std::swap(ids[--left], ids[right++]);
            }
        }
        self(self, ids.first(first));
        self(self, ids.subspan(last));
    };
    partition(partition, order);
    std::stable_sort(order.begin(), order.end(), higher);
    return order;
}

template<class Store>
auto lookup(Store& store, Int target, Int type) -> decltype(&store.entries.front()) {
    for (auto& e : store.entries)
        if (e.target == target && (type == -1 || e.type == type) && !e.expired) return &e;
    for (auto& e : store.evaluating)
        if (e.target == target && e.type == type) return &e;
    return nullptr;
}

bool visible_this_turn(const Emergency& e, Int turn) {
    return !e.complete || (e.end == static_cast<Int>(static_cast<Hash>(turn) - 1) && e.start != e.end);
}
} // namespace

// Linux XP2 RVA 0x292ea20
const Emergency* EmergencyStore::GetEmergency(Int target, Int type) const {
    return lookup(*this, target, type);
}

// Linux XP2 RVA 0x292e830
Emergency* EmergencyStore::EditEmergency(Int target, Int type) {
    return lookup(*this, target, type);
}

// Linux XP2 RVA 0x292eb20
const Emergency* EmergencyStore::GetEmergency(Int target, Int type, Int start) const {
    for (const auto& e : entries)
        if (e.target == target && (type == -1 || type == e.type) && e.start == start) return &e;
    return nullptr;
}

// Linux XP2 RVA 0x292e950
Emergency* EmergencyStore::EditEmergency(Int target, Int type, Int start) {
    for (auto& e : entries)
        if (e.target == target && (type == -1 || type == e.type) && e.start == start) return &e;
    return nullptr;
}

// Linux XP2 RVA 0x292ebc0
const Emergency* EmergencyStore::GetEmergency(Key key) const {
    const auto [target, type, start] = key;
    return start == -1 ? GetEmergency(target, type) : GetEmergency(target, type, start);
}

// Linux XP2 RVA 0x292ea00
Emergency* EmergencyStore::EditEmergency(Key key) {
    const auto [target, type, start] = key;
    return start == -1 ? EditEmergency(target, type) : EditEmergency(target, type, start);
}

// Linux XP2 RVA 0x292eee0
void EmergencyStore::EditPlayersEmergencies(std::vector<Emergency*>& result, Int player) {
    result.clear();
    for (auto& e : entries) if (!e.expired && e.ContainsPlayerID(player)) result.push_back(&e);
}

// Linux XP2 RVA 0x292ebe0
void EmergencyStore::GetPlayersEmergencies(std::vector<const Emergency*>& result, Int player) const {
    result.clear();
    for (const auto& e : entries) if (!e.expired && e.ContainsPlayerID(player)) result.push_back(&e);
}

// Linux XP2 RVA 0x292ecf0
std::vector<const Emergency*> EmergencyStore::GetPlayersEmergencies(Int player, Int type) const {
    std::vector<const Emergency*> result;
    for (const auto& e : entries)
        if (!e.expired && (type == -1 || type == e.type) && e.ContainsPlayerID(player))
            result.push_back(&e);
    return result;
}

// Linux XP2 RVA 0x292edf0
std::vector<const Emergency*> EmergencyStore::GetPlayersCompletedEmergencies(Int player, Int type) const {
    std::vector<const Emergency*> result;
    for (const auto& e : entries)
        if (e.type == type && e.ContainsPlayerID(player) && e.complete) result.push_back(&e);
    return result;
}

// Linux XP2 RVA 0x292efa0
void EmergencyStore::GetCurrentEmergencies(std::vector<const Emergency*>& result, Int turn) const {
    result.clear();
    for (const auto& e : entries)
        if (visible_this_turn(e, turn) && e.end != -1) result.push_back(&e);
}

// Linux XP2 RVA 0x292f080
void EmergencyStore::GetPendingEmergencies(std::vector<const Emergency*>& result, Int turn) const {
    result.clear();
    for (const auto& e : entries)
        if (visible_this_turn(e, turn) && e.end == -1) result.push_back(&e);
}

Emergency& EmergencyStore::operator[](std::pair<Int, Int> key) {
    if (auto* e = EditEmergency(key.first, key.second)) return *e;
    auto& e = entries.emplace_back();
    e.target = key.first;
    e.type = key.second;
    return e;
}

// Linux XP2 RVA 0x206dd10
std::span<const Hash> Emergency::GetData(Int kind) const {
    return data_type == kind ? std::span<const Hash>{data} : std::span<const Hash>{};
}

// Linux XP2 RVA 0x292e7d0
Hash Emergency::GetNumMembers() const {
    return static_cast<Hash>(members.size());
}

// Linux XP2 RVA 0x292eca0
bool Emergency::ContainsPlayerID(Int player) const {
    return target == player || std::ranges::find(members, player) != members.end();
}

// Linux XP2 RVA 0x292f240
bool Emergency::HasPlayerExamined(Int player) const {
    if (target == player) return examined.at(examined.size() - 1);
    auto it = std::ranges::find(members, player);
    return it == members.end() || examined.at(it - members.begin());
}

// Linux XP2 RVA 0x2930da0
void Emergency::SetPlayerExamined(Int player, bool value) {
    if (examined.size() != members.size() + 1) return;
    if (target == player) examined.back() = value;
    else if (auto it = std::ranges::find(members, player); it != members.end())
        examined[it - members.begin()] = value;
}

// Linux XP2 RVA 0x292e7e0
bool Emergency::IsGoalCompleted() const {
    return std::find(goals.begin(), goals.end(), false) == goals.end();
}

// Linux XP2 RVA 0x29338f0
bool Emergency::IsActive() const {
    return !complete && !expired && end != -1;
}

// Linux XP2 RVA 0x2932980
Int Emergency::GetTurnsRemaining(Int turn) const {
    return static_cast<Int>(static_cast<Hash>(end) - turn);
}

// Linux XP2 RVA 0x2430320
Int Emergency::GetPlayerScore(Int player) const {
    return static_cast<Hash>(player) < scores.size() ? scores[player] : 0;
}

// Linux XP2 RVA 0x2930a10
bool Emergency::IsPlayerInFirstPlace(Int player) const {
    Int best = 0, own = 0;
    for (auto id : members) {
        if (id == player) own = scores.at(id);
        best = std::max(best, scores.at(id));
    }
    return own > 0 && own == best;
}

// Linux XP2 RVA 0x2930ad0
bool Emergency::IsPlayerInTopScoreBracket(Int player) const {
    const auto order = ranked(*this);
    auto it = std::ranges::find(order, player);
    return it != order.end() && static_cast<std::size_t>(it - order.begin()) <= order.size() / 4;
}

// Linux XP2 RVA 0x2930c30
bool Emergency::IsPlayerInBottomScoreBracket(Int player) const {
    const auto order = ranked(*this);
    auto it = std::ranges::find(order, player);
    const auto rank = static_cast<std::size_t>(it - order.begin());
    return it != order.end() && rank > order.size() / 4 && rank <= order.size() / 2;
}

// Linux XP2 RVA 0x2933880
Int Emergency::GetPlayerTier(Int player) const {
    if (!ContainsPlayerID(player) || !scores.at(player)) return -1;
    if (IsPlayerInFirstPlace(player)) return 1;
    if (IsPlayerInTopScoreBracket(player)) return 2;
    return IsPlayerInBottomScoreBracket(player) ? 3 : 0;
}

} // namespace c6::congress

namespace c6::emergency {
namespace {
constexpr Hash duration_scaling = 0xafc894aa;
constexpr Hash religious = 0x7088855a, religious_goal = 0xda9861cd;
constexpr Hash occupation = 0x61a4d669, capture = 0x193aa34e;

Int sum(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
Int difference(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) - b); }
Int product(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) * b); }

bool human(const Manager& m, Int id) {
    auto it = m.diplomacy.players.find(id);
    return it != m.diplomacy.players.end() && !it->second.ai;
}

const Definition* definition(const Manager& m, const Instance* e) {
    if (!e || e->type == -1) return nullptr;
    auto it = m.definitions.find(e->type);
    return it == m.definitions.end() ? nullptr : &it->second;
}

void configure(Instance& e, const Definition& d, const eras::Speed& speed) {
    e.hostile = d.hostile;
    e.adjusted_duration = speed.AdjustForGameSpeed(d.duration, duration_scaling);
}

bool met(const Manager& m, Int id, Int target) {
    auto it = m.relations.find(id);
    if (it != m.relations.end() && target >= 0) return it->second->met.at(target);
    auto p = m.congress.players.find(id);
    return p != m.congress.players.end() && p->second.met.contains(target);
}

std::vector<Int> invitees(const Manager& m, const Instance& e, const Definition& d) {
    std::vector<Int> result;
    for (Int id : m.congress.alive_majors) {
        if (!met(m, id, e.target) || !m.effects.requirements(e, id, d.member_requirements)) continue;
        if (*d.hostile && m.teams.at(id) == m.teams.at(e.target)) continue;
        result.push_back(id);
    }
    return result;
}

void both_directions(Manager& m, Instance* e, Relation relation, bool enable) {
    if (!e || !m.effects.relation) return;
    for (std::size_t i = 0; i < e->members.size(); ++i) {
        for (std::size_t j = e->members.size(); j > i + 1; --j) {
            auto a = e->members[i], b = e->members[j - 1];
            m.effects.relation(relation, a, b, enable);
            m.effects.relation(relation, b, a, enable);
        }
    }
}

void end_friendship(Manager& m, Int player, Int target) {
    m.friendships.erase({player, target});
    if (m.effects.relation) m.effects.relation(Relation::end_friendship, player, target, false);
}

void change_score(Manager& m, Int player, std::optional<Int> target, Int type, Int amount) {
    for (auto& e : m.congress.emergencies.entries) {
        // The native listeners do not test the lockout-expired flag.
        if (e.complete || e.end == -1 || e.type != type || !e.ContainsPlayerID(player) ||
            player == e.target || (target && *target != e.target)) continue;
        e.scores.at(player) = sum(e.scores.at(player), amount);
    }
}

template<class Count>
void score_assets(Manager& m, const ScoreSource& source, Count count) {
    if (!source.source) return;
    for (auto id : m.congress.alive_majors) {
        const auto& player = *m.scores.at(id);
        Int n = count(player, *source.source);
        if (!n) {
            for (auto type : source.replacements) n = sum(n, count(player, type));
        }
        if (n > 0) m.ChangePlayerScore(id, source.type, product(n, source.amount));
    }
}
} // namespace

Manager::Manager(congress::Manager& session, diplomacy::Manager& game)
    : congress(session), diplomacy(game) {
    if (session.emergency_manager) throw std::logic_error("duplicate emergency manager");
    session.emergency_manager = this;
}

Manager::~Manager() {
    congress.emergency_manager = nullptr;
}

Instance& Manager::add(Int target, Int type) {
    auto& e = congress.emergencies[{target, type}];
    if (const auto* d = definition(*this, &e)) configure(e, *d, speed);
    return e;
}

// Linux XP2 RVA 0x292f5c0
void Manager::StartEmergency(Int target, Int type, Int turn,
                             const std::function<void(Instance&)>& setup) {
    auto& store = congress.emergencies;
    if (!enabled || store.GetEmergency(target, type)) return;
    const auto& d = definitions.at(type);
    if (d.target_requirements.empty()) return;

    Instance provisional{target, type};
    setup(provisional);
    store.evaluating.push_back(provisional);
    const auto& candidate = store.evaluating.back();
    auto player = diplomacy.players.find(target);
    if ((target == -1 || (player != diplomacy.players.end() && player->second.major && d.hostile))
        && effects.requirements(candidate, target, d.target_requirements)) {
        auto members = target == -1 ? congress.alive_majors : invitees(*this, candidate, d);
        if (members.size() > 1) {
            Instance e{target, type, turn, -1, false, false, std::move(members)};
            configure(e, d, speed);
            setup(e);
            store.entries.push_back(std::move(e));
        }
    }
    store.evaluating.clear();
}

// Linux XP2 RVA 0x2933580
void Manager::ExpandEmergencyInvitees(Instance* e) {
    const auto* d = definition(*this, e);
    if (d && diplomacy.players.contains(e->target) && d->hostile)
        e->members = invitees(*this, *e, *d);
}

// Linux XP2 RVA 0x2933560
void Manager::PrepareEmergencyForCongress(Int target, Int type) {
    ExpandEmergencyInvitees(congress.emergencies.EditEmergency(target, type));
}

// Linux XP2 RVA 0x29309e0
void Manager::PlayerGlancedAtEmergency(Int player, Instance* e) {
    if (e) e->SetPlayerExamined(player, true);
}

// Linux XP2 RVA 0x2930920
void Manager::RejectEmergency(Int player, Int target, Int type) {
    auto* e = congress.emergencies.EditEmergency(target, type);
    if (!e || !e->ContainsPlayerID(player)) return;
    auto it = std::ranges::find(e->members, player);
    if (it == e->members.end()) return;
    PlayerGlancedAtEmergency(player, e);
    e->members.erase(it);
    if (effects.dispatch) effects.dispatch(Signal::rejected, *e);
}

// Linux XP2 RVA 0x292d0d0
Int Manager::ConfirmEmergency(const Instance* e, bool check_goal) const {
    if (!e) return -1;
    const auto& d = definitions.at(e->type);
    const auto plots = e->GetData(0);
    if (plots.empty()) return -1;
    if (check_goal) {
        if (d.goal_trigger != religious && d.goal_trigger != religious_goal) return -1;
        return city_at(plots.front()) ? -1 : 3;
    }
    if (d.trigger != capture && d.trigger != occupation && d.trigger != religious) return -1;
    const auto* city = city_at(plots.front());
    if (!city) return 3;
    if (d.trigger == capture && city->key.owner != e->target) return 2;
    if (d.trigger != religious) {
        if (city->key.owner == city->identity.original_owner) return 0;
        if (city->key.owner == city_transfer::GetOwnerBeforeOccupation(*city)) return 1;
    }
    return -1;
}

// Linux XP2 RVA 0x292f2c0
void Manager::FillEmergency(Instance* e) {
    if (!e) return;
    const auto& d = definitions.at(e->type);
    const auto plots = e->GetData(0);
    switch (d.trigger) {
    case 0x9a428a94: case 0xb8f3b387: case 0x48ed2676: case 0x5fe7d949:
    case 0x4822d7a8: case 0x63e0b202:
        e->goals.assign(1, false);
        break;
    case 0xa4fb4f0f: case occupation:
        if (!plots.empty()) {
            const auto* city = city_at(plots.front());
            if (city && city->key.owner == e->target) {
                e->data.resize(1);
                e->goals.assign(1, false);
                break;
            }
        }
        [[fallthrough]];
    case 0x6134199e: case 0xf4a7407b:
        if (auto capital = capital_plot(e->target)) {
            e->data.assign(1, *capital);
            e->goals.assign(1, false);
        } else {
            e->data.clear();
            e->goals.clear();
        }
        e->data_type = 0;
        break;
    case capture:
        if (!plots.empty()) {
            e->data.resize(1);
            e->goals.assign(1, false);
            e->data_type = 0;
        }
        break;
    case religious:
        if (!plots.empty()) {
            const auto plot = plots.front();
            const auto n = speed.AdjustForGameSpeed(d.duration, duration_scaling) / 2 + 1;
            if (n < 0) throw std::invalid_argument("negative religious goal count");
            e->data.assign(n, plot);
            e->goals.assign(n, false);
        }
        break;
    }
}

// Linux XP2 RVA 0x292fcb0
void Manager::ApplyBuffs(Instance* e) {
    const auto* d = definition(*this, e);
    if (!d || !effects.attach) return;
    for (const auto& modifier : d->buffs) effects.attach(*e, modifier, true);
}

// Linux XP2 RVA 0x2930290
void Manager::RemoveBuffs(Instance* e) {
    const auto* d = definition(*this, e);
    if (!d || d->buffs.empty() || !effects.owned) return;
    for (const auto& modifier : effects.owned(*e)) {
        const auto hash = initialization::MakeHash(modifier.name.c_str());
        for (const auto& buff : d->buffs) {
            if (initialization::MakeHash(buff.c_str()) != hash) continue;
            effects.clear(modifier.id);
            break;
        }
    }
}

// Linux XP2 RVA 0x2930480
void Manager::ApplyRewards(Instance* e, bool success) {
    const auto* d = definition(*this, e);
    if (!d || !effects.attach) return;
    for (const auto& reward : d->rewards) {
        if (reward.success == success) effects.attach(*e, reward.modifier, true);
    }
}

// Linux XP2 RVA 0x292fe20
void Manager::ApplyPeace(Instance* e) {
    if (!e) return;
    for (std::size_t i = 0; i < e->members.size(); ++i) {
        auto a = e->members[i];
        for (std::size_t j = i + 1; j < e->members.size(); ++j) {
            auto b = e->members[j];
            if (!relations.at(a)->at_war.at(b)) continue;
            if (effects.relation) effects.relation(Relation::peace, a, b, true);
        }
    }
}

// Linux XP2 RVA 0x292fed0
void Manager::ApplyWar(Instance* e) {
    if (!e) return;
    auto target = e->target;
    for (auto id : e->members) {
        if (friendships.contains({id, target})) {
            end_friendship(*this, id, target);
            end_friendship(*this, target, id);
        }
        auto& player = *relations.at(id);
        if (player.allied.at(target)) {
            player.allied[target] = false;
            if (effects.relation) effects.relation(Relation::end_alliance, id, target, false);
            relations.at(target)->allied.at(id) = false;
            if (effects.relation) effects.relation(Relation::end_alliance, target, id, false);
        }
        // DeclareWarOn(target, 0x1f4de45, true, false, false).
        if (!player.at_war.at(target) && effects.relation)
            effects.relation(Relation::war, id, target, true);
    }
}

// Linux XP2 RVA 0x2930050
void Manager::ApplyNotDeclaredFriends(Instance* e) {
    if (!e) return;
    for (auto id : e->members) {
        if (friendships.contains({id, e->target})) end_friendship(*this, id, e->target);
    }
}

// Linux XP2 RVA 0x29300e0
void Manager::ApplyOpenBorders(Instance* e) {
    both_directions(*this, e, Relation::borders, true);
}

// Linux XP2 RVA 0x2930760
void Manager::RemoveOpenBorders(Instance* e) {
    both_directions(*this, e, Relation::borders, false);
}

// Linux XP2 RVA 0x2930190
void Manager::ApplySharedVis(Instance* e) {
    both_directions(*this, e, Relation::visibility, true);
}

// Linux XP2 RVA 0x2930810
void Manager::RemoveSharedVis(Instance* e) {
    both_directions(*this, e, Relation::visibility, false);
}

// Linux XP2 RVA 0x2930220
void Manager::TargetNeedsToLookAtEmergency(Instance* e) {
    if (!e) return;
    e->examined.resize(e->members.size() + 1);
    e->SetPlayerExamined(e->target, false);
}

// Linux XP2 RVA 0x29308a0
void Manager::MembersNeedToLookAtEmergency(Instance* e) {
    if (!e) return;
    e->examined.resize(e->members.size() + 1);
    for (auto id : e->members) e->SetPlayerExamined(id, false);
}

// Linux XP2 RVA 0x2939020
EmergencySignal::EmergencySignal(Int id, const Instance& e, Hash kind)
    : target(e.target), type(e.type), start(e.start), player(id), event(kind) {}

// Linux XP2 RVA 0x292d280
void Manager::ApplyEmergency(Instance* e) {
    if (!e) return;
    FillEmergency(e);
    ApplyBuffs(e);
    const auto* d = definition(*this, e);
    if (!d) return;
    if (d->peace) ApplyPeace(e);
    if (d->war) ApplyWar(e);
    if (d->end_friendship) ApplyNotDeclaredFriends(e);
    if (d->open_borders) ApplyOpenBorders(e);
    if (d->shared_visibility) ApplySharedVis(e);
    TargetNeedsToLookAtEmergency(e);
    if (effects.notify) {
        for (auto id : congress.alive_majors) {
            if (!human(*this, id) || id == e->target) continue;
            Hash kind = 0xb5dc4ce3;
            if (!d->hostile.value_or(true))
                kind = met(*this, id, e->target) ? 0xf230ce09 : 0x486ae980;
            effects.notify(id, kind, *e, -1);
        }
    }
    if (effects.dispatch) effects.dispatch(Signal::started, *e);
    for (auto id : e->members) {
        if (human(*this, id)) signals.emplace_front(id, *e, start_event);
        if (auto it = stats.find(id); it != stats.end()) it->second->ChangeEmergenciesJoined(1);
    }
    if (human(*this, e->target)) signals.emplace_front(e->target, *e, start_event);
}

// Linux XP2 RVA 0x292db40
void Manager::RemoveEmergency(Instance* e, bool success, Int turn) {
    if (!e) return;
    RemoveBuffs(e);
    ApplyRewards(e, success);
    const auto* d = definition(*this, e);
    if (!d) return;
    if (d->open_borders) RemoveOpenBorders(e);
    if (d->shared_visibility) RemoveSharedVis(e);
    MembersNeedToLookAtEmergency(e);
    TargetNeedsToLookAtEmergency(e);
    if (effects.notify) {
        for (auto id : congress.alive_majors) {
            if (!human(*this, id)) continue;
            Hash kind = 0x61a7540c;
            if (d->hostile.value_or(true)) {
                if (id == e->target) kind = success ? 0x488e63f4 : 0x9568b110;
                else kind = success ? 0x2ddcd4d1 : 0x72845674;
            }
            effects.notify(id, kind, *e, -1);
        }
    }
    e->complete = true;
    e->end = difference(turn, 1);
    if (effects.dispatch) effects.dispatch(Signal::ended, *e);
    for (auto id : e->members) {
        if (human(*this, id)) signals.emplace_front(id, *e, member_end);
    }
    if (human(*this, e->target)) signals.emplace_front(e->target, *e, target_end);
}

// Linux XP2 RVA 0x2931b70
void Manager::OnPlayerTurnStarted(Int player) {
    if (!human(*this, player) || !effects.report) return;
    for (const auto& s : signals) {
        if (s.player != player) continue;
        if (s.event == start_event) effects.report(start_event, s.target, s.type, s.start);
        effects.report(update_event, s.target, s.type, s.start);
    }
}

// Linux XP2 RVA 0x2931cb0
void Manager::OnPlayerDestroyed(Int player) {
    std::vector<Instance*> affected;
    congress.emergencies.EditPlayersEmergencies(affected, player);
    for (auto* e : affected) {
        if (e->target == player) continue;
        for (auto it = e->members.begin(); it != e->members.end();) {
            if (*it != player) {
                ++it;
                continue;
            }
            it = e->members.erase(it);
            if (effects.dispatch) effects.dispatch(Signal::member_lost, *e);
        }
    }
}

// Linux XP2 RVA 0x292c470
void Manager::DoTurn(Int turn) {
    if (!enabled) return;
    std::vector<Instance*> snapshot;
    for (auto& e : congress.emergencies.entries) snapshot.push_back(&e);
    signals.clear();
    for (auto* e : snapshot) {
        if (e->expired) continue;
        const auto* d = definition(*this, e);
        if (!d) continue;
        const auto first = sum(e->start, 1);
        if (e->end == -1) {
            if (!d->hostile.has_value() || !d->no_congress) continue;
            e->end = sum(first, speed.AdjustForGameSpeed(d->duration, duration_scaling));
        }
        if (first == turn && !e->complete) {
            if (e->GetNumMembers()) {
                const auto reason = ConfirmEmergency(e, false);
                if (reason == -1) {
                    ApplyEmergency(e);
                    continue;
                }
                for (auto id : e->members) {
                    if (human(*this, id) && effects.notify) effects.notify(id, 0x8c168dfc, *e, reason);
                }
            }
            e->complete = true;
            e->end = e->start;
            continue;
        }
        if (turn >= sum(e->end, d->lockout)) {
            e->expired = true;
            continue;
        }
        if (e->complete) continue;
        if (e->target != -1 && !diplomacy.players.at(e->target).alive) {
            std::fill(e->goals.begin(), e->goals.end(), true);
            RemoveEmergency(e, true, turn);
            continue;
        }
        if (!e->GetNumMembers() || e->failed) {
            RemoveEmergency(e, false, turn);
            continue;
        }

        std::size_t index = 0;
        for (Hash plot : e->GetData(0)) {
            const auto* city = city_at(plot);
            if (!city || (city->key.owner != e->target && d->goal_trigger != religious &&
                          d->goal_trigger != religious_goal)) e->goals.at(index) = true;
            ++index;
        }
        if (e->IsGoalCompleted()) {
            RemoveEmergency(e, true, turn);
        } else if (turn == e->end && !e->complete) {
            const bool success = !d->hostile.value_or(true);
            if (success) std::fill(e->goals.begin(), e->goals.end(), true);
            RemoveEmergency(e, success, turn);
        }
    }
}

// Linux XP2 RVA 0x2930e40
void Manager::ApplyFunctionToMatchingEmergencies(Int type, const std::function<void(Instance&)>& fn) {
    for (auto& e : congress.emergencies.entries)
        if (!e.goals.empty() && e.type == type && !e.complete && e.end != -1) fn(e);
}

// Linux XP2 RVA 0x2931930
void Manager::CheckNewReligiousGoal(Int type, Hash event_turn, Int current_turn) {
    ApplyFunctionToMatchingEmergencies(type, [&](Instance& e) {
        CheckReligiousProgress(e, event_turn, current_turn);
    });
}

// Linux XP2 RVA 0x2936a50
void Manager::CheckReligiousProgress(Instance& e, Hash event_turn, Int current_turn) {
    const auto religion = religion_created(e.target);
    if (static_cast<Int>(event_turn) <= sum(e.start, 1)) return;
    const auto plots = e.GetData(0);
    for (std::size_t i = 0; i < plots.size(); ++i) {
        if (e.goals.at(i)) continue;
        const auto* city = city_at(plots[i]);
        if (city && city->faith.GetMajorityReligion() != religion) e.goals[i] = true;
        else if (static_cast<Hash>(e.goals.size() - i) > static_cast<Hash>(e.GetTurnsRemaining(current_turn)))
            e.failed = true;
        break;
    }
}

// Linux XP2 RVA 0x2931de0
void Manager::ChangePlayerScore(Int player, Int target, Int type, Int amount) {
    change_score(*this, player, target, type, amount);
}

// Linux XP2 RVA 0x2931ee0
void Manager::ChangePlayerScore(Int player, Int type, Int amount) {
    change_score(*this, player, std::nullopt, type, amount);
}

// Linux XP2 RVA 0x29320b0
void Manager::ScoreOnMilitaryInEnemyTerritory(const ScoreSource& source,
        const std::map<Int, std::vector<UnitView>>& units,
        const std::function<std::optional<Int>(PlotCoord)>& plot_owner) {
    for (Int player : congress.alive_majors) {
        for (Int target : congress.alive_majors) {
            if (player == target) continue;
            for (const auto& view : units.at(player)) {
                if (!fortify::IsCombat(view.unit) || view.operations.IsDelayedDeath()) continue;
                if (plot_owner(view.operations.location) != target) continue;
                ChangePlayerScore(player, target, source.type, source.amount);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2932c10
void Manager::ScoreOnFavorPerTurn(const ScoreSource& source) {
    for (auto id : congress.alive_majors) {
        const auto favor = stats.at(id)->GetNewFavor();
        if (favor > 0) ChangePlayerScore(id, source.type, product(favor, source.amount));
    }
}

// Linux XP2 RVA 0x2932ce0
void Manager::ScoreOnCO2PerTurn(const ScoreSource& source, Int worst_last_turn) {
    for (auto id : congress.alive_majors) {
        const auto& p = congress.players.at(id);
        const auto amount = difference(worst_last_turn, difference(p.this_co2, p.last_co2));
        if (amount > 0) ChangePlayerScore(id, source.type, product(amount, source.amount));
    }
}

// Linux XP2 RVA 0x2932dd0
void Manager::ScoreOnBadCO2PerTurn(const ScoreSource& source) {
    for (auto id : congress.alive_majors) {
        const auto& p = congress.players.at(id);
        const auto excess = difference(difference(p.this_co2, p.last_co2), congress.average_last_co2);
        if (excess <= 0) continue;
        const float value = (static_cast<float>(source.amount) * 0.001f) * static_cast<float>(excess);
        const auto points = value >= 0x1p31f || value < -0x1p31f ? std::numeric_limits<Int>::min()
                                                               : static_cast<Int>(value);
        ChangePlayerScore(id, source.type, points);
    }
}

// Linux XP2 RVA 0x29331f0
void Manager::ScoreFromBuilding(const ScoreSource& source) {
    score_assets(*this, source, [](const score::Player& p, Int type) {
        return p.GetNumBuildings(type);
    });
}

// Linux XP2 RVA 0x29333a0
void Manager::ScoreFromDistrict(const ScoreSource& source) {
    score_assets(*this, source, [](const score::Player& p, Int type) {
        return p.GetNumDistrictsOfType(type, false, false, true);
    });
}

} // namespace c6::emergency

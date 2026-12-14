#include "c6/emergency.hpp"

#include "c6/city_transfer.hpp"
#include "c6/stats.hpp"
#include "c6/relations.hpp"
#include "c6/deals.hpp"
#include "c6/healing.hpp"
#include "c6/fortify.hpp"
#include "c6/world_turn.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::congress {
namespace {
template<class Compare>
std::vector<Int> ranked(const Emergency& e, Compare compare) {
    std::vector<Int> order;
    for (auto id : e.members) if (e.scores.at(id) > 0) order.push_back(id);
    const auto higher = [&](Int a, Int b) { return compare({a, e.scores[a]}, {b, e.scores[b]}); };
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

// Linux XP2 RVA 0x206dd30
std::span<const Hash>::iterator Emergency::GetDataEnd() const {
    return std::span<const Hash>{data}.end();
}

// Linux XP2 RVA 0x206dd50
Int Emergency::GetTarget() const {
    return target;
}

// Linux XP2 RVA 0x208e950
bool Emergency::IsComplete() const {
    return complete;
}

// Linux XP2 RVA 0x208e960
Int Emergency::GetType() const {
    return type;
}

// Linux XP2 RVA 0x2427f30
std::vector<Int>::const_iterator Emergency::GetMemberPlayersEnd() const {
    return members.end();
}

// Linux XP2 RVA 0x272eb70
std::string Emergency::GetStringData(Hash index) const {
    return index < strings.size() ? strings[index] : std::string{};
}

// Linux XP2 RVA 0x2930a00
std::vector<Int>::const_iterator Emergency::GetMemberPlayers() const {
    return members.begin();
}

// Linux XP2 RVA 0x2939630
Int Emergency::GetStartingTurn() const {
    return start;
}

// Linux XP2 RVA 0x2c4f5c0
bool Emergency::IsExpired() const {
    return expired;
}

// Linux XP2 RVA 0x2c4f800
Int Emergency::GetEndingTurn() const {
    return end;
}

// Linux XP2 RVA 0x29379b0
bool Emergency::HigherTopScore(ScoreEntry a, ScoreEntry b) {
    return a.second > b.second;
}

// Linux XP2 RVA 0x2938290
bool Emergency::HigherBottomScore(ScoreEntry a, ScoreEntry b) {
    return a.second > b.second;
}

// Linux XP2 RVA 0x206dd10
std::span<const Hash> Emergency::GetData(Int kind) const {
    const std::span<const Hash> range{data};
    return data_type == kind ? range : range.last(0);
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
    const auto order = ranked(*this, HigherTopScore);
    auto it = std::ranges::find(order, player);
    return it != order.end() && static_cast<std::size_t>(it - order.begin()) <= order.size() / 4;
}

// Linux XP2 RVA 0x2930c30
bool Emergency::IsPlayerInBottomScoreBracket(Int player) const {
    const auto order = ranked(*this, HigherBottomScore);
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

// Linux XP2 RVA 0x292a390
const Manager* Manager::Get(const components::Game& game) {
    const auto* slot = dynamic_cast<const components::EmergencyComponent*>(game.GetComponentByIndex(game.emergency_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x292b2c0
Events* Manager::EditParent() { return events; }

// Linux XP2 RVA 0x203bad0
const Definition* Manager::At(Hash index) const {
    if (index >= size()) return nullptr;
    const auto it = definitions.find(static_cast<Int>(index));
    return it == definitions.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2159810
const Definition* Manager::Find(Hash value) const {
    if (value < size()) return At(value);
    for (const auto& [id, def] : definitions)
        if (def.hash == value && value != UINT32_MAX) return &def;
    return nullptr;
}

// Linux XP2 RVA 0x22c55d0
Hash Manager::size() const { return static_cast<Hash>(definitions.size()); }

// Linux XP2 RVA 0x2938820
Hash Manager::GetCount() const { return size(); }

// Linux XP2 RVA 0x242d850
Int Manager::FindEmergencyIndex(Hash value) const {
    const auto id = static_cast<Int>(value);
    if (definitions.contains(id)) return id;
    for (const auto& [index, def] : definitions)
        if (def.hash == value && value != UINT32_MAX) return index;
    return -1;
}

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

// Linux XP2 RVA 0x292a4c0
Manager::Manager(congress::Manager& session, diplomacy::Manager& game)
    : congress(session), diplomacy(game) {
    if (session.emergency_manager) throw std::logic_error("duplicate emergency manager");
    session.emergency_manager = this;
}

namespace {
void disconnect(std::vector<requirements::Unsubscribe>& handles) {
    for (auto& handle : handles) if (handle) handle();
    handles.clear();
}
} // namespace

Manager::~Manager() {
    disconnect(triggers);
    disconnect(score_handles);
    if (destroyed) destroyed();
    if (player_turn) player_turn();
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

// Linux XP2 RVA 0x292f160
bool Manager::GetNextEmergencyThatNeedsPlayerAttention(Int player, Int& target, Int& type) const {
    for (const auto& e : congress.emergencies.entries) {
        if (e.complete || e.HasPlayerExamined(player)) continue;
        target = e.target;
        type = e.type;
        return true;
    }
    return false;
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
    if (events) events->started.Emit(e->target, e->type, e->start);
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
    if (events) events->ended.Emit(e->target, e->type, e->start);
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
        if (e.GetNumGoals() && e.type == type && !e.complete && e.end != -1) fn(e);
}

namespace {
void set_plot(Instance& e, const City& city) {
    e.data = {static_cast<Hash>(city.plot_state.center)};
    e.data_type = 0;
}

void mark_plots(Instance& e, const City& city) {
    const auto plots = e.GetData(0);
    for (std::size_t i = 0; i < plots.size(); ++i)
        if (plots[i] == static_cast<Hash>(city.plot_state.center)) e.goals.at(i) = true;
}
} // namespace

// Linux XP2 RVA 0x2930f20
void Manager::CheckMilitaryAllianceStart(Int previous, Int owner, const City* city, Int type) {
    if (!city || city->plot_state.center == -1) return;
    const auto player = diplomacy.players.find(previous);
    if (player == diplomacy.players.end() || !player->second.major) return;
    std::vector<const Instance*> current;
    congress.emergencies.GetPlayersEmergencies(current, owner);
    for (const auto* e : current)
        if (e->target == previous && previous != owner) return;
    StartEmergency(owner, type, congress.current_turn, [&](Instance& e) { SetMilitaryData(e, *city); });
}

// Linux XP2 RVA 0x2935a70
void Manager::SetMilitaryData(Instance& e, const City& city) {
    set_plot(e, city);
    e.strings = {city.name};
}

// Linux XP2 RVA 0x2931060
void Manager::CheckSettlementAllianceStart(const City* city, bool, Int type) {
    if (city && city->plot_state.center != -1)
        StartEmergency(-1, type, congress.current_turn, [&](Instance& e) { SetSettlementData(e, *city); });
}

// Linux XP2 RVA 0x2935bd0
void Manager::SetSettlementData(Instance& e, const City& city) {
    set_plot(e, city);
}

// Linux XP2 RVA 0x29310f0
void Manager::CheckCityStateStart(Int previous, const City* city, Int type) {
    if (!city || city->plot_state.center == -1 || !city->original_capital ||
        city->identity.original_owner != previous || !minors.contains(previous)) return;
    StartEmergency(city->key.owner, type, congress.current_turn, [&](Instance& e) { SetCityStateData(e, *city); });
}

// Linux XP2 RVA 0x2935d00
void Manager::SetCityStateData(Instance& e, const City& city) {
    set_plot(e, city);
    e.strings = {city.name};
}

// Linux XP2 RVA 0x29311c0
void Manager::CheckReligiousStart(const City* city, Int, Int next, Int type) {
    if (!city || city->plot_state.center == -1 || next == -1 || city->faith.previous_majority == -1) return;
    const auto owner = city->key.owner;
    if (holy_city(owner) != city || religion_created(owner) != city->faith.previous_majority ||
        city->faith.previous_majority == next || religion_created(owner) == next) return;
    for (auto id : congress.alive_majors) {
        if (religion_created(id) != next) continue;
        if (id != owner && id != -1)
            StartEmergency(id, type, congress.current_turn, [&](Instance& e) { SetReligiousData(e, *city); });
        break;
    }
}

// Linux XP2 RVA 0x2935e60
void Manager::SetReligiousData(Instance& e, const City& city) {
    set_plot(e, city);
    e.strings = {city.name, religion_name(city.key.owner)};
}

// Linux XP2 RVA 0x2931380
void Manager::CheckSpyingStart(Int spy, Int victim, Int type) {
    if (!diplomacy.players.contains(spy) || !diplomacy.players.contains(victim)) return;
    StartEmergency(spy, type, congress.current_turn, [&](Instance& e) { SetSpyingData(e); });
}

// Linux XP2 RVA 0x2936000
void Manager::SetSpyingData(Instance& e) {
    e.data.clear();
    e.data_type = -1;
}

// Linux XP2 RVA 0x2931470
void Manager::CheckBackstabStart(Int attacker, Int victim, Int type, Hash war) {
    if (!diplomacy.players.contains(attacker) || !diplomacy.players.contains(victim) ||
        war == 0xfb189687 || war == 0x1f4de45 || war == 0x114b1c94) return;
    StartEmergency(attacker, type, congress.current_turn, [&](Instance& e) { SetBackstabData(e, victim); });
}

// Linux XP2 RVA 0x29361c0
void Manager::SetBackstabData(Instance& e, Int victim) {
    e.data = {static_cast<Hash>(victim)};
    e.data_type = 1;
    e.strings = {"", "", player_name(victim)};
}

// Linux XP2 RVA 0x2931520
void Manager::CheckAidRequestStart(Int player, Hash first, Hash second, Hash third, Int type) {
    auto it = diplomacy.players.find(player);
    if (it == diplomacy.players.end() || !it->second.major || !it->second.alive) return;
    if (aid_damage_min > first * 0.5 + second + third) return;
    StartEmergency(player, type, congress.current_turn, [&](Instance& e) { SetAidData(e, player); });
}

// Linux XP2 RVA 0x2936330
void Manager::SetAidData(Instance& e, Int player) {
    e.data = {static_cast<Hash>(player)};
    e.data_type = 1;
}

// Linux XP2 RVA 0x2931630
void Manager::CheckMilitaryAidStart(Int attacker, Int victim, Int type, Hash) {
    if (!diplomacy.players.at(attacker).major || !diplomacy.players.at(victim).major) return;
    if (!diplomatic_relations || !military_aid_min)
        throw std::logic_error("military aid requires diplomatic relations and grievance threshold");
    if (relations.at(victim)->GetGrievancesFromPlayer(attacker, *diplomatic_relations) < *military_aid_min) return;
    StartEmergency(victim, type, congress.current_turn, [&](Instance& e) { SetMilitaryAidData(e, victim); });
}

// Linux XP2 RVA 0x2936450
void Manager::SetMilitaryAidData(Instance& e, Int victim) {
    e.data = {static_cast<Hash>(victim)};
    e.data_type = 1;
}

// Linux XP2 RVA 0x2931710
void Manager::CheckInjectionStart(Int type) {
    StartEmergency(-1, type, congress.current_turn, [&](Instance& e) { SetInjectionData(e); });
}

// Linux XP2 RVA 0x2936550
void Manager::SetInjectionData(Instance& e) {
    e.data.clear();
    e.data_type = -1;
}

// Linux XP2 RVA 0x2931780
void Manager::CheckMilitaryAllianceGoal(Int previous, const City* city, Int type) {
    if (city) ApplyFunctionToMatchingEmergencies(type, [&](Instance& e) { MarkMilitaryGoal(e, previous, *city); });
}

// Linux XP2 RVA 0x2936640
void Manager::MarkMilitaryGoal(Instance& e, Int previous, const City& city) {
    if (e.target == previous) mark_plots(e, city);
}

// Linux XP2 RVA 0x2931800
void Manager::CheckCityStateGoal(const City* city, Int type) {
    if (city) ApplyFunctionToMatchingEmergencies(type, [&](Instance& e) { MarkCityStateGoal(e, *city); });
}

// Linux XP2 RVA 0x2936790
void Manager::MarkCityStateGoal(Instance& e, const City& city) {
    mark_plots(e, city);
}

// Linux XP2 RVA 0x2931880
void Manager::CheckReligiousGoal(const City* city, Int previous, Int next, Int type) {
    if (city) ApplyFunctionToMatchingEmergencies(type, [&](Instance& e) {
        MarkReligiousGoal(e, *city, previous, next);
    });
}

// Linux XP2 RVA 0x29368d0
void Manager::MarkReligiousGoal(Instance& e, const City& city, Int previous, Int next) {
    const auto religion = religion_created(e.target);
    if (previous == religion && next != religion) mark_plots(e, city);
}

// Linux XP2 RVA 0x292a6a0
void Manager::Initialize(Events* parent) {
    events = parent;
    if (!events || !enabled) return;
    // The normal entry path calls Uninitialize before rebinding. Clear old
    // local handles too if the host has supplied a new parent directly.
    disconnect(triggers);
    if (destroyed) destroyed();
    if (player_turn) player_turn();
    disconnect(score_handles);
    triggers.resize(GetCount() * 2);
    std::size_t index = 0;
    for (const auto& [id, def] : definitions) {
        const Int type = id;
        auto& start = triggers[index++];
        auto& goal = triggers[index++];
        switch (def.trigger) {
        case occupation:
            start = events->occupied.Subscribe([this, type](Int previous, const City* city) {
                OnOccupation(previous, *city, type);
            });
            break;
        case 0xa4fb4f0f:
            start = events->built.Subscribe([this, type](const City* city, bool) {
                CheckSettlementAllianceStart(city, false, type);
            });
            break;
        case capture:
            start = events->captured.Subscribe([this, type](Int previous, const City* city) {
                CheckCityStateStart(previous, city, type);
            });
            break;
        case religious:
            start = events->converted.Subscribe([this, type](const City* city, Int previous, Int next) {
                CheckReligiousStart(city, previous, next, type);
            });
            break;
        case 0x48ed2676:
            start = events->spying.Subscribe([this, type](Int spy, Int victim) {
                CheckSpyingStart(spy, victim, type);
            });
            break;
        case 0xf4a7407b:
            start = events->external_start.Subscribe([this, type](Int player) { external_start(player, type); });
            break;
        case 0x6134199e:
            start = events->declaration.Subscribe([this, type](Int a, Int b, Hash war, bool) {
                CheckBackstabStart(a, b, type, war);
            });
            break;
        case 0x63e0b202:
            start = events->damage.Subscribe([this, type](Hash, Int id, Hash a, Hash b, Hash c) {
                OnDamage(id, a, b, c, type);
            });
            break;
        case 0xb8f3b387:
            start = events->congress.Subscribe([this, type] { CheckInjectionStart(type); });
            break;
        case 0x4822d7a8:
            start = events->declaration.Subscribe([this, type](Int a, Int b, Hash war, bool) {
                CheckMilitaryAidStart(a, b, type, war);
            });
            break;
        case 0x9a428a94:
            start = events->turn.Subscribe([this, type](Hash) { CheckInjectionStart(type); });
            break;
        }
        switch (def.goal_trigger) {
        case occupation:
            goal = events->occupied.Subscribe([this, type](Int previous, const City* city) {
                OnOccupationGoal(previous, city, type);
            });
            break;
        case 0xbbceab76:
            goal = events->liberated.Subscribe([this, type](Int, const City* city) { CheckCityStateGoal(city, type); });
            break;
        case religious:
            goal = events->converted.Subscribe([this, type](const City* city, Int previous, Int next) {
                CheckReligiousGoal(city, previous, next, type);
            });
            break;
        case religious_goal:
            goal = events->turn.Subscribe([this, type](Hash turn) {
                CheckNewReligiousGoal(type, turn, congress.current_turn);
            });
            break;
        }
    }
    AttachScoreListeners();
    destroyed = events->destroyed.Subscribe([this](Int player) { OnPlayerDestroyed(player); });
    player_turn = events->player_turn.Subscribe([this](Int player) { OnTurnStarted(player); });
    congress.emergencies.entries.clear();
    congress.emergencies.evaluating.clear();
    signals.clear();
}

// Linux XP2 RVA 0x29339e0
void Manager::OnOccupation(Int previous, const City& city, Int type) {
    CheckMilitaryAllianceStart(previous, city.key.owner, &city, type);
}

// Linux XP2 RVA 0x2934050
void Manager::OnDamage(Int player, Hash a, Hash b, Hash c, Int type) {
    CheckAidRequestStart(player, a, b, c, type);
}

// Linux XP2 RVA 0x29343d0
void Manager::OnOccupationGoal(Int previous, const City* city, Int type) {
    CheckMilitaryAllianceGoal(previous, city, type);
}

// Linux XP2 RVA 0x2934840
void Manager::OnTurnStarted(Int player) {
    OnPlayerTurnStarted(player);
}

// Linux XP2 RVA 0x292c000
void Manager::Uninitialize() {
    if (!events) {
        disconnect(triggers);
        return;
    }
    if (!enabled) return;
    disconnect(triggers);
    DetachScoreListeners();
    if (destroyed) destroyed();
    if (player_turn) player_turn();
    destroyed = player_turn = {};
}

// Linux XP2 RVA 0x292c440
void Manager::Reset() {
    auto* parent = events;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x292c1b0
void Manager::DetachScoreListeners() {
    disconnect(score_handles);
}

namespace {
Int gift_turns(const Manager& m, Int from, Int to, Int type, Int duration) {
    Int remaining = 0;
    for (const auto& e : m.congress.emergencies.entries) {
        if (!e.complete && e.end != -1 && e.type == type && e.ContainsPlayerID(from) &&
            e.target != from && e.target == to) remaining = e.GetTurnsRemaining(m.congress.current_turn);
    }
    return std::min(remaining, duration);
}
} // namespace

// Linux XP2 RVA 0x2931fe0
void Manager::ScoreOnProjectComplete(const City& city, std::optional<Hash> project, const ScoreRule& rule) {
    if (!project || project != rule.project) return;
    ChangePlayerScore(city.key.owner, rule.score.type, rule.score.amount);
    if (project_report) project_report(0x6a1f04b8, city.key.owner, rule.score.type);
}

// Linux XP2 RVA 0x2932290
void Manager::ScoreOnAttackedEnemyCity(const CombatResult& result, const ScoreSource& source) {
    if (result.versus != 0xc2f3d823 || !result.city_center) return;
    const auto& p = result.participants;
    ChangePlayerScore(p.attacker->owner, p.defending_district_owner.value(), source.type, source.amount);
}

// Linux XP2 RVA 0x2932330
void Manager::ScoreOnKilledEnemy(const CombatResult& result, const ScoreSource& source) {
    const auto& p = result.participants;
    const auto owner = p.attacker ? p.attacker->owner : p.attacking_district_owner.value();
    if (p.defender && p.defender->delayed_death)
        ChangePlayerScore(owner, p.defender->owner, source.type, source.amount);
}

// Linux XP2 RVA 0x29323f0
void Manager::ScoreOnReligionAttack(const CombatResult& result, const ScoreSource& source) {
    const auto& p = result.participants;
    if (result.versus == 0x58e7998b && p.attacker && p.defender)
        ChangePlayerScore(p.attacker->owner, p.defender->owner, source.type, source.amount);
}

// Linux XP2 RVA 0x2932490
void Manager::ScoreOnReligionInEnemyTerritory(const ScoreSource& source) {
    for (auto player : congress.alive_majors) {
        for (auto target : congress.alive_majors) {
            if (player == target) continue;
            for (const auto& view : units.at(player)) {
                if (view.unit.religion == -1 || view.operations.IsDelayedDeath()) continue;
                const auto* owner = owning_city(view.operations.location);
                for (auto& e : congress.emergencies.entries) {
                    if (e.complete || e.end == -1 || e.type != source.type ||
                        !e.ContainsPlayerID(player) || e.target != target) continue;
                    auto plots = e.GetData(0);
                    if (plots.empty()) continue;
                    const auto* city = city_at(plots.front());
                    if (city && owner && city->key == owner->key)
                        e.scores.at(player) = sum(e.scores.at(player), source.amount);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2932790
void Manager::ScoreOnGoldPerTurn(Int from, Int to, const deals::Instance& deal, const ScoreSource& source) {
    if (!deal.IsGift()) return;
    for (const auto& item : deal.GetItems()) {
        if (item->GetType() != deals::Gold::type || item->GetDuration() <= 0) continue;
        const auto n = gift_turns(*this, from, to, source.type, item->GetDuration());
        ChangePlayerScore(item->GetFromPlayer(), item->GetToPlayer(), source.type,
                          product(product(source.amount, n), item->GetAmount()));
    }
}

// Linux XP2 RVA 0x29329a0
void Manager::ScoreOnGoldPerTurnReneged(Int from, Int to, const deals::Item& item, const ScoreSource& source) {
    if (item.GetFromPlayer() != from || item.GetToPlayer() != to ||
        item.GetType() != deals::Gold::type || item.GetDuration() <= 0) return;
    const auto n = gift_turns(*this, from, to, source.type, item.GetDuration());
    ChangePlayerScore(from, to, source.type, product(product(difference(0, n), source.amount), item.GetAmount()));
}

// Linux XP2 RVA 0x2932b20
void Manager::ScoreOnGoldFromDeal(Int, Int, const deals::Instance& deal, const ScoreSource& source) {
    if (!deal.IsGift()) return;
    for (const auto& item : deal.GetItems())
        if (item->GetType() == deals::Gold::type && item->GetDuration() == 0)
            ChangePlayerScore(item->GetFromPlayer(), item->GetToPlayer(), source.type,
                              product(item->GetAmount(), source.amount));
}

// Linux XP2 RVA 0x2932ee0
void Manager::ScoreOnAtWarPerTurn(const ScoreSource& source) {
    for (auto player : congress.alive_majors)
        for (auto target : congress.alive_majors)
            if (player != target && relations.at(player)->at_war.at(target))
                change_score(*this, player, target, source.type, source.amount);
}

// Linux XP2 RVA 0x29330f0
void Manager::ScoreOnSacrificedUnit(const combat::MeleeUnit& unit, const ScoreSource& source) {
    ChangePlayerScore(unit.owner, source.type, product(unit.GetCombat(true), source.amount));
}

// Linux XP2 RVA 0x2933150
void Manager::ScoreOnGreatPersonPoints(Int player, std::optional<Hash> kind, Int amount, const ScoreRule& rule) {
    if (amount > 0 && kind && kind == rule.great_person)
        ChangePlayerScore(player, rule.score.type, product(amount, rule.score.amount));
}

// Linux XP2 RVA 0x292b4b0
void Manager::AttachScoreListeners() {
    for (const auto& rule : score_rules) {
        const auto& score = rule.score;
        auto& handles = score_handles;
        if (rule.project) handles.push_back(events->project.Subscribe([this, &rule](const City& city, auto project) {
            ScoreOnProjectComplete(city, project, rule);
        }));
        if (rule.military) handles.push_back(events->turn.Subscribe([this, &score](Hash turn) {
            OnMilitaryTurn(score, turn);
        }));
        if (rule.religious_units) handles.push_back(events->turn.Subscribe([this, &score](Hash) {
            ScoreOnReligionInEnemyTerritory(score);
        }));
        if (rule.gold) {
            handles.push_back(events->gift.Subscribe([this, &score](Int a, Int b, const deals::Instance& deal) {
                ScoreOnGoldPerTurn(a, b, deal, score);
            }));
            handles.push_back(events->gift.Subscribe([this, &score](Int a, Int b, const deals::Instance& deal) {
                ScoreOnGoldFromDeal(a, b, deal, score);
            }));
            handles.push_back(events->reneged.Subscribe([this, &score](Int a, Int b, const deals::Item& item) {
                ScoreOnGoldPerTurnReneged(a, b, item, score);
            }));
        }
        if (rule.killed) handles.push_back(events->combat.Subscribe([this, &score](const CombatResult& result) {
            ScoreOnKilledEnemy(result, score);
        }));
        if (rule.city_attack) handles.push_back(events->combat.Subscribe([this, &score](const CombatResult& result) {
            ScoreOnAttackedEnemyCity(result, score);
        }));
        if (rule.religion_attack) handles.push_back(events->combat.Subscribe([this, &score](const CombatResult& result) {
            ScoreOnReligionAttack(result, score);
        }));
        if (rule.favor) handles.push_back(events->turn.Subscribe([this, &score](Hash) { ScoreOnFavorPerTurn(score); }));
        if (rule.co2) handles.push_back(events->turn.Subscribe([this, &score](Hash) {
            ScoreOnCO2PerTurn(score, worst_last_turn());
        }));
        if (rule.great_person) handles.push_back(events->points.Subscribe([this, &rule](Int id, auto kind, Int gain, Int) {
            ScoreOnGreatPersonPoints(id, kind, gain >> 8, rule);
        }));
        if (rule.building) handles.push_back(events->turn.Subscribe([this, &rule](Hash turn) {
            OnBuildingTurn(*rule.building, turn);
        }));
        if (rule.district) handles.push_back(events->turn.Subscribe([this, &rule](Hash turn) {
            OnDistrictTurn(*rule.district, turn);
        }));
        if (rule.religious) handles.push_back(events->turn.Subscribe([this, &score](Hash) {
            ScoreOnReligionInEnemyTerritory(score);
        }));
        if (rule.war) handles.push_back(events->turn.Subscribe([this, &score](Hash) { ScoreOnAtWarPerTurn(score); }));
        if (rule.bad_co2) handles.push_back(events->turn.Subscribe([this, &score](Hash) { ScoreOnBadCO2PerTurn(score); }));
        if (rule.sacrifice) handles.push_back(events->sacrificed.Subscribe([this, &score](const combat::MeleeUnit& unit) {
            ScoreOnSacrificedUnit(unit, score);
        }));
    }
}

// Linux XP2 RVA 0x2934a10
void Manager::OnMilitaryTurn(const ScoreSource& source, Hash) {
    ScoreOnMilitaryInEnemyTerritory(source, units, plot_owner);
}

// Linux XP2 RVA 0x29354d0
void Manager::OnBuildingTurn(const ScoreSource& source, Hash) {
    ScoreFromBuilding(source);
}

// Linux XP2 RVA 0x29355c0
void Manager::OnDistrictTurn(const ScoreSource& source, Hash) {
    ScoreFromDistrict(source);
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

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>
// XP2 pending 0x2246980
c6::emergency::Manager::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246980: xorps  xmm0,xmm0
    0x2246983: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246987: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224698b: movups XMMWORD PTR [rdi],xmm0
    0x224698e: ret
    */
    throw "TODO: reconstruct 0x2246980";
}
// XP2 pending 0x2249510
c6::emergency::Manager::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249510: push   rbx
    0x2249511: mov    rbx,rdi
    0x2249514: call   1e07770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::clear()@plt>
    0x2249519: lea    rdi,[rbx+0x18]
    0x224951d: call   1e9fb40 <std::__1::__vector_base<GameCore::Definition::EmergencyAlliance*, std::__1::allocator<GameCore::Definition::EmergencyAlliance*> >::~__vector_base()@plt>
    0x2249522: mov    rdi,rbx
    0x2249525: pop    rbx
    0x2249526: jmp    1e9fb40 <std::__1::__vector_base<GameCore::Definition::EmergencyAlliance*, std::__1::allocator<GameCore::Definition::EmergencyAlliance*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249510";
}
// XP2 pending 0x22a0210
void c6::emergency::Manager::clear() {
    /* XP2 assembly
    0x22a0210: push   r15
    0x22a0212: push   r14
    0x22a0214: push   rbx
    0x22a0215: mov    r14,rdi
    0x22a0218: mov    rbx,QWORD PTR [r14]
    0x22a021b: mov    r15,QWORD PTR [r14+0x8]
    0x22a021f: cmp    rbx,r15
    0x22a0222: je     22a0247
    0x22a0224: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0230: mov    rdi,QWORD PTR [rbx]
    0x22a0233: test   rdi,rdi
    0x22a0236: je     22a023e
    0x22a0238: mov    rax,QWORD PTR [rdi]
    0x22a023b: call   QWORD PTR [rax+0x8]
    0x22a023e: add    rbx,0x8
    0x22a0242: cmp    r15,rbx
    0x22a0245: jne    22a0230
    0x22a0247: mov    rax,QWORD PTR [r14]
    0x22a024a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a024e: mov    QWORD PTR [r14+0x8],rax
    0x22a0252: mov    QWORD PTR [r14+0x20],rcx
    0x22a0256: pop    rbx
    0x22a0257: pop    r14
    0x22a0259: pop    r15
    0x22a025b: ret
    */
    throw "TODO: reconstruct 0x22a0210";
}
// XP2 pending 0x22c5590
void c6::emergency::Manager::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c5590: push   r14
    0x22c5592: push   rbx
    0x22c5593: push   rax
    0x22c5594: mov    rbx,rdi
    0x22c5597: mov    r14d,esi
    0x22c559a: mov    rsi,r14
    0x22c559d: call   1e1f1d0 <std::__1::vector<GameCore::Definition::EmergencyAlliance*, std::__1::allocator<GameCore::Definition::EmergencyAlliance*> >::reserve(unsigned long)@plt>
    0x22c55a2: add    rbx,0x18
    0x22c55a6: mov    rdi,rbx
    0x22c55a9: mov    rsi,r14
    0x22c55ac: add    rsp,0x8
    0x22c55b0: pop    rbx
    0x22c55b1: pop    r14
    0x22c55b3: jmp    1e1f1d0 <std::__1::vector<GameCore::Definition::EmergencyAlliance*, std::__1::allocator<GameCore::Definition::EmergencyAlliance*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c5590";
}
// XP2 pending 0x22c55e0
void c6::emergency::Manager::push_back(GameCore::Definition::EmergencyAlliance * value) {
    /* XP2 assembly
    0x22c55e0: push   r14
    0x22c55e2: push   rbx
    0x22c55e3: push   rax
    0x22c55e4: mov    rbx,rdi
    0x22c55e7: mov    QWORD PTR [rsp],rsi
    0x22c55eb: test   rsi,rsi
    0x22c55ee: je     22c5638
    0x22c55f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22c55f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c55f8: jae    22c5608
    0x22c55fa: mov    rcx,QWORD PTR [rsp]
    0x22c55fe: mov    QWORD PTR [rax],rcx
    0x22c5601: add    QWORD PTR [rbx+0x8],0x8
    0x22c5606: jmp    22c5613
    0x22c5608: mov    rsi,rsp
    0x22c560b: mov    rdi,rbx
    0x22c560e: call   1e89ff0 <void std::__1::vector<GameCore::Definition::EmergencyAlliance*, std::__1::allocator<GameCore::Definition::EmergencyAlliance*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyAlliance*&>(GameCore::Definition::EmergencyAlliance*&)@plt>
    0x22c5613: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c5617: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c561b: lea    rbx,[rbx+0x18]
    0x22c561f: mov    r14,rsp
    0x22c5622: mov    rdx,r14
    0x22c5625: call   1e8b0b0 <std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance**>, GameCore::Definition::EmergencyAlliance*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::push_back(GameCore::Definition::EmergencyAlliance*)::{lambda(GameCore::Definition::EmergencyAlliance const*, GameCore::Definition::EmergencyAlliance const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance**>, std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance**>, GameCore::Definition::EmergencyAlliance* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::push_back(GameCore::Definition::EmergencyAlliance*)::{lambda(GameCore::Definition::EmergencyAlliance const*, GameCore::Definition::EmergencyAlliance const*)#1})@plt>
    0x22c562a: mov    rdi,rbx
    0x22c562d: mov    rsi,rax
    0x22c5630: mov    rdx,r14
    0x22c5633: call   1f72870 <std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance**> std::__1::vector<GameCore::Definition::EmergencyAlliance*, std::__1::allocator<GameCore::Definition::EmergencyAlliance*> >::emplace<GameCore::Definition::EmergencyAlliance*&>(std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance* const*>, GameCore::Definition::EmergencyAlliance*&)@plt>
    0x22c5638: add    rsp,0x8
    0x22c563c: pop    rbx
    0x22c563d: pop    r14
    0x22c563f: ret
    */
    throw "TODO: reconstruct 0x22c55e0";
}
// XP2 pending 0x228fcc0
c6::emergency::Manager::iterator c6::emergency::Manager::begin() {
    /* XP2 assembly
    0x228fcc0: mov    rax,QWORD PTR [rdi]
    0x228fcc3: ret
    */
    throw "TODO: reconstruct 0x228fcc0";
}
// XP2 pending 0x2621220
c6::emergency::Manager::const_iterator c6::emergency::Manager::begin() const {
    /* XP2 assembly
    0x2621220: mov    rax,QWORD PTR [rdi]
    0x2621223: ret
    */
    throw "TODO: reconstruct 0x2621220";
}
// XP2 pending 0x228fcd0
c6::emergency::Manager::iterator c6::emergency::Manager::end() {
    /* XP2 assembly
    0x228fcd0: mov    rax,QWORD PTR [rdi+0x8]
    0x228fcd4: ret
    */
    throw "TODO: reconstruct 0x228fcd0";
}
// XP2 pending 0x2621230
c6::emergency::Manager::const_iterator c6::emergency::Manager::end() const {
    /* XP2 assembly
    0x2621230: mov    rax,QWORD PTR [rdi+0x8]
    0x2621234: ret
    */
    throw "TODO: reconstruct 0x2621230";
}
// XP2 pending 0x228d160
const GameCore::Definition::EmergencyAlliance * c6::emergency::Manager::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228d160: push   rbp
    0x228d161: push   r15
    0x228d163: push   r14
    0x228d165: push   rbx
    0x228d166: push   rax
    0x228d167: mov    r15d,esi
    0x228d16a: mov    rbx,QWORD PTR [rdi]
    0x228d16d: mov    rbp,QWORD PTR [rdi+0x8]
    0x228d171: xor    r14d,r14d
    0x228d174: cmp    rbx,rbp
    0x228d177: je     228d19b
    0x228d179: nop    DWORD PTR [rax+0x0]
    0x228d180: mov    rdi,QWORD PTR [rbx]
    0x228d183: call   1f1bff0 <GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const@plt>
    0x228d188: cmp    eax,r15d
    0x228d18b: je     228d198
    0x228d18d: add    rbx,0x8
    0x228d191: cmp    rbp,rbx
    0x228d194: jne    228d180
    0x228d196: jmp    228d19b
    0x228d198: mov    r14,QWORD PTR [rbx]
    0x228d19b: mov    rax,r14
    0x228d19e: add    rsp,0x8
    0x228d1a2: pop    rbx
    0x228d1a3: pop    r14
    0x228d1a5: pop    r15
    0x228d1a7: pop    rbp
    0x228d1a8: ret
    */
    throw "TODO: reconstruct 0x228d160";
}
// XP2 pending 0x214f0b0
const GameCore::Definition::EmergencyAlliance * c6::emergency::Manager::Find(const char * t) const {
    /* XP2 assembly
    0x214f0b0: push   rbx
    0x214f0b1: mov    rbx,rdi
    0x214f0b4: mov    rdi,rsi
    0x214f0b7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214f0bc: mov    rdi,rbx
    0x214f0bf: mov    esi,eax
    0x214f0c1: pop    rbx
    0x214f0c2: jmp    1ec78b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x214f0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::EmergencySignal
// XP2 pending 0x293a520
c6::emergency::EmergencySignal::EmergencySignal() {
    /* XP2 assembly
    0x293a520: ret
    */
    throw "TODO: reconstruct 0x293a520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Manager
// XP2 pending 0x292a450
GameCore::Emergency::Manager * c6::emergency::Manager::CreateComponent() {
    /* XP2 assembly
    0x292a450: push   rbp
    0x292a451: push   r14
    0x292a453: push   rbx
    0x292a454: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x292a459: mov    ebp,eax
    0x292a45b: lea    rdx,[rip+0x609ece]        # 2f34330 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x70>
    0x292a462: mov    edi,0xb0
    0x292a467: mov    ecx,0xdc
    0x292a46c: mov    r8d,0x33
    0x292a472: xor    r9d,r9d
    0x292a475: mov    esi,ebp
    0x292a477: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x292a47c: mov    rbx,rax
    0x292a47f: mov    rdi,rbx
    0x292a482: call   1f018c0 <GameCore::Emergency::Manager::Manager()@plt>
    0x292a487: mov    rax,rbx
    0x292a48a: pop    rbx
    0x292a48b: pop    r14
    0x292a48d: pop    rbp
    0x292a48e: ret
    0x292a48f: mov    r14,rax
    0x292a492: lea    rdx,[rip+0x609e97]        # 2f34330 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x70>
    0x292a499: mov    ecx,0xdc
    0x292a49e: mov    r8d,0x33
    0x292a4a4: xor    r9d,r9d
    0x292a4a7: mov    rdi,rbx
    0x292a4aa: mov    esi,ebp
    0x292a4ac: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x292a4b1: mov    rdi,r14
    0x292a4b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x292a450";
}
// XP2 pending 0x292a620
c6::emergency::Manager::~Manager() {
    /* XP2 assembly
    0x292a620: push   rbx
    0x292a621: mov    rbx,rdi
    0x292a624: mov    rax,QWORD PTR [rip+0x11e9d8d]        # 3b143b8 <vtable for GameCore::Emergency::Manager+0x4eca8>
    0x292a62b: add    rax,0x10
    0x292a62f: mov    QWORD PTR [rbx],rax
    0x292a632: lea    rdi,[rbx+0x98]
    0x292a639: call   1fae550 <eastl::ListBase<GameCore::Emergency::EmergencySignal, eastl::allocator>::~ListBase()@plt>
    0x292a63e: mov    rdi,rbx
    0x292a641: sub    rdi,0xffffffffffffff80
    0x292a645: call   1e030c0 <eastl::ListBase<GameCore::Emergency::Instance, eastl::allocator>::~ListBase()@plt>
    0x292a64a: lea    rdi,[rbx+0x68]
    0x292a64e: call   1e030c0 <eastl::ListBase<GameCore::Emergency::Instance, eastl::allocator>::~ListBase()@plt>
    0x292a653: lea    rdi,[rbx+0x50]
    0x292a657: call   1e769b0 <Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x292a65c: lea    rdi,[rbx+0x40]
    0x292a660: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x292a665: lea    rdi,[rbx+0x30]
    0x292a669: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x292a66e: lea    rdi,[rbx+0x18]
    0x292a672: call   1e769b0 <Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x292a677: mov    rdi,rbx
    0x292a67a: pop    rbx
    0x292a67b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x292a620";
}
// XP2 pending 0x292a680
c6::emergency::Manager::~Manager() {
    /* XP2 assembly
    0x292a680: push   rbx
    0x292a681: mov    rbx,rdi
    0x292a684: call   1f30990 <GameCore::Emergency::Manager::~Manager()@plt>
    0x292a689: mov    rdi,rbx
    0x292a68c: pop    rbx
    0x292a68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x292a680";
}
// XP2 pending 0x292d0c0
const GameCore::Game::Instance * c6::emergency::Manager::GetParent() const {
    /* XP2 assembly
    0x292d0c0: mov    rax,QWORD PTR [rdi+0x8]
    0x292d0c4: ret
    */
    throw "TODO: reconstruct 0x292d0c0";
}
// XP2 pending 0x2931400
void c6::emergency::Manager::CheckNuclearStart(const GameCore::Player::Instance * pTarget, const GameCore::PlotCoord &, const GameCore::Definition::EmergencyAllianceReference & kEmergency) {
    /* XP2 assembly
    0x2931400: push   rbp
    0x2931401: push   r15
    0x2931403: push   r14
    0x2931405: push   rbx
    0x2931406: sub    rsp,0x38
    0x293140a: mov    r14,rcx
    0x293140d: mov    rbx,rdi
    0x2931410: test   rsi,rsi
    0x2931413: je     2931442
    0x2931415: mov    rdi,rsi
    0x2931418: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x293141d: mov    ebp,eax
    0x293141f: mov    r15,rsp
    0x2931422: mov    rdi,r15
    0x2931425: call   2931460 <std::__1::function<void (GameCore::Emergency::Instance*)>::function<GameCore::Emergency::Manager::CheckNuclearStart(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::Definition::EmergencyAlliance const* const&)::$_40, void>(GameCore::Emergency::Manager::CheckNuclearStart(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::Definition::EmergencyAlliance const* const&)::$_40)>
    0x293142a: mov    rdi,rbx
    0x293142d: mov    esi,ebp
    0x293142f: mov    rdx,r14
    0x2931432: mov    rcx,r15
    0x2931435: call   1f55f00 <GameCore::Emergency::Manager::StartEmergency(GameCore::PlayerTypes, GameCore::Definition::EmergencyAlliance const* const&, std::__1::function<void (GameCore::Emergency::Instance*)>)@plt>
    0x293143a: mov    rdi,rsp
    0x293143d: call   1e97750 <std::__1::function<void (GameCore::Emergency::Instance*)>::~function()@plt>
    0x2931442: add    rsp,0x38
    0x2931446: pop    rbx
    0x2931447: pop    r14
    0x2931449: pop    r15
    0x293144b: pop    rbp
    0x293144c: ret
    0x293144d: mov    rbx,rax
    0x2931450: mov    rdi,rsp
    0x2931453: call   1e97750 <std::__1::function<void (GameCore::Emergency::Instance*)>::~function()@plt>
    0x2931458: mov    rdi,rbx
    0x293145b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2931400";
}
// XP2 pending 0x29319a0
void c6::emergency::Manager::GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & sortedCities, uint numCities, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x29319a0: push   rbp
    0x29319a1: push   r15
    0x29319a3: push   r14
    0x29319a5: push   r13
    0x29319a7: push   r12
    0x29319a9: push   rbx
    0x29319aa: sub    rsp,0x38
    0x29319ae: mov    ebx,ecx
    0x29319b0: mov    r15d,edx
    0x29319b3: mov    r14,rsi
    0x29319b6: call   1ef43e0 <GameCore::Emergency::Manager::GetParent() const@plt>
    0x29319bb: mov    rdi,rax
    0x29319be: mov    esi,ebx
    0x29319c0: call   1f71100 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x29319c5: mov    rbx,rax
    0x29319c8: lea    rdi,[rsp+0x10]
    0x29319cd: call   1f1e7b0 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x29319d2: mov    rdi,rbx
    0x29319d5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29319da: mov    rdi,rax
    0x29319dd: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x29319e2: mov    esi,eax
    0x29319e4: lea    rdi,[rsp+0x10]
    0x29319e9: call   1ee2820 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x29319ee: mov    rdi,rbx
    0x29319f1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29319f6: mov    rbx,rax
    0x29319f9: mov    rdi,rbx
    0x29319fc: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2931a01: mov    QWORD PTR [rsp+0x8],rax
    0x2931a06: mov    rdi,rbx
    0x2931a09: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2931a0e: mov    QWORD PTR [rsp+0x28],rax
    0x2931a13: lea    rdi,[rsp+0x8]
    0x2931a18: lea    rsi,[rsp+0x28]
    0x2931a1d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2931a22: test   al,al
    0x2931a24: je     2931a6f
    0x2931a26: lea    rbx,[rsp+0x8]
    0x2931a2b: lea    r12,[rsp+0x10]
    0x2931a30: lea    rbp,[rsp+0x30]
    0x2931a35: lea    r13,[rsp+0x28]
    0x2931a3a: nop    WORD PTR [rax+rax*1+0x0]
    0x2931a40: mov    rdi,rbx
    0x2931a43: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2931a48: mov    QWORD PTR [rsp+0x30],rax
    0x2931a4d: mov    rdi,r12
    0x2931a50: mov    rsi,rbp
    0x2931a53: call   1e276e0 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::City::Instance const*&&)@plt>
    0x2931a58: mov    rdi,rbx
    0x2931a5b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2931a60: mov    rdi,rbx
    0x2931a63: mov    rsi,r13
    0x2931a66: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2931a6b: test   al,al
    0x2931a6d: jne    2931a40
    0x2931a6f: lea    rbx,[rsp+0x10]
    0x2931a74: mov    rdi,rbx
    0x2931a77: call   1ec4b00 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2931a7c: mov    rbp,rax
    0x2931a7f: mov    rdi,rbx
    0x2931a82: call   1e5e050 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2931a87: mov    rdi,rbp
    0x2931a8a: mov    rsi,rax
    0x2931a8d: call   2931b60 <void ASL::StdLib::Sort::sort<GameCore::City::Instance const**, GameCore::Emergency::Manager::GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int, GameCore::PlayerTypes) const::$_49>(GameCore::City::Instance const**, GameCore::City::Instance const**, GameCore::Emergency::Manager::GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int, GameCore::PlayerTypes) const::$_49)>
    0x2931a92: lea    rdi,[rsp+0x10]
    0x2931a97: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931a9c: mov    ecx,eax
    0x2931a9e: mov    eax,r15d
    0x2931aa1: cmp    ecx,r15d
    0x2931aa4: jae    2931ab0
    0x2931aa6: lea    rdi,[rsp+0x10]
    0x2931aab: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931ab0: mov    esi,eax
    0x2931ab2: mov    rdi,r14
    0x2931ab5: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2931aba: lea    rdi,[rsp+0x10]
    0x2931abf: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931ac4: test   r15d,r15d
    0x2931ac7: je     2931b22
    0x2931ac9: test   eax,eax
    0x2931acb: je     2931b22
    0x2931acd: mov    r12d,r15d
    0x2931ad0: xor    ebp,ebp
    0x2931ad2: lea    rbx,[rsp+0x10]
    0x2931ad7: lea    r15,[rsp+0x8]
    0x2931adc: nop    DWORD PTR [rax+0x0]
    0x2931ae0: mov    rdi,rbx
    0x2931ae3: mov    rsi,rbp
    0x2931ae6: call   1f97250 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2931aeb: mov    rdi,QWORD PTR [rax]
    0x2931aee: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2931af3: mov    rdi,rax
    0x2931af6: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2931afb: mov    DWORD PTR [rsp+0x8],eax
    0x2931aff: mov    rdi,r14
    0x2931b02: mov    rsi,r15
    0x2931b05: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2931b0a: add    rbp,0x1
    0x2931b0e: mov    rdi,rbx
    0x2931b11: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931b16: cmp    rbp,r12
    0x2931b19: jae    2931b22
    0x2931b1b: mov    eax,eax
    0x2931b1d: cmp    rbp,rax
    0x2931b20: jb     2931ae0
    0x2931b22: lea    rdi,[rsp+0x10]
    0x2931b27: call   1ef9870 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2931b2c: add    rsp,0x38
    0x2931b30: pop    rbx
    0x2931b31: pop    r12
    0x2931b33: pop    r13
    0x2931b35: pop    r14
    0x2931b37: pop    r15
    0x2931b39: pop    rbp
    0x2931b3a: ret
    0x2931b3b: jmp    2931b43
    0x2931b3d: jmp    2931b43
    0x2931b3f: jmp    2931b43
    0x2931b41: jmp    2931b43
    0x2931b43: mov    rbx,rax
    0x2931b46: lea    rdi,[rsp+0x10]
    0x2931b4b: call   1ef9870 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2931b50: mov    rdi,rbx
    0x2931b53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29319a0";
}
#endif // XP2 scaffold

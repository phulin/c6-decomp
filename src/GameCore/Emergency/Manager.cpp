#include "GameCore/City/Founding.hpp"
#include "ASL/StdLib/Sort.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Emergency/Manager.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/WorldTurn.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation::Congress {
namespace {
template<class Compare>
std::vector<Int> ranked(const GameCore::Emergency::Instance& e, Compare compare) {
    std::vector<Int> order;
    for (auto id : e.members) if (e.scores.at(id) > 0) order.push_back(id);
    const auto higher = [&](Int a, Int b) { return compare({a, e.scores[a]}, {b, e.scores[b]}); };
    Detail::AslSort(std::span{order}, order.size(), higher);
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

bool visible_this_turn(const GameCore::Emergency::Instance& e, Int turn) {
    return !e.complete || (e.end == static_cast<Int>(static_cast<Hash>(turn) - 1) && e.start != e.end);
}
} // namespace

// Linux XP2 RVA 0x292ea20
const GameCore::Emergency::Instance* EmergencyStore::GetEmergency(Int target, Int type) const {
    return lookup(*this, target, type);
}

// Linux XP2 RVA 0x292e830
GameCore::Emergency::Instance* EmergencyStore::EditEmergency(Int target, Int type) {
    return lookup(*this, target, type);
}

// Linux XP2 RVA 0x292eb20
const GameCore::Emergency::Instance* EmergencyStore::GetEmergency(Int target, Int type, Int start) const {
    for (const auto& e : entries)
        if (e.target == target && (type == -1 || type == e.type) && e.start == start) return &e;
    return nullptr;
}

// Linux XP2 RVA 0x292e950
GameCore::Emergency::Instance* EmergencyStore::EditEmergency(Int target, Int type, Int start) {
    for (auto& e : entries)
        if (e.target == target && (type == -1 || type == e.type) && e.start == start) return &e;
    return nullptr;
}

// Linux XP2 RVA 0x292ebc0
const GameCore::Emergency::Instance* EmergencyStore::GetEmergency(Key key) const {
    const auto [target, type, start] = key;
    return start == -1 ? GetEmergency(target, type) : GetEmergency(target, type, start);
}

// Linux XP2 RVA 0x292ea00
GameCore::Emergency::Instance* EmergencyStore::EditEmergency(Key key) {
    const auto [target, type, start] = key;
    return start == -1 ? EditEmergency(target, type) : EditEmergency(target, type, start);
}

// Linux XP2 RVA 0x292eee0
void EmergencyStore::EditPlayersEmergencies(std::vector<GameCore::Emergency::Instance*>& result, Int player) {
    result.clear();
    for (auto& e : entries) if (!e.expired && e.ContainsPlayerID(player)) result.push_back(&e);
}

// Linux XP2 RVA 0x292ebe0
void EmergencyStore::GetPlayersEmergencies(std::vector<const GameCore::Emergency::Instance*>& result, Int player) const {
    result.clear();
    for (const auto& e : entries) if (!e.expired && e.ContainsPlayerID(player)) result.push_back(&e);
}

// Linux XP2 RVA 0x292ecf0
std::vector<const GameCore::Emergency::Instance*> EmergencyStore::GetPlayersEmergencies(Int player, Int type) const {
    std::vector<const GameCore::Emergency::Instance*> result;
    for (const auto& e : entries)
        if (!e.expired && (type == -1 || type == e.type) && e.ContainsPlayerID(player))
            result.push_back(&e);
    return result;
}

// Linux XP2 RVA 0x292edf0
std::vector<const GameCore::Emergency::Instance*> EmergencyStore::GetPlayersCompletedEmergencies(Int player, Int type) const {
    std::vector<const GameCore::Emergency::Instance*> result;
    for (const auto& e : entries)
        if (e.type == type && e.ContainsPlayerID(player) && e.complete) result.push_back(&e);
    return result;
}

// Linux XP2 RVA 0x292efa0
void EmergencyStore::GetCurrentEmergencies(std::vector<const GameCore::Emergency::Instance*>& result, Int turn) const {
    result.clear();
    for (const auto& e : entries)
        if (visible_this_turn(e, turn) && e.end != -1) result.push_back(&e);
}

// Linux XP2 RVA 0x292f080
void EmergencyStore::GetPendingEmergencies(std::vector<const GameCore::Emergency::Instance*>& result, Int turn) const {
    result.clear();
    for (const auto& e : entries)
        if (visible_this_turn(e, turn) && e.end == -1) result.push_back(&e);
}

GameCore::Emergency::Instance& EmergencyStore::operator[](std::pair<Int, Int> key) {
    if (auto* e = EditEmergency(key.first, key.second)) return *e;
    auto& e = entries.emplace_back();
    e.target = key.first;
    e.type = key.second;
    return e;
}

}

namespace GameCore::Emergency {

// Linux XP2 RVA 0x206dd30
std::span<const Simulation::Congress::Hash>::iterator Instance::GetDataEnd() const {
    return std::span<const Simulation::Congress::Hash>{data}.end();
}

// Linux XP2 RVA 0x206dd50
Simulation::Congress::Int Instance::GetTarget() const {
    return target;
}

// Linux XP2 RVA 0x208e950
bool Instance::IsComplete() const {
    return complete;
}

// Linux XP2 RVA 0x208e960
Simulation::Congress::Int Instance::GetType() const {
    return type;
}

// Linux XP2 RVA 0x2427f30
std::vector<Simulation::Congress::Int>::const_iterator Instance::GetMemberPlayersEnd() const {
    return members.end();
}

// Linux XP2 RVA 0x272eb70
std::string Instance::GetStringData(Simulation::Congress::Hash index) const {
    return index < strings.size() ? strings[index] : std::string{};
}

// Linux XP2 RVA 0x2930a00
std::vector<Simulation::Congress::Int>::const_iterator Instance::GetMemberPlayers() const {
    return members.begin();
}

// Linux XP2 RVA 0x2939630
Simulation::Congress::Int Instance::GetStartingTurn() const {
    return start;
}

// Linux XP2 RVA 0x2c4f5c0
bool Instance::IsExpired() const {
    return expired;
}

// Linux XP2 RVA 0x2c4f800
Simulation::Congress::Int Instance::GetEndingTurn() const {
    return end;
}

// Linux XP2 RVA 0x29379b0
bool Instance::HigherTopScore(ScoreEntry a, ScoreEntry b) {
    return a.second > b.second;
}

// Linux XP2 RVA 0x2938290
bool Instance::HigherBottomScore(ScoreEntry a, ScoreEntry b) {
    return a.second > b.second;
}

// Linux XP2 RVA 0x206dd10
std::span<const Simulation::Congress::Hash> Instance::GetData(Simulation::Congress::Int kind) const {
    const std::span<const Simulation::Congress::Hash> range{data};
    return data_type == kind ? range : range.last(0);
}

// Linux XP2 RVA 0x292e7d0
Simulation::Congress::Hash Instance::GetNumMembers() const {
    return static_cast<Simulation::Congress::Hash>(members.size());
}

// Linux XP2 RVA 0x292eca0
bool Instance::ContainsPlayerID(Simulation::Congress::Int player) const {
    return target == player || std::ranges::find(members, player) != members.end();
}

// Linux XP2 RVA 0x292f240
bool Instance::HasPlayerExamined(Simulation::Congress::Int player) const {
    if (target == player) return examined.at(examined.size() - 1);
    auto it = std::ranges::find(members, player);
    return it == members.end() || examined.at(it - members.begin());
}

// Linux XP2 RVA 0x2930da0
void Instance::SetPlayerExamined(Simulation::Congress::Int player, bool value) {
    if (examined.size() != members.size() + 1) return;
    if (target == player) examined.back() = value;
    else if (auto it = std::ranges::find(members, player); it != members.end())
        examined[it - members.begin()] = value;
}

// Linux XP2 RVA 0x292e7e0
bool Instance::IsGoalCompleted() const {
    return std::find(goals.begin(), goals.end(), false) == goals.end();
}

// Linux XP2 RVA 0x29338f0
bool Instance::IsActive() const {
    return !complete && !expired && end != -1;
}

// Linux XP2 RVA 0x2932980
Simulation::Congress::Int Instance::GetTurnsRemaining(Simulation::Congress::Int turn) const {
    return static_cast<Simulation::Congress::Int>(static_cast<Simulation::Congress::Hash>(end) - turn);
}

// Linux XP2 RVA 0x2430320
Simulation::Congress::Int Instance::GetPlayerScore(Simulation::Congress::Int player) const {
    return static_cast<Simulation::Congress::Hash>(player) < scores.size() ? scores[player] : 0;
}

// Linux XP2 RVA 0x2930a10
bool Instance::IsPlayerInFirstPlace(Simulation::Congress::Int player) const {
    Simulation::Congress::Int best = 0, own = 0;
    for (auto id : members) {
        if (id == player) own = scores.at(id);
        best = std::max(best, scores.at(id));
    }
    return own > 0 && own == best;
}

// Linux XP2 RVA 0x2930ad0
bool Instance::IsPlayerInTopScoreBracket(Simulation::Congress::Int player) const {
    const auto order = Simulation::Congress::ranked(*this, HigherTopScore);
    auto it = std::ranges::find(order, player);
    return it != order.end() && static_cast<std::size_t>(it - order.begin()) <= order.size() / 4;
}

// Linux XP2 RVA 0x2930c30
bool Instance::IsPlayerInBottomScoreBracket(Simulation::Congress::Int player) const {
    const auto order = Simulation::Congress::ranked(*this, HigherBottomScore);
    auto it = std::ranges::find(order, player);
    const auto rank = static_cast<std::size_t>(it - order.begin());
    return it != order.end() && rank > order.size() / 4 && rank <= order.size() / 2;
}

// Linux XP2 RVA 0x2933880
Simulation::Congress::Int Instance::GetPlayerTier(Simulation::Congress::Int player) const {
    if (!ContainsPlayerID(player) || !scores.at(player)) return -1;
    if (IsPlayerInFirstPlace(player)) return 1;
    if (IsPlayerInTopScoreBracket(player)) return 2;
    return IsPlayerInBottomScoreBracket(player) ? 3 : 0;
}

// Linux XP2 RVA 0x292a390
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    const auto* slot = dynamic_cast<const Simulation::Components::EmergencyComponent*>(game.GetComponentByIndex(game.emergency_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x292b2c0
Simulation::Emergency::Events* Manager::EditParent() { return events; }

// Linux XP2 RVA 0x203bad0
const Simulation::Emergency::Definition* Manager::At(Simulation::Emergency::Hash index) const {
    if (index >= size()) return nullptr;
    const auto it = definitions.find(static_cast<Simulation::Emergency::Int>(index));
    return it == definitions.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2159810
const Simulation::Emergency::Definition* Manager::Find(Simulation::Emergency::Hash value) const {
    if (value < size()) return At(value);
    for (const auto& [id, def] : definitions)
        if (def.hash == value && value != UINT32_MAX) return &def;
    return nullptr;
}

// Linux XP2 RVA 0x22c55d0
Simulation::Emergency::Hash Manager::size() const { return static_cast<Simulation::Emergency::Hash>(definitions.size()); }

// Linux XP2 RVA 0x2938820
Simulation::Emergency::Hash Manager::GetCount() const { return size(); }

// Linux XP2 RVA 0x242d850
Simulation::Emergency::Int Manager::FindEmergencyIndex(Simulation::Emergency::Hash value) const {
    const auto id = static_cast<Simulation::Emergency::Int>(value);
    if (definitions.contains(id)) return id;
    for (const auto& [index, def] : definitions)
        if (def.hash == value && value != UINT32_MAX) return index;
    return -1;
}

} // namespace GameCore::Emergency

namespace Simulation::Emergency {

namespace {
constexpr Hash duration_scaling = 0xafc894aa;
constexpr Hash religious = 0x7088855a, religious_goal = 0xda9861cd;
constexpr Hash occupation = 0x61a4d669, capture = 0x193aa34e;

Int sum(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
Int difference(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) - b); }
Int product(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) * b); }

bool human(const GameCore::Emergency::Manager& m, Int id) {
    auto it = m.diplomacy.players.find(id);
    return it != m.diplomacy.players.end() && !it->second.ai;
}

const Definition* definition(const GameCore::Emergency::Manager& m, const Instance* e) {
    if (!e || e->type == -1) return nullptr;
    auto it = m.definitions.find(e->type);
    return it == m.definitions.end() ? nullptr : &it->second;
}

void configure(Instance& e, const Definition& d, const Eras::Speed& speed) {
    e.hostile = d.hostile;
    e.adjusted_duration = speed.AdjustForGameSpeed(d.duration, duration_scaling);
}

bool met(const GameCore::Emergency::Manager& m, Int id, Int target) {
    auto it = m.relations.find(id);
    if (it != m.relations.end() && target >= 0) return it->second->met.at(target);
    auto p = m.congress.players.find(id);
    return p != m.congress.players.end() && p->second.met.contains(target);
}

std::vector<Int> invitees(const GameCore::Emergency::Manager& m, const Instance& e, const Definition& d) {
    std::vector<Int> result;
    for (Int id : m.congress.alive_majors) {
        if (!met(m, id, e.target) || !m.effects.requirements(e, id, d.member_requirements)) continue;
        if (*d.hostile && m.teams.at(id) == m.teams.at(e.target)) continue;
        result.push_back(id);
    }
    return result;
}

void both_directions(GameCore::Emergency::Manager& m, Instance* e, Relation relation, bool enable) {
    if (!e || !m.effects.relation) return;
    for (std::size_t i = 0; i < e->members.size(); ++i) {
        for (std::size_t j = e->members.size(); j > i + 1; --j) {
            auto a = e->members[i], b = e->members[j - 1];
            m.effects.relation(relation, a, b, enable);
            m.effects.relation(relation, b, a, enable);
        }
    }
}

void end_friendship(GameCore::Emergency::Manager& m, Int player, Int target) {
    m.friendships.erase({player, target});
    if (m.effects.relation) m.effects.relation(Relation::end_friendship, player, target, false);
}

void change_score(GameCore::Emergency::Manager& m, Int player, std::optional<Int> target, Int type, Int amount) {
    for (auto& e : m.congress.emergencies.entries) {
        // The native listeners do not test the lockout-expired flag.
        if (e.complete || e.end == -1 || e.type != type || !e.ContainsPlayerID(player) ||
            player == e.target || (target && *target != e.target)) continue;
        e.scores.at(player) = sum(e.scores.at(player), amount);
    }
}

template<class Count>
void score_assets(GameCore::Emergency::Manager& m, const ScoreSource& source, Count count) {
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

}

namespace GameCore::Emergency {

// Linux XP2 RVA 0x292a4c0
Manager::Manager(GameCore::Congress::Manager& session, GameCore::Diplomacy::Manager& game)
    : congress(session), diplomacy(game) {
    if (session.emergency_manager) throw std::logic_error("duplicate emergency manager");
    session.emergency_manager = this;
}

} // namespace GameCore::Emergency

namespace Simulation::Emergency {

namespace {
void disconnect(std::vector<Requirements::Unsubscribe>& handles) {
    for (auto& handle : handles) if (handle) handle();
    handles.clear();
}
} // namespace

}

namespace GameCore::Emergency {

Manager::~Manager() {
    Simulation::Emergency::disconnect(triggers);
    Simulation::Emergency::disconnect(score_handles);
    if (destroyed) destroyed();
    if (player_turn) player_turn();
    congress.emergency_manager = nullptr;
}

Simulation::Emergency::Instance& Manager::add(Simulation::Emergency::Int target, Simulation::Emergency::Int type) {
    auto& e = congress.emergencies[{target, type}];
    if (const auto* d = Simulation::Emergency::definition(*this, &e)) Simulation::Emergency::configure(e, *d, speed);
    return e;
}

// Linux XP2 RVA 0x292f5c0
void Manager::StartEmergency(Simulation::Emergency::Int target, Simulation::Emergency::Int type, Simulation::Emergency::Int turn,
                             const std::function<void(Simulation::Emergency::Instance&)>& setup) {
    auto& store = congress.emergencies;
    if (!enabled || store.GetEmergency(target, type)) return;
    const auto& d = definitions.at(type);
    if (d.target_requirements.empty()) return;

    Simulation::Emergency::Instance provisional{target, type};
    setup(provisional);
    store.evaluating.push_back(provisional);
    const auto& candidate = store.evaluating.back();
    auto player = diplomacy.players.find(target);
    if ((target == -1 || (player != diplomacy.players.end() && player->second.major && d.hostile))
        && effects.requirements(candidate, target, d.target_requirements)) {
        auto members = target == -1 ? congress.alive_majors : Simulation::Emergency::invitees(*this, candidate, d);
        if (members.size() > 1) {
            Simulation::Emergency::Instance e{target, type, turn, -1, false, false, std::move(members)};
            Simulation::Emergency::configure(e, d, speed);
            setup(e);
            store.entries.push_back(std::move(e));
        }
    }
    store.evaluating.clear();
}

// Linux XP2 RVA 0x2933580
void Manager::ExpandEmergencyInvitees(Simulation::Emergency::Instance* e) {
    const auto* d = Simulation::Emergency::definition(*this, e);
    if (d && diplomacy.players.contains(e->target) && d->hostile)
        e->members = Simulation::Emergency::invitees(*this, *e, *d);
}

// Linux XP2 RVA 0x2933560
void Manager::PrepareEmergencyForCongress(Simulation::Emergency::Int target, Simulation::Emergency::Int type) {
    ExpandEmergencyInvitees(congress.emergencies.EditEmergency(target, type));
}

// Linux XP2 RVA 0x29309e0
void Manager::PlayerGlancedAtEmergency(Simulation::Emergency::Int player, Simulation::Emergency::Instance* e) {
    if (e) e->SetPlayerExamined(player, true);
}

// Linux XP2 RVA 0x292f160
bool Manager::GetNextEmergencyThatNeedsPlayerAttention(Simulation::Emergency::Int player, Simulation::Emergency::Int& target, Simulation::Emergency::Int& type) const {
    for (const auto& e : congress.emergencies.entries) {
        if (e.complete || e.HasPlayerExamined(player)) continue;
        target = e.target;
        type = e.type;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2930920
void Manager::RejectEmergency(Simulation::Emergency::Int player, Simulation::Emergency::Int target, Simulation::Emergency::Int type) {
    auto* e = congress.emergencies.EditEmergency(target, type);
    if (!e || !e->ContainsPlayerID(player)) return;
    auto it = std::ranges::find(e->members, player);
    if (it == e->members.end()) return;
    PlayerGlancedAtEmergency(player, e);
    e->members.erase(it);
    if (effects.dispatch) effects.dispatch(Simulation::Emergency::Signal::rejected, *e);
}

// Linux XP2 RVA 0x292d0d0
Simulation::Emergency::Int Manager::ConfirmEmergency(const Simulation::Emergency::Instance* e, bool check_goal) const {
    if (!e) return -1;
    const auto& d = definitions.at(e->type);
    const auto plots = e->GetData(0);
    if (plots.empty()) return -1;
    if (check_goal) {
        if (d.goal_trigger != Simulation::Emergency::religious && d.goal_trigger != Simulation::Emergency::religious_goal) return -1;
        return city_at(plots.front()) ? -1 : 3;
    }
    if (d.trigger != Simulation::Emergency::capture && d.trigger != Simulation::Emergency::occupation && d.trigger != Simulation::Emergency::religious) return -1;
    const auto* city = city_at(plots.front());
    if (!city) return 3;
    if (d.trigger == Simulation::Emergency::capture && city->key.owner != e->target) return 2;
    if (d.trigger != Simulation::Emergency::religious) {
        if (city->key.owner == city->identity.original_owner) return 0;
        if (city->key.owner == Simulation::CityTransfer::GetOwnerBeforeOccupation(*city)) return 1;
    }
    return -1;
}

// Linux XP2 RVA 0x292f2c0
void Manager::FillEmergency(Simulation::Emergency::Instance* e) {
    if (!e) return;
    const auto& d = definitions.at(e->type);
    const auto plots = e->GetData(0);
    switch (d.trigger) {
    case 0x9a428a94: case 0xb8f3b387: case 0x48ed2676: case 0x5fe7d949:
    case 0x4822d7a8: case 0x63e0b202:
        e->goals.assign(1, false);
        break;
    case 0xa4fb4f0f: case Simulation::Emergency::occupation:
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
    case Simulation::Emergency::capture:
        if (!plots.empty()) {
            e->data.resize(1);
            e->goals.assign(1, false);
            e->data_type = 0;
        }
        break;
    case Simulation::Emergency::religious:
        if (!plots.empty()) {
            const auto plot = plots.front();
            const auto n = speed.AdjustForGameSpeed(d.duration, Simulation::Emergency::duration_scaling) / 2 + 1;
            if (n < 0) throw std::invalid_argument("negative religious goal count");
            e->data.assign(n, plot);
            e->goals.assign(n, false);
        }
        break;
    }
}

// Linux XP2 RVA 0x292fcb0
void Manager::ApplyBuffs(Simulation::Emergency::Instance* e) {
    const auto* d = Simulation::Emergency::definition(*this, e);
    if (!d || !effects.attach) return;
    for (const auto& modifier : d->buffs) effects.attach(*e, modifier, true);
}

// Linux XP2 RVA 0x2930290
void Manager::RemoveBuffs(Simulation::Emergency::Instance* e) {
    const auto* d = Simulation::Emergency::definition(*this, e);
    if (!d || d->buffs.empty() || !effects.owned) return;
    for (const auto& modifier : effects.owned(*e)) {
        const auto hash = GameCore::Utilities::MakeHash(modifier.name.c_str());
        for (const auto& buff : d->buffs) {
            if (GameCore::Utilities::MakeHash(buff.c_str()) != hash) continue;
            effects.clear(modifier.id);
            break;
        }
    }
}

// Linux XP2 RVA 0x2930480
void Manager::ApplyRewards(Simulation::Emergency::Instance* e, bool success) {
    const auto* d = Simulation::Emergency::definition(*this, e);
    if (!d || !effects.attach) return;
    for (const auto& reward : d->rewards) {
        if (reward.success == success) effects.attach(*e, reward.modifier, true);
    }
}

// Linux XP2 RVA 0x292fe20
void Manager::ApplyPeace(Simulation::Emergency::Instance* e) {
    if (!e) return;
    for (std::size_t i = 0; i < e->members.size(); ++i) {
        auto a = e->members[i];
        for (std::size_t j = i + 1; j < e->members.size(); ++j) {
            auto b = e->members[j];
            if (!relations.at(a)->at_war.at(b)) continue;
            if (effects.relation) effects.relation(Simulation::Emergency::Relation::peace, a, b, true);
        }
    }
}

// Linux XP2 RVA 0x292fed0
void Manager::ApplyWar(Simulation::Emergency::Instance* e) {
    if (!e) return;
    auto target = e->target;
    for (auto id : e->members) {
        if (friendships.contains({id, target})) {
            Simulation::Emergency::end_friendship(*this, id, target);
            Simulation::Emergency::end_friendship(*this, target, id);
        }
        auto& player = *relations.at(id);
        if (player.allied.at(target)) {
            player.allied[target] = false;
            if (effects.relation) effects.relation(Simulation::Emergency::Relation::end_alliance, id, target, false);
            relations.at(target)->allied.at(id) = false;
            if (effects.relation) effects.relation(Simulation::Emergency::Relation::end_alliance, target, id, false);
        }
        // DeclareWarOn(target, 0x1f4de45, true, false, false).
        if (!player.at_war.at(target) && effects.relation)
            effects.relation(Simulation::Emergency::Relation::war, id, target, true);
    }
}

// Linux XP2 RVA 0x2930050
void Manager::ApplyNotDeclaredFriends(Simulation::Emergency::Instance* e) {
    if (!e) return;
    for (auto id : e->members) {
        if (friendships.contains({id, e->target})) Simulation::Emergency::end_friendship(*this, id, e->target);
    }
}

// Linux XP2 RVA 0x29300e0
void Manager::ApplyOpenBorders(Simulation::Emergency::Instance* e) {
    Simulation::Emergency::both_directions(*this, e, Simulation::Emergency::Relation::borders, true);
}

// Linux XP2 RVA 0x2930760
void Manager::RemoveOpenBorders(Simulation::Emergency::Instance* e) {
    Simulation::Emergency::both_directions(*this, e, Simulation::Emergency::Relation::borders, false);
}

// Linux XP2 RVA 0x2930190
void Manager::ApplySharedVis(Simulation::Emergency::Instance* e) {
    Simulation::Emergency::both_directions(*this, e, Simulation::Emergency::Relation::visibility, true);
}

// Linux XP2 RVA 0x2930810
void Manager::RemoveSharedVis(Simulation::Emergency::Instance* e) {
    Simulation::Emergency::both_directions(*this, e, Simulation::Emergency::Relation::visibility, false);
}

// Linux XP2 RVA 0x2930220
void Manager::TargetNeedsToLookAtEmergency(Simulation::Emergency::Instance* e) {
    if (!e) return;
    e->examined.resize(e->members.size() + 1);
    e->SetPlayerExamined(e->target, false);
}

// Linux XP2 RVA 0x29308a0
void Manager::MembersNeedToLookAtEmergency(Simulation::Emergency::Instance* e) {
    if (!e) return;
    e->examined.resize(e->members.size() + 1);
    for (auto id : e->members) e->SetPlayerExamined(id, false);
}

// Linux XP2 RVA 0x2939020
EmergencySignal::EmergencySignal(Simulation::Emergency::Int id, const Simulation::Emergency::Instance& e, Simulation::Emergency::Hash kind)
    : target(e.target), type(e.type), start(e.start), player(id), event(kind) {}

// Linux XP2 RVA 0x292d280
void Manager::ApplyEmergency(Simulation::Emergency::Instance* e) {
    if (!e) return;
    FillEmergency(e);
    ApplyBuffs(e);
    const auto* d = Simulation::Emergency::definition(*this, e);
    if (!d) return;
    if (d->peace) ApplyPeace(e);
    if (d->war) ApplyWar(e);
    if (d->end_friendship) ApplyNotDeclaredFriends(e);
    if (d->open_borders) ApplyOpenBorders(e);
    if (d->shared_visibility) ApplySharedVis(e);
    TargetNeedsToLookAtEmergency(e);
    if (effects.notify) {
        for (auto id : congress.alive_majors) {
            if (!Simulation::Emergency::human(*this, id) || id == e->target) continue;
            Simulation::Emergency::Hash kind = 0xb5dc4ce3;
            if (!d->hostile.value_or(true))
                kind = Simulation::Emergency::met(*this, id, e->target) ? 0xf230ce09 : 0x486ae980;
            effects.notify(id, kind, *e, -1);
        }
    }
    if (effects.dispatch) effects.dispatch(Simulation::Emergency::Signal::started, *e);
    if (events) events->started.Emit(e->target, e->type, e->start);
    for (auto id : e->members) {
        if (Simulation::Emergency::human(*this, id)) signals.emplace_front(id, *e, Simulation::Emergency::start_event);
        if (auto it = stats.find(id); it != stats.end()) it->second->ChangeEmergenciesJoined(1);
    }
    if (Simulation::Emergency::human(*this, e->target)) signals.emplace_front(e->target, *e, Simulation::Emergency::start_event);
}

// Linux XP2 RVA 0x292db40
void Manager::RemoveEmergency(Simulation::Emergency::Instance* e, bool success, Simulation::Emergency::Int turn) {
    if (!e) return;
    RemoveBuffs(e);
    ApplyRewards(e, success);
    const auto* d = Simulation::Emergency::definition(*this, e);
    if (!d) return;
    if (d->open_borders) RemoveOpenBorders(e);
    if (d->shared_visibility) RemoveSharedVis(e);
    MembersNeedToLookAtEmergency(e);
    TargetNeedsToLookAtEmergency(e);
    if (effects.notify) {
        for (auto id : congress.alive_majors) {
            if (!Simulation::Emergency::human(*this, id)) continue;
            Simulation::Emergency::Hash kind = 0x61a7540c;
            if (d->hostile.value_or(true)) {
                if (id == e->target) kind = success ? 0x488e63f4 : 0x9568b110;
                else kind = success ? 0x2ddcd4d1 : 0x72845674;
            }
            effects.notify(id, kind, *e, -1);
        }
    }
    e->complete = true;
    e->end = Simulation::Emergency::difference(turn, 1);
    if (effects.dispatch) effects.dispatch(Simulation::Emergency::Signal::ended, *e);
    if (events) events->ended.Emit(e->target, e->type, e->start);
    for (auto id : e->members) {
        if (Simulation::Emergency::human(*this, id)) signals.emplace_front(id, *e, Simulation::Emergency::member_end);
    }
    if (Simulation::Emergency::human(*this, e->target)) signals.emplace_front(e->target, *e, Simulation::Emergency::target_end);
}

// Linux XP2 RVA 0x2931b70
void Manager::OnPlayerTurnStarted(Simulation::Emergency::Int player) {
    if (!Simulation::Emergency::human(*this, player) || !effects.report) return;
    for (const auto& s : signals) {
        if (s.player != player) continue;
        if (s.event == Simulation::Emergency::start_event) effects.report(Simulation::Emergency::start_event, s.target, s.type, s.start);
        effects.report(Simulation::Emergency::update_event, s.target, s.type, s.start);
    }
}

// Linux XP2 RVA 0x2931cb0
void Manager::OnPlayerDestroyed(Simulation::Emergency::Int player) {
    std::vector<Simulation::Emergency::Instance*> affected;
    congress.emergencies.EditPlayersEmergencies(affected, player);
    for (auto* e : affected) {
        if (e->target == player) continue;
        for (auto it = e->members.begin(); it != e->members.end();) {
            if (*it != player) {
                ++it;
                continue;
            }
            it = e->members.erase(it);
            if (effects.dispatch) effects.dispatch(Simulation::Emergency::Signal::member_lost, *e);
        }
    }
}

// Linux XP2 RVA 0x292c470
void Manager::DoTurn(Simulation::Emergency::Int turn) {
    if (!enabled) return;
    std::vector<Simulation::Emergency::Instance*> snapshot;
    for (auto& e : congress.emergencies.entries) snapshot.push_back(&e);
    signals.clear();
    for (auto* e : snapshot) {
        if (e->expired) continue;
        const auto* d = Simulation::Emergency::definition(*this, e);
        if (!d) continue;
        const auto first = Simulation::Emergency::sum(e->start, 1);
        if (e->end == -1) {
            if (!d->hostile.has_value() || !d->no_congress) continue;
            e->end = Simulation::Emergency::sum(first, speed.AdjustForGameSpeed(d->duration, Simulation::Emergency::duration_scaling));
        }
        if (first == turn && !e->complete) {
            if (e->GetNumMembers()) {
                const auto reason = ConfirmEmergency(e, false);
                if (reason == -1) {
                    ApplyEmergency(e);
                    continue;
                }
                for (auto id : e->members) {
                    if (Simulation::Emergency::human(*this, id) && effects.notify) effects.notify(id, 0x8c168dfc, *e, reason);
                }
            }
            e->complete = true;
            e->end = e->start;
            continue;
        }
        if (turn >= Simulation::Emergency::sum(e->end, d->lockout)) {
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
        for (Simulation::Emergency::Hash plot : e->GetData(0)) {
            const auto* city = city_at(plot);
            if (!city || (city->key.owner != e->target && d->goal_trigger != Simulation::Emergency::religious &&
                          d->goal_trigger != Simulation::Emergency::religious_goal)) e->goals.at(index) = true;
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
void Manager::ApplyFunctionToMatchingEmergencies(Simulation::Emergency::Int type, const std::function<void(Simulation::Emergency::Instance&)>& fn) {
    for (auto& e : congress.emergencies.entries)
        if (e.GetNumGoals() && e.type == type && !e.complete && e.end != -1) fn(e);
}

} // namespace GameCore::Emergency

namespace Simulation::Emergency {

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

}

namespace GameCore::Emergency {

// Linux XP2 RVA 0x2930f20
void Manager::CheckMilitaryAllianceStart(Simulation::Emergency::Int previous, Simulation::Emergency::Int owner, const Simulation::Emergency::City* city, Simulation::Emergency::Int type) {
    if (!city || city->plot_state.center == -1) return;
    const auto player = diplomacy.players.find(previous);
    if (player == diplomacy.players.end() || !player->second.major) return;
    std::vector<const Simulation::Emergency::Instance*> current;
    congress.emergencies.GetPlayersEmergencies(current, owner);
    for (const auto* e : current)
        if (e->target == previous && previous != owner) return;
    StartEmergency(owner, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetMilitaryData(e, *city); });
}

// Linux XP2 RVA 0x2935a70
void Manager::SetMilitaryData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city) {
    Simulation::Emergency::set_plot(e, city);
    e.strings = {city.name};
}

// Linux XP2 RVA 0x2931060
void Manager::CheckSettlementAllianceStart(const Simulation::Emergency::City* city, bool, Simulation::Emergency::Int type) {
    if (city && city->plot_state.center != -1)
        StartEmergency(-1, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetSettlementData(e, *city); });
}

// Linux XP2 RVA 0x2935bd0
void Manager::SetSettlementData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city) {
    Simulation::Emergency::set_plot(e, city);
}

// Linux XP2 RVA 0x29310f0
void Manager::CheckCityStateStart(Simulation::Emergency::Int previous, const Simulation::Emergency::City* city, Simulation::Emergency::Int type) {
    if (!city || city->plot_state.center == -1 || !city->original_capital ||
        city->identity.original_owner != previous || !minors.contains(previous)) return;
    StartEmergency(city->key.owner, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetCityStateData(e, *city); });
}

// Linux XP2 RVA 0x2935d00
void Manager::SetCityStateData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city) {
    Simulation::Emergency::set_plot(e, city);
    e.strings = {city.name};
}

// Linux XP2 RVA 0x29311c0
void Manager::CheckReligiousStart(const Simulation::Emergency::City* city, Simulation::Emergency::Int, Simulation::Emergency::Int next, Simulation::Emergency::Int type) {
    if (!city || city->plot_state.center == -1 || next == -1 || city->faith.previous_majority == -1) return;
    const auto owner = city->key.owner;
    if (holy_city(owner) != city || religion_created(owner) != city->faith.previous_majority ||
        city->faith.previous_majority == next || religion_created(owner) == next) return;
    for (auto id : congress.alive_majors) {
        if (religion_created(id) != next) continue;
        if (id != owner && id != -1)
            StartEmergency(id, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetReligiousData(e, *city); });
        break;
    }
}

// Linux XP2 RVA 0x2935e60
void Manager::SetReligiousData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city) {
    Simulation::Emergency::set_plot(e, city);
    e.strings = {city.name, religion_name(city.key.owner)};
}

// Linux XP2 RVA 0x2931380
void Manager::CheckSpyingStart(Simulation::Emergency::Int spy, Simulation::Emergency::Int victim, Simulation::Emergency::Int type) {
    if (!diplomacy.players.contains(spy) || !diplomacy.players.contains(victim)) return;
    StartEmergency(spy, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetSpyingData(e); });
}

// Linux XP2 RVA 0x2936000
void Manager::SetSpyingData(Simulation::Emergency::Instance& e) {
    e.data.clear();
    e.data_type = -1;
}

// Linux XP2 RVA 0x2931470
void Manager::CheckBackstabStart(Simulation::Emergency::Int attacker, Simulation::Emergency::Int victim, Simulation::Emergency::Int type, Simulation::Emergency::Hash war) {
    if (!diplomacy.players.contains(attacker) || !diplomacy.players.contains(victim) ||
        war == 0xfb189687 || war == 0x1f4de45 || war == 0x114b1c94) return;
    StartEmergency(attacker, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetBackstabData(e, victim); });
}

// Linux XP2 RVA 0x29361c0
void Manager::SetBackstabData(Simulation::Emergency::Instance& e, Simulation::Emergency::Int victim) {
    e.data = {static_cast<Simulation::Emergency::Hash>(victim)};
    e.data_type = 1;
    e.strings = {"", "", player_name(victim)};
}

// Linux XP2 RVA 0x2931520
void Manager::CheckAidRequestStart(Simulation::Emergency::Int player, Simulation::Emergency::Hash first, Simulation::Emergency::Hash second, Simulation::Emergency::Hash third, Simulation::Emergency::Int type) {
    auto it = diplomacy.players.find(player);
    if (it == diplomacy.players.end() || !it->second.major || !it->second.alive) return;
    if (aid_damage_min > first * 0.5 + second + third) return;
    StartEmergency(player, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetAidData(e, player); });
}

// Linux XP2 RVA 0x2936330
void Manager::SetAidData(Simulation::Emergency::Instance& e, Simulation::Emergency::Int player) {
    e.data = {static_cast<Simulation::Emergency::Hash>(player)};
    e.data_type = 1;
}

// Linux XP2 RVA 0x2931630
void Manager::CheckMilitaryAidStart(Simulation::Emergency::Int attacker, Simulation::Emergency::Int victim, Simulation::Emergency::Int type, Simulation::Emergency::Hash) {
    if (!diplomacy.players.at(attacker).major || !diplomacy.players.at(victim).major) return;
    if (!diplomatic_relations || !military_aid_min)
        throw std::logic_error("military aid requires diplomatic relations and grievance threshold");
    if (relations.at(victim)->GetGrievancesFromPlayer(attacker, *diplomatic_relations) < *military_aid_min) return;
    StartEmergency(victim, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetMilitaryAidData(e, victim); });
}

// Linux XP2 RVA 0x2936450
void Manager::SetMilitaryAidData(Simulation::Emergency::Instance& e, Simulation::Emergency::Int victim) {
    e.data = {static_cast<Simulation::Emergency::Hash>(victim)};
    e.data_type = 1;
}

// Linux XP2 RVA 0x2931710
void Manager::CheckInjectionStart(Simulation::Emergency::Int type) {
    StartEmergency(-1, type, congress.current_turn, [&](Simulation::Emergency::Instance& e) { SetInjectionData(e); });
}

// Linux XP2 RVA 0x2936550
void Manager::SetInjectionData(Simulation::Emergency::Instance& e) {
    e.data.clear();
    e.data_type = -1;
}

// Linux XP2 RVA 0x2931780
void Manager::CheckMilitaryAllianceGoal(Simulation::Emergency::Int previous, const Simulation::Emergency::City* city, Simulation::Emergency::Int type) {
    if (city) ApplyFunctionToMatchingEmergencies(type, [&](Simulation::Emergency::Instance& e) { MarkMilitaryGoal(e, previous, *city); });
}

// Linux XP2 RVA 0x2936640
void Manager::MarkMilitaryGoal(Simulation::Emergency::Instance& e, Simulation::Emergency::Int previous, const Simulation::Emergency::City& city) {
    if (e.target == previous) Simulation::Emergency::mark_plots(e, city);
}

// Linux XP2 RVA 0x2931800
void Manager::CheckCityStateGoal(const Simulation::Emergency::City* city, Simulation::Emergency::Int type) {
    if (city) ApplyFunctionToMatchingEmergencies(type, [&](Simulation::Emergency::Instance& e) { MarkCityStateGoal(e, *city); });
}

// Linux XP2 RVA 0x2936790
void Manager::MarkCityStateGoal(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city) {
    Simulation::Emergency::mark_plots(e, city);
}

// Linux XP2 RVA 0x2931880
void Manager::CheckReligiousGoal(const Simulation::Emergency::City* city, Simulation::Emergency::Int previous, Simulation::Emergency::Int next, Simulation::Emergency::Int type) {
    if (city) ApplyFunctionToMatchingEmergencies(type, [&](Simulation::Emergency::Instance& e) {
        MarkReligiousGoal(e, *city, previous, next);
    });
}

// Linux XP2 RVA 0x29368d0
void Manager::MarkReligiousGoal(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city, Simulation::Emergency::Int previous, Simulation::Emergency::Int next) {
    const auto religion = religion_created(e.target);
    if (previous == religion && next != religion) Simulation::Emergency::mark_plots(e, city);
}

// Linux XP2 RVA 0x292a6a0
void Manager::Initialize(Simulation::Emergency::Events* parent) {
    events = parent;
    if (!events || !enabled) return;
    // The normal entry path calls Uninitialize before rebinding. Clear old
    // local handles too if the host has supplied a new parent directly.
    Simulation::Emergency::disconnect(triggers);
    if (destroyed) destroyed();
    if (player_turn) player_turn();
    Simulation::Emergency::disconnect(score_handles);
    triggers.resize(GetCount() * 2);
    std::size_t index = 0;
    for (const auto& [id, def] : definitions) {
        const Simulation::Emergency::Int type = id;
        auto& start = triggers[index++];
        auto& goal = triggers[index++];
        switch (def.trigger) {
        case Simulation::Emergency::occupation:
            start = events->occupied.Subscribe([this, type](Simulation::Emergency::Int previous, const Simulation::Emergency::City* city) {
                OnOccupation(previous, *city, type);
            });
            break;
        case 0xa4fb4f0f:
            start = events->built.Subscribe([this, type](const Simulation::Emergency::City* city, bool) {
                CheckSettlementAllianceStart(city, false, type);
            });
            break;
        case Simulation::Emergency::capture:
            start = events->captured.Subscribe([this, type](Simulation::Emergency::Int previous, const Simulation::Emergency::City* city) {
                CheckCityStateStart(previous, city, type);
            });
            break;
        case Simulation::Emergency::religious:
            start = events->converted.Subscribe([this, type](const Simulation::Emergency::City* city, Simulation::Emergency::Int previous, Simulation::Emergency::Int next) {
                CheckReligiousStart(city, previous, next, type);
            });
            break;
        case 0x48ed2676:
            start = events->spying.Subscribe([this, type](Simulation::Emergency::Int spy, Simulation::Emergency::Int victim) {
                CheckSpyingStart(spy, victim, type);
            });
            break;
        case 0xf4a7407b:
            start = events->nuclear.Subscribe([this, type](const GameCore::Player::Instance* player,
                                                          const Simulation::PlotCoord& plot, GameCore::WMDTypes) {
                CheckNuclearStart(player, plot, type);
            });
            break;
        case 0x6134199e:
            start = events->declaration.Subscribe([this, type](Simulation::Emergency::Int a, Simulation::Emergency::Int b, Simulation::Emergency::Hash war, bool) {
                CheckBackstabStart(a, b, type, war);
            });
            break;
        case 0x63e0b202:
            start = events->damage.Subscribe([this, type](Simulation::Emergency::Hash, Simulation::Emergency::Int id, Simulation::Emergency::Hash a, Simulation::Emergency::Hash b, Simulation::Emergency::Hash c) {
                OnDamage(id, a, b, c, type);
            });
            break;
        case 0xb8f3b387:
            start = events->congress.Subscribe([this, type] { CheckInjectionStart(type); });
            break;
        case 0x4822d7a8:
            start = events->declaration.Subscribe([this, type](Simulation::Emergency::Int a, Simulation::Emergency::Int b, Simulation::Emergency::Hash war, bool) {
                CheckMilitaryAidStart(a, b, type, war);
            });
            break;
        case 0x9a428a94:
            start = events->turn.Subscribe([this, type](Simulation::Emergency::Hash) { CheckInjectionStart(type); });
            break;
        }
        switch (def.goal_trigger) {
        case Simulation::Emergency::occupation:
            goal = events->occupied.Subscribe([this, type](Simulation::Emergency::Int previous, const Simulation::Emergency::City* city) {
                OnOccupationGoal(previous, city, type);
            });
            break;
        case 0xbbceab76:
            goal = events->liberated.Subscribe([this, type](Simulation::Emergency::Int, const Simulation::Emergency::City* city) { CheckCityStateGoal(city, type); });
            break;
        case Simulation::Emergency::religious:
            goal = events->converted.Subscribe([this, type](const Simulation::Emergency::City* city, Simulation::Emergency::Int previous, Simulation::Emergency::Int next) {
                CheckReligiousGoal(city, previous, next, type);
            });
            break;
        case Simulation::Emergency::religious_goal:
            goal = events->turn.Subscribe([this, type](Simulation::Emergency::Hash turn) {
                CheckNewReligiousGoal(type, turn, congress.current_turn);
            });
            break;
        }
    }
    AttachScoreListeners();
    destroyed = events->destroyed.Subscribe([this](Simulation::Emergency::Int player) { OnPlayerDestroyed(player); });
    player_turn = events->player_turn.Subscribe([this](Simulation::Emergency::Int player) { OnTurnStarted(player); });
    congress.emergencies.entries.clear();
    congress.emergencies.evaluating.clear();
    signals.clear();
}

// Linux XP2 RVA 0x29339e0
void Manager::OnOccupation(Simulation::Emergency::Int previous, const Simulation::Emergency::City& city, Simulation::Emergency::Int type) {
    CheckMilitaryAllianceStart(previous, city.key.owner, &city, type);
}

// Linux XP2 RVA 0x2934050
void Manager::OnDamage(Simulation::Emergency::Int player, Simulation::Emergency::Hash a, Simulation::Emergency::Hash b, Simulation::Emergency::Hash c, Simulation::Emergency::Int type) {
    CheckAidRequestStart(player, a, b, c, type);
}

// Linux XP2 RVA 0x29343d0
void Manager::OnOccupationGoal(Simulation::Emergency::Int previous, const Simulation::Emergency::City* city, Simulation::Emergency::Int type) {
    CheckMilitaryAllianceGoal(previous, city, type);
}

// Linux XP2 RVA 0x2934840
void Manager::OnTurnStarted(Simulation::Emergency::Int player) {
    OnPlayerTurnStarted(player);
}

// Linux XP2 RVA 0x292c000
void Manager::Uninitialize() {
    if (!events) {
        Simulation::Emergency::disconnect(triggers);
        return;
    }
    if (!enabled) return;
    Simulation::Emergency::disconnect(triggers);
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
    Simulation::Emergency::disconnect(score_handles);
}

} // namespace GameCore::Emergency

namespace Simulation::Emergency {

namespace {
Int gift_turns(const GameCore::Emergency::Manager& m, Int from, Int to, Int type, Int duration) {
    Int remaining = 0;
    for (const auto& e : m.congress.emergencies.entries) {
        if (!e.complete && e.end != -1 && e.type == type && e.ContainsPlayerID(from) &&
            e.target != from && e.target == to) remaining = e.GetTurnsRemaining(m.congress.current_turn);
    }
    return std::min(remaining, duration);
}
} // namespace

}

namespace GameCore::Emergency {

// Linux XP2 RVA 0x2931fe0
void Manager::ScoreOnProjectComplete(const Simulation::Emergency::City& city, std::optional<Simulation::Emergency::Hash> project, const Simulation::Emergency::ScoreRule& rule) {
    if (!project || project != rule.project) return;
    ChangePlayerScore(city.key.owner, rule.score.type, rule.score.amount);
    if (project_report) project_report(0x6a1f04b8, city.key.owner, rule.score.type);
}

// Linux XP2 RVA 0x2932290
void Manager::ScoreOnAttackedEnemyCity(const Simulation::Emergency::CombatResult& result, const Simulation::Emergency::ScoreSource& source) {
    if (result.versus != 0xc2f3d823 || !result.city_center) return;
    const auto& p = result.participants;
    ChangePlayerScore(p.attacker->owner, p.defending_district_owner.value(), source.type, source.amount);
}

// Linux XP2 RVA 0x2932330
void Manager::ScoreOnKilledEnemy(const Simulation::Emergency::CombatResult& result, const Simulation::Emergency::ScoreSource& source) {
    const auto& p = result.participants;
    const auto owner = p.attacker ? p.attacker->owner : p.attacking_district_owner.value();
    if (p.defender && p.defender->delayed_death)
        ChangePlayerScore(owner, p.defender->owner, source.type, source.amount);
}

// Linux XP2 RVA 0x29323f0
void Manager::ScoreOnReligionAttack(const Simulation::Emergency::CombatResult& result, const Simulation::Emergency::ScoreSource& source) {
    const auto& p = result.participants;
    if (result.versus == 0x58e7998b && p.attacker && p.defender)
        ChangePlayerScore(p.attacker->owner, p.defender->owner, source.type, source.amount);
}

// Linux XP2 RVA 0x2932490
void Manager::ScoreOnReligionInEnemyTerritory(const Simulation::Emergency::ScoreSource& source) {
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
                        e.scores.at(player) = Simulation::Emergency::sum(e.scores.at(player), source.amount);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2932790
void Manager::ScoreOnGoldPerTurn(Simulation::Emergency::Int from, Simulation::Emergency::Int to, const GameCore::Diplomacy::Deal::Instance& deal, const Simulation::Emergency::ScoreSource& source) {
    if (!deal.IsGift()) return;
    for (const auto& item : deal.GetItems()) {
        if (item->GetType() != GameCore::Diplomacy::Deal::Item::Gold::type || item->GetDuration() <= 0) continue;
        const auto n = Simulation::Emergency::gift_turns(*this, from, to, source.type, item->GetDuration());
        ChangePlayerScore(item->GetFromPlayer(), item->GetToPlayer(), source.type,
                          Simulation::Emergency::product(Simulation::Emergency::product(source.amount, n), item->GetAmount()));
    }
}

// Linux XP2 RVA 0x29329a0
void Manager::ScoreOnGoldPerTurnReneged(Simulation::Emergency::Int from, Simulation::Emergency::Int to, const GameCore::Diplomacy::Deal::Item::Instance& item, const Simulation::Emergency::ScoreSource& source) {
    if (item.GetFromPlayer() != from || item.GetToPlayer() != to ||
        item.GetType() != GameCore::Diplomacy::Deal::Item::Gold::type || item.GetDuration() <= 0) return;
    const auto n = Simulation::Emergency::gift_turns(*this, from, to, source.type, item.GetDuration());
    ChangePlayerScore(from, to, source.type, Simulation::Emergency::product(Simulation::Emergency::product(Simulation::Emergency::difference(0, n), source.amount), item.GetAmount()));
}

// Linux XP2 RVA 0x2932b20
void Manager::ScoreOnGoldFromDeal(Simulation::Emergency::Int, Simulation::Emergency::Int, const GameCore::Diplomacy::Deal::Instance& deal, const Simulation::Emergency::ScoreSource& source) {
    if (!deal.IsGift()) return;
    for (const auto& item : deal.GetItems())
        if (item->GetType() == GameCore::Diplomacy::Deal::Item::Gold::type && item->GetDuration() == 0)
            ChangePlayerScore(item->GetFromPlayer(), item->GetToPlayer(), source.type,
                              Simulation::Emergency::product(item->GetAmount(), source.amount));
}

// Linux XP2 RVA 0x2932ee0
void Manager::ScoreOnAtWarPerTurn(const Simulation::Emergency::ScoreSource& source) {
    for (auto player : congress.alive_majors)
        for (auto target : congress.alive_majors)
            if (player != target && relations.at(player)->at_war.at(target))
                Simulation::Emergency::change_score(*this, player, target, source.type, source.amount);
}

// Linux XP2 RVA 0x29330f0
void Manager::ScoreOnSacrificedUnit(const Simulation::Combat::MeleeUnit& unit, const Simulation::Emergency::ScoreSource& source) {
    ChangePlayerScore(unit.owner, source.type, Simulation::Emergency::product(unit.GetCombat(true), source.amount));
}

// Linux XP2 RVA 0x2933150
void Manager::ScoreOnGreatPersonPoints(Simulation::Emergency::Int player, std::optional<Simulation::Emergency::Hash> kind, Simulation::Emergency::Int amount, const Simulation::Emergency::ScoreRule& rule) {
    if (amount > 0 && kind && kind == rule.great_person)
        ChangePlayerScore(player, rule.score.type, Simulation::Emergency::product(amount, rule.score.amount));
}

// Linux XP2 RVA 0x292b4b0
void Manager::AttachScoreListeners() {
    for (const auto& rule : score_rules) {
        const auto& score = rule.score;
        auto& handles = score_handles;
        if (rule.project) handles.push_back(events->project.Subscribe([this, &rule](const Simulation::Emergency::City& city, auto project) {
            ScoreOnProjectComplete(city, project, rule);
        }));
        if (rule.military) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash turn) {
            OnMilitaryTurn(score, turn);
        }));
        if (rule.religious_units) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash) {
            ScoreOnReligionInEnemyTerritory(score);
        }));
        if (rule.gold) {
            handles.push_back(events->gift.Subscribe([this, &score](Simulation::Emergency::Int a, Simulation::Emergency::Int b, const GameCore::Diplomacy::Deal::Instance& deal) {
                ScoreOnGoldPerTurn(a, b, deal, score);
            }));
            handles.push_back(events->gift.Subscribe([this, &score](Simulation::Emergency::Int a, Simulation::Emergency::Int b, const GameCore::Diplomacy::Deal::Instance& deal) {
                ScoreOnGoldFromDeal(a, b, deal, score);
            }));
            handles.push_back(events->reneged.Subscribe([this, &score](Simulation::Emergency::Int a, Simulation::Emergency::Int b, const GameCore::Diplomacy::Deal::Item::Instance& item) {
                ScoreOnGoldPerTurnReneged(a, b, item, score);
            }));
        }
        if (rule.killed) handles.push_back(events->combat.Subscribe([this, &score](const Simulation::Emergency::CombatResult& result) {
            ScoreOnKilledEnemy(result, score);
        }));
        if (rule.city_attack) handles.push_back(events->combat.Subscribe([this, &score](const Simulation::Emergency::CombatResult& result) {
            ScoreOnAttackedEnemyCity(result, score);
        }));
        if (rule.religion_attack) handles.push_back(events->combat.Subscribe([this, &score](const Simulation::Emergency::CombatResult& result) {
            ScoreOnReligionAttack(result, score);
        }));
        if (rule.favor) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash) { ScoreOnFavorPerTurn(score); }));
        if (rule.co2) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash) {
            ScoreOnCO2PerTurn(score, worst_last_turn());
        }));
        if (rule.great_person) handles.push_back(events->points.Subscribe([this, &rule](Simulation::Emergency::Int id, auto kind, Simulation::Emergency::Int gain, Simulation::Emergency::Int) {
            ScoreOnGreatPersonPoints(id, kind, gain >> 8, rule);
        }));
        if (rule.building) handles.push_back(events->turn.Subscribe([this, &rule](Simulation::Emergency::Hash turn) {
            OnBuildingTurn(*rule.building, turn);
        }));
        if (rule.district) handles.push_back(events->turn.Subscribe([this, &rule](Simulation::Emergency::Hash turn) {
            OnDistrictTurn(*rule.district, turn);
        }));
        if (rule.religious) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash) {
            ScoreOnReligionInEnemyTerritory(score);
        }));
        if (rule.war) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash) { ScoreOnAtWarPerTurn(score); }));
        if (rule.bad_co2) handles.push_back(events->turn.Subscribe([this, &score](Simulation::Emergency::Hash) { ScoreOnBadCO2PerTurn(score); }));
        if (rule.sacrifice) handles.push_back(events->sacrificed.Subscribe([this, &score](const Simulation::Combat::MeleeUnit& unit) {
            ScoreOnSacrificedUnit(unit, score);
        }));
    }
}

// Linux XP2 RVA 0x2934a10
void Manager::OnMilitaryTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Hash) {
    ScoreOnMilitaryInEnemyTerritory(source, units, plot_owner);
}

// Linux XP2 RVA 0x29354d0
void Manager::OnBuildingTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Hash) {
    ScoreFromBuilding(source);
}

// Linux XP2 RVA 0x29355c0
void Manager::OnDistrictTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Hash) {
    ScoreFromDistrict(source);
}

// Linux XP2 RVA 0x2931930
void Manager::CheckNewReligiousGoal(Simulation::Emergency::Int type, Simulation::Emergency::Hash event_turn, Simulation::Emergency::Int current_turn) {
    ApplyFunctionToMatchingEmergencies(type, [&](Simulation::Emergency::Instance& e) {
        CheckReligiousProgress(e, event_turn, current_turn);
    });
}

// Linux XP2 RVA 0x2936a50
void Manager::CheckReligiousProgress(Simulation::Emergency::Instance& e, Simulation::Emergency::Hash event_turn, Simulation::Emergency::Int current_turn) {
    const auto religion = religion_created(e.target);
    if (static_cast<Simulation::Emergency::Int>(event_turn) <= Simulation::Emergency::sum(e.start, 1)) return;
    const auto plots = e.GetData(0);
    for (std::size_t i = 0; i < plots.size(); ++i) {
        if (e.goals.at(i)) continue;
        const auto* city = city_at(plots[i]);
        if (city && city->faith.GetMajorityReligion() != religion) e.goals[i] = true;
        else if (static_cast<Simulation::Emergency::Hash>(e.goals.size() - i) > static_cast<Simulation::Emergency::Hash>(e.GetTurnsRemaining(current_turn)))
            e.failed = true;
        break;
    }
}

// Linux XP2 RVA 0x2931de0
void Manager::ChangePlayerScore(Simulation::Emergency::Int player, Simulation::Emergency::Int target, Simulation::Emergency::Int type, Simulation::Emergency::Int amount) {
    Simulation::Emergency::change_score(*this, player, target, type, amount);
}

// Linux XP2 RVA 0x2931ee0
void Manager::ChangePlayerScore(Simulation::Emergency::Int player, Simulation::Emergency::Int type, Simulation::Emergency::Int amount) {
    Simulation::Emergency::change_score(*this, player, std::nullopt, type, amount);
}

// Linux XP2 RVA 0x29320b0
void Manager::ScoreOnMilitaryInEnemyTerritory(const Simulation::Emergency::ScoreSource& source,
        const std::map<Simulation::Emergency::Int, std::vector<Simulation::Emergency::UnitView>>& units,
        const std::function<std::optional<Simulation::Emergency::Int>(Simulation::PlotCoord)>& plot_owner) {
    for (Simulation::Emergency::Int player : congress.alive_majors) {
        for (Simulation::Emergency::Int target : congress.alive_majors) {
            if (player == target) continue;
            for (const auto& view : units.at(player)) {
                if (!Simulation::Fortify::IsCombat(view.unit) || view.operations.IsDelayedDeath()) continue;
                if (plot_owner(view.operations.location) != target) continue;
                ChangePlayerScore(player, target, source.type, source.amount);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2932c10
void Manager::ScoreOnFavorPerTurn(const Simulation::Emergency::ScoreSource& source) {
    for (auto id : congress.alive_majors) {
        const auto favor = stats.at(id)->GetNewFavor();
        if (favor > 0) ChangePlayerScore(id, source.type, Simulation::Emergency::product(favor, source.amount));
    }
}

// Linux XP2 RVA 0x2932ce0
void Manager::ScoreOnCO2PerTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Int worst_last_turn) {
    for (auto id : congress.alive_majors) {
        const auto& p = congress.players.at(id);
        const auto amount = Simulation::Emergency::difference(worst_last_turn, Simulation::Emergency::difference(p.this_co2, p.last_co2));
        if (amount > 0) ChangePlayerScore(id, source.type, Simulation::Emergency::product(amount, source.amount));
    }
}

// Linux XP2 RVA 0x2932dd0
void Manager::ScoreOnBadCO2PerTurn(const Simulation::Emergency::ScoreSource& source) {
    for (auto id : congress.alive_majors) {
        const auto& p = congress.players.at(id);
        const auto excess = Simulation::Emergency::difference(Simulation::Emergency::difference(p.this_co2, p.last_co2), congress.average_last_co2);
        if (excess <= 0) continue;
        const float value = (static_cast<float>(source.amount) * 0.001f) * static_cast<float>(excess);
        const auto points = value >= 0x1p31f || value < -0x1p31f ? std::numeric_limits<Simulation::Emergency::Int>::min()
                                                               : static_cast<Simulation::Emergency::Int>(value);
        ChangePlayerScore(id, source.type, points);
    }
}

// Linux XP2 RVA 0x29331f0
void Manager::ScoreFromBuilding(const Simulation::Emergency::ScoreSource& source) {
    Simulation::Emergency::score_assets(*this, source, [](const Simulation::Score::Player& p, Simulation::Emergency::Int type) {
        return p.GetNumBuildings(type);
    });
}

// Linux XP2 RVA 0x29333a0
void Manager::ScoreFromDistrict(const Simulation::Emergency::ScoreSource& source) {
    Simulation::Emergency::score_assets(*this, source, [](const Simulation::Score::Player& p, Simulation::Emergency::Int type) {
        return p.GetNumDistrictsOfType(type, false, false, true);
    });
}

// XP2 pending 0x293a520
void EmergencySignal::Construct() {
    /* XP2 assembly
    0x293a520: ret
    */
    ::xp2::unimplemented(0x293a520);
}

// XP2 pending 0x292a450
GameCore::Emergency::Manager * Manager::CreateComponent() {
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
    ::xp2::unimplemented(0x292a450);
}

// XP2 pending 0x292a620
// XP2 pending 0x292a680
void Manager::Destruct() {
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
    /* XP2 assembly
    0x292a680: push   rbx
    0x292a681: mov    rbx,rdi
    0x292a684: call   1f30990 <GameCore::Emergency::Manager::~Manager()@plt>
    0x292a689: mov    rdi,rbx
    0x292a68c: pop    rbx
    0x292a68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x292a620);
}

// Linux XP2 RVA 0x292d0c0
const Simulation::Emergency::Events* Manager::GetParent() const { return events; }

// Linux XP2 RVA 0x2931400
void Manager::CheckNuclearStart(const GameCore::Player::Instance* target, const Simulation::PlotCoord&, Simulation::Emergency::Int type) {
    if (target) StartEmergency(target->GetID(), type, congress.current_turn, SetNuclearData);
}

// Linux XP2 RVA 0x29360d0
void Manager::SetNuclearData(Simulation::Emergency::Instance& e) {
    e.data.clear();
    e.data_type = -1;
}

// Linux XP2 RVA 0x2937080
bool Manager::LowerLoyalty(const Simulation::Emergency::City* a, const Simulation::Emergency::City* b) {
    const auto left = a->GetCulturalIdentity().GetLoyalty();
    const auto right = b->GetCulturalIdentity().GetLoyalty();
    return left == right ? a->city.GetPopulation() < b->city.GetPopulation() : left < right;
}

// Linux XP2 RVA 0x29319a0
void Manager::GetLowestLoyaltyCities(std::vector<Simulation::Emergency::Hash>& sortedCities, Simulation::Emergency::Hash numCities,
                                     GameCore::PlayerTypes player) const {
    const auto& game = *GetParent()->game;
    const auto& cities = *game.GameGetPlayer(Simulation::Emergency::Int(player))->GetCities();
    std::vector<const Simulation::Emergency::City*> order;
    order.reserve(cities.GetList().size());
    for (auto it = cities.Begin(); it != cities.End(); ++it) order.push_back(&it->second);
    Simulation::Detail::AslSort(std::span{order}, order.size(), LowerLoyalty);
    const auto count = std::min(numCities, static_cast<Simulation::Emergency::Hash>(order.size()));
    sortedCities.reserve(count);
    for (Simulation::Emergency::Hash i = 0; i < count; ++i)
        sortedCities.push_back(order[i]->GetPlot(*game.map)->GetIndex(*game.map));
}

} // namespace GameCore::Emergency

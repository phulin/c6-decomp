#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include "GameCore/Game/Religion.hpp"
#include <algorithm>
#include <stdexcept>

namespace Simulation::PlayerOperations {

Parameters::Parameters(std::initializer_list<Entry> input) {
    for (const auto& entry : input) set(entry);
}

void Parameters::set(Entry entry) {
    const auto it = find(entry.first);
    if (it == end()) entries.push_back(std::move(entry));
    else entries[it - begin()] = std::move(entry);
}

std::vector<Parameters::Entry>::const_iterator Parameters::find(Hash key) const {
    return std::ranges::find(entries, key, &Entry::first);
}

const Value& Parameters::at(Hash key) const {
    return entries.at(find(key) - begin()).second;
}

Value& Parameters::operator[](Hash key) {
    const auto it = find(key);
    if (it != end()) return entries[it - begin()].second;
    return entries.emplace_back(Entry{key}).second;
}

void Parameters::erase(Hash key) {
    const auto it = find(key);
    if (it != end()) entries.erase(it);
}

}

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x203b5d0
Request::Request() : type(Simulation::PlayerOperations::Operation(0xffffffff)), mode(2) {}

// Linux XP2 RVA 0x203b620
Request::~Request() = default;

// Linux XP2 RVA 0x203e0b0
Request::Request(const Request&) = default;

// Linux XP2 RVA 0x203e150
Request::Request(Request&&) noexcept = default;

// Linux XP2 RVA 0x2d26ef0
Request& Request::operator=(const Request&) = default;

// Linux XP2 RVA 0x26a4d60
Simulation::PlayerOperations::Parameters& Request::EditParameters() { return parameters; }

// Linux XP2 RVA 0x2b56060
const Simulation::PlayerOperations::Parameters& Request::GetParameters() const { return parameters; }

// Linux XP2 RVA 0x2b55fc0
BaseHandler::BaseHandler() : type(Simulation::PlayerOperations::Operation(0xffffffff)) {}

// Linux XP2 RVA 0x26a4d70
BaseHandler::~BaseHandler() = default;

// Linux XP2 RVA 0x2b56070
Simulation::PlayerOperations::Operation BaseHandler::GetType() const { return type; }

// Linux XP2 RVA 0x2b55fe0
void BaseHandler::Initialize(Simulation::PlayerOperations::Id id, const Simulation::PlayerOperations::Parameters& input) {
    player = id;
    parameters = input;
}

// Linux XP2 RVA 0x2b55ff0
void BaseHandler::Initialize(Simulation::PlayerOperations::Id id, const Request& request) {
    player = id;
    parameters = request.GetParameters();
}

// Linux XP2 RVA 0x2b56020
bool BaseHandler::MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request* out) const {
    if (!out) return false;
    out->type = GetType();
    return true;
}

// Linux XP2 RVA 0x2b56090
void BaseHandler::Start() {}

// The request owns the payload. XP2 stores no additional handler data.
// Linux XP2 RVA 0x2b56040
bool BaseHandler::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x2b56050
bool BaseHandler::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x2b56860
void Manager::RegisterName(const char* name) {
    if (name) names.try_emplace(GameCore::Utilities::MakeHash(name), name);
}

// Linux XP2 RVA 0x2b568f0
const char* Manager::GetKeyName(Simulation::PlayerOperations::Hash key) const {
    const auto it = names.find(key);
    return it == names.end() ? nullptr : it->second.c_str();
}

// Linux XP2 RVA 0x2b59510
void Manager::RegisterHandler(Simulation::PlayerOperations::Operation type, const Simulation::PlayerOperations::Factory& factory) {
    if (auto existing = handlers.find(type); existing != handlers.end()) {
        existing->second.factory = factory;
        return;
    }
    GameCore::Player::Operations::HandlerEntry entry;
    entry.type = type;
    entry.factory = factory;
    handlers[type] = entry;
}

// Linux XP2 RVA 0x2b56c40
void Manager::RegisterHandler(const char* name, const Simulation::PlayerOperations::Factory& factory) {
    if (!name || !*name) return;
    RegisterName(name);
    const auto type = Simulation::PlayerOperations::Operation(GameCore::Utilities::MakeHash(name));
    if (auto existing = handlers.find(type); existing != handlers.end()) {
        existing->second.factory = factory;
        return;
    }
    GameCore::Player::Operations::HandlerEntry entry;
    entry.type = type;
    entry.name = name;
    entry.factory = factory;
    handlers[type] = entry;
}

// Linux XP2 RVA 0x2b56990
void Manager::Initialize(const Simulation::PlayerOperations::Factories& factories) {
    for (const auto* name : {
        "RESEARCH", "DECLARE_WAR", "MAKE_PEACE", "PROGRESS_CIVIC", "FOUND_PANTHEON",
        "FOUND_RELIGION", "ADD_BELIEF", "GIVE_INFLUENCE_TOKEN", "RECRUIT_GREAT_PERSON",
        "REJECT_GREAT_PERSON", "PATRONIZE_GREAT_PERSON", "UNLOCK_POLICIES", "LEVY_MILITARY",
        "RETURN_LEVIED_MILITARY", "SET_ESCAPE_ROUTE", "CHOOSE_ARTIFACT_PLAYER", "MOVE_GREAT_WORK",
        "APPOINT_GOVERNOR", "ASSIGN_GOVERNOR", "PROMOTE_GOVERNOR", "COMMEMORATE",
        "COMPLIMENT_PRIDE_MOMENT", "REJECT_EMERGENCY", "ACCEPT_EMERGENCY", "NAME_CORPORATION"
    }) RegisterName(name);
    RegisterHandler("EXECUTE_SCRIPT", factories.script);
    RegisterHandler("START_OBSERVER_MODE", factories.observer);
    RegisterHandler("HIRE_CLAN", factories.hire);
    RegisterHandler("BRIBE_CLAN", factories.bribe);
    RegisterHandler("RANSOM_CLAN", factories.ransom);
    RegisterHandler("INCITE_CLAN", factories.incite);
}

// Linux XP2 RVA 0x2b577c0
Simulation::PlayerOperations::Handler Manager::CreateHandler(Simulation::PlayerOperations::Operation type) const {
    const auto it = handlers.find(type);
    if (it == handlers.end()) return nullptr;
    if (!it->second.factory) throw std::logic_error("Unbound player operation factory");
    return it->second.factory();
}

// Linux XP2 RVA 0x2b57540
Simulation::PlayerOperations::Handler Manager::CreateHandler(Simulation::PlayerOperations::Id player, const Request& request) const {
    auto handler = CreateHandler(request.type);
    if (handler) handler->Initialize(player, request);
    return handler;
}

} // namespace GameCore::Player::Operations

namespace Simulation::PlayerOperations {

// Linux XP2 RVA 0x2b577a0
bool Manager::CanStart(const GameCore::Player::Operations::BaseHandler* handler, bool visible_only, Parameters* results) {
    return handler && handler->CanStart(visible_only, results);
}

// Linux XP2 RVA 0x2b57570
bool Manager::CanStart(const GameCore::Player::Operations::Request& request, bool visible_only) const {
    if (visible_only) return true;
    if (!turn_active) return false;
    if (!strategic_commands) {
        using enum Operation;
        switch (request.type) {
        case research: case progress_civic: case found_pantheon: case found_religion: case add_belief:
        case give_influence_token: case levy_military: case return_levied_military:
        case recruit_great_person: case reject_great_person: case patronize_great_person:
        case unlock_policies: case set_escape_route: case choose_artifact_player: case move_great_work:
        case appoint_governor: case assign_governor: case promote_governor:
        case commemorate: case compliment_pride_moment: case reject_emergency: case accept_emergency:
        case name_corporation: case hire_clan: case bribe_clan: case ransom_clan: case incite_clan:
            return false;
        default: break;
        }
    }
    return !(human && paused);
}

namespace {
template<typename T>
const T* find(const Parameters& params, Hash key) {
    const auto it = params.find(key);
    return it == params.end() ? nullptr : std::get_if<T>(&it->second);
}

Id index(Hash value, std::size_t count, std::span<const Hash> hashes) {
    if (value < count) return Id(value);
    if (value <= 0x7ff) return -1;
    hashes = hashes.first(std::min(hashes.size(), count));
    const auto it = std::ranges::find(hashes, value);
    return it == hashes.end() ? -1 : Id(it - hashes.begin());
}

bool valid_choice(const Parameters& params, Hash key, std::size_t count, std::span<const Hash> hashes) {
    auto valid = [&](Hash value) { return index(value, count, hashes) != -1; };
    if (const auto* array = find<Array>(params, key)) return std::ranges::all_of(*array, valid);
    const auto* scalar = find<Hash>(params, key);
    return scalar && valid(*scalar);
}
} // namespace

// Linux XP2 RVA 0x2b57830
bool Manager::GetInsertMode(const Parameters& params, GameCore::Player::Operations::Request& out) {
    if (!params.contains(Key::insert_mode)) return true;
    const auto* mode = find<Hash>(params, Key::insert_mode);
    if (!mode) return false;
    switch (*mode) {
    case 0x97fea5c6: out.mode = 0; break;
    case 0x39d9fbb1: out.mode = 1; break;
    case 0x1609071a: out.mode = 2; break;
    default: return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b56e20
bool Manager::MakeRequest(Operation type, const Parameters& params, GameCore::Player::Operations::Request& out) const {
    if (auto handler = registry.CreateHandler(type))
        return handler->MakeRequest(player, params, &out);

    // A recognized command writes the type even when a required parameter fails.
    const auto require = [&](std::initializer_list<Hash> keys) {
        out.type = type;
        return std::ranges::all_of(keys, [&](Hash key) { return params.contains(key); });
    };
    using enum Operation;
    bool parse_mode = true;
    switch (type) {
    case research:
        out.type = type;
        if (!technologies || !valid_choice(params, Key::tech, technologies->game.definitions.size(),
                                           technologies->hashes)) return false;
        break;
    case progress_civic:
        out.type = type;
        if (!culture || !valid_choice(params, Key::civic, culture->game.definitions.size(),
                                      culture->hashes)) return false;
        break;
    case found_religion: {
        out.type = type;
        const auto* value = find<Hash>(params, Key::religion);
        if (!value || !faith ||
            ReligiousUnits::ReligionDefinitions{faith->game.religion_hashes}.GetIndex(*value) == -1)
            return false;
        break;
    }
    case found_pantheon: case add_belief: {
        out.type = type;
        const auto* value = find<Hash>(params, Key::belief);
        if (!value || !faith || faith->game.beliefs.GetIndex(*value) == -1) return false;
        break;
    }
    case set_escape_route: {
        out.type = type;
        const auto* value = find<Hash>(params, Key::district);
        if (!value || index(*value, districts.size(), districts) == -1) return false;
        break;
    }
    case declare_war: case make_peace:
        if (!require({Key::player_one, Key::player_two})) return false;
        parse_mode = false;
        break;
    case unlock_policies:
        out.type = type;
        parse_mode = false;
        break;
    case choose_artifact_player: case levy_military: case return_levied_military: case give_influence_token:
        if (!require({Key::player_one})) return false;
        break;
    case recruit_great_person: case reject_great_person:
        if (!require({Key::individual})) return false;
        break;
    case patronize_great_person:
        if (!require({Key::individual, Key::yield})) return false;
        break;
    case appoint_governor: case assign_governor: case promote_governor:
        if (!require({Key::governor})) return false;
        break;
    case move_great_work:
        if (!require({Key::player_one, Key::city_src, Key::city_dest, Key::great_work,
                      Key::building_dest, Key::slot})) return false;
        break;
    case name_corporation:
        if (!require({Key::player_one, Key::resource, Key::corporation_name})) return false;
        break;
    case commemorate:
        if (!require({Key::commemoration})) return false;
        break;
    case compliment_pride_moment:
        if (!require({Key::moment})) return false;
        break;
    case accept_emergency: case reject_emergency:
        if (!require({Key::emergency, Key::other_player})) return false;
        break;
    case resolution_vote:
        if (!require({Key::votes})) return false;
        [[fallthrough]];
    case resolution_selection:
        if (!require({Key::resolution, Key::selection, Key::option})) return false;
        break;
    case discussion_vote:
        if (!require({Key::player_one, Key::player_two, Key::votes})) return false;
        break;
    case discussion_selection:
        if (!require({Key::other_player, Key::discussion})) return false;
        break;
    case indicate_desire:
        if (!require({Key::flags})) return false;
        break;
    case looked_at_available: case submit_turn:
        out.type = type;
        break;
    default: return false;
    }
    if (parse_mode && !GetInsertMode(params, out)) return false;
    out.parameters = params;
    return true;
}

// Linux XP2 RVA 0x2b56d60
bool Manager::CanStart(Operation type, const Parameters& params, bool visible_only, Parameters* results) const {
    GameCore::Player::Operations::Request request;
    if (!MakeRequest(type, params, request)) return false;
    if (auto handler = registry.CreateHandler(player, request))
        return handler->CanStart(visible_only, results);
    return CanStart(request, visible_only);
}

namespace {
// The following helpers split out branches of Process.
template<class T>
T& bound(T* ptr) {
    if (!ptr) throw std::logic_error("Missing player operation manager");
    return *ptr;
}

template<class T>
void choose(const Parameters& params, Hash key, const std::optional<T>& binding,
            auto single, auto queue) {
    // Process uses the scalar and queue setters independently of MakeRequest.
    const auto* scalar = find<Hash>(params, key);
    const auto* array = find<Array>(params, key);
    if (!scalar && !array) return;
    const auto& state = binding.value();
    const auto resolve = [&](Hash value) {
        return index(value, state.game.definitions.size(), state.hashes);
    };
    if (scalar) return single(state, resolve(*scalar));
    std::vector<Id> incoming;
    incoming.reserve(array->size());
    for (const auto value : *array) incoming.push_back(resolve(value));
    queue(state, std::move(incoming));
}

void decide_resolution(const Congress& state, Id player, Id resolution, Id selection, Id option) {
    Hash kind;
    if (state.target_kind) {
        kind = state.target_kind(resolution);
    } else {
        const auto* entry = bound(state.world.manager).FindResolutionDefinition(resolution);
        if (!entry) return;
        kind = entry->GetTargetKindHash();
    }
    switch (kind) {
    case 0x971e421c: case 0x855d97a5: case 0xdf6d7483: case 0xef09d10b:
    case 0xa0ac91ec: case 0xa886d6d0: case 0x12739664: case 0x2999974a:
    case 0x9bccf485: case 0x9ecbb9d8: case 0xff7a3d6f: case 0x080d3734:
    case 0xb1ee7844: case 0xd8a30267: case 0x3fb57bdb: case 0x5f149060:
        if (state.decide) state.decide(player, resolution, kind, selection, option);
        else bound(state.world.manager).SubmitResolutionDecisionFromUi(
            player, resolution, static_cast<Simulation::Congress::TargetKind>(kind), selection, option);
        break;
    }
}

void choose_artifact(Artifacts& a, Id owner) {
    auto* unit = a.next();
    if (!unit) return;
    a.set_player(unit->work, owner);
    unit->choosing = false;
    a.add_to_building(*unit);
    unit->artifact = -1;
    unit->work = -1;
    a.report_chosen(unit->unit);
    const auto building = unit->home_building;
    const auto city = unit->home_city;
    if (a.free_slot(city, building) != -1) return;
    a.for_each_unit([&](const GameCore::Unit::Archaeology& candidate) {
        // XP2 re-reads the extracting unit's building, even for another unit.
        if (unit->home_building == building && candidate.home_city == city && building != -1) {
            a.report_removal(candidate.unit, 0);
            a.delayed_destroy(candidate.unit);
        }
    });
}

void move_work(Works& works, Id owner, Hash from, Hash to, Id work, Id src, Id dest, Id slot) {
    if (work == -1) return;
    auto* first = works.city(owner, from);
    auto* second = works.city(owner, to);
    if (!first || !second) return;
    const auto other = second->at(dest, slot);
    const auto previous = first->remove(work);
    if (previous < 0) return;
    const auto signal = [&](Id value) {
        const auto type = works.type(value);
        works.source_signal(*first, type);
        works.destination_signal(*second, type);
    };
    if (src != -1 && other != -1) {
        signal(other);
        second->remove(other);
        first->add(other, src, previous);
        works.report(*second, *first, other, src);
    }
    signal(work);
    second->add(work, dest, slot);
    works.report(*first, *second, work, dest);
}
} // namespace

// Linux XP2 RVA 0x2b57890
void Manager::Process(const GameCore::Player::Operations::Request& request) const {
    if (Hash(player) >= 64) return;
    auto handler = registry.CreateHandler(player, request);
    if (handler) {
        if (!CanStart(handler.get(), false)) return;
        handler->Start();
    } else {
        if (!CanStart(request, false)) return;
        const auto& params = request.parameters;
        const auto value = [&](Hash key, Id missing = 0) {
            const auto* raw = find<Hash>(params, key);
            return raw ? Id(*raw) : missing;
        };
        const auto name = [&](Hash key) {
            const auto* text = find<std::string>(params, key);
            return text ? text->c_str() : nullptr;
        };
        using enum Operation;
        switch (request.type) {
        case research: {
            const auto mode = Simulation::Research::InsertMode(request.mode);
            choose(params, Key::tech, technologies,
                   [mode](const Technologies& s, Id id) { s.player.SetResearchingTech(s.game, id, mode, s.report); },
                   [mode](const Technologies& s, auto ids) { s.player.SetResearchingTech(std::move(ids), mode, s.report); });
            break;
        }
        case progress_civic: {
            const auto mode = Simulation::Civics::InsertMode(request.mode);
            choose(params, Key::civic, culture,
                   [mode](const Civics& s, Id id) { s.player.SetProgressingCivic(s.game, id, mode, s.report); },
                   [mode](const Civics& s, auto ids) { s.player.SetProgressingCivic(std::move(ids), mode, s.report); });
            break;
        }
        case found_pantheon: {
            const auto& f = faith.value();
            f.game.FoundPantheon(f.player, value(Key::belief), f.world, f.effects);
            break;
        }
        case found_religion: {
            const auto& f = faith.value();
            auto type = ReligiousUnits::ReligionDefinitions{f.game.religion_hashes}.GetIndex(value(Key::religion));
            f.game.FoundReligion(f.player, type, name(Key::religion_name), f.turn, f.effects);
            break;
        }
        case add_belief: {
            const auto& f = faith.value();
            f.game.AddBelief(player, value(Key::belief), f.effects);
            break;
        }
        case appoint_governor: {
            const auto type = value(Key::governor);
            if (type != -1 && bound(governors).CanAppointGovernor(type)) governors->AppointGovernor(type);
            break;
        }
        case assign_governor: {
            const auto type = value(Key::governor), owner = value(Key::player_one);
            if (type != -1 && owner != -1)
                bound(governors).AssignGovernor(type, {owner, Hash(value(Key::city_dest))});
            break;
        }
        case promote_governor: {
            const auto type = value(Key::governor), promotion = value(Key::promotion);
            if (type == -1 || promotion == -1) break;
            auto* governor = bound(governors).EditGovernor(type);
            if (governor && governors->CanEarnPromotion(governor, promotion))
                governors->PromoteGovernor(type, promotion);
            break;
        }
        case recruit_great_person:
            bound(people).RecruitPerson(bound(points), value(Key::individual));
            break;
        case reject_great_person:
            bound(people).RejectPerson(bound(points), value(Key::individual));
            break;
        case patronize_great_person:
            bound(people).PatronizePerson(bound(points), value(Key::individual), value(Key::yield));
            break;
        case commemorate:
            bound(eras).Commemorate(player, value(Key::commemoration));
            break;
        case compliment_pride_moment:
            bound(eras).ComplimentPrideMoment(player, value(Key::moment));
            break;
        case declare_war: case make_peace: {
            const auto a = value(Key::player_one), b = value(Key::player_two);
            if (!calls.valid_player(a) || !calls.valid_player(b) || a == b) break;
            if (request.type == declare_war) calls.declare_war(a, b, 0x4396d725, false, false, false);
            else calls.make_peace(a, b, false);
            break;
        }
        case give_influence_token: case levy_military: case return_levied_military: {
            const auto target = value(Key::player_one);
            if (!calls.valid_player(target)) break;
            if (request.type == levy_military) calls.levy(target);
            else if (request.type == return_levied_military) calls.return_levied(target);
            else calls.give_token(target);
            break;
        }
        case set_escape_route: {
            const auto unit = value(Key::unit, -1);
            auto* route = unit == -1 ? calls.next_escape_route() : calls.find_escape_route(Hash(unit));
            if (route) {
                *route = value(Key::district);
                calls.resolve_escape(*route);
            }
            break;
        }
        case unlock_policies: {
            const auto& rules = bound(unlock);
            auto& state = culture.value().player;
            const Id cost_q8 = Id(0u - Hash(rules.cost) * 256u);
            if (rules.with_faith) {
                auto& f = faith.value();
                f.player.ChangeFaithBalance(cost_q8, f.world, f.effects);
            } else {
                bound(rules.treasury).ChangeGoldBalance(cost_q8);
            }
            state.SetCivicCompletedThisTurn(true, [&](Simulation::Civics::Report, Id) {
                rules.report_civic_completed(player);
            });
            break;
        }
        case resolution_vote:
            bound(bound(congress).world.manager).SubmitResolutionVotes(player, value(Key::resolution),
                                                                      value(Key::votes));
            [[fallthrough]];
        case resolution_selection:
            decide_resolution(bound(congress), player, value(Key::resolution),
                              value(Key::selection), value(Key::option));
            break;
        case discussion_vote: {
            auto& game = bound(bound(congress).world.manager);
            if (auto* d = game.FindDiscussion(value(Key::player_one), value(Key::player_two)))
                game.SubmitVotes(player, *d, value(Key::votes));
            break;
        }
        case discussion_selection: {
            const auto& world = bound(congress).world;
            bound(world.manager).SubmitDiscussionDecision(player, value(Key::other_player),
                                                         value(Key::discussion), world);
            break;
        }
        case indicate_desire:
            bound(congress).change_desire(value(Key::flags) != 0);
            break;
        case looked_at_available: case submit_turn: {
            auto& state = bound(congress);
            if (request.type == submit_turn) state.completed_turn = state.current_turn;
            else state.considered_turn = state.current_turn;
            break;
        }
        case move_great_work:
            move_work(bound(works), value(Key::player_one), value(Key::city_src), value(Key::city_dest),
                      value(Key::great_work), value(Key::building_src, -1), value(Key::building_dest),
                      value(Key::slot));
            break;
        case choose_artifact_player:
            choose_artifact(bound(artifacts), value(Key::player_one));
            break;
        case name_corporation:
            calls.name_corporation(player, value(Key::resource), name(Key::corporation_name));
            break;
        case accept_emergency: case reject_emergency:
            // XP2 reads the emergency and player scalars then joins the report path.
            break;
        default: break; // A raw request with no matching command also reports.
        }
    }
    effects.ReportOperation(player, Hash(request.type));
    effects.UpdateEndTurnBlockingState(player);
}

}

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b5a450
StartObserverMode::StartObserverMode(const GameCore::Map::IInstance& map, GameCore::Map::Player::Visibility::Manager& sight,
                                     std::function<void(Simulation::PlayerOperations::Id)> set_observer)
    : BaseHandler(Simulation::PlayerOperations::Operation::start_observer_mode), map(map), sight(sight),
      set_observer(std::move(set_observer)) {}

// Linux XP2 RVA 0x2b5a470
bool StartObserverMode::CanStart(bool, Simulation::PlayerOperations::Parameters*) const {
    return true;
}

// Linux XP2 RVA 0x2b5a480
void StartObserverMode::Start() {
    const Simulation::PlayerOperations::Id count = Simulation::PlayerOperations::Id(map.GetPlotCount());
    for (Simulation::PlayerOperations::Id plot = 0; plot < count; ++plot) sight.ChangeVisibilityCount(player, plot, 2);
    set_observer(player);
}

// Linux XP2 RVA 0x2b5a520
bool StartObserverMode::MakeRequest(Simulation::PlayerOperations::Id id, const Simulation::PlayerOperations::Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

// XP2 pending 0x2b56080
void BaseHandler::Destruct() {
    /* XP2 assembly
    0x2b56080: ud2
    */
    ::xp2::unimplemented(0x2b56080);
}

// XP2 pending 0x2b562f0
AutoVariableString Manager::toString(const GameCore::Player::Operations::Request & kRequest) {
    /* XP2 assembly
    0x2b562f0: push   rbp
    0x2b562f1: push   r15
    0x2b562f3: push   r14
    0x2b562f5: push   rbx
    0x2b562f6: sub    rsp,0x118
    0x2b562fd: mov    r15,rsi
    0x2b56300: mov    r14,rdi
    0x2b56303: lea    rbx,[rsp+0x8]
    0x2b56308: mov    rdi,rbx
    0x2b5630b: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2b56310: mov    ebp,DWORD PTR [r15]
    0x2b56313: mov    rdi,rsp
    0x2b56316: mov    rsi,rbx
    0x2b56319: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2b5631e: mov    rdi,rsp
    0x2b56321: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2b56326: mov    rbx,rax
    0x2b56329: lea    rdi,[rsp+0x8]
    0x2b5632e: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2b56333: mov    edi,ebp
    0x2b56335: mov    rsi,rbx
    0x2b56338: mov    edx,eax
    0x2b5633a: call   1f92f40 <GameCore::Player::Operations::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x2b5633f: mov    rdi,rsp
    0x2b56342: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2b56347: mov    rdi,r14
    0x2b5634a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b5634f: lea    rdi,[rsp+0x8]
    0x2b56354: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2b56359: lea    esi,[rax+0x40]
    0x2b5635c: mov    rdi,r14
    0x2b5635f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b56364: mov    ebx,DWORD PTR [r15+0x4]
    0x2b56368: lea    rdi,[rsp+0x8]
    0x2b5636d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b56372: mov    rcx,rax
    0x2b56375: lea    rsi,[rip+0x40fc92]        # 2f6600e <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x2e>
    0x2b5637c: xor    eax,eax
    0x2b5637e: mov    rdi,r14
    0x2b56381: mov    edx,ebx
    0x2b56383: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56388: mov    eax,DWORD PTR [r15]
    0x2b5638b: cmp    eax,0xe8e854b9
    0x2b56390: jg     2b563ff
    0x2b56392: cmp    eax,0x9fa5c527
    0x2b56397: jle    2b564c5
    0x2b5639d: cmp    eax,0x9fa5c528
    0x2b563a2: je     2b565e7
    0x2b563a8: cmp    eax,0x9fc14f7a
    0x2b563ad: je     2b56681
    0x2b563b3: cmp    eax,0xa4daffb5
    0x2b563b8: jne    2b56786
    0x2b563be: mov    rdi,r15
    0x2b563c1: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b563c6: mov    rcx,QWORD PTR [rax]
    0x2b563c9: mov    esi,0x22a25b8b
    0x2b563ce: mov    rdi,rax
    0x2b563d1: call   QWORD PTR [rcx+0x70]
    0x2b563d4: mov    rdi,rax
    0x2b563d7: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b563dc: mov    edi,eax
    0x2b563de: call   1e314c0 <GameCore::Types::GetName(GameCore::ReligionTypes)@plt>
    0x2b563e3: mov    rcx,rax
    0x2b563e6: lea    rsi,[rip+0x2d639d]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b563ed: xor    eax,eax
    0x2b563ef: mov    rdi,r14
    0x2b563f2: mov    rdx,rcx
    0x2b563f5: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b563fa: jmp    2b56786
    0x2b563ff: cmp    eax,0xf8828e23
    0x2b56404: jle    2b56513
    0x2b5640a: cmp    eax,0xf8828e24
    0x2b5640f: je     2b566b9
    0x2b56415: cmp    eax,0x5ace248
    0x2b5641a: je     2b565a6
    0x2b56420: cmp    eax,0x6e273371
    0x2b56425: jne    2b56786
    0x2b5642b: mov    rdi,r15
    0x2b5642e: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56433: mov    rcx,QWORD PTR [rax]
    0x2b56436: mov    esi,0x14b7f8a8
    0x2b5643b: mov    rdi,rax
    0x2b5643e: call   QWORD PTR [rcx+0x60]
    0x2b56441: mov    r15,rax
    0x2b56444: test   r15,r15
    0x2b56447: je     2b56786
    0x2b5644d: mov    rdi,r15
    0x2b56450: call   1e0e860 <Data::TypedVariant::IsArray() const@plt>
    0x2b56455: test   al,al
    0x2b56457: je     2b56738
    0x2b5645d: mov    rdi,r15
    0x2b56460: call   1f6fd90 <Data::TypedVariant::GetElementSize() const@plt>
    0x2b56465: cmp    eax,0x4
    0x2b56468: jne    2b56786
    0x2b5646e: mov    rdi,r15
    0x2b56471: call   1f883f0 <GameCore::TechTypes const* Data::TypedVariant::GetAs<GameCore::TechTypes>() const@plt>
    0x2b56476: mov    rbx,rax
    0x2b56479: test   rbx,rbx
    0x2b5647c: je     2b56786
    0x2b56482: mov    rdi,r15
    0x2b56485: call   1e4b770 <Data::TypedVariant::GetElementCount() const@plt>
    0x2b5648a: mov    ebp,eax
    0x2b5648c: test   ebp,ebp
    0x2b5648e: je     2b56786
    0x2b56494: lea    r15,[rip+0x2d62ef]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b5649b: mov    edi,DWORD PTR [rbx]
    0x2b5649d: call   1e08c50 <GameCore::Types::GetName(GameCore::TechTypes)@plt>
    0x2b564a2: mov    rcx,rax
    0x2b564a5: xor    eax,eax
    0x2b564a7: mov    rdi,r14
    0x2b564aa: mov    rsi,r15
    0x2b564ad: mov    rdx,rcx
    0x2b564b0: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b564b5: add    ebp,0xffffffff
    0x2b564b8: add    rbx,0x4
    0x2b564bc: test   ebp,ebp
    0x2b564be: jne    2b5649b
    0x2b564c0: jmp    2b56786
    0x2b564c5: cmp    eax,0x9671c7d1
    0x2b564ca: je     2b566fa
    0x2b564d0: cmp    eax,0x9e4ddfd9
    0x2b564d5: jne    2b56786
    0x2b564db: mov    rdi,r15
    0x2b564de: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b564e3: mov    rcx,QWORD PTR [rax]
    0x2b564e6: mov    esi,0x6a475e64
    0x2b564eb: mov    rdi,rax
    0x2b564ee: call   QWORD PTR [rcx+0x70]
    0x2b564f1: mov    rdi,rax
    0x2b564f4: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b564f9: mov    ecx,eax
    0x2b564fb: lea    rsi,[rip+0x3de098]        # 2f3459a <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2da>
    0x2b56502: xor    eax,eax
    0x2b56504: mov    rdi,r14
    0x2b56507: mov    edx,ecx
    0x2b56509: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b5650e: jmp    2b56786
    0x2b56513: cmp    eax,0xe8e854ba
    0x2b56518: je     2b565a6
    0x2b5651e: cmp    eax,0xebdeb9f6
    0x2b56523: jne    2b56786
    0x2b56529: mov    rdi,r15
    0x2b5652c: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56531: mov    rcx,QWORD PTR [rax]
    0x2b56534: mov    esi,0x385fc342
    0x2b56539: mov    rdi,rax
    0x2b5653c: call   QWORD PTR [rcx+0x70]
    0x2b5653f: mov    rdi,rax
    0x2b56542: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56547: mov    edi,eax
    0x2b56549: call   1ece630 <GameCore::Types::GetName(GameCore::GreatPersonIndividualTypes)@plt>
    0x2b5654e: mov    rcx,rax
    0x2b56551: lea    rsi,[rip+0x2d6232]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56558: xor    eax,eax
    0x2b5655a: mov    rdi,r14
    0x2b5655d: mov    rdx,rcx
    0x2b56560: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56565: mov    rdi,r15
    0x2b56568: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b5656d: mov    rcx,QWORD PTR [rax]
    0x2b56570: mov    esi,0x2b8aba02
    0x2b56575: mov    rdi,rax
    0x2b56578: call   QWORD PTR [rcx+0x70]
    0x2b5657b: mov    rdi,rax
    0x2b5657e: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56583: mov    edi,eax
    0x2b56585: call   1f12360 <GameCore::Types::GetName(GameCore::YieldTypes)@plt>
    0x2b5658a: mov    rcx,rax
    0x2b5658d: lea    rsi,[rip+0x2d61f6]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56594: xor    eax,eax
    0x2b56596: mov    rdi,r14
    0x2b56599: mov    rdx,rcx
    0x2b5659c: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b565a1: jmp    2b56786
    0x2b565a6: mov    rdi,r15
    0x2b565a9: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b565ae: mov    rcx,QWORD PTR [rax]
    0x2b565b1: mov    esi,0x385fc342
    0x2b565b6: mov    rdi,rax
    0x2b565b9: call   QWORD PTR [rcx+0x70]
    0x2b565bc: mov    rdi,rax
    0x2b565bf: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b565c4: mov    edi,eax
    0x2b565c6: call   1ece630 <GameCore::Types::GetName(GameCore::GreatPersonIndividualTypes)@plt>
    0x2b565cb: mov    rcx,rax
    0x2b565ce: lea    rsi,[rip+0x2d61b5]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b565d5: xor    eax,eax
    0x2b565d7: mov    rdi,r14
    0x2b565da: mov    rdx,rcx
    0x2b565dd: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b565e2: jmp    2b56786
    0x2b565e7: mov    rdi,r15
    0x2b565ea: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b565ef: mov    rcx,QWORD PTR [rax]
    0x2b565f2: mov    esi,0xa60f82f4
    0x2b565f7: mov    rdi,rax
    0x2b565fa: call   QWORD PTR [rcx+0x60]
    0x2b565fd: mov    r15,rax
    0x2b56600: test   r15,r15
    0x2b56603: je     2b56786
    0x2b56609: mov    rdi,r15
    0x2b5660c: call   1e0e860 <Data::TypedVariant::IsArray() const@plt>
    0x2b56611: test   al,al
    0x2b56613: je     2b56760
    0x2b56619: mov    rdi,r15
    0x2b5661c: call   1f6fd90 <Data::TypedVariant::GetElementSize() const@plt>
    0x2b56621: cmp    eax,0x4
    0x2b56624: jne    2b56786
    0x2b5662a: mov    rdi,r15
    0x2b5662d: call   1e64a40 <GameCore::CivicTypes const* Data::TypedVariant::GetAs<GameCore::CivicTypes>() const@plt>
    0x2b56632: mov    rbx,rax
    0x2b56635: test   rbx,rbx
    0x2b56638: je     2b56786
    0x2b5663e: mov    rdi,r15
    0x2b56641: call   1e4b770 <Data::TypedVariant::GetElementCount() const@plt>
    0x2b56646: mov    ebp,eax
    0x2b56648: test   ebp,ebp
    0x2b5664a: je     2b56786
    0x2b56650: lea    r15,[rip+0x2d6133]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56657: mov    edi,DWORD PTR [rbx]
    0x2b56659: call   1f3f390 <GameCore::Types::GetName(GameCore::CivicTypes)@plt>
    0x2b5665e: mov    rcx,rax
    0x2b56661: xor    eax,eax
    0x2b56663: mov    rdi,r14
    0x2b56666: mov    rsi,r15
    0x2b56669: mov    rdx,rcx
    0x2b5666c: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56671: add    ebp,0xffffffff
    0x2b56674: add    rbx,0x4
    0x2b56678: test   ebp,ebp
    0x2b5667a: jne    2b56657
    0x2b5667c: jmp    2b56786
    0x2b56681: mov    rdi,r15
    0x2b56684: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56689: mov    rcx,QWORD PTR [rax]
    0x2b5668c: mov    esi,0xdcbf23c7
    0x2b56691: mov    rdi,rax
    0x2b56694: call   QWORD PTR [rcx+0x70]
    0x2b56697: mov    rdi,rax
    0x2b5669a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b5669f: mov    ecx,eax
    0x2b566a1: lea    rsi,[rip+0x3ddef2]        # 2f3459a <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2da>
    0x2b566a8: xor    eax,eax
    0x2b566aa: mov    rdi,r14
    0x2b566ad: mov    edx,ecx
    0x2b566af: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b566b4: jmp    2b56786
    0x2b566b9: mov    rdi,r15
    0x2b566bc: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b566c1: mov    rcx,QWORD PTR [rax]
    0x2b566c4: mov    esi,0xa44b2907
    0x2b566c9: mov    rdi,rax
    0x2b566cc: call   QWORD PTR [rcx+0x70]
    0x2b566cf: mov    rdi,rax
    0x2b566d2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b566d7: mov    edi,eax
    0x2b566d9: call   1f016f0 <GameCore::Types::GetName(GameCore::BeliefTypes)@plt>
    0x2b566de: mov    rcx,rax
    0x2b566e1: lea    rsi,[rip+0x2d60a2]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b566e8: xor    eax,eax
    0x2b566ea: mov    rdi,r14
    0x2b566ed: mov    rdx,rcx
    0x2b566f0: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b566f5: jmp    2b56786
    0x2b566fa: mov    rdi,r15
    0x2b566fd: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56702: mov    rcx,QWORD PTR [rax]
    0x2b56705: mov    esi,0xa44b2907
    0x2b5670a: mov    rdi,rax
    0x2b5670d: call   QWORD PTR [rcx+0x70]
    0x2b56710: mov    rdi,rax
    0x2b56713: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56718: mov    edi,eax
    0x2b5671a: call   1f016f0 <GameCore::Types::GetName(GameCore::BeliefTypes)@plt>
    0x2b5671f: mov    rcx,rax
    0x2b56722: lea    rsi,[rip+0x2d6061]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56729: xor    eax,eax
    0x2b5672b: mov    rdi,r14
    0x2b5672e: mov    rdx,rcx
    0x2b56731: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56736: jmp    2b56786
    0x2b56738: mov    rdi,r15
    0x2b5673b: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56740: mov    edi,eax
    0x2b56742: call   1e08c50 <GameCore::Types::GetName(GameCore::TechTypes)@plt>
    0x2b56747: mov    rcx,rax
    0x2b5674a: lea    rsi,[rip+0x2d6039]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56751: xor    eax,eax
    0x2b56753: mov    rdi,r14
    0x2b56756: mov    rdx,rcx
    0x2b56759: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b5675e: jmp    2b56786
    0x2b56760: mov    rdi,r15
    0x2b56763: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56768: mov    edi,eax
    0x2b5676a: call   1f3f390 <GameCore::Types::GetName(GameCore::CivicTypes)@plt>
    0x2b5676f: mov    rcx,rax
    0x2b56772: lea    rsi,[rip+0x2d6011]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56779: xor    eax,eax
    0x2b5677b: mov    rdi,r14
    0x2b5677e: mov    rdx,rcx
    0x2b56781: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56786: lea    rdi,[rsp+0x8]
    0x2b5678b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2b56790: mov    rax,r14
    0x2b56793: add    rsp,0x118
    0x2b5679a: pop    rbx
    0x2b5679b: pop    r14
    0x2b5679d: pop    r15
    0x2b5679f: pop    rbp
    0x2b567a0: ret
    0x2b567a1: jmp    2b567c3
    0x2b567a3: jmp    2b567c3
    0x2b567a5: jmp    2b567c3
    0x2b567a7: jmp    2b567c3
    0x2b567a9: jmp    2b567c3
    0x2b567ab: jmp    2b567c3
    0x2b567ad: mov    rbx,rax
    0x2b567b0: mov    rdi,rsp
    0x2b567b3: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2b567b8: jmp    2b567ce
    0x2b567ba: mov    rbx,rax
    0x2b567bd: jmp    2b567ce
    0x2b567bf: jmp    2b567c3
    0x2b567c1: jmp    2b567c3
    0x2b567c3: mov    rbx,rax
    0x2b567c6: mov    rdi,r14
    0x2b567c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b567ce: lea    rdi,[rsp+0x8]
    0x2b567d3: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2b567d8: mov    rdi,rbx
    0x2b567db: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b562f0);
}

// XP2 pending 0x2b567e0
const char * Manager::GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2b567e0: push   rbp
    0x2b567e1: push   r15
    0x2b567e3: push   r14
    0x2b567e5: push   rbx
    0x2b567e6: push   rax
    0x2b567e7: mov    r15d,edx
    0x2b567ea: mov    r14,rsi
    0x2b567ed: mov    ebp,edi
    0x2b567ef: call   1e0b210 <GameCore::Player::Operations::Manager::GetKeyName(unsigned int)@plt>
    0x2b567f4: mov    rbx,rax
    0x2b567f7: test   rbx,rbx
    0x2b567fa: je     2b5682e
    0x2b567fc: test   r14,r14
    0x2b567ff: je     2b5680f
    0x2b56801: mov    edx,r15d
    0x2b56804: mov    rdi,r14
    0x2b56807: mov    rsi,rbx
    0x2b5680a: call   1fa44e0 <Platform::strncpy(char*, char const*, unsigned long)@plt>
    0x2b5680f: mov    rdi,rbx
    0x2b56812: call   1eb9150 <strlen@plt>
    0x2b56817: add    r15d,0xffffffff
    0x2b5681b: cmp    rax,r15
    0x2b5681e: mov    rax,rbx
    0x2b56821: cmovb  rax,r14
    0x2b56825: test   r14,r14
    0x2b56828: cmove  rax,rbx
    0x2b5682c: jmp    2b5684c
    0x2b5682e: test   r14,r14
    0x2b56831: je     2b56849
    0x2b56833: mov    esi,r15d
    0x2b56836: lea    rdx,[rip+0x42ed48]        # 2f85585 <typeinfo name for GameCore::Messages::PlayerSwap+0x125>
    0x2b5683d: xor    eax,eax
    0x2b5683f: mov    rdi,r14
    0x2b56842: mov    ecx,ebp
    0x2b56844: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2b56849: mov    rax,r14
    0x2b5684c: add    rsp,0x8
    0x2b56850: pop    rbx
    0x2b56851: pop    r14
    0x2b56853: pop    r15
    0x2b56855: pop    rbp
    0x2b56856: ret
    */
    ::xp2::unimplemented(0x2b567e0);
}

// XP2 pending 0x2b56970
const char * Manager::GetSafeKeyName(unsigned int uiKey) {
    /* XP2 assembly
    0x2b56970: push   rax
    0x2b56971: call   1e0b210 <GameCore::Player::Operations::Manager::GetKeyName(unsigned int)@plt>
    0x2b56976: test   rax,rax
    0x2b56979: lea    rcx,[rip+0x2a75f1]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2b56980: cmove  rax,rcx
    0x2b56984: pop    rcx
    0x2b56985: ret
    */
    ::xp2::unimplemented(0x2b56970);
}

// Linux XP2 RVA 0x2b56d50
void Manager::Uninitialize() {}

// XP2 pending 0x2b5a570
bool StartObserverMode::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2b5a570: mov    al,0x1
    0x2b5a572: ret
    */
    ::xp2::unimplemented(0x2b5a570);
}

// XP2 pending 0x2b5a580
bool StartObserverMode::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2b5a580: mov    al,0x1
    0x2b5a582: ret
    */
    ::xp2::unimplemented(0x2b5a580);
}

// XP2 pending 0x2b5a590
GameCore::Player::Operations::BaseHandler * StartObserverMode::Create() {
    /* XP2 assembly
    0x2b5a590: push   rbp
    0x2b5a591: push   r14
    0x2b5a593: push   rbx
    0x2b5a594: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2b5a599: mov    ebp,eax
    0x2b5a59b: lea    rdx,[rip+0x40bd4e]        # 2f662f0 <typeinfo name for GameCore::Player::Operations::BaseHandler* ()+0x30>
    0x2b5a5a2: mov    edi,0x58
    0x2b5a5a7: mov    ecx,0x50
    0x2b5a5ac: mov    r8d,0x33
    0x2b5a5b2: xor    r9d,r9d
    0x2b5a5b5: mov    esi,ebp
    0x2b5a5b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2b5a5bc: mov    rbx,rax
    0x2b5a5bf: mov    rdi,rbx
    0x2b5a5c2: call   1f32260 <GameCore::Player::Operations::StartObserverMode::StartObserverMode()@plt>
    0x2b5a5c7: mov    rax,rbx
    0x2b5a5ca: pop    rbx
    0x2b5a5cb: pop    r14
    0x2b5a5cd: pop    rbp
    0x2b5a5ce: ret
    0x2b5a5cf: mov    r14,rax
    0x2b5a5d2: lea    rdx,[rip+0x40bd17]        # 2f662f0 <typeinfo name for GameCore::Player::Operations::BaseHandler* ()+0x30>
    0x2b5a5d9: mov    ecx,0x50
    0x2b5a5de: mov    r8d,0x33
    0x2b5a5e4: xor    r9d,r9d
    0x2b5a5e7: mov    rdi,rbx
    0x2b5a5ea: mov    esi,ebp
    0x2b5a5ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2b5a5f1: mov    rdi,r14
    0x2b5a5f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b5a590);
}

// XP2 pending 0x2b5a600
void StartObserverMode::Destruct() {
    /* XP2 assembly
    0x2b5a600: push   rbx
    0x2b5a601: mov    rbx,rdi
    0x2b5a604: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x2b5a609: mov    rdi,rbx
    0x2b5a60c: pop    rbx
    0x2b5a60d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2b5a600);
}

} // namespace GameCore::Player::Operations

namespace GameCore::Unit {

// XP2 pending 0x2c12520
AutoVariableString Archaeology::toString() const {
    /* XP2 assembly
    0x2c12520: push   r14
    0x2c12522: push   rbx
    0x2c12523: push   rax
    0x2c12524: mov    rbx,rsi
    0x2c12527: mov    r14,rdi
    0x2c1252a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c1252f: mov    esi,0x200
    0x2c12534: mov    rdi,r14
    0x2c12537: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c1253c: mov    edx,DWORD PTR [rbx+0x8]
    0x2c1253f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2c12542: mov    r8d,DWORD PTR [rbx+0x10]
    0x2c12546: mov    r9d,DWORD PTR [rbx+0x14]
    0x2c1254a: movzx  r10d,BYTE PTR [rbx+0x18]
    0x2c1254f: movzx  ebx,BYTE PTR [rbx+0x19]
    0x2c12553: lea    rsi,[rip+0x35e49f]        # 2f709f9 <typeinfo name for GameCore::Unit::Archaeology::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0+0x99>
    0x2c1255a: mov    eax,0x0
    0x2c1255f: mov    rdi,r14
    0x2c12562: push   rbx
    0x2c12563: push   r10
    0x2c12565: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c1256a: add    rsp,0x10
    0x2c1256e: mov    rax,r14
    0x2c12571: add    rsp,0x8
    0x2c12575: pop    rbx
    0x2c12576: pop    r14
    0x2c12578: ret
    0x2c12579: mov    rbx,rax
    0x2c1257c: mov    rdi,r14
    0x2c1257f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c12584: mov    rdi,rbx
    0x2c12587: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c12520);
}

} // namespace GameCore::Unit

namespace Simulation::PlayerOperations {

std::vector<Parameters::Entry>::const_iterator Parameters::begin() const { return entries.begin(); }

std::vector<Parameters::Entry>::const_iterator Parameters::end() const { return entries.end(); }

std::size_t Parameters::size() const { return entries.size(); }

bool Parameters::empty() const { return entries.empty(); }

void Parameters::clear() { entries.clear(); }

bool Parameters::contains(Hash key) const { return find(key) != end(); }

} // namespace Simulation::PlayerOperations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a4db0
bool BaseHandler::CanBeInterrupted() const { return false; }

// Linux XP2 RVA 0x2b56010
bool BaseHandler::Deactivate() { return true; }

BaseHandler::BaseHandler(Simulation::PlayerOperations::Operation operation) : BaseHandler() { type = operation; }

} // namespace GameCore::Player::Operations

namespace GameCore::Unit {

Archaeology::Archaeology(Simulation::PlayerOperations::Hash parent, Simulation::PlayerOperations::Hash city,
        Simulation::PlayerOperations::Id building, Simulation::PlayerOperations::Id record,
        Simulation::PlayerOperations::Id great_work, bool pending, bool sea)
    : unit(parent), home_city(city), home_building(building), artifact(record), work(great_work),
      choosing(pending), can_extract_sea(sea) {}

} // namespace GameCore::Unit

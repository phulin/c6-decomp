#include "c6/player_operations.hpp"

#include "c6/congress.hpp"
#include "c6/eras.hpp"
#include "c6/found_religion.hpp"
#include "c6/governors.hpp"
#include "c6/starting_grants.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::player_operations {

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

// Linux XP2 RVA 0x203b5d0
Request::Request() : type(Operation(0xffffffff)), mode(2) {}

// Linux XP2 RVA 0x203e0b0
Request::Request(const Request&) = default;

// Linux XP2 RVA 0x203e150
Request::Request(Request&&) noexcept = default;

// Linux XP2 RVA 0x2d26ef0
Request& Request::operator=(const Request&) = default;

// Linux XP2 RVA 0x26a4d60
Parameters& Request::EditParameters() { return parameters; }

// Linux XP2 RVA 0x2b56060
const Parameters& Request::GetParameters() const { return parameters; }

// Linux XP2 RVA 0x2b55ff0
void BaseHandler::Initialize(Id id, const Request& request) {
    player = id;
    parameters = request.GetParameters();
}

// Linux XP2 RVA 0x2b56020
bool BaseHandler::MakeRequest(Id, const Parameters&, Request* out) const {
    if (!out) return false;
    out->type = type;
    return true;
}

// Linux XP2 RVA 0x2b56860
void Registry::RegisterName(const char* name) {
    if (name) names.try_emplace(initialization::MakeHash(name), name);
}

// Linux XP2 RVA 0x2b568f0
const char* Registry::GetKeyName(Hash key) const {
    const auto it = names.find(key);
    return it == names.end() ? nullptr : it->second.c_str();
}

// Linux XP2 RVA 0x2b59510
void Registry::RegisterHandler(Operation type, const Factory& factory) {
    handlers[type].factory = factory;
}

// Linux XP2 RVA 0x2b56c40
void Registry::RegisterHandler(const char* name, const Factory& factory) {
    if (!name || !*name) return;
    RegisterName(name);
    const auto type = Operation(initialization::MakeHash(name));
    const auto [it, inserted] = handlers.try_emplace(type);
    if (inserted) it->second.name = name;
    it->second.factory = factory;
}

// Linux XP2 RVA 0x2b56990
void Registry::Initialize(const Factories& factories) {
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
Handler Registry::CreateHandler(Operation type) const {
    const auto it = handlers.find(type);
    if (it == handlers.end()) return nullptr;
    if (!it->second.factory) throw std::logic_error("Unbound player operation factory");
    return it->second.factory();
}

// Linux XP2 RVA 0x2b57540
Handler Registry::CreateHandler(Id player, const Request& request) const {
    auto handler = CreateHandler(request.type);
    if (handler) handler->Initialize(player, request);
    return handler;
}

// Linux XP2 RVA 0x2b577a0
bool Manager::CanStart(const BaseHandler* handler, bool visible_only, Parameters* results) {
    return handler && handler->CanStart(visible_only, results);
}

// Linux XP2 RVA 0x2b57570
bool Manager::CanStart(const Request& request, bool visible_only) const {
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
bool Manager::GetInsertMode(const Parameters& params, Request& out) {
    if (!params.contains(key::insert_mode)) return true;
    const auto* mode = find<Hash>(params, key::insert_mode);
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
bool Manager::MakeRequest(Operation type, const Parameters& params, Request& out) const {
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
        if (!technologies || !valid_choice(params, key::tech, technologies->game.definitions.size(),
                                           technologies->hashes)) return false;
        break;
    case progress_civic:
        out.type = type;
        if (!culture || !valid_choice(params, key::civic, culture->game.definitions.size(),
                                      culture->hashes)) return false;
        break;
    case found_religion: {
        out.type = type;
        const auto* value = find<Hash>(params, key::religion);
        if (!value || !faith ||
            religious_units::ReligionDefinitions{faith->game.religion_hashes}.GetIndex(*value) == -1)
            return false;
        break;
    }
    case found_pantheon: case add_belief: {
        out.type = type;
        const auto* value = find<Hash>(params, key::belief);
        if (!value || !faith || faith->game.beliefs.GetIndex(*value) == -1) return false;
        break;
    }
    case set_escape_route: {
        out.type = type;
        const auto* value = find<Hash>(params, key::district);
        if (!value || index(*value, districts.size(), districts) == -1) return false;
        break;
    }
    case declare_war: case make_peace:
        if (!require({key::player_one, key::player_two})) return false;
        parse_mode = false;
        break;
    case unlock_policies:
        out.type = type;
        parse_mode = false;
        break;
    case choose_artifact_player: case levy_military: case return_levied_military: case give_influence_token:
        if (!require({key::player_one})) return false;
        break;
    case recruit_great_person: case reject_great_person:
        if (!require({key::individual})) return false;
        break;
    case patronize_great_person:
        if (!require({key::individual, key::yield})) return false;
        break;
    case appoint_governor: case assign_governor: case promote_governor:
        if (!require({key::governor})) return false;
        break;
    case move_great_work:
        if (!require({key::player_one, key::city_src, key::city_dest, key::great_work,
                      key::building_dest, key::slot})) return false;
        break;
    case name_corporation:
        if (!require({key::player_one, key::resource, key::corporation_name})) return false;
        break;
    case commemorate:
        if (!require({key::commemoration})) return false;
        break;
    case compliment_pride_moment:
        if (!require({key::moment})) return false;
        break;
    case accept_emergency: case reject_emergency:
        if (!require({key::emergency, key::other_player})) return false;
        break;
    case resolution_vote:
        if (!require({key::votes})) return false;
        [[fallthrough]];
    case resolution_selection:
        if (!require({key::resolution, key::selection, key::option})) return false;
        break;
    case discussion_vote:
        if (!require({key::player_one, key::player_two, key::votes})) return false;
        break;
    case discussion_selection:
        if (!require({key::other_player, key::discussion})) return false;
        break;
    case indicate_desire:
        if (!require({key::flags})) return false;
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
    Request request;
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
            player, resolution, static_cast<congress::TargetKind>(kind), selection, option);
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
    a.for_each_unit([&](const Archaeology& candidate) {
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
void Manager::Process(const Request& request) const {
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
            const auto mode = c6::research::InsertMode(request.mode);
            choose(params, key::tech, technologies,
                   [mode](const Technologies& s, Id id) { s.player.SetResearchingTech(s.game, id, mode, s.report); },
                   [mode](const Technologies& s, auto ids) { s.player.SetResearchingTech(std::move(ids), mode, s.report); });
            break;
        }
        case progress_civic: {
            const auto mode = civics::InsertMode(request.mode);
            choose(params, key::civic, culture,
                   [mode](const Civics& s, Id id) { s.player.SetProgressingCivic(s.game, id, mode, s.report); },
                   [mode](const Civics& s, auto ids) { s.player.SetProgressingCivic(std::move(ids), mode, s.report); });
            break;
        }
        case found_pantheon: {
            const auto& f = faith.value();
            f.game.FoundPantheon(f.player, value(key::belief), f.world, f.effects);
            break;
        }
        case found_religion: {
            const auto& f = faith.value();
            auto type = religious_units::ReligionDefinitions{f.game.religion_hashes}.GetIndex(value(key::religion));
            f.game.FoundReligion(f.player, type, name(key::religion_name), f.turn, f.effects);
            break;
        }
        case add_belief: {
            const auto& f = faith.value();
            f.game.AddBelief(player, value(key::belief), f.effects);
            break;
        }
        case appoint_governor: {
            const auto type = value(key::governor);
            if (type != -1 && bound(governors).CanAppointGovernor(type)) governors->AppointGovernor(type);
            break;
        }
        case assign_governor: {
            const auto type = value(key::governor), owner = value(key::player_one);
            if (type != -1 && owner != -1)
                bound(governors).AssignGovernor(type, {owner, Hash(value(key::city_dest))});
            break;
        }
        case promote_governor: {
            const auto type = value(key::governor), promotion = value(key::promotion);
            if (type == -1 || promotion == -1) break;
            auto* governor = bound(governors).EditGovernor(type);
            if (governor && governors->CanEarnPromotion(governor, promotion))
                governors->PromoteGovernor(type, promotion);
            break;
        }
        case recruit_great_person:
            bound(people).RecruitPerson(bound(points), value(key::individual));
            break;
        case reject_great_person:
            bound(people).RejectPerson(bound(points), value(key::individual));
            break;
        case patronize_great_person:
            bound(people).PatronizePerson(bound(points), value(key::individual), value(key::yield));
            break;
        case commemorate:
            bound(eras).Commemorate(player, value(key::commemoration));
            break;
        case compliment_pride_moment:
            bound(eras).ComplimentPrideMoment(player, value(key::moment));
            break;
        case declare_war: case make_peace: {
            const auto a = value(key::player_one), b = value(key::player_two);
            if (!calls.valid_player(a) || !calls.valid_player(b) || a == b) break;
            if (request.type == declare_war) calls.declare_war(a, b, 0x4396d725, false, false, false);
            else calls.make_peace(a, b, false);
            break;
        }
        case give_influence_token: case levy_military: case return_levied_military: {
            const auto target = value(key::player_one);
            if (!calls.valid_player(target)) break;
            if (request.type == levy_military) calls.levy(target);
            else if (request.type == return_levied_military) calls.return_levied(target);
            else calls.give_token(target);
            break;
        }
        case set_escape_route: {
            const auto unit = value(key::unit, -1);
            auto* route = unit == -1 ? calls.next_escape_route() : calls.find_escape_route(Hash(unit));
            if (route) {
                *route = value(key::district);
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
            state.SetCivicCompletedThisTurn(true, [&](civics::Report, Id) {
                rules.report_civic_completed(player);
            });
            break;
        }
        case resolution_vote:
            bound(bound(congress).world.manager).SubmitResolutionVotes(player, value(key::resolution),
                                                                      value(key::votes));
            [[fallthrough]];
        case resolution_selection:
            decide_resolution(bound(congress), player, value(key::resolution),
                              value(key::selection), value(key::option));
            break;
        case discussion_vote: {
            auto& game = bound(bound(congress).world.manager);
            if (auto* d = game.FindDiscussion(value(key::player_one), value(key::player_two)))
                game.SubmitVotes(player, *d, value(key::votes));
            break;
        }
        case discussion_selection: {
            const auto& world = bound(congress).world;
            bound(world.manager).SubmitDiscussionDecision(player, value(key::other_player),
                                                         value(key::discussion), world);
            break;
        }
        case indicate_desire:
            bound(congress).change_desire(value(key::flags) != 0);
            break;
        case looked_at_available: case submit_turn: {
            auto& state = bound(congress);
            if (request.type == submit_turn) state.completed_turn = state.current_turn;
            else state.considered_turn = state.current_turn;
            break;
        }
        case move_great_work:
            move_work(bound(works), value(key::player_one), value(key::city_src), value(key::city_dest),
                      value(key::great_work), value(key::building_src, -1), value(key::building_dest),
                      value(key::slot));
            break;
        case choose_artifact_player:
            choose_artifact(bound(artifacts), value(key::player_one));
            break;
        case name_corporation:
            calls.name_corporation(player, value(key::resource), name(key::corporation_name));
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

// Linux XP2 RVA 0x2b5a450
StartObserverMode::StartObserverMode(const Map& map, visibility::Manager& sight,
                                     std::function<void(Id)> set_observer)
    : BaseHandler(Operation::start_observer_mode), map(map), sight(sight),
      set_observer(std::move(set_observer)) {}

// Linux XP2 RVA 0x2b5a470
bool StartObserverMode::CanStart(bool, Parameters*) const {
    return true;
}

// Linux XP2 RVA 0x2b5a480
void StartObserverMode::Start() {
    const Id count = Id(map.GetPlotCount());
    for (Id plot = 0; plot < count; ++plot) sight.ChangeVisibilityCount(player, plot, 2);
    set_observer(player);
}

// Linux XP2 RVA 0x2b5a520
bool StartObserverMode::MakeRequest(Id id, const Parameters& params, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, params, out)) return false;
    out->parameters = params;
    return true;
}

} // namespace c6::player_operations

#if 0 // XP2 scaffold
// GameCore::Player::Operations::BaseHandler
// XP2 pending 0x2b55fc0
c6::player_operations::BaseHandler::BaseHandler() {
    throw "TODO: reconstruct 0x2b55fc0";
}
// XP2 pending 0x26a4d70
c6::player_operations::BaseHandler::~BaseHandler() {
    throw "TODO: reconstruct 0x26a4d70";
}
// XP2 pending 0x2b56080
c6::player_operations::BaseHandler::~BaseHandler() {
    throw "TODO: reconstruct 0x2b56080";
}
// XP2 pending 0x2b55fe0
void c6::player_operations::BaseHandler::Initialize(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters) {
    throw "TODO: reconstruct 0x2b55fe0";
}
// XP2 pending 0x2b56070
GameCore::Player::Operations::Types::TypeHash c6::player_operations::BaseHandler::GetType() const {
    throw "TODO: reconstruct 0x2b56070";
}
// XP2 pending 0x26a4db0
bool c6::player_operations::BaseHandler::CanBeInterrupted() const {
    throw "TODO: reconstruct 0x26a4db0";
}
// XP2 pending 0x2b56090
void c6::player_operations::BaseHandler::Start() {
    throw "TODO: reconstruct 0x2b56090";
}
// XP2 pending 0x2b56010
bool c6::player_operations::BaseHandler::Deactivate() {
    throw "TODO: reconstruct 0x2b56010";
}
// XP2 pending 0x2b56040
bool c6::player_operations::BaseHandler::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2b56040";
}
// XP2 pending 0x2b56050
bool c6::player_operations::BaseHandler::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2b56050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::Manager
// XP2 pending 0x2b56d50
void c6::player_operations::Registry::Uninitialize() {
    throw "TODO: reconstruct 0x2b56d50";
}
// XP2 pending 0x2b562f0
AutoVariableString c6::player_operations::Registry::toString(const GameCore::Player::Operations::Request & kRequest) {
    throw "TODO: reconstruct 0x2b562f0";
}
// XP2 pending 0x2b56970
const char * c6::player_operations::Registry::GetSafeKeyName(uint uiKey) {
    throw "TODO: reconstruct 0x2b56970";
}
// XP2 pending 0x2b567e0
const char * c6::player_operations::Registry::GetKeyNameOrNumber(uint uiKey, char * pszBuffer, uint uiBufferSize) {
    throw "TODO: reconstruct 0x2b567e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::Request
// XP2 pending 0x203b620
c6::player_operations::Request::~Request() {
    throw "TODO: reconstruct 0x203b620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::StartObserverMode
// XP2 pending 0x2b5a600
c6::player_operations::StartObserverMode::~StartObserverMode() {
    throw "TODO: reconstruct 0x2b5a600";
}
// XP2 pending 0x2b5a570
bool c6::player_operations::StartObserverMode::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2b5a570";
}
// XP2 pending 0x2b5a580
bool c6::player_operations::StartObserverMode::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2b5a580";
}
// XP2 pending 0x2b5a590
GameCore::Player::Operations::BaseHandler * c6::player_operations::StartObserverMode::Create() {
    throw "TODO: reconstruct 0x2b5a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Archaeology
// XP2 pending 0x2c12010
c6::player_operations::Archaeology::Archaeology() {
    throw "TODO: reconstruct 0x2c12010";
}
// XP2 pending 0x2c39e90
GameCore::Unit::Archaeology & c6::player_operations::Archaeology::operator=(GameCore::Unit::Archaeology && rhs) {
    throw "TODO: reconstruct 0x2c39e90";
}
// XP2 pending 0x2c120f0
void c6::player_operations::Archaeology::OnHomeCityDestroyed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int, bool) {
    throw "TODO: reconstruct 0x2c120f0";
}
// XP2 pending 0x2c121d0
void c6::player_operations::Archaeology::GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const {
    throw "TODO: reconstruct 0x2c121d0";
}
// XP2 pending 0x2c12390
bool c6::player_operations::Archaeology::GetExtractArtifact(const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2c12390";
}
// XP2 pending 0x2c12520
AutoVariableString c6::player_operations::Archaeology::toString() const {
    throw "TODO: reconstruct 0x2c12520";
}
#endif // XP2 scaffold

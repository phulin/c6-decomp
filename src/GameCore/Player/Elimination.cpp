#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Emergency/Manager.hpp"

#include <stdexcept>

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf1370
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("PLAYERS")));
}

// Linux XP2 RVA 0x2bf1400
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bf1410
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bf2020
Simulation::Elimination::Hash Instance::GetID() const { return 0xe6f44243; }

// Linux XP2 RVA 0x2bf1de0
void Instance::PlayerIntroduced(Simulation::Initialization::Initializer& game, Simulation::Elimination::Id player, Simulation::Elimination::Hash reason) {
    if (player == -1) return;
    if (report) report(0xa4b6c9d5, reason, 0xf06a2af2, player);
    if (static_cast<Simulation::Elimination::Hash>(player) >= game.player_to_index.size() || game.player_to_index[player] == -1) return;
    if (auto* instance = game.GetPlayer(player); instance && introduced)
        introduced(*instance, reason);
}

} // namespace GameCore::Rules::Players

namespace Simulation::Elimination {

// Linux XP2 RVA 0x27cf200
Hash Captivity::GetNumSpiesCaptured() const { return Hash(spies.size()); }

// Linux XP2 RVA 0x27cf210
const CapturedSpy* Captivity::GetNthCapturedSpy(Id index) const {
    if (index < 0 || index >= Id(GetNumSpiesCaptured())) return nullptr;
    return &spies[index];
}

// Linux XP2 RVA 0x2c6e4a0
const std::vector<CapturedSpy>& Captivity::GetCapturedSpies() const { return spies; }

// Linux XP2 RVA 0x2af2ac0
void Captivity::AddCapturedSpy(const GameCore::Unit::Experience& xp, const Initialization::StartingGrants& grants) {
    const auto& unit = xp.unit;
    CapturedSpy spy{unit.owner, grants.types.at(unit.type).hash, unit.citizen_name, xp.GetLevel()};
    if (!xp.GetPromotions().empty()) spy.promotions = xp.GetPromotions();
    spies.push_back(std::move(spy));
}

// Linux XP2 RVA 0x2af2cc0
const CapturedSpy* Captivity::GetCapturedSpy(Id owner, Id name) const {
    for (const auto& spy : spies) {
        if (spy.owner == owner && spy.name == name) return &spy;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af2c00
void Captivity::RemoveCapturedSpy(Id owner, Id name) {
    const auto snapshot = spies;
    spies.clear();
    for (const auto& spy : snapshot) {
        if (spy.owner != owner || spy.name != name) spies.push_back(spy);
    }
}

// Linux XP2 RVA 0x2af3f00
bool CapturedSpy::OwnedBy(Id player) const {
    return owner == player;
}

// Linux XP2 RVA 0x2af1870
void Captivity::OnPlayerDestroyed(Id owner) {
    std::erase_if(spies, [owner](const CapturedSpy& spy) { return spy.OwnedBy(owner); });
}

World::World(CityTransfer::World& world, TurnEffects& effects)
    : transfers(world), game(world.cities.grants.game), turns(effects) {
    world_builder = game.config.world_builder;
    // Stock ScoringLineItems in definition order. The host can supply a
    // replacement span when it supplies different scoring rules.
    static const GameCore::Definition::ScoringLineItem lines[] = {
        {{Score::civics, 3}, 100}, {{Score::cities, 5}, 90}, {{Score::districts, 2}, 80},
        {{Score::population}, 70}, {{Score::great_people, 5}, 60}, {{Score::religion, 5}, 50},
        {{Score::techs, 2}, 40}, {{Score::wonders, 15}, 30}, {{Score::buildings}, 1030},
        {{Score::converted, 2}, 1020}, {{Score::era_score}, 1010},
    };
    teams.tie_breakers = lines;
}

// Linux XP2 RVA 0x2b52740
bool World::IsAlive(Id id) const {
    return static_cast<Hash>(id) <= game.scratch_id && game.GetPlayer(id) && game.turn_state(id).IsAlive();
}

// Linux XP2 RVA 0x2b52780
bool World::WasEverAlive(Id id) const {
    if (static_cast<Hash>(id) > game.scratch_id) return false;
    const auto* player = game.GetPlayer(id);
    return player && player->WasEverAlive();
}

const GameCore::City::Instance* World::GetCapitalCity(Id owner) const {
    return GetCapitalCity(game.players.at(owner), transfers.cities, owner);
}

// Linux XP2 RVA 0x2a59930
const GameCore::City::Instance* World::GetCapitalCity(const GameCore::Player::Instance& player, const GameCore::City::Placement& cities, Id owner) {
    for (Id id : player.city_order) {
        const auto& city = cities.players.at(owner).cities.at(id);
        if (city.identity.capital) return &city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af2d20
void World::ReturnAllCapturedSpies(Id captor) {
    auto& held = captivity.at(captor).spies;
    const auto snapshot = held;
    held.clear();
    for (const auto& spy : snapshot) {
        if (!IsAlive(spy.owner) || !GetCapitalCity(spy.owner)) continue;
        GameCore::Player::OffMapSpy saved;
        saved.type_hash = spy.type;
        saved.promotions = spy.promotions;
        saved.level = spy.level;
        saved.name = spy.name;
        saved.destination = GetCapitalCity(spy.owner)->identity.location;
        saved.controller = UINT32_MAX;
        auto* recipient = espionage[spy.owner];
        if (!recipient) throw std::logic_error("missing returning spy recipient");
        recipient->AddReturningSpy(saved);
    }
}

// Linux XP2 RVA 0x2b304e0
void World::SetAlive(Id id, bool alive) {
    auto& slot = game.processor.players.at(id);
    if (!slot.valid) throw std::invalid_argument("life change requires an allocated player");
    const bool changed = slot.alive != alive;
    game.InitializeAliveState(id, alive);
    game.InitializeLists();
    transfers.RefreshViews();
    const auto* player = GetValidPlayer(id);
    if (alive && changed) {
        game.processor.SetPlayerRevived(id, turns);
        revived_.Emit(*player);
    }
    if (changed && report_alive) report_alive(id, slot.alive);
}

// Linux XP2 RVA 0x2b30170
void World::OnPlayerDefeated(Id listener, Id player, Id defeat) {
    PlayerDefeated(listener, player, defeat);
}

// Linux XP2 RVA 0x2bf15b0
void World::PlayerDefeated(Id listener, Id player, Id) {
    if (listener != player) return;
    SetAlive(player, false);
    auto& cities = transfers.cities;
    if (auto it = cities.grants.players.find(player); it != cities.grants.players.end()) {
        for (auto& [id, unit] : it->second.units) cities.DelayedDestroy(&unit);
    }
    if (!occupied_forever) {
        for (Id owner : game.lists.majors) {
            for (Id id : game.players[owner].city_order) {
                auto& city = cities.players.at(owner).cities.at(id);
                if (!transfers.IsOccupied(city, true) ||
                    CityTransfer::GetOwnerBeforeOccupation(city) != player) continue;
                transfers.SetOccupied(city, false);
                const auto* current = transfers.Find(city.key);
                if (current) game.GetSignals().city_ceded.Emit(player, current);
                if (current && city_ceded) city_ceded(player, *current);
            }
        }
    }
    ReturnAllCapturedSpies(player);
    // Bound subscribers to the player destruction signal (+0x900).
    if (emergencies) emergencies->OnPlayerDestroyed(player);
    for (Id id : game.allocation) {
        if (static_cast<Hash>(id) < captivity.size()) captivity[id].OnPlayerDestroyed(player);
    }
    game.GetSignals().player_destroyed.Emit(player);
    if (destroyed) destroyed(player);
    game.processor.SetTurnComplete(player, true, 0xb6fa1284, turns);
    if (game.processor.players[player].IsTurnActive()) game.processor.GameUpdate(turns);
}

// Linux XP2 RVA 0x2b30140
void World::OnCityLiberated(Id listener, Id, const GameCore::City::Instance* city) {
    CityLiberated(listener, city, 0xd2022433);
}

// Linux XP2 RVA 0x2bf1460
void World::CityLiberated(Id listener, const GameCore::City::Instance* city, Hash reason) {
    if (!GetValidPlayer(listener) || !city || listener != city->key.owner ||
        IsAlive(listener) || !WasEverAlive(listener)) return;
    SetAlive(listener, true);
    if (auto* current = transfers.Find(city->key)) {
        transfers.cities.AddPalace(*current);
        current->queue.CheckProduction();
    }
    if (report_revived) report_revived(listener, reason);
}

// The adapters below project the game-owned objects into VictoryEffects and
// DefeatEffects. The manager keeps player pointers across global defeats.
const Player* World::GetValidPlayer(Id id) const {
    if (static_cast<Hash>(id) >= players_.size() || !game.processor.players[id].valid) return nullptr;
    const auto& slot = game.config.slots[id];
    auto& player = players_[id];
    player = {id, slot.team, slot.IsMajor(),
              game.players[id].initialized && slot.civilization != Initialization::none,
              slot.level == Initialization::barbarian, slot.level == Initialization::free_cities,
              IsAlive(id), WasEverAlive(id), slot.IsHuman(), slot.IsMinor()};
    return &player;
}

std::span<const Player* const> World::GetAlive() const {
    alive_.clear();
    for (Id id : game.lists.alive) alive_.push_back(GetValidPlayer(id));
    return alive_;
}

std::span<const Player* const> World::GetAliveMajors() const {
    majors_.clear();
    for (Id id : game.lists.majors) majors_.push_back(GetValidPlayer(id));
    return majors_;
}

// Linux XP2 RVA 0x2667920
Id World::GetLocalPlayer() const { return game.processor.local_player; }

bool World::HasMet(Id observer, Id player) const {
    const auto* relations = transfers.diplomacy.at(observer).relations;
    return relations && relations->met.at(player);
}

bool World::IsAtWarWith(Id observer, Id player) const {
    const auto* relations = transfers.diplomacy.at(observer).relations;
    return relations && relations->at_war.at(player);
}

void World::PlayerDefeated(Id player, Id defeat) {
    const auto listeners = game.allocation;
    for (Id id : listeners) {
        if (static_cast<Hash>(id) < game.players.size()) OnPlayerDefeated(id, player, defeat);
    }
}

void World::TeamWon(Id team, Id type) {
    game.GetSignals().team_victorious.Emit(team, type);
    if (team_won) team_won(team, type);
}

void World::Report(Victory::Event event, Id owner, Id type) {
    if (report) report(event, owner, type);
}

void World::RequestSession(Id player, Id local, Hash statement) {
    if (request_session) request_session(player, local, statement);
}

Unsubscribe World::SubscribePlayer(std::function<void(const Player&)> fn) {
    return revived_.Subscribe(std::move(fn));
}

Unsubscribe World::SubscribeCityDestroyed(std::function<void(const Victory::DefeatCity*)> fn) {
    return city_destroyed_.Subscribe(std::move(fn));
}

Unsubscribe World::SubscribeUnitDestroyed(std::function<void(const Victory::DefeatUnit*)> fn) {
    return unit_destroyed_.Subscribe(std::move(fn));
}

static Victory::DefeatUnit unit_view(const GameCore::Unit::Instance& unit) {
    return {unit.owner, unit.type, unit.health.damage, unit.operations.IsDelayedDeath(),
            unit.health.max_damage, unit.operations.location};
}

void World::UnitDestroyed(const GameCore::Unit::Instance& unit) {
    const auto victim = unit_view(unit);
    unit_destroyed_.Emit(&victim);
}

void World::CityDestroyed(GameCore::City::Instance& city) {
    // The native city removal site sets delayed death before dispatch.
    city.queue.effects.delayed_death = true;
    const Victory::DefeatCity victim{city.key.owner, city.queue.effects.delayed_death};
    city_destroyed_.Emit(&victim);
}

const Victory::DefeatRoster* World::GetRoster(Id id) const {
    if (!GetValidPlayer(id)) return nullptr;
    const auto& world = transfers.cities;
    cities_.clear();
    units_.clear();
    Id peak_cities = 0, peak_units = 0;
    if (auto it = world.players.find(id); it != world.players.end()) {
        peak_cities = static_cast<Id>(it->second.peak);
        for (Id key : game.players[id].city_order) {
            const auto& city = it->second.cities.at(key);
            cities_.push_back({id, city.queue.effects.delayed_death, city.identity.location,
                               city.identity.capital});
        }
    }
    if (auto it = world.grants.players.find(id); it != world.grants.players.end()) {
        peak_units = static_cast<Id>(it->second.peak_units);
        for (const auto& [key, unit] : it->second.units) units_.push_back(unit_view(unit));
    }
    // Each live unit above carries its own resolved maximum damage.
    roster_ = {100, peak_cities, peak_units, cities_, units_};
    return &roster_;
}

std::shared_ptr<Victory::RequirementSet> World::GetRequirementSet(
        Victory::Scope scope, Id owner, Id type) {
    auto& player_begin = game.GetSignals().player_turn_start;
    if (scope == Victory::Scope::Game &&
        defeats.at(type).type_hash == GameCore::Utilities::MakeHash("DEFEAT_TIME")) {
        auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
        definition->members = {"TIME_DEFEAT_SCORE_DISABLED", "TIME_DEFEAT_MAX_TURN_REACHED"};
        auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
        set->Initialize({definition, {}, {}, [&](const auto&, const auto&, auto name) -> Requirements::Leaf {
            if (name == "TIME_DEFEAT_SCORE_DISABLED") {
                auto disabled = std::make_shared<GameEffects::Requirements::GameVictoryEnabled>(
                    game.victory, GameCore::Utilities::MakeHash("VICTORY_SCORE"));
                disabled->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(1, true)});
                return disabled;
            }
            auto limit = std::make_shared<GameEffects::Requirements::GameTurnMaxReached>(&game, player_begin);
            limit->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>()});
            return limit;
        }});
        return set;
    }
    if (scope == Victory::Scope::Team &&
        victories.at(type).type_hash == GameCore::Utilities::MakeHash("VICTORY_SCORE")) {
        auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
        definition->members = {"VICTORY_SCORE_REQUIRES_MAX_TURN_REACHED",
                               "VICTORY_SCORE_TEAM_HAS_HIGHEST_SCORE"};
        auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
        set->Initialize({definition, {}, {}, [&](const auto&, const auto&, auto name) -> Requirements::Leaf {
            if (name == "VICTORY_SCORE_REQUIRES_MAX_TURN_REACHED") {
                auto limit = std::make_shared<GameEffects::Requirements::GameTurnMaxReached>(&game, player_begin);
                limit->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(0)});
                return limit;
            }
            auto highest = std::make_shared<GameEffects::Requirements::TeamHasHighestScore>(teams, owner);
            highest->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>()});
            return highest;
        }});
        return set;
    }
    if (scope == Victory::Scope::Team &&
        victories.at(type).type_hash == GameCore::Utilities::MakeHash("VICTORY_DIPLOMATIC")) {
        auto leaf = std::make_shared<GameEffects::Requirements::TeamDiplomaticVictory>(
            game, owner, player_begin, diplomatic_points);
        if (!leaf->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>()})) return {};
        auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
        definition->members = {"DIPLOMATIC_VICTORY_REQUIREMENT"};
        auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
        set->Initialize({definition, {}, {}, [&](const auto&, const auto&, auto) { return leaf; }});
        return set;
    }
    if (scope == Victory::Scope::Player &&
        defeats.at(type).type_hash == GameCore::Utilities::MakeHash("DEFEAT_DEFAULT")) {
        // The stock requirement looks up just one unit name.
        const auto& types = transfers.cities.grants.types;
        std::vector<std::string_view> names(types.size());
        const auto settler = GameCore::Utilities::MakeHash("UNIT_SETTLER");
        for (std::size_t i = 0; i < types.size(); ++i) {
            if (types[i].hash == settler) names[i] = "UNIT_SETTLER";
        }
        GameEffects::Requirements::PlayerDefaultDefeat rule;
        if (!rule.OnInitialize(owner, names)) return {};
        return rule.Bind(*this);
    }
    return other_set ? other_set(scope, owner, type) : nullptr;
}

} // namespace Simulation::Elimination

namespace GameCore::Rules::Players {

// XP2 pending 0x2bf1380
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf1380: mov    al,0x1
    0x2bf1382: cmp    esi,0xe6f44243
    0x2bf1388: je     2bf138e
    0x2bf138a: test   esi,esi
    0x2bf138c: jne    2bf138f
    0x2bf138e: ret
    0x2bf138f: xor    eax,eax
    0x2bf1391: ret
    */
    ::xp2::unimplemented(0x2bf1380);
}

// XP2 pending 0x2bf13a0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf13a0: cmp    esi,0xe6f44243
    0x2bf13a6: sete   al
    0x2bf13a9: ret
    */
    ::xp2::unimplemented(0x2bf13a0);
}

// XP2 pending 0x2bf13b0
void Instance::Construct() {
    /* XP2 assembly
    0x2bf13b0: push   rbx
    0x2bf13b1: mov    rbx,rdi
    0x2bf13b4: call   1eb0dc0 <GameCore::Rules::Players::Shared::Instance::Instance()@plt>
    0x2bf13b9: mov    rdi,rbx
    0x2bf13bc: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bf13c1: mov    rax,QWORD PTR [rip+0xf21868]        # 3b12c30 <vtable for GameCore::Rules::Players::Instance+0x2eea0>
    0x2bf13c8: add    rax,0x10
    0x2bf13cc: mov    QWORD PTR [rbx],rax
    0x2bf13cf: mov    DWORD PTR [rbx+0x8],0x0
    0x2bf13d6: pop    rbx
    0x2bf13d7: ret
    */
    ::xp2::unimplemented(0x2bf13b0);
}

// XP2 pending 0x2bf13e0
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf13e0: lea    rax,[rdi+0x8]
    0x2bf13e4: mov    rdi,rsi
    0x2bf13e7: mov    rsi,rax
    0x2bf13ea: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bf13e0);
}

// XP2 pending 0x2bf13f0
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf13f0: ret
    */
    ::xp2::unimplemented(0x2bf13f0);
}

// XP2 pending 0x2bf1420
void Instance::Uninitialize(::xp2::NativeCall) {
    /* XP2 assembly
    0x2bf1420: mov    rdi,QWORD PTR [rip+0x1015391]        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf1427: test   rdi,rdi
    0x2bf142a: je     2bf1437
    0x2bf142c: push   rax
    0x2bf142d: mov    rax,QWORD PTR [rdi]
    0x2bf1430: call   QWORD PTR [rax+0x8]
    0x2bf1433: add    rsp,0x8
    0x2bf1437: mov    QWORD PTR [rip+0x1015376],0x0        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf1442: ret
    */
    ::xp2::unimplemented(0x2bf1420);
}

// XP2 pending 0x2bf18f0
Localization::String Instance::GetWarmongerLevel(int iWarmongerPoints) {
    /* XP2 assembly
    0x2bf18f0: push   rbp
    0x2bf18f1: push   r15
    0x2bf18f3: push   r14
    0x2bf18f5: push   r13
    0x2bf18f7: push   r12
    0x2bf18f9: push   rbx
    0x2bf18fa: sub    rsp,0x88
    0x2bf1901: mov    r15d,edx
    0x2bf1904: mov    r14,rdi
    0x2bf1907: lea    rdi,[rsp+0x8]
    0x2bf190c: call   1eeb740 <Localization::String::String()@plt>
    0x2bf1911: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2bf1916: mov    rbp,rax
    0x2bf1919: mov    rdi,rbp
    0x2bf191c: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x2bf1921: mov    rbx,rax
    0x2bf1924: mov    rdi,rbp
    0x2bf1927: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x2bf192c: mov    r13,rax
    0x2bf192f: cmp    rbx,r13
    0x2bf1932: je     2bf196c
    0x2bf1934: lea    r12,[rsp+0x8]
    0x2bf1939: nop    DWORD PTR [rax+0x0]
    0x2bf1940: mov    rbp,QWORD PTR [rbx]
    0x2bf1943: mov    rdi,rbp
    0x2bf1946: call   1e27460 <GameCore::Definition::Era::GetWarmongerPoints() const@plt>
    0x2bf194b: cmp    eax,r15d
    0x2bf194e: jge    2bf197b
    0x2bf1950: mov    rdi,rbp
    0x2bf1953: call   1eb0410 <GameCore::Definition::Era::GetWarmongerLevelDescription() const@plt>
    0x2bf1958: mov    rdi,r12
    0x2bf195b: mov    rsi,rax
    0x2bf195e: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2bf1963: add    rbx,0x8
    0x2bf1967: cmp    r13,rbx
    0x2bf196a: jne    2bf1940
    0x2bf196c: lea    rsi,[rsp+0x8]
    0x2bf1971: mov    rdi,r14
    0x2bf1974: call   1f16c20 <Localization::String::String(Localization::String&&)@plt>
    0x2bf1979: jmp    2bf198e
    0x2bf197b: mov    rdi,rbp
    0x2bf197e: call   1eb0410 <GameCore::Definition::Era::GetWarmongerLevelDescription() const@plt>
    0x2bf1983: mov    rdi,r14
    0x2bf1986: mov    rsi,rax
    0x2bf1989: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2bf198e: lea    rdi,[rsp+0x8]
    0x2bf1993: call   1e2f960 <Localization::String::~String()@plt>
    0x2bf1998: mov    rax,r14
    0x2bf199b: add    rsp,0x88
    0x2bf19a2: pop    rbx
    0x2bf19a3: pop    r12
    0x2bf19a5: pop    r13
    0x2bf19a7: pop    r14
    0x2bf19a9: pop    r15
    0x2bf19ab: pop    rbp
    0x2bf19ac: ret
    0x2bf19ad: jmp    2bf19b1
    0x2bf19af: jmp    2bf19b1
    0x2bf19b1: mov    rbx,rax
    0x2bf19b4: lea    rdi,[rsp+0x8]
    0x2bf19b9: call   1e2f960 <Localization::String::~String()@plt>
    0x2bf19be: mov    rdi,rbx
    0x2bf19c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2bf18f0);
}

// XP2 pending 0x2bf2000
void Instance::Destruct() {
    /* XP2 assembly
    0x2bf2000: push   rbx
    0x2bf2001: mov    rbx,rdi
    0x2bf2004: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf2009: mov    rdi,rbx
    0x2bf200c: pop    rbx
    0x2bf200d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bf2000);
}

} // namespace GameCore::Rules::Players

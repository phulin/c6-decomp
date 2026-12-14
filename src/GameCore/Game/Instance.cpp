#include "FAutoVariable.hpp"
#include "GameCore/Game/Instance.hpp"

#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Player/Processor.hpp"

#include <charconv>
#include <cstddef>
#include <istream>
#include <locale>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace Simulation {
namespace {

constexpr char snapshot_version[] = "c6-game-v1";
constexpr Economic standard{100};

std::string read_token(std::istream& input, const char* field) {
    std::string token;
    if (!(input >> token)) {
        throw std::invalid_argument(std::string("missing game field ") + field);
    }
    return token;
}

template <typename Integer>
Integer read_number(std::istream& input, const char* field) {
    const auto token = read_token(input, field);
    Integer number{};
    const auto end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, number);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument(std::string("invalid game field ") + field);
    }
    return number;
}

void require_end(std::istream& input) {
    std::string extra;
    if (input >> extra || !input.eof() || input.bad()) {
        throw std::invalid_argument("unexpected trailing game input");
    }
}

GameCore::Random& named_stream(GameCore::Game::Instance& game, const std::string& name) {
    if (name == "gameplay") {
        return game.GetSyncRandom();
    }
    if (name == "map") {
        return game.map;
    }
    if (name == "policy") {
        return game.policy;
    }
    throw std::invalid_argument("unknown game random stream: " + name);
}

std::pair<std::uint32_t, City> read_city(std::istream& input) {
    const auto id = read_number<std::uint32_t>(input, "city ID");
    const City city{
        read_number<std::int32_t>(input, "population"),
        read_number<std::int32_t>(input, "food_q8"),
    };
    if (city.population < 1) {
        throw std::invalid_argument("population must be positive");
    }
    if (city.growth.GetFood() < 0) {
        throw std::invalid_argument("stored food must be nonnegative");
    }
    return {id, city};
}

void add_city(GameCore::Game::Instance& game, const std::pair<std::uint32_t, City>& city) {
    if (!game.cities.insert(city).second) {
        throw std::invalid_argument("duplicate city ID");
    }
}

void write_random(std::ostream& output, const GameCore::Random& random) {
    output << ' ' << random.seed << ' ' << random.calls << ' ' << random.resets
           << ' ' << random.locks << ' ' << static_cast<unsigned>(random.sync);
}

void read_random(std::istream& input, GameCore::Random& random) {
    random.seed = read_number<std::uint32_t>(input, "random seed");
    random.calls = read_number<std::uint32_t>(input, "random calls");
    random.resets = read_number<std::uint32_t>(input, "random resets");
    random.locks = read_number<std::uint32_t>(input, "random locks");
    random.sync = read_number<std::uint8_t>(input, "random sync");
}

void write_snapshot(std::ostream& output, const GameCore::Game::Instance& game) {
    std::ostringstream snapshot;
    snapshot.imbue(std::locale::classic());
    snapshot << snapshot_version;
    write_random(snapshot, game.GetSyncRandom());
    write_random(snapshot, game.map);
    write_random(snapshot, game.policy);
    snapshot << ' ' << game.cities.size();
    for (const auto& [id, city] : game.cities) {
        snapshot << ' ' << id << ' ' << city.population << ' ' << city.growth.GetFood();
    }
    output << snapshot.str() << '\n';
}

void restore_snapshot(std::istream& input, GameCore::Game::Instance& game) {
    if (read_token(input, "snapshot version") != snapshot_version) {
        throw std::invalid_argument("unsupported game snapshot version");
    }
    GameCore::Game::Instance restored;
    read_random(input, restored.EditSyncRandom());
    read_random(input, restored.map);
    read_random(input, restored.policy);
    const auto count = read_number<std::uint64_t>(input, "city count");
    for (std::uint64_t index = 0; index < count; ++index) {
        add_city(restored, read_city(input));
    }
    require_end(input);
    restored.initialized = true;
    game = std::move(restored);
}

void setup(std::istream& input, GameCore::Game::Instance& game) {
    if (game.initialized) {
        throw std::invalid_argument("game setup has already completed");
    }
    GameCore::Game::Instance configured;
    configured.gameplay.SetSynchronous(true);
    configured.gameplay.Initialize(read_number<std::uint32_t>(input, "gameplay seed"));
    configured.map.Initialize(read_number<std::uint32_t>(input, "map seed"));
    configured.policy.Initialize(read_number<std::uint32_t>(input, "policy seed"));
    require_end(input);
    configured.initialized = true;
    game = std::move(configured);
}

City apply_growth(std::istream& input, GameCore::Game::Instance& game) {
    const auto id = read_number<std::uint32_t>(input, "city ID");
    const auto delta = read_number<std::int32_t>(input, "delta_q8");
    require_end(input);
    const auto entry = game.cities.find(id);
    if (entry == game.cities.end()) {
        throw std::invalid_argument("unknown city ID");
    }
    auto next = entry->second;
    if (std::int64_t{next.growth.GetFood()} + delta > INT32_MAX) {
        throw std::invalid_argument("food exceeds the signed 32-bit Q8 range");
    }
    GameCore::City::Growth::AddGrowth(next, delta, standard);
    entry->second = next;
    return next;
}

}  // namespace

// Linux XP2 RVA 0x1fe7230
GameCore::Random& SyncRandomVariable::edit() noexcept {
    return FAutoVariable<GameCore::Random>::Edit(value, [this](GameCore::Random&) noexcept {
        if (changed) *changed = true;
    });
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2662460
GameCore::Random& Instance::EditSyncRandom() noexcept {
    return Simulation::SyncRandomVariable{gameplay, &gameplay_changed}.edit();
}

// Linux XP2 RVA 0x28e8af0
GameCore::Random& Instance::GetSyncRandom() noexcept {
    return Simulation::SyncRandomVariable{gameplay, &gameplay_changed}.edit();
}

// Linux XP2 RVA 0x2d7b4d0
const GameCore::Random& Instance::GetSyncRandom() const noexcept {
    return gameplay;
}

// Linux XP2 RVA 0x2661cb0
bool Instance::IsTurnProcessing(const GameCore::Phase::Processor& processor) const noexcept {
    return processor.IsTurnProcessing();
}

// Linux XP2 RVA 0x2661cc0
bool Instance::IsHumanFirstActivated(const GameCore::Phase::Processor& processor) const noexcept {
    return processor.IsHumanFirstActivated();
}

// Linux XP2 RVA 0x2661cd0
std::int32_t Instance::GetCurrentTurnPhase(const GameCore::Phase::Processor& processor) noexcept {
    return processor.GetCurrentPhase();
}

// Linux XP2 RVA 0x2661ce0
bool Instance::IsAllowStrategicCommands(const GameCore::Phase::Processor& processor, std::int32_t player) {
    return processor.IsAllowStrategicCommands(player);
}

// Linux XP2 RVA 0x2661cf0
bool Instance::IsAllowTacticalCommands(const GameCore::Phase::Processor& processor, std::int32_t player) {
    return processor.IsAllowTacticalCommands(player);
}

// Linux XP2 RVA 0x2661d10
std::uint32_t Instance::GetCurrentTurnSegment(const GameCore::Phase::Processor& processor) {
    return processor.GetCurrentTurnSegment();
}

// Linux XP2 RVA 0x20de950
const GameCore::Game::GlobalParameters& Instance::GetParameters() {
    return parameters;
}

Instance::Instance(const Instance& other) {
    // Random's copy constructor clears locks. Game copies preserve the full state.
    *this = other;
}

} // namespace GameCore::Game

namespace Simulation {

void game_command(std::istream& input, std::ostream& output, GameCore::Game::Instance& game) {
    std::string line;
    if (!std::getline(input, line)) {
        throw std::invalid_argument("missing game command");
    }
    std::istringstream fields(line);
    fields.imbue(std::locale::classic());
    const auto command = read_token(fields, "command");
    if (command == "setup") {
        setup(fields, game);
        output << "ok\n";
        return;
    }
    if (command == "restore") {
        restore_snapshot(fields, game);
        output << "ok\n";
        return;
    }
    if (command != "draw" && command != "city" && command != "growth" &&
        command != "combat" && command != "snapshot") {
        throw std::invalid_argument("unsupported game command: " + command);
    }
    if (!game.initialized) {
        throw std::invalid_argument("game requires setup or restore first");
    }

    if (command == "draw") {
        const auto name = read_token(fields, "random stream");
        const auto bound = read_number<std::uint16_t>(fields, "draw bound");
        require_end(fields);
        output << named_stream(game, name).Get(bound) << '\n';
    } else if (command == "city") {
        const auto city = read_city(fields);
        require_end(fields);
        add_city(game, city);
        output << "ok\n";
    } else if (command == "growth") {
        const auto city = apply_growth(fields, game);
        output << city.population << ' ' << city.growth.GetFood() << '\n';
    } else if (command == "combat") {
        const auto parameters = read_combat_inputs(fields);
        require_end(fields);
        GameCore::Random gameplay;
        gameplay = game.gameplay;
        const auto damage = CalculateDamage(parameters, &gameplay);
        game.EditSyncRandom() = gameplay;
        output << damage << '\n';
    } else {
        require_end(fields);
        write_snapshot(output, game);
    }
}

}  // namespace Simulation

namespace GameCore::Game {

// XP2 pending 0x1fcc330
GameCore::AI::GlobalAi & Instance::GetGlobalAi() {
    /* XP2 assembly
    0x1fcc330: mov    rax,QWORD PTR [rdi+0x258]
    0x1fcc337: ret
    */
    ::xp2::unimplemented(0x1fcc330);
}

// XP2 pending 0x21043d0
const GameCore::AI::GlobalAi & Instance::GetGlobalAi() const {
    /* XP2 assembly
    0x21043d0: mov    rax,QWORD PTR [rdi+0x258]
    0x21043d7: ret
    */
    ::xp2::unimplemented(0x21043d0);
}

// XP2 pending 0x21043e0
GameCore::AI::GlobalAi & Instance::EditGlobalAi() {
    /* XP2 assembly
    0x21043e0: mov    rax,QWORD PTR [rdi+0x258]
    0x21043e7: ret
    */
    ::xp2::unimplemented(0x21043e0);
}

// XP2 pending 0x21043f0
bool Instance::HasGlobalAi() const {
    /* XP2 assembly
    0x21043f0: cmp    QWORD PTR [rdi+0x258],0x0
    0x21043f8: setne  al
    0x21043fb: ret
    */
    ::xp2::unimplemented(0x21043f0);
}

// XP2 pending 0x2660bf0
void Instance::Destruct() {
    /* XP2 assembly
    0x2660bf0: push   rbx
    0x2660bf1: mov    rbx,rdi
    0x2660bf4: call   1e31f30 <GameCore::Game::Instance::~Instance()@plt>
    0x2660bf9: mov    rdi,rbx
    0x2660bfc: pop    rbx
    0x2660bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2660bf0);
}

// XP2 pending 0x2661690
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2661690: push   rbp
    0x2661691: push   r15
    0x2661693: push   r14
    0x2661695: push   rbx
    0x2661696: push   rax
    0x2661697: mov    r14,rdi
    0x266169a: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x266169f: mov    rdi,rax
    0x26616a2: call   1fab2f0 <GameCore::Map::Instance::RestoreVisualState()@plt>
    0x26616a7: mov    BYTE PTR [rsp+0x7],al
    0x26616ab: lea    rbx,[r14+0x8]
    0x26616af: mov    rdi,rbx
    0x26616b2: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26616b7: test   eax,eax
    0x26616b9: je     26616e4
    0x26616bb: xor    ebp,ebp
    0x26616bd: nop    DWORD PTR [rax]
    0x26616c0: mov    rdi,rbx
    0x26616c3: mov    esi,ebp
    0x26616c5: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x26616ca: mov    rcx,QWORD PTR [rax]
    0x26616cd: xor    esi,esi
    0x26616cf: mov    rdi,rax
    0x26616d2: call   QWORD PTR [rcx+0x38]
    0x26616d5: add    ebp,0x1
    0x26616d8: mov    rdi,rbx
    0x26616db: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26616e0: cmp    ebp,eax
    0x26616e2: jb     26616c0
    0x26616e4: mov    rdi,r14
    0x26616e7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26616ec: lea    rdi,[rax+0x18c0]
    0x26616f3: lea    rdx,[rsp+0x7]
    0x26616f8: xor    esi,esi
    0x26616fa: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26616ff: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2661704: mov    rdi,rax
    0x2661707: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x266170c: mov    r15,rax
    0x266170f: mov    rdi,r15
    0x2661712: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2661717: mov    rbp,rax
    0x266171a: mov    rdi,r15
    0x266171d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2661722: mov    r15,rax
    0x2661725: cmp    rbp,r15
    0x2661728: je     2661746
    0x266172a: nop    WORD PTR [rax+rax*1+0x0]
    0x2661730: mov    rdi,QWORD PTR [rbp+0x0]
    0x2661734: call   1ec0350 <GameCore::Player::Instance::RestoreVisualState()@plt>
    0x2661739: and    BYTE PTR [rsp+0x7],al
    0x266173d: add    rbp,0x8
    0x2661741: cmp    r15,rbp
    0x2661744: jne    2661730
    0x2661746: mov    rdi,rbx
    0x2661749: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x266174e: test   eax,eax
    0x2661750: je     2661787
    0x2661752: xor    ebp,ebp
    0x2661754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2661760: mov    rdi,rbx
    0x2661763: mov    esi,ebp
    0x2661765: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x266176a: mov    rcx,QWORD PTR [rax]
    0x266176d: mov    esi,0x1
    0x2661772: mov    rdi,rax
    0x2661775: call   QWORD PTR [rcx+0x38]
    0x2661778: add    ebp,0x1
    0x266177b: mov    rdi,rbx
    0x266177e: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2661783: cmp    ebp,eax
    0x2661785: jb     2661760
    0x2661787: mov    rdi,r14
    0x266178a: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x266178f: lea    rdi,[rax+0x18c0]
    0x2661796: lea    rdx,[rsp+0x7]
    0x266179b: mov    esi,0x1
    0x26617a0: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26617a5: mov    al,BYTE PTR [rsp+0x7]
    0x26617a9: add    rsp,0x8
    0x26617ad: pop    rbx
    0x26617ae: pop    r14
    0x26617b0: pop    r15
    0x26617b2: pop    rbp
    0x26617b3: ret
    */
    ::xp2::unimplemented(0x2661690);
}

// XP2 pending 0x26617c0
bool Instance::InitializeVisualState() {
    /* XP2 assembly
    0x26617c0: push   rbp
    0x26617c1: push   r15
    0x26617c3: push   r14
    0x26617c5: push   rbx
    0x26617c6: push   rax
    0x26617c7: mov    r14,rdi
    0x26617ca: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x26617cf: mov    rdi,rax
    0x26617d2: call   1fab2f0 <GameCore::Map::Instance::RestoreVisualState()@plt>
    0x26617d7: mov    BYTE PTR [rsp+0x7],al
    0x26617db: lea    rbx,[r14+0x8]
    0x26617df: mov    rdi,rbx
    0x26617e2: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26617e7: test   eax,eax
    0x26617e9: je     2661814
    0x26617eb: xor    ebp,ebp
    0x26617ed: nop    DWORD PTR [rax]
    0x26617f0: mov    rdi,rbx
    0x26617f3: mov    esi,ebp
    0x26617f5: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x26617fa: mov    rcx,QWORD PTR [rax]
    0x26617fd: xor    esi,esi
    0x26617ff: mov    rdi,rax
    0x2661802: call   QWORD PTR [rcx+0x40]
    0x2661805: add    ebp,0x1
    0x2661808: mov    rdi,rbx
    0x266180b: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2661810: cmp    ebp,eax
    0x2661812: jb     26617f0
    0x2661814: mov    rdi,r14
    0x2661817: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x266181c: lea    rdi,[rax+0x18a8]
    0x2661823: lea    rdx,[rsp+0x7]
    0x2661828: xor    esi,esi
    0x266182a: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x266182f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2661834: mov    rdi,rax
    0x2661837: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x266183c: mov    r15,rax
    0x266183f: mov    rdi,r15
    0x2661842: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2661847: mov    rbp,rax
    0x266184a: mov    rdi,r15
    0x266184d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2661852: mov    r15,rax
    0x2661855: cmp    rbp,r15
    0x2661858: je     2661876
    0x266185a: nop    WORD PTR [rax+rax*1+0x0]
    0x2661860: mov    rdi,QWORD PTR [rbp+0x0]
    0x2661864: call   1e8e910 <GameCore::Player::Instance::RestoreVisibility()@plt>
    0x2661869: and    BYTE PTR [rsp+0x7],al
    0x266186d: add    rbp,0x8
    0x2661871: cmp    r15,rbp
    0x2661874: jne    2661860
    0x2661876: mov    rdi,rbx
    0x2661879: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x266187e: test   eax,eax
    0x2661880: je     26618b7
    0x2661882: xor    ebp,ebp
    0x2661884: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2661890: mov    rdi,rbx
    0x2661893: mov    esi,ebp
    0x2661895: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x266189a: mov    rcx,QWORD PTR [rax]
    0x266189d: mov    esi,0x1
    0x26618a2: mov    rdi,rax
    0x26618a5: call   QWORD PTR [rcx+0x40]
    0x26618a8: add    ebp,0x1
    0x26618ab: mov    rdi,rbx
    0x26618ae: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26618b3: cmp    ebp,eax
    0x26618b5: jb     2661890
    0x26618b7: mov    rdi,r14
    0x26618ba: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26618bf: lea    rdi,[rax+0x18a8]
    0x26618c6: lea    rdx,[rsp+0x7]
    0x26618cb: mov    esi,0x1
    0x26618d0: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26618d5: mov    al,BYTE PTR [rsp+0x7]
    0x26618d9: add    rsp,0x8
    0x26618dd: pop    rbx
    0x26618de: pop    r14
    0x26618e0: pop    r15
    0x26618e2: pop    rbp
    0x26618e3: ret
    */
    ::xp2::unimplemented(0x26617c0);
}

// Linux XP2 RVA 0x2661d00
const char* Instance::GetCurrentTurnPhaseName(const GameCore::Phase::Processor& processor) {
    return processor.GetPhaseName();
}

// Linux XP2 RVA 0x2661d20
const char* Instance::GetCurrentTurnSegmentName(const GameCore::Phase::Processor& processor) {
    return processor.GetCurrentTurnSegmentName();
}

// XP2 pending 0x2661dc0
uint32_t Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) {
    /* XP2 assembly
    0x2661dc0: mov    edi,esi
    0x2661dc2: mov    esi,edx
    0x2661dc4: jmp    1e19ed0 <GameCore::Player::Processor::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool)@plt>
    */
    ::xp2::unimplemented(0x2661dc0);
}

// XP2 pending 0x2661dd0
uint32_t Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    /* XP2 assembly
    0x2661dd0: mov    edi,esi
    0x2661dd2: mov    esi,edx
    0x2661dd4: jmp    1f61920 <GameCore::Player::Processor::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes, bool)@plt>
    */
    ::xp2::unimplemented(0x2661dd0);
}

// XP2 pending 0x2661de0
uint32_t Instance::GetBasePhaseTimeLimit() {
    /* XP2 assembly
    0x2661de0: jmp    1e45aa0 <GameCore::Phase::Processor::GetPhaseTimeLimit()@plt>
    */
    ::xp2::unimplemented(0x2661de0);
}

// XP2 pending 0x2667800
GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    /* XP2 assembly
    0x2667800: mov    rax,QWORD PTR [rdi+0x270]
    0x2667807: ret
    */
    ::xp2::unimplemented(0x2667800);
}

// XP2 pending 0x2667a40
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2667a40: test   esi,esi
    0x2667a42: sete   al
    0x2667a45: ret
    */
    ::xp2::unimplemented(0x2667a40);
}

// XP2 pending 0x2667a50
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2667a50: test   esi,esi
    0x2667a52: sete   al
    0x2667a55: ret
    */
    ::xp2::unimplemented(0x2667a50);
}

// XP2 pending 0x27a1060
const GameCore::Analysis::Manager & Instance::GetAnalysisManager() const {
    /* XP2 assembly
    0x27a1060: mov    rax,QWORD PTR [rdi+0x290]
    0x27a1067: ret
    */
    ::xp2::unimplemented(0x27a1060);
}

// XP2 pending 0x290d950
GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    /* XP2 assembly
    0x290d950: mov    rax,QWORD PTR [rdi+0x270]
    0x290d957: ret
    */
    ::xp2::unimplemented(0x290d950);
}

// Linux XP2 RVA 0x2cb3d90
GameCore::Game::GameID Instance::GetComponentID() {
    return {-1, 4, 0};
}

// XP2 pending 0x2d7b500
const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    /* XP2 assembly
    0x2d7b500: mov    rax,QWORD PTR [rdi+0x270]
    0x2d7b507: ret
    */
    ::xp2::unimplemented(0x2d7b500);
}

// XP2 pending 0x2662420
Instance::ComponentEntry::ComponentEntry() {
    /* XP2 assembly
    0x2662420: push   rbx
    0x2662421: mov    rbx,rdi
    0x2662424: lea    rdi,[rbx+0x8]
    0x2662428: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x266242d: mov    QWORD PTR [rbx+0x30],0x0
    0x2662435: pop    rbx
    0x2662436: ret
    */
    ::xp2::unimplemented(0x2662420);
}

// XP2 pending 0x2662440
Instance::ComponentEntry::~ComponentEntry() {
    /* XP2 assembly
    0x2662440: push   rbx
    0x2662441: mov    rbx,rdi
    0x2662444: lea    rdi,[rbx+0x10]
    0x2662448: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x266244d: add    rbx,0x8
    0x2662451: mov    rdi,rbx
    0x2662454: pop    rbx
    0x2662455: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x2662440);
}

// XP2 pending 0x2694ec0
Instance::ComponentEntry::ComponentEntry(Instance::ComponentEntry &&) {
    /* XP2 assembly
    0x2694ec0: push   r14
    0x2694ec2: push   rbx
    0x2694ec3: push   rax
    0x2694ec4: mov    r14,rsi
    0x2694ec7: mov    rbx,rdi
    0x2694eca: mov    eax,DWORD PTR [r14]
    0x2694ecd: mov    DWORD PTR [rbx],eax
    0x2694ecf: lea    rdi,[rbx+0x8]
    0x2694ed3: lea    rsi,[r14+0x8]
    0x2694ed7: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2694edc: add    rbx,0x10
    0x2694ee0: add    r14,0x10
    0x2694ee4: mov    rdi,rbx
    0x2694ee7: mov    rsi,r14
    0x2694eea: add    rsp,0x8
    0x2694eee: pop    rbx
    0x2694eef: pop    r14
    0x2694ef1: jmp    1f88990 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()>&&)@plt>
    */
    ::xp2::unimplemented(0x2694ec0);
}

} // namespace GameCore::Game

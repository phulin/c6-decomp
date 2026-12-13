#include "c6/game.hpp"

#include "c6/combat.hpp"
#include "c6/turn.hpp"

#include <charconv>
#include <cstddef>
#include <istream>
#include <locale>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace c6 {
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

Random& named_stream(Game& game, const std::string& name) {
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

void add_city(Game& game, const std::pair<std::uint32_t, City>& city) {
    if (!game.cities.insert(city).second) {
        throw std::invalid_argument("duplicate city ID");
    }
}

void write_random(std::ostream& output, const Random& random) {
    output << ' ' << random.seed << ' ' << random.calls << ' ' << random.resets
           << ' ' << random.locks << ' ' << static_cast<unsigned>(random.sync);
}

void read_random(std::istream& input, Random& random) {
    random.seed = read_number<std::uint32_t>(input, "random seed");
    random.calls = read_number<std::uint32_t>(input, "random calls");
    random.resets = read_number<std::uint32_t>(input, "random resets");
    random.locks = read_number<std::uint32_t>(input, "random locks");
    random.sync = read_number<std::uint8_t>(input, "random sync");
}

void write_snapshot(std::ostream& output, const Game& game) {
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

void restore_snapshot(std::istream& input, Game& game) {
    if (read_token(input, "snapshot version") != snapshot_version) {
        throw std::invalid_argument("unsupported game snapshot version");
    }
    Game restored;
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

void setup(std::istream& input, Game& game) {
    if (game.initialized) {
        throw std::invalid_argument("game setup has already completed");
    }
    Game configured;
    configured.gameplay.SetSynchronous(true);
    configured.gameplay.Initialize(read_number<std::uint32_t>(input, "gameplay seed"));
    configured.map.Initialize(read_number<std::uint32_t>(input, "map seed"));
    configured.policy.Initialize(read_number<std::uint32_t>(input, "policy seed"));
    require_end(input);
    configured.initialized = true;
    game = std::move(configured);
}

City apply_growth(std::istream& input, Game& game) {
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
    CityGrowth::AddGrowth(next, delta, standard);
    entry->second = next;
    return next;
}

}  // namespace

// Linux XP2 RVA 0x1fe7230
Random& SyncRandomVariable::edit() noexcept {
    if (changed) *changed = true;
    return value;
}

// Linux XP2 RVA 0x2662460
Random& Game::EditSyncRandom() noexcept {
    return SyncRandomVariable{gameplay, &gameplay_changed}.edit();
}

// Linux XP2 RVA 0x28e8af0
Random& Game::GetSyncRandom() noexcept {
    return SyncRandomVariable{gameplay, &gameplay_changed}.edit();
}

// Linux XP2 RVA 0x2d7b4d0
const Random& Game::GetSyncRandom() const noexcept {
    return gameplay;
}

// Linux XP2 RVA 0x2661cb0
bool Game::IsTurnProcessing(const Processor& processor) const noexcept {
    return processor.IsTurnProcessing();
}

// Linux XP2 RVA 0x2661cc0
bool Game::IsHumanFirstActivated(const Processor& processor) const noexcept {
    return processor.IsHumanFirstActivated();
}

// Linux XP2 RVA 0x2661cd0
std::int32_t Game::GetCurrentTurnPhase(const Processor& processor) const noexcept {
    return processor.GetCurrentPhase();
}

// Linux XP2 RVA 0x2661ce0
bool Game::IsAllowStrategicCommands(const Processor& processor, std::int32_t player) const {
    return processor.IsAllowStrategicCommands(player);
}

// Linux XP2 RVA 0x2661cf0
bool Game::IsAllowTacticalCommands(const Processor& processor, std::int32_t player) const {
    return processor.IsAllowTacticalCommands(player);
}

// Linux XP2 RVA 0x2661d10
std::uint32_t Game::GetCurrentTurnSegment(const Processor& processor) const {
    return processor.GetCurrentTurnSegment();
}

Game::Game(const Game& other) {
    // Random's copy constructor clears locks. Game copies preserve the full state.
    *this = other;
}

void game_command(std::istream& input, std::ostream& output, Game& game) {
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
        Random gameplay;
        gameplay = game.gameplay;
        const auto damage = CalculateDamage(parameters, &gameplay);
        game.EditSyncRandom() = gameplay;
        output << damage << '\n';
    } else {
        require_end(fields);
        write_snapshot(output, game);
    }
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Game::Instance
// XP2 pending 0x2660bf0
c6::Game::~Game() {
    throw "TODO: reconstruct 0x2660bf0";
}
// XP2 pending 0x2667a40
bool c6::Game::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2667a40";
}
// XP2 pending 0x2667a50
bool c6::Game::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2667a50";
}
// XP2 pending 0x2cb3d90
GameCore::Game::GameID c6::Game::GetComponentID() const {
    throw "TODO: reconstruct 0x2cb3d90";
}
// XP2 pending 0x2661690
bool c6::Game::RestoreVisualState() {
    throw "TODO: reconstruct 0x2661690";
}
// XP2 pending 0x26617c0
bool c6::Game::InitializeVisualState() {
    throw "TODO: reconstruct 0x26617c0";
}
// XP2 pending 0x2667800
GameCore::GameSummary::Instance & c6::Game::EditGameSummary() {
    throw "TODO: reconstruct 0x2667800";
}
// XP2 pending 0x290d950
GameCore::GameSummary::Instance & c6::Game::GetGameSummary() {
    throw "TODO: reconstruct 0x290d950";
}
// XP2 pending 0x2d7b500
const GameCore::GameSummary::Instance & c6::Game::GetGameSummary() const {
    throw "TODO: reconstruct 0x2d7b500";
}
// XP2 pending 0x20de950
const GameCore::Game::GlobalParameters & c6::Game::GetParameters() {
    throw "TODO: reconstruct 0x20de950";
}
// XP2 pending 0x21043e0
GameCore::AI::GlobalAi & c6::Game::EditGlobalAi() {
    throw "TODO: reconstruct 0x21043e0";
}
// XP2 pending 0x1fcc330
GameCore::AI::GlobalAi & c6::Game::GetGlobalAi() {
    throw "TODO: reconstruct 0x1fcc330";
}
// XP2 pending 0x21043d0
const GameCore::AI::GlobalAi & c6::Game::GetGlobalAi() const {
    throw "TODO: reconstruct 0x21043d0";
}
// XP2 pending 0x21043f0
bool c6::Game::HasGlobalAi() const {
    throw "TODO: reconstruct 0x21043f0";
}
// XP2 pending 0x27a1060
const GameCore::Analysis::Manager & c6::Game::GetAnalysisManager() const {
    throw "TODO: reconstruct 0x27a1060";
}
// XP2 pending 0x2667830
GameCore::Analysis::Manager & c6::Game::EditAnalysisManager() {
    throw "TODO: reconstruct 0x2667830";
}
// XP2 pending 0x2661d00
const char * c6::Game::GetCurrentTurnPhaseName() const {
    throw "TODO: reconstruct 0x2661d00";
}
// XP2 pending 0x2661d20
const char * c6::Game::GetCurrentTurnSegmentName() const {
    throw "TODO: reconstruct 0x2661d20";
}
// XP2 pending 0x2661dc0
uint32 c6::Game::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) {
    throw "TODO: reconstruct 0x2661dc0";
}
// XP2 pending 0x2661dd0
uint32 c6::Game::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    throw "TODO: reconstruct 0x2661dd0";
}
// XP2 pending 0x2661de0
uint32 c6::Game::GetBasePhaseTimeLimit() {
    throw "TODO: reconstruct 0x2661de0";
}
// XP2 pending 0x2660620
const GameCore::Game::Instance & c6::Game::Get() {
    throw "TODO: reconstruct 0x2660620";
}
// XP2 pending 0x2660630
GameCore::Game::Instance & c6::Game::Edit() {
    throw "TODO: reconstruct 0x2660630";
}
#endif // XP2 scaffold

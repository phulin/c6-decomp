// Plays a game on the compiled C++. See usage below.
#include <cstdio>
#include <cstdlib>

#include "Database/Database.hpp"
#include "Engine.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "Settings.hpp"
#include "play/DecisionPolicy.hpp"
#include "Trace.hpp"

namespace Platform {
class JobManager {
public:
    static void Initialize(unsigned threads);
};
} // namespace Platform

namespace {

// The cache copies the game for the screen. The rules never read it.
class NoCache final : public GameCore::Cache::Context::Instance {
    void Initialize(const GameCore::Context::Instance*) override {}
    void Uninitialize() override {}
    void Update(const GameCore::Context::Instance*, bool) override {}
    void UpdateCache(const GameCore::Player::ComponentID&, bool) override {}
};

class Context final : public GameCore::XP2::Context::Instance {
    GameCore::Cache::Context::Instance* CreateCacheContext() override { return new NoCache; }
};

void step(const char* name) { std::fprintf(stderr, "harness: %s\n", name); }

} // namespace

int main(int argc, char** argv) {
    if (argc != 7 && argc != 8)
        return std::fprintf(stderr, "usage: c6 GAMEPLAY.sqlite CONFIGURATION.sqlite SETTINGS TRACE TURNS SEED [POLICIES]\n"), 2;
    Data::TypedVariantMap settings;
    if (!ReadSettings(argv[3], settings)) return std::fprintf(stderr, "cannot read %s\n", argv[3]), 1;
    g_trace = std::fopen(argv[4], "w");
    if (!g_trace) return std::fprintf(stderr, "cannot write %s\n", argv[4]), 1;
    std::setvbuf(g_trace, nullptr, _IOLBF, 0);
    // One thread keeps the order of jobs the same in every run.
    Platform::JobManager::Initialize(1);
    if (!Database::Initialize()) return std::fprintf(stderr, "SQLite did not start\n"), 1;
    auto* context = new Context;
    GameCore::Context::Globals::SetEngineUtility(CreateEngine(argv[1], argv[2]));
    step("initialize");
    context->Initialize();
    step("load rules");
    context->StartupGame();
    step("new game");
    // The recorded settings already name every player. Civ6 shuffled the city
    // states to choose them, which used random draws. Choose them again.
    context->SetConfiguration(settings);
    auto& configuration = context->EditConfiguration();
    context->InitializeSyncRandomSeed(static_cast<int>(configuration.GetSyncRandomSeed()));
    for (auto& player : configuration.EditPlayers()) {
        if (player.GetCivilizationLevelTypeID() != GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) continue;
        player.SetSlotStatus(GameCore::SlotStatus::SS_CLOSED);
        player.SetCivilizationTypeName(nullptr);
        player.SetCivilizationLevelTypeName(nullptr);
    }
    GameCore::Game::Initializer::ResolveRandomValues(configuration);
    GameCore::Configuration::Game::Resolver::CITY_STATE_COUNT(configuration);
    if (!context->InitializeNewGame(&settings, nullptr)) return std::fprintf(stderr, "the game did not start\n"), 1;
    step("play");
    const Play::WriteLine write = [](const char* line) { std::fprintf(g_trace, "%s\n", line); };
    const auto policy = Play::CreatePolicy(argc == 8 ? argv[7] : "random", std::strtoull(argv[6], nullptr, 0), write);
    const Play::UpdateGame update = [] {
        GameCore::Context::Globals::EditGame()->Update();
        std::fputs("update\n", g_trace);
    };
    const bool finished = Play::Run(*policy, std::atoi(argv[5]), update, write);
    write(finished ? "finished" : "stuck");
    std::fclose(g_trace);
    // Skip tearing the game down. Nothing is left to save.
    std::_Exit(!finished);
}

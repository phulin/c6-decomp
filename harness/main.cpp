// Plays a game on the compiled C++: c6 GAMEPLAY.sqlite CONFIGURATION.sqlite
#include <cstdio>

#include "Data/TypedVariantMap.hpp"
#include "Database/Database.hpp"
#include "Engine.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"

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
    if (argc != 3) return std::fprintf(stderr, "usage: c6 GAMEPLAY.sqlite CONFIGURATION.sqlite\n"), 2;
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
    Data::TypedVariantMap configuration;
    context->InitializeNewGame(&configuration, nullptr);
    step("update");
    context->GetGame()->Update();
}

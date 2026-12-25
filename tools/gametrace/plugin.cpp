// Plays the original game with harness/play instead of the arena's own turn
// loop. The arena loads this as its policy library. Build it with plugin.py.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

#include "play/DecisionPolicy.hpp"

// Civ6's own controller, exported by the game's program.
class GameCoreController {
public:
    static GameCoreController* GetActiveController();
    void GetLock() const;
    void ReleaseLock() const;
    void ExecuteGameCoreUpdate();
};

namespace {

// The arena holds the lock while it asks for a decision, as Civ6 does while a
// player gives orders. audit.c writes the "update" line.
void Update() {
    auto* controller = GameCoreController::GetActiveController();
    controller->ReleaseLock();
    controller->ExecuteGameCoreUpdate();
    controller->GetLock();
}

} // namespace

extern "C" {
// audit.c fills these in when the library loads.
__attribute__((visibility("default"))) Play::WriteLine c6_trace_line;
__attribute__((visibility("default"))) const char* c6_trace_policies;

// The arena asks for its first decision once the game is ready to play.
__attribute__((visibility("default"))) int c6_arena_choose_v1(const void*, std::uint32_t*) {
    const char* turns = std::getenv("C6_ARENA_ROUNDS");
    const char* seed = std::getenv("C6_ARENA_SEED");
    if (!c6_trace_line || !c6_trace_policies || !turns || !seed) {
        std::fprintf(stderr, "play.so needs audit.so, C6_ARENA_ROUNDS and C6_ARENA_SEED\n");
        _exit(1);
    }
    const auto policy = Play::CreatePolicy(c6_trace_policies, std::strtoull(seed, nullptr, 0), c6_trace_line);
    const bool finished = Play::Run(*policy, std::atoi(turns), Update, c6_trace_line);
    c6_trace_line(finished ? "finished" : "stuck");
    std::fflush(nullptr);
    _exit(!finished);
}

__attribute__((visibility("default"))) int c6_arena_choose_context_v1(const void*, const void* request, std::uint32_t* selected) {
    return c6_arena_choose_v1(request, selected);
}
}

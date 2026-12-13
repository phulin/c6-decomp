#pragma once

#include "c6/growth.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <iosfwd>
#include <map>

namespace c6 {

class Processor;

// One tracked variable. A null membership flag represents an unattached variable.
struct SyncRandomVariable {
    Random& value;
    bool* changed;
    Random& edit() noexcept;
};

struct Game {
    Random gameplay;
    Random map;
    Random policy;
    std::map<std::uint32_t, City> cities;
    bool initialized = false;
    bool gameplay_changed = false;

    Random& EditSyncRandom() noexcept;
    Random& GetSyncRandom() noexcept;
    [[nodiscard]] const Random& GetSyncRandom() const noexcept;

    [[nodiscard]] bool IsTurnProcessing(const Processor&) const noexcept;
    [[nodiscard]] bool IsHumanFirstActivated(const Processor&) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentTurnPhase(const Processor&) const noexcept;
    [[nodiscard]] std::uint32_t GetCurrentTurnSegment(const Processor&) const;
    [[nodiscard]] bool IsAllowStrategicCommands(const Processor&, std::int32_t player) const;
    [[nodiscard]] bool IsAllowTacticalCommands(const Processor&, std::int32_t player) const;

    Game() = default;
    Game(const Game& other);
    Game& operator=(const Game&) = default;
    Game& operator=(Game&&) noexcept = default;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Instance
public:
    // XP2 declaration 0x2660bf0
    virtual ~Game();  // virtual slot 0
    // XP2 declaration 0x2667a40
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2667a50
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2cb3d90
    GameCore::Game::GameID GetComponentID() const;
    // No separate body
    bool IsInitializing() const;
    // XP2 declaration 0x2661690
    bool RestoreVisualState();
    // XP2 declaration 0x26617c0
    bool InitializeVisualState();
    // XP2 declaration 0x2667800
    GameCore::GameSummary::Instance & EditGameSummary();
    // XP2 declaration 0x290d950
    GameCore::GameSummary::Instance & GetGameSummary();
    // XP2 declaration 0x2d7b500
    const GameCore::GameSummary::Instance & GetGameSummary() const;
    // No separate body
    GameCore::Context::Instance * GetContext() const;
    // XP2 declaration 0x20de950  stock game-access
    const GameCore::Game::GlobalParameters & GetParameters();
    // No separate body
    const Data::VariantMap & GetKeyedParameters();
    // XP2 declaration 0x21043e0
    GameCore::AI::GlobalAi & EditGlobalAi();
    // XP2 declaration 0x1fcc330
    GameCore::AI::GlobalAi & GetGlobalAi();
    // XP2 declaration 0x21043d0
    const GameCore::AI::GlobalAi & GetGlobalAi() const;
    // XP2 declaration 0x21043f0
    bool HasGlobalAi() const;
    // XP2 declaration 0x27a1060
    const GameCore::Analysis::Manager & GetAnalysisManager() const;
    // XP2 declaration 0x2667830  stock game-access
    GameCore::Analysis::Manager & EditAnalysisManager();
    // XP2 declaration 0x2661d00
    const char * GetCurrentTurnPhaseName() const;
    // XP2 declaration 0x2661d20
    const char * GetCurrentTurnSegmentName() const;
    // XP2 declaration 0x2661dc0
    uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn);
    // XP2 declaration 0x2661dd0
    uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers);
    // XP2 declaration 0x2661de0
    uint32 GetBasePhaseTimeLimit();
    // XP2 declaration 0x2660620  stock game-access
    static const GameCore::Game::Instance & Get();
    // XP2 declaration 0x2660630  stock game-access
    static GameCore::Game::Instance & Edit();
private:
    // No separate body
    Game(const GameCore::Game::Instance &);
    // No separate body
    Game(GameCore::Game::Instance &&);
    // No separate body
    GameCore::Game::Instance & operator=(const GameCore::Game::Instance &);
    // No separate body
    GameCore::Game::Instance & operator=(GameCore::Game::Instance &&);
#endif // XP2 scaffold
};

// Read and execute one line of externally ordered simulation commands.
void game_command(std::istream& input, std::ostream& output, Game& game);

}  // namespace c6

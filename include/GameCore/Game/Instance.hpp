#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Growth.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Game/GlobalParameters.hpp"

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
    GameCore::Game::GlobalParameters parameters;
    [[nodiscard]] const GameCore::Game::GlobalParameters& GetParameters();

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
    [[nodiscard]] static std::int32_t GetCurrentTurnPhase(const Processor&) noexcept;
    [[nodiscard]] static std::uint32_t GetCurrentTurnSegment(const Processor&);
    [[nodiscard]] static bool IsAllowStrategicCommands(const Processor&, std::int32_t player);
    [[nodiscard]] static bool IsAllowTacticalCommands(const Processor&, std::int32_t player);

    Game() = default;
    Game(const Game& other);
    Game& operator=(const Game&) = default;
    Game& operator=(Game&&) noexcept = default;

public:
    class ComponentEntry;
    // XP2 declaration 0x1fcc330
    GameCore::AI::GlobalAi & GetGlobalAi();
    // XP2 declaration 0x21043d0
    const GameCore::AI::GlobalAi & GetGlobalAi() const;
    // XP2 declaration 0x21043e0
    GameCore::AI::GlobalAi & EditGlobalAi();
    // XP2 declaration 0x21043f0
    bool HasGlobalAi() const;
    // XP2 declaration 0x2660bf0
    void Destruct();
    // XP2 declaration 0x2661690
    bool RestoreVisualState();
    // XP2 declaration 0x26617c0
    bool InitializeVisualState();
    [[nodiscard]] static const char* GetCurrentTurnPhaseName(const Processor&);
    [[nodiscard]] static const char* GetCurrentTurnSegmentName(const Processor&);
    // XP2 declaration 0x2661dc0
    uint32_t GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn);
    // XP2 declaration 0x2661dd0
    uint32_t CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers);
    // XP2 declaration 0x2661de0
    uint32_t GetBasePhaseTimeLimit();
    // XP2 declaration 0x2667800
    GameCore::GameSummary::Instance & EditGameSummary();
    // XP2 declaration 0x2667a40
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2667a50
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x27a1060
    const GameCore::Analysis::Manager & GetAnalysisManager() const;
    // XP2 declaration 0x290d950
    GameCore::GameSummary::Instance & GetGameSummary();
    [[nodiscard]] static GameCore::Game::GameID GetComponentID();
    // XP2 declaration 0x2d7b500
    const GameCore::GameSummary::Instance & GetGameSummary() const;
};

// Read and execute one line of externally ordered simulation commands.
void game_command(std::istream& input, std::ostream& output, Game& game);

}  // namespace c6

namespace c6 {

class Game::ComponentEntry {
public:
    // XP2 declaration 0x2662420
    ComponentEntry();
    // XP2 declaration 0x2662440
    ~ComponentEntry();
    // XP2 declaration 0x2694ec0
    ComponentEntry(Game::ComponentEntry &&);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Game::CreateComponentFunc m_kCreator;  // 0x10
};

} // namespace c6

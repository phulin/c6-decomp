#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Growth.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/IInstance.hpp"

#include <cstdint>
#include <iosfwd>
#include <map>
#include <vector>

namespace GameEffects { class Instance; }
namespace GameCore::Phase { class Processor; }

namespace Simulation::Components { struct Game; }

namespace Simulation {

// One tracked variable. A null membership flag represents an unattached variable.
struct SyncRandomVariable {
    GameCore::Random& value;
    bool* changed;
    GameCore::Random& edit() noexcept;
};

}

namespace GameCore::Game {

struct Instance : IInstance {
    GameCore::Game::GlobalParameters parameters;
    [[nodiscard]] const GameCore::Game::GlobalParameters& GetParameters();

    Simulation::Components::Game* components{}; // Registry owned by the active game.
    GameCore::AI::GlobalAi* global_ai{}; // Borrowed from the active turn context.
    GameEffects::Instance* effects{}; // Borrowed from the active gameplay catalog.
    GameCore::Random gameplay;
    GameCore::Random map;
    GameCore::Random policy;
    std::map<std::uint32_t, Simulation::City> cities;
    bool initialized = false;
    bool gameplay_changed = false;
protected:
    bool* gameplay_dirty = &gameplay_changed; // Rebound to the archive when the game owns one.
public:

    GameCore::Random& EditSyncRandom() noexcept;
    GameCore::Random& GetSyncRandom() noexcept;
    [[nodiscard]] const GameCore::Random& GetSyncRandom() const noexcept;

    [[nodiscard]] bool IsTurnProcessing(const GameCore::Phase::Processor&) const noexcept;
    [[nodiscard]] bool IsHumanFirstActivated(const GameCore::Phase::Processor&) const noexcept;
    [[nodiscard]] static std::int32_t GetCurrentTurnPhase(const GameCore::Phase::Processor&) noexcept;
    [[nodiscard]] static std::uint32_t GetCurrentTurnSegment(const GameCore::Phase::Processor&);
    [[nodiscard]] static bool IsAllowStrategicCommands(const GameCore::Phase::Processor&, std::int32_t player);
    [[nodiscard]] static bool IsAllowTacticalCommands(const GameCore::Phase::Processor&, std::int32_t player);

    Instance() = default;
    Instance(const Instance& other);
    ~Instance() override;
    Instance& operator=(const Instance&) = delete;

public:
    struct ComponentEntry;
    using ComponentRegistry = std::vector<ComponentEntry>;
    ComponentRegistry m_kComponentRegistry;

    unsigned int RegisterComponent(const char* pszComponentName, CreateComponentFunc kFunc);
    virtual void InitializeComponents();
    virtual void UninitializeComponents();
    GameCore::AI::GlobalAi & GetGlobalAi();
    const GameCore::AI::GlobalAi & GetGlobalAi() const;
    GameCore::AI::GlobalAi & EditGlobalAi();
    bool HasGlobalAi() const;
    // XP2 declaration 0x2660bf0
    void Destruct();
    // XP2 declaration 0x2661690
    bool RestoreVisualState();
    // XP2 declaration 0x26617c0
    bool InitializeVisualState();
    [[nodiscard]] static const char* GetCurrentTurnPhaseName(const GameCore::Phase::Processor&);
    [[nodiscard]] static const char* GetCurrentTurnSegmentName(const GameCore::Phase::Processor&);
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

} // namespace GameCore::Game

namespace Simulation {

// Read and execute one line of externally ordered simulation commands.
void game_command(std::istream& input, std::ostream& output, GameCore::Game::Instance& game);

}  // namespace Simulation

namespace GameCore::Game {

struct Instance::ComponentEntry {
    ComponentEntry();
    ~ComponentEntry();
    ComponentEntry(ComponentEntry&&);
    ComponentEntry(const ComponentEntry&);

    unsigned int m_uiID;
    String::BasicA m_szID;
    CreateComponentFunc m_kCreator;
};

} // namespace GameCore::Game

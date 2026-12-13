#pragma once

#include "c6/production.hpp"

namespace c6::initialization { struct GameSignals; struct StartingUnit; }
namespace c6::ranged_operations { struct Results; }

namespace c6::stats {

// One game-wide record. Production can query buildings directly, while the
// shared building signal delivers construction events from every player.
struct GameStats {
    using Int = std::int32_t;
    std::uint32_t archive_id = UINT32_MAX;
    std::size_t unit_count = 0, building_count = 0;
    std::vector<Int> constructed{};
    BuildingStats buildings{};
    Int alliances = 0, emergency_alliances = 0, free_cities = 0;
    Int smallest = 0, largest = 0;
    float average = 0;
    Int killed = 0;

    GameStats() = default;
    GameStats(const GameStats&) = delete;
    GameStats& operator=(const GameStats&) = delete;
    ~GameStats() { Uninitialize(); }

    void Initialize(initialization::GameSignals&, std::size_t units, std::size_t buildings);
    void Uninitialize();
    void Reset();
    void DoTurn();
    void UnitConstructed(const initialization::StartingUnit*);
    void IncrementNumUnitsConstructed(Int type);
    [[nodiscard]] Int GetNumUnitsConstructed(Int type) const;
    void OnCombatOccuredBeforeSignal(const ranged_operations::Results&);
    [[nodiscard]] Int GetNumUnitsKilled() const;
    [[nodiscard]] Int GetTotalAlliancesFormed() const;
    [[nodiscard]] Int GetTotalEmergencyAlliances() const;
    [[nodiscard]] Int GetTotalFreeCities() const;
    [[nodiscard]] Int GetSmallestEmergencyAllianceSize() const;
    [[nodiscard]] Int GetLargestEmergencyAllianceSize() const;
    [[nodiscard]] float GetAverageEmergencyAllianceSize() const;

private:
    std::function<void()> unsubscribe;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Stats
public:
    // XP2 declaration 0x2a1b730  stock game-access
    static const GameCore::Game::Stats & Get();
    // XP2 declaration 0x2a1b750  stock game-access
    static GameCore::Game::Stats & Edit();
    // XP2 declaration 0x2a1b770
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a1b7f0
    static GameCore::Game::Stats * CreateComponent();
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2a1c4d0  stock game-access
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a1b860  stock constructor
    GameStats();
    // XP2 declaration 0x2a1bc40
    // XP2 declaration 0x2a1bd80
    virtual ~GameStats();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::stats

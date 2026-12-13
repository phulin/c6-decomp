#pragma once

#include "c6/game_components.hpp"
#include "c6/production.hpp"

namespace c6::initialization { struct GameSignals; struct StartingUnit; }
namespace c6::ranged_operations { struct Results; }

namespace c6::stats {

// One game-wide record. Production can query buildings directly, while the
// shared building signal delivers construction events from every player.
struct GameStats final : components::Component {
    using Int = std::int32_t;
    std::uint32_t archive_id = UINT32_MAX;
    std::size_t unit_count = 0, building_count = 0;
    std::vector<Int> constructed{};
    BuildingStats buildings{};
    Int alliances = 0, emergency_alliances = 0, free_cities = 0;
    Int smallest = 0, largest = 0;
    float average = 0;
    Int killed = 0;

    GameStats();
    static const GameStats* Get(const components::Game&);
    static GameStats* Edit(components::Game&);
    components::Game* EditParent();
    void Initialize() override;

    GameStats(const GameStats&) = delete;
    GameStats& operator=(const GameStats&) = delete;
    ~GameStats() { Uninitialize(); }

    void Initialize(initialization::GameSignals&, std::size_t units, std::size_t buildings);
    void Uninitialize() override;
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
    friend struct components::XP2Game;
    components::Game* parent = nullptr;
    std::function<void()> unsubscribe;

#if 0 // XP2 scaffold
// GameCore::Game::Stats
public:
    // XP2 declaration 0x2a1b770
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a1b7f0
    static GameCore::Game::Stats * CreateComponent();
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2a1bc40
    // XP2 declaration 0x2a1bd80
    virtual ~GameStats();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::stats

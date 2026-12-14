#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/City/BuildQueue.hpp"

namespace GameCore::Game { struct Signals; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Combat { struct Results; }

namespace GameCore::Game {

// One game-wide record. Production can query buildings directly, while the
// shared building signal delivers construction events from every player.
struct Stats final : Simulation::Components::Component {
    using Int = std::int32_t;
    std::uint32_t archive_id = UINT32_MAX;
    std::size_t unit_count = 0, building_count = 0;
    std::vector<Int> constructed{};
    Simulation::BuildingStats buildings{};
    Int alliances = 0, emergency_alliances = 0, free_cities = 0;
    Int smallest = 0, largest = 0;
    float average = 0;
    Int killed = 0;

    Stats();
    static const Stats* Get(const Simulation::Components::Game&);
    static Stats* Edit(Simulation::Components::Game&);
    Simulation::Components::Game* EditParent();
    void Initialize() override;

    Stats(const Stats&) = delete;
    Stats& operator=(const Stats&) = delete;
    ~Stats() { Uninitialize(); }

    void Initialize(Signals&, std::size_t units, std::size_t buildings);
    void Uninitialize() override;
    void Reset();
    void DoTurn();
    void UnitConstructed(const GameCore::Unit::Instance*);
    void IncrementNumUnitsConstructed(Int type);
    [[nodiscard]] Int GetNumUnitsConstructed(Int type) const;
    void OnCombatOccuredBeforeSignal(const GameCore::Combat::Results&);
    [[nodiscard]] Int GetNumUnitsKilled() const;
    [[nodiscard]] Int GetTotalAlliancesFormed() const;
    [[nodiscard]] Int GetTotalEmergencyAlliances() const;
    [[nodiscard]] Int GetTotalFreeCities() const;
    [[nodiscard]] Int GetSmallestEmergencyAllianceSize() const;
    [[nodiscard]] Int GetLargestEmergencyAllianceSize() const;
    [[nodiscard]] float GetAverageEmergencyAllianceSize() const;

private:
    friend struct GameCore::XP2::Game::Instance;
    Simulation::Components::Game* parent = nullptr;
    std::function<void()> unsubscribe;

public:
    // XP2 declaration 0x2a1b770
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a1b7f0
    static GameCore::Game::Stats * CreateComponent();
    // XP2 declaration 0x2a1bc40
    // XP2 declaration 0x2a1bd80
    void Destruct();
};

} // namespace GameCore::Game

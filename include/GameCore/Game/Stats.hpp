#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/BuildingStats.hpp"

namespace GameCore::Game { struct Signals; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Combat { struct Results; }

namespace GameCore::Game {

// One game-wide record. Production can query buildings directly, while the
// shared building signal delivers construction events from every player.
struct Stats final : Component::IInstance {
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
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Stats> CreateComponent();
    void Initialize(GameCore::Game::IInstance*) override;

    Stats(const Stats&) = delete;
    Stats& operator=(const Stats&) = delete;
    ~Stats() override;

    void Initialize(Signals&, std::size_t units, std::size_t buildings);
    void Uninitialize() override;
    void Reset();
    void DoTurn() override;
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
    std::function<void()> unsubscribe;
};

} // namespace GameCore::Game

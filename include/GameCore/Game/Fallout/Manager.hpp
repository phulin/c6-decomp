#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "Simulation/Component.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Signal.hpp"

#include <cstdint>
#include <functional>
#include <new>
#include <optional>
#include <span>
#include <vector>

namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Game { struct Signals; }
namespace GameCore::City { struct Instance; }
namespace Simulation::RandomEvents { struct Definition; }
namespace Simulation::Religion { struct Rules; }

namespace GameCore::Game::Fallout {

struct Instance {
    std::int32_t turns;
    bool prevents_work;
    Instance();

public:
    // XP2 declaration 0x29aacc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct NuclearReactors {
    int plot;
    GameCore::PlayerTypes owner;
    int age, last_accident;
    NuclearReactors();
};
static_assert(sizeof(NuclearReactors) == 16);

} // namespace GameCore::Game::Fallout

namespace Simulation::World {

using Reactor = GameCore::Game::Fallout::NuclearReactors;

}

namespace GameCore::Game::Fallout {

struct Manager final : GameCore::Game::Component::IInstance {
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static Manager* GetInstance(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent(const GameCore::Map::IInstance&, Simulation::Initialization::Initializer&);
    explicit Manager(const GameCore::Map::IInstance&);
    ~Manager() override;
    static void operator delete(Manager*, std::destroying_delete_t) noexcept;

    Simulation::Initialization::Initializer* game = nullptr;
    using Int = std::int32_t;
    const GameCore::Map::IInstance& map;
    std::vector<Instance> plots{};
    std::vector<Simulation::World::Reactor> reactors{};
    Int base_damage = 0, damage_override = -1;
    std::function<void(Simulation::PlotCoord, Int, bool)> signal{}, report_change{}; // 0x8e5e1e95
    std::function<Int(Int)> revealed_state{};
    std::function<void(Simulation::PlotCoord, Int)> report_visibility{}; // 0x8cbda9f3

    // XP2 buildings in definition order. No index means the base row was missing.
    struct Building { bool reactor; std::optional<Int> index; };
    std::vector<Building> buildings{};
    std::function<Int(Int)> district_type{};
    std::function<bool(Int)> is_city{};
    // The caller resolves the owning city and dispatches SetPillaged if found.
    std::function<void(Int plot, Int building)> repair{};
    std::function<void(Int)> report_reset{}; // 0x686fdce3

    void Initialize(GameCore::Game::IInstance* owner = nullptr) override;
    void Uninitialize() override;
    void DoTurn() override;
    void OnMapInitialized(const GameCore::Map::Instance* initialized = nullptr);
    void GetFalloutData(Instance* buffer, std::uint32_t size) const;
    void GetReactorData(std::vector<Simulation::World::Reactor>& data) const;
    [[nodiscard]] Int GetReactorAge(const GameCore::City::Instance* city) const;
    // Q8, with the resolved realism setting and game-speed rules from the caller.
    [[nodiscard]] Int GetChanceOfNuclearAccident(const GameCore::City::Instance* city, Int minimum_severity,
        std::span<const Simulation::RandomEvents::Definition> events, Int setting, const Simulation::Religion::Rules& speed) const;
    void Reset();
    void UpdateFallout();
    bool AddFallout(Int plot, Int turns);
    void RemoveFallout(Int plot);
    [[nodiscard]] Int GetFalloutTurnsRemaining(Int plot) const;
    void SetFalloutTurnsRemaining(Int plot, Int turns);
    [[nodiscard]] bool GetFalloutPreventsWork(Int plot) const;
    void SetFalloutPreventsWork(Int plot, bool value);
    [[nodiscard]] bool HasFallout(Int plot) const;
    [[nodiscard]] bool HasFallout(Simulation::PlotCoord location) const;
    [[nodiscard]] Int GetFalloutDamage() const;
    [[nodiscard]] Int GetFalloutDamageOverride() const;
    void SetFalloutDamageOverride(Int value);

    void UpdateNuclearReactorStatus();
    void AddNuclearReactor(Int plot, Int owner);
    void RemoveNuclearReactor(Int plot);
    [[nodiscard]] bool HasNuclearReactor(Int plot) const;
    [[nodiscard]] Int reactor_building() const;
    void ResetReactorAge(Int plot);
    [[nodiscard]] Int GetReactorAge(Int plot) const;
    void SetReactorAccidentTurn(Int plot, Int turn);
    [[nodiscard]] Int GetReactorCount() const;
    [[nodiscard]] const Simulation::World::Reactor* GetReactorByIndex(Int index) const;

private:
    // The registry can release the game's signal owner before live components.
    std::shared_ptr<GameCore::Game::Signals> signals;
    Simulation::Initialization::MessageHandle map_initialized;
    void changed(Simulation::PlotCoord location, Instance value) const;

public:
    // XP2 declaration 0x29a9cc0
    void SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost);
    // XP2 declaration 0x29aa2c0
    bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29aa440
    bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29aa510
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Fallout

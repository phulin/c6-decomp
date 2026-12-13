#pragma once

#include "c6/game_components.hpp"
#include "c6/geometry.hpp"
#include "c6/map_signal.hpp"

#include <cstdint>
#include <functional>
#include <new>
#include <optional>
#include <span>
#include <vector>

namespace c6::initialization { struct Initializer; struct GameSignals; }
namespace c6::found_city { struct Record; }

namespace c6::random_events { struct Definition; }
namespace c6::religion { struct Rules; }

namespace c6::world {

struct FalloutPlot {
    std::int32_t turns;
    bool prevents_work;
    FalloutPlot();

#if 0 // XP2 scaffold
// GameCore::Game::Fallout::Instance
public:
    // XP2 declaration 0x29aacc0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Reactor {
    std::int32_t plot, owner, age, last_accident;
    Reactor();
};

struct Fallout final : components::Component {
    static const Fallout* Get(const components::Game&);
    static Fallout* Edit(components::Game&);
    static Fallout* GetInstance(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Fallout> CreateComponent(const Map&, initialization::Initializer&);
    explicit Fallout(const Map&);
    ~Fallout() override;
    static void operator delete(Fallout*, std::destroying_delete_t) noexcept;

    initialization::Initializer* parent = nullptr; // Bound by the game factory.
    using Int = std::int32_t;
    const Map& map;
    std::vector<FalloutPlot> plots{};
    std::vector<Reactor> reactors{};
    Int base_damage = 0, damage_override = -1;
    std::function<void(PlotCoord, Int, bool)> signal{}, report_change{}; // 0x8e5e1e95
    std::function<Int(Int)> revealed_state{};
    std::function<void(PlotCoord, Int)> report_visibility{}; // 0x8cbda9f3

    // XP2 buildings in definition order. No index means the base row was missing.
    struct Building { bool reactor; std::optional<Int> index; };
    std::vector<Building> buildings{};
    std::function<Int(Int)> district_type{};
    std::function<bool(Int)> is_city{};
    // The caller resolves the owning city and dispatches SetPillaged if found.
    std::function<void(Int plot, Int building)> repair{};
    std::function<void(Int)> report_reset{}; // 0x686fdce3

    void Initialize() override;
    void Uninitialize() override;
    void OnMapInitialized(const map::Instance* initialized = nullptr);
    void GetFalloutData(FalloutPlot* buffer, std::uint32_t size) const;
    void GetReactorData(std::vector<Reactor>& data) const;
    [[nodiscard]] Int GetReactorAge(const found_city::Record* city) const;
    // Q8, with the resolved realism setting and game-speed rules from the caller.
    [[nodiscard]] Int GetChanceOfNuclearAccident(const found_city::Record* city, Int minimum_severity,
        std::span<const random_events::Definition> events, Int setting, const religion::Rules& speed) const;
    void Reset();
    void UpdateFallout();
    bool AddFallout(Int plot, Int turns);
    void RemoveFallout(Int plot);
    [[nodiscard]] Int GetFalloutTurnsRemaining(Int plot) const;
    void SetFalloutTurnsRemaining(Int plot, Int turns);
    [[nodiscard]] bool GetFalloutPreventsWork(Int plot) const;
    void SetFalloutPreventsWork(Int plot, bool value);
    [[nodiscard]] bool HasFallout(Int plot) const;
    [[nodiscard]] bool HasFallout(PlotCoord location) const;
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
    [[nodiscard]] const Reactor* GetReactorByIndex(Int index) const;

private:
    // The registry can release the game's signal owner before live components.
    std::shared_ptr<initialization::GameSignals> signals;
    initialization::MessageHandle map_initialized;
    void changed(PlotCoord location, FalloutPlot value) const;

#if 0 // XP2 scaffold
// GameCore::Game::Fallout::Manager
public:
    // XP2 declaration 0x29aa2c0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 7
    // XP2 declaration 0x29aa440
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 8
    // XP2 declaration 0x29a9cc0
    void SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost);
    // XP2 declaration 0x29aa510
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::world

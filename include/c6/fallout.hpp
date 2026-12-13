#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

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

struct Fallout {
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

    void OnMapInitialized();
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
    void changed(PlotCoord location, FalloutPlot value) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Fallout::Manager
public:
    // XP2 declaration 0x29a8210  stock game-access
    static const GameCore::Game::Fallout::Manager & Get();
    // XP2 declaration 0x29a8230  stock game-access
    static GameCore::Game::Fallout::Manager & Edit();
    // XP2 declaration 0x29a8250
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29a82d0
    static GameCore::Game::Fallout::Manager * CreateComponent();
    // XP2 declaration 0x29a8340  stock constructor
    Fallout();
    // XP2 declaration 0x29a84b0
    // XP2 declaration 0x29a8510
    virtual ~Fallout();  // virtual slot 0
    // XP2 declaration 0x29a8530  stock wiring
    virtual void Initialize(GameCore::Game::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x29a8620
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x29aa2c0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 7
    // XP2 declaration 0x29aa440
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 8
    // XP2 declaration 0x29aa450
    void GetFalloutData(GameCore::Game::Fallout::Instance * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x29a9110
    int GetReactorAge(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x29a9cc0
    void SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost);
    // XP2 declaration 0x29aa4c0
    void GetReactorData(eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator> & aData) const;
    // XP2 declaration 0x29a94b0
    GameCore::FixedPoint GetChanceOfNuclearAccident(const GameCore::City::Instance * city, int minimumSeverity) const;
    // XP2 declaration 0x29a8660
    static GameCore::Game::Fallout::Manager & GetInstance();
    // XP2 declaration 0x29aa510
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::world

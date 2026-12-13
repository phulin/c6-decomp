#pragma once

#include "c6/game_components.hpp"
#include "c6/unit_lifetime.hpp"

namespace c6::components {

struct MovementRules final : Component {
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] static PlotCoord GetBestRetreatLocation(const found_city::World&,
        const initialization::StartingUnit*, WorkerCityID excluded);
};

struct PlacementRules final : Component {
    using Unit = initialization::StartingUnit;
    using Options = found_city::ExpelOptions;
    using Type = initialization::UnitType;

    unit_lifetime::Manager& lifetime;
    skip_turn::Effects& reports;
    const plot_yield::Rules& plots;
    Hash last_read_version = 0;
    std::function<void(Hash, const found_city::Record&, PlotCoord)> notify{};
    std::function<skip_turn::Manager&(Unit&)> operations{};
    std::function<bool(Unit&, const c6::Map::Plot*, bool)> try_rebase{};
    std::function<bool(Id, Id)> teams_friendly{};

    PlacementRules(unit_lifetime::Manager& manager, skip_turn::Effects& events,
                   const plot_yield::Rules& map) : lifetime(manager), reports(events), plots(map) {}
    // Call after creating the host. The installed listeners borrow this component.
    void Bind();
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] static Id GetDefaultMapLayer(const initialization::StartingGrants&, Hash type);
    [[nodiscard]] static Id GetDefaultMapLayer(const initialization::StartingGrants&, const Unit*);
    bool ChangeUnitLayer(initialization::Occupant, PlotCoord, Id from, Id to);
    void AwardPostMoveBonuses(Unit&, PlotCoord) const;
    void NotifyBarbarianApproach(Unit&, PlotCoord) const;
    static void EmbarkedStateChange(movement::Player&, movement::Id, bool embarked, bool placed,
                                    movement::Reporter&);

    [[nodiscard]] Options::Failure GetExpelFailedFunction(Id reason) const;
    void GetExpelFailedFunction(Options*) const;
    Id ExpelFailed(Unit*, PlotCoord, Options*) const;
    void InitializeToDefault(Options*, Id reason) const;
    [[nodiscard]] Options::Check GetExpelPlayerTerritoryCheckFunction(Id reason) const;
    void GetExpelPlayerTerritoryCheckFunction(Options*) const;
    [[nodiscard]] Options::Check GetExpelCityTerritoryCheckFunction(Id reason) const;
    void GetExpelCityTerritoryCheckFunction(Options*) const;
    [[nodiscard]] bool CheckPlayer(Options*, const c6::Map::Plot*, const Unit*, const Type*) const;
    [[nodiscard]] bool CheckCity(Options*, const c6::Map::Plot*, const Unit*, const Type*) const;
    struct ExpelFilter {
        Options* options;
        bool operator()(const c6::Map::Plot*, const Unit*, const Type*) const;
    };
    void ExpelFromPlot(PlotCoord, Options*) const;
    void ExpelFromCity(Options*) const;
    void ExpelFromCity(WorkerCityID, Id reason) const;

private:
    [[nodiscard]] bool Reject(const Options&, Id owner) const;

#if 0 // XP2 scaffold
// GameCore::Rules::Placement::Instance
public:
    // XP2 declaration 0x2bf10a0
    virtual ~PlacementRules();  // virtual slot 0
    // XP2 declaration 0x2bef120
    PlacementRules();
    // XP2 declaration 0x2bef0f0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bef110
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bef330
    virtual void Uninitialize();  // virtual slot 7
#endif // XP2 scaffold
};

} // namespace c6::components

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bef0e0
// DWARF Rules_Placement.cpp:60; GameCore::Rules::Placement::Get()
GameCore::Rules::Placement::Instance & GameCore::Rules::Placement::Get();
#endif // XP2 scaffold: outside stock declarations

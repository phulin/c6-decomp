#pragma once

#include "xp2/types.hpp"

#include "c6/components/game_components.hpp"
#include "c6/unit_lifetime/unit_lifetime.hpp"

namespace c6::components {

struct MovementRules final : Component {
    static MovementRules* Get(const components::RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] static PlotCoord GetBestRetreatLocation(const found_city::World&,
        const initialization::StartingUnit*, WorkerCityID excluded);
};

struct PlacementRules final : Component {
    static PlacementRules* Get(const RuleManager&);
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

public:
    // XP2 declaration 0x2bef0f0
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bef110
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bef120
    static void Construct();
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2bef330
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2bf10a0
    void Destruct();
};

} // namespace c6::components

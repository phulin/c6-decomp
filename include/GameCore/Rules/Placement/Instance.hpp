#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace Simulation::Components {

struct MovementRules final : Component {
    static MovementRules* Get(const GameCore::Rules::Manager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] static PlotCoord GetBestRetreatLocation(const GameCore::City::Placement&,
        const GameCore::Unit::Instance*, WorkerCityID excluded);
};

}

namespace GameCore::Rules::Placement {

struct Instance final : Simulation::Components::Component {
    static Instance* Get(const GameCore::Rules::Manager&);
    using Unit = GameCore::Unit::Instance;
    using Options = ExpelOptions;
    using Type = Simulation::Initialization::UnitType;

    GameCore::Unit::Manager& lifetime;
    Simulation::SkipTurn::Effects& reports;
    const GameCore::Map::Improvement::Yields& plots;
    Simulation::Components::Hash last_read_version = 0;
    std::function<void(Simulation::Components::Hash, const GameCore::City::Instance&, Simulation::PlotCoord)> notify{};
    std::function<GameCore::Unit::Operations::Manager&(Unit&)> operations{};
    std::function<bool(Unit&, const GameCore::Map::IInstance::Plot*, bool)> try_rebase{};
    std::function<bool(Simulation::Components::Id, Simulation::Components::Id)> teams_friendly{};

    Instance(GameCore::Unit::Manager& manager, Simulation::SkipTurn::Effects& events,
                   const GameCore::Map::Improvement::Yields& map) : lifetime(manager), reports(events), plots(map) {}
    // Call after creating the host. The installed listeners borrow this component.
    void Bind();
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] static Simulation::Components::Id GetDefaultMapLayer(const Simulation::Initialization::StartingGrants&, Simulation::Components::Hash type);
    [[nodiscard]] static Simulation::Components::Id GetDefaultMapLayer(const Simulation::Initialization::StartingGrants&, const Unit*);
    bool ChangeUnitLayer(Simulation::Initialization::Occupant, Simulation::PlotCoord, Simulation::Components::Id from, Simulation::Components::Id to);
    void AwardPostMoveBonuses(Unit&, Simulation::PlotCoord) const;
    void NotifyBarbarianApproach(Unit&, Simulation::PlotCoord) const;
    static void EmbarkedStateChange(Simulation::Movement::Player&, Simulation::Movement::Id, bool embarked, bool placed,
                                    Simulation::Movement::Reporter&);

    [[nodiscard]] Options::Failure GetExpelFailedFunction(Simulation::Components::Id reason) const;
    void GetExpelFailedFunction(Options*) const;
    Simulation::Components::Id ExpelFailed(Unit*, Simulation::PlotCoord, Options*) const;
    void InitializeToDefault(Options*, Simulation::Components::Id reason) const;
    [[nodiscard]] Options::Check GetExpelPlayerTerritoryCheckFunction(Simulation::Components::Id reason) const;
    void GetExpelPlayerTerritoryCheckFunction(Options*) const;
    [[nodiscard]] Options::Check GetExpelCityTerritoryCheckFunction(Simulation::Components::Id reason) const;
    void GetExpelCityTerritoryCheckFunction(Options*) const;
    [[nodiscard]] bool CheckPlayer(Options*, const GameCore::Map::IInstance::Plot*, const Unit*, const Type*) const;
    [[nodiscard]] bool CheckCity(Options*, const GameCore::Map::IInstance::Plot*, const Unit*, const Type*) const;
    struct ExpelFilter {
        Options* options;
        bool operator()(const GameCore::Map::IInstance::Plot*, const Unit*, const Type*) const;
    };
    void ExpelFromPlot(Simulation::PlotCoord, Options*) const;
    void ExpelFromCity(Options*) const;
    void ExpelFromCity(Simulation::WorkerCityID, Simulation::Components::Id reason) const;

private:
    [[nodiscard]] bool Reject(const Options&, Simulation::Components::Id owner) const;

public:
    // XP2 declaration 0x2bef0f0
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bef110
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bef120
    static void Construct();
    using Simulation::Components::Component::Uninitialize;
    // XP2 declaration 0x2bef330
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2bf10a0
    void Destruct();
};

} // namespace GameCore::Rules::Placement

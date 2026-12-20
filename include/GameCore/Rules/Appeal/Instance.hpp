#pragma once

#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Appeal/Shared/Instance.hpp"

#include "GameCore/Player/Governors.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Simulation/PlotYield/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::City { struct Placement; }
namespace Simulation::Builder { struct Planting; }

namespace Simulation::Appeal {
using PlotYield::Index;
using PlotYield::Hash;
using Plot = GameCore::Map::IInstance::Plot;

}

namespace GameCore::Rules::Appeal {

struct Instance final : Shared::Instance, IInstance {
    explicit Instance(const Simulation::Builder::Planting&);
    ~Instance() override;
    static Instance* Get(const GameCore::City::Placement&);
    const Simulation::Builder::Planting& planting;
    std::map<Simulation::Appeal::Index, const GameCore::Player::Governors*> governors_by_owner{};
    Simulation::Requirements::Signal<const Simulation::Appeal::Plot&, Simulation::Appeal::Index> changed{};
    std::function<void(Simulation::Appeal::Hash, Simulation::PlotCoord)> report{};
    std::function<void()> track_plot_edit{};
    unsigned int last_read_version = 0;

    void Initialize() override;
    [[nodiscard]] Simulation::Appeal::Hash GetID() const override;
    [[nodiscard]] bool HasFeatureBeenAdded(const Simulation::Appeal::Plot&) const;
    [[nodiscard]] Simulation::Appeal::Index GetAddCivicReference(Simulation::Appeal::Index feature) const;
    void AccumulateAdjacent(const Simulation::Appeal::Plot&, Simulation::Appeal::Index& total) const;
    [[nodiscard]] Simulation::Appeal::Index GetAppeal(const Simulation::Appeal::Plot&) const;
    [[nodiscard]] const Simulation::Appeal::Plot* EditPlot(Simulation::PlotCoord location) const;
    void UpdateOnly(const Simulation::Appeal::Plot*);
    void Update(const Simulation::Appeal::Plot*);
    void Update(Simulation::PlotCoord location);
    void UpdateAndTestAdjacent(const Simulation::Appeal::Plot*, std::function<bool(const Simulation::Appeal::Plot&)> test);

    // Bind the live map query used by its owning world.
    void BindMap();
    [[nodiscard]] std::function<void(Simulation::Appeal::Index)> CityUpdater();
    [[nodiscard]] GameCore::Map::Improvement::Yields& Yields() const;

    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd3550
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bd3560
    void Write(Serialization::OStream & stream);
    void InitializePostLoad() override;
    void Uninitialize() override;
};

} // namespace GameCore::Rules::Appeal

namespace Simulation::Appeal {

// Resolve the subject's current plot on each query. A mobile unit has a
// movement signal selected by its component ID at initialization.
struct PlotQueries {
    std::function<const Plot*(const Requirements::Object&)> plot;
    std::function<Requirements::Signal<>*(const Requirements::Object&)> unit_moves{};
    std::function<Index(const Requirements::Object&)> plot_index{};
};

}

namespace GameEffects::Requirements {

class PlotRequirement : public SimpleRequirement {
public:
    PlotRequirement();
    explicit PlotRequirement(Simulation::Appeal::PlotQueries queries);
    ~PlotRequirement() override;
    bool OnInitialize(const RequirementParameters&) override;
    virtual bool PlotRequirement_OnInitialize(const RequirementParameters&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    virtual bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&);
    [[nodiscard]] bool IsFixedPlot() const;
    GameEffects::RequirementState Test() override;
    virtual GameEffects::RequirementState TestPlot(const Simulation::Appeal::Plot*) = 0;
protected:
    const GameCore::Map::Plot::Instance* SubjectPlot() const;
    Simulation::Appeal::PlotQueries queries_;
private:
    bool fixed_ = true;
    Simulation::Requirements::Unsubscribe moved_{};
};

class PlotIsAppealBetween final : public PlotRequirement {
public:
    PlotIsAppealBetween(Simulation::Appeal::PlotQueries queries, GameCore::Rules::Appeal::Instance&, std::optional<Simulation::Appeal::Index> minimum_q8 = {},
                        std::optional<Simulation::Appeal::Index> maximum_q8 = {});
    ~PlotIsAppealBetween() override;
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Simulation::Appeal::Plot*) override;
    void OnPlotAppealChanged(const Simulation::Appeal::Plot&);
private:
    GameCore::Rules::Appeal::Instance& rules_;
    std::optional<Simulation::Appeal::Index> minimum_q8_, maximum_q8_;
    Simulation::Appeal::Index minimum_ = 0, maximum_ = 0;
    Simulation::Requirements::Unsubscribe changed_{};

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

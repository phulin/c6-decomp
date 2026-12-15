#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

#include "GameCore/Player/Governors.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::City { struct Placement; }
namespace Simulation::Builder { struct Planting; }

namespace Simulation::Appeal {
using PlotYield::Index;
using PlotYield::Hash;
using Plot = GameCore::Map::IInstance::Plot;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24311f0 0x2471ca0
struct AdjustCityAppeal : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2431c10
struct AdjustFeatureAppealModifier {
    Simulation::Appeal::Index feature = -1, amount = 0;
    bool Initialize(std::optional<Simulation::Appeal::Index> amount_q8, std::optional<Simulation::Appeal::Index> resolved_feature);
    bool Apply(Simulation::City&) const;
    bool Remove(Simulation::City&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24894e0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Rules::Appeal {

struct Instance {
    static Instance* Get(const GameCore::City::Placement&);
    const Simulation::Builder::Planting& planting;
    std::map<Simulation::Appeal::Index, const GameCore::Player::Governors*> governors_by_owner{};
    Simulation::Requirements::Signal<const Simulation::Appeal::Plot&, Simulation::Appeal::Index> changed{};
    std::function<void(Simulation::Appeal::Hash, Simulation::PlotCoord)> report{};
    std::function<void()> track_plot_edit{};
    Simulation::Appeal::Index state = 0;

    void Initialize();
    [[nodiscard]] Simulation::Appeal::Hash GetID() const;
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

public:
    // XP2 declaration 0x2bd34f0
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd3510
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd3520
    static void Construct();
    // XP2 declaration 0x2bd3550
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bd3560
    void Write(Serialization::OStream & stream);
    void InitializePostLoad();
    // XP2 declaration 0x2bd3590
    void Uninitialize();
    // XP2 declaration 0x2bd3dc0
    void Destruct();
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
    explicit PlotRequirement(Simulation::Appeal::PlotQueries queries);
    ~PlotRequirement() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    virtual bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&);
    [[nodiscard]] bool IsFixedPlot() const;
    GameEffects::RequirementState Test() override;
    virtual GameEffects::RequirementState TestPlot(const Simulation::Appeal::Plot*) = 0;
protected:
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

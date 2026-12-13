#pragma once

#include "c6/governors.hpp"
#include "c6/plot_yield.hpp"
#include "c6/requirements.hpp"

namespace c6::builder { struct Planting; }

namespace c6::appeal {
using plot_yield::Index;
using plot_yield::Hash;
using Plot = Map::Plot;

struct AdjustCityAppeal {
    Index amount = 0;
    bool Initialize(std::optional<Index> amount_q8);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAppeal
public:
    // XP2 declaration 0x24311f0
    virtual ~AdjustCityAppeal();  // virtual slot 0
    // XP2 declaration 0x2471ca0
    AdjustCityAppeal();
    // XP2 declaration 0x23462c0
    static const char * GetTypeName();
    // XP2 declaration 0x23462d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFeatureAppealModifier {
    Index feature = -1, amount = 0;
    bool Initialize(std::optional<Index> amount_q8, std::optional<Index> resolved_feature);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureAppealModifier
public:
    // XP2 declaration 0x2431c10
    virtual ~AdjustFeatureAppealModifier();  // virtual slot 0
    // XP2 declaration 0x24894e0
    AdjustFeatureAppealModifier();
    // XP2 declaration 0x234c050
    static const char * GetTypeName();
    // XP2 declaration 0x234c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Instance {
    const builder::Planting& planting;
    std::map<Index, const governors::Governors*> governors_by_owner{};
    requirements::Signal<const Plot&, Index> changed{};
    std::function<void(Hash, PlotCoord)> report{};
    std::function<void()> track_plot_edit{};
    Index state = 0;

    void Initialize();
    [[nodiscard]] Hash GetID() const;
    [[nodiscard]] bool HasFeatureBeenAdded(const Plot&) const;
    [[nodiscard]] Index GetAddCivicReference(Index feature) const;
    void AccumulateAdjacent(const Plot&, Index& total) const;
    [[nodiscard]] Index GetAppeal(const Plot&) const;
    [[nodiscard]] const Plot* EditPlot(PlotCoord location) const;
    void UpdateOnly(const Plot*);
    void Update(const Plot*);
    void Update(PlotCoord location);
    void UpdateAndTestAdjacent(const Plot*, std::function<bool(const Plot&)> test);

    // Borrow this instance for the lifetime of the installed callbacks.
    void BindMap();
    void BindWorkers(WorkerInputs&);
    [[nodiscard]] std::function<void(Index)> CityUpdater();
    [[nodiscard]] plot_yield::Rules& Yields() const;

#if 0 // XP2 scaffold
// GameCore::Rules::Appeal::Instance
public:
    // XP2 declaration 0x2bd3dc0
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd3520
    Instance();
    // XP2 declaration 0x2bd34f0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd3510
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd3580
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd3590
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd3550
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd3560
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
#endif // XP2 scaffold
};

// Resolve the subject's current plot on each query. A mobile unit has a
// movement signal selected by its component ID at initialization.
struct PlotQueries {
    std::function<const Plot*(const requirements::Object&)> plot;
    std::function<requirements::Signal<>*(const requirements::Object&)> unit_moves{};
    std::function<Index(const requirements::Object&)> plot_index{};
};

class PlotRequirement : public requirements::SimpleRequirement {
public:
    explicit PlotRequirement(PlotQueries queries);
    ~PlotRequirement() override;
    bool OnInitialize(const requirements::Parameters&) override;
    virtual bool PlotRequirement_OnInitialize(const requirements::Parameters&);
    [[nodiscard]] bool IsFixedPlot() const;
    requirements::State Test() override;
    virtual requirements::State TestPlot(const Plot*) = 0;
protected:
    PlotQueries queries_;
private:
    bool fixed_ = true;
    requirements::Unsubscribe moved_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotRequirement
public:
    // XP2 declaration 0x2539b40
    PlotRequirement();
protected:
    // XP2 declaration 0x238f0b0
    // XP2 declaration 0x23f8b20
    virtual ~PlotRequirement();  // virtual slot 0
    // No separate body
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance *) = 0;  // virtual slot 25
#endif // XP2 scaffold
};

class PlotIsAppealBetween final : public PlotRequirement {
public:
    PlotIsAppealBetween(PlotQueries queries, Instance&, std::optional<Index> minimum_q8 = {},
                        std::optional<Index> maximum_q8 = {});
    ~PlotIsAppealBetween() override;
    bool PlotRequirement_OnInitialize(const requirements::Parameters&) override;
    requirements::State TestPlot(const Plot*) override;
    void OnPlotAppealChanged(const Plot&);
private:
    Instance& rules_;
    std::optional<Index> minimum_q8_, maximum_q8_;
    Index minimum_ = 0, maximum_ = 0;
    requirements::Unsubscribe changed_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsAppealBetween
public:
    // XP2 declaration 0x2545160
    PlotIsAppealBetween();
    // XP2 declaration 0x238e400
    // XP2 declaration 0x238e460
    virtual ~PlotIsAppealBetween();  // virtual slot 0
    // XP2 declaration 0x238e480
    static const char * GetTypeName();
    // XP2 declaration 0x238e490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};
} // namespace c6::appeal

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bd34e0
// DWARF Rules_Appeal.cpp:47; GameCore::Rules::Appeal::Get()
GameCore::Rules::Appeal::Instance & GameCore::Rules::Appeal::Get();
#endif // XP2 scaffold: outside stock declarations

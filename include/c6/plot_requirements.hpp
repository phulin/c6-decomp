#pragma once

#include "c6/appeal.hpp"

#include <span>

namespace c6 { struct TagRepository; }
namespace c6::modifiers { class RequirementSystem; }
namespace c6::terrain { struct Builder; }

namespace c6::requirements {

struct PlotArguments {
    std::int32_t min_range_q8 = 256, max_range_q8 = 256;
    std::int32_t terrain = -1, feature = -1;
    std::uint32_t terrain_class = 0;
    std::string tag{};
};

struct PlotConditions {
    terrain::Builder& terrain;
    appeal::PlotQueries subject;
    std::span<const std::uint32_t> terrain_classes{};
    const TagRepository* tags = nullptr;
    std::function<PlotArguments(const Parameters&)> arguments{};
    Signal<const Map::Plot*, std::int32_t> placed{}, removed{};

    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
};

class PlotLeaf : public appeal::PlotRequirement {
public:
    explicit PlotLeaf(PlotConditions& data) : PlotRequirement(data.subject), data_(data) {}
    ~PlotLeaf() override;
protected:
    using Plot = Map::Plot;
    using Int = std::int32_t;
    using Hash = std::uint32_t;
    PlotConditions& data_;
    PlotArguments Arguments(const Parameters&) const;
    const plot_yield::Plot& Tile(const Plot&) const;
    const plot_yield::Definitions& Definitions() const;
    bool Shallow(const Plot&) const;
    bool MutableFeature(Int feature) const;
    State AdjacentState(bool) const;
    void WatchFeature(Signal<const Plot*, Int>::Callback callback);
    Unsubscribe placed_{}, removed_{};
};

class AdjacentPlotRequirement : public PlotLeaf {
public:
    using PlotLeaf::PlotLeaf;
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    virtual bool AdjacentPlotRequirement_OnInitialize(const Parameters&);
    State TestPlot(const Plot*) override;
    virtual State TestAdjacentPlot(const Plot* center, const Plot* neighbor) = 0;
private:
    std::uint8_t minimum_ = 1, maximum_ = 1;
};

struct PlotAdjacentFeatureTypeMatches final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    void OnFeaturePlacedOrRemoved(Int feature);
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
private:
    Int feature_ = -1;
    bool mutable_ = true;
};

struct PlotAdjacentToCoast final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
};

struct PlotAdjacentToLake final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
};

struct PlotAdjacentToMountain final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
};

struct PlotAdjacentToNaturalWonder final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
};

struct PlotAdjacentToRiver final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotFeatureTagMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    void OnFeaturePlacedOrRemoved();
    State TestPlot(const Plot* plot) override;
private:
    std::string tag_;
};

struct PlotFeatureTypeMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    void OnFeaturePlacedOrRemoved(Int feature);
    State TestPlot(const Plot* plot) override;
private:
    Int feature_ = -1;
    bool mutable_ = true;
};

struct PlotIsCoast final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotIsCoastalLand final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotIsFreshWater final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotIsHills final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotIsLake final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotIsOwnerCapitalContinent final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotTerrainClassMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    Hash hash_ = 0;
};

struct PlotTerrainTypeMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    Int terrain_ = -1;
};

struct PlotHasAnyFeature final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    void OnFeatureChanged(const Plot* plot, Int);
    State TestPlot(const Plot* plot) override;
};

struct PlotIsImpassable final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

struct PlotIsMountain final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;
};

} // namespace c6::requirements

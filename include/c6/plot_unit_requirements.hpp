#pragma once

#include "c6/plot_requirements.hpp"

namespace c6::requirements {

using PlotUnit = initialization::StartingUnit;

class PlotPairRequirement : public SimpleRequirement {
public:
    explicit PlotPairRequirement(PlotConditions& data) : data_(data) {}
protected:
    using Int = std::int32_t;
    PlotConditions& data_;
    PlotSubscriptions events_{};
    Int minimum_ = 1, maximum_ = 1;
    void Range(const Parameters&);
    bool InRange(PlotCoord, PlotCoord) const;
    bool BothFixed() const;
};

struct PlotAdjacentToOwner final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
};

struct PlotAdjacentToOwnerAtWar final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
    void OnWarDeclared(Int first, Int second);
    void OnPeaceDeclared(Int first, Int second);
};

struct PlotAdjacentFriendlyTerritory final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters&) override;
    State TestAdjacentPlot(const Plot*, const Plot*) override;
    void OnPlotAnnexed(const Plot*);
};

struct PlotUnitCityHasAnyDistrict final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    State TestPlot(const Plot*) override;
    void OnUnitMoved(const PlotUnit&);
    void OnDistrictUpdated(const DistrictWork*);
private:
    bool functioning_ = true;
};

struct PlotUnitCityHasDistrictSameOwner final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnDistrictUpdated(const DistrictWork*);
private:
    Int district_ = -1;
    bool exact_ = false, functioning_ = true;
};

struct PlotUnitEmbarked final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnUnitMoved();
};

} // namespace c6::requirements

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
    const PlotUnit* CascadeUnit() const;
    Int CascadePlayer() const;
    const Map::Plot* ContextUnitPlot() const;
    void MovedInRange(PlotCoord from, PlotCoord to, bool include_center);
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

struct PlotAdjacentFriendlyUnitTagMatches final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool IsFriendlyUnit(Int observer, Int owner) const;
    void OnUnitMoved(const PlotUnit&, PlotCoord from, PlotCoord to);
private:
    bool Tagged(const PlotUnit&) const;
    std::vector<bool> types_{};
    bool center_ = true;
};

struct PlotAdjacentFriendlyUnitTypeMatches final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool TestUnit(Int observer, const PlotUnit&) const;
    bool IsFriendlyUnit(Int observer, Int owner) const;
    void OnUnitMoved(const PlotUnit&, PlotCoord from, PlotCoord to);
private:
    Int type_ = -1;
    bool center_ = false;
};

struct PlotAdjacentUnitTypeMatches final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    Int type_ = -1;
};

struct PlotUnitTypeMatches final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    Int type_ = -1, layer_ = 0;
};

struct PlotNearbyFriendlyUnitTagMatches final : PlotPairRequirement {
    using PlotPairRequirement::PlotPairRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    std::string tag_{};
    bool matched_ = false;
};

struct PlotUnitFlanked final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnUnitMoved();
};

} // namespace c6::requirements

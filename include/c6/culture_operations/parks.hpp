#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/plot_unit.hpp"

namespace c6::harvest { struct World; }
namespace c6::culture_operations {
struct NationalParks;
NationalParks* ResolveParks(harvest::World&);
}

namespace c6::requirements {

class UnitPlotHasNationalPark final : public PlotPairRequirement {
public:
    explicit UnitPlotHasNationalPark(PlotConditions&);
    ~UnitPlotHasNationalPark() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnNationalParkBuiltOrDestroyed(Int, PlotCoord);
    void OnUnitMoved(const PlotUnit&, PlotCoord from, PlotCoord to);
    void VisitParkPlot(const PlotUnit&, const Map::Plot& center, const Map::Plot&, bool& found) const;
private:
    bool same_owner_ = false;

public:
    // XP2 declaration 0x23f4530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f48a0
    void Destruct();
};

} // namespace c6::requirements

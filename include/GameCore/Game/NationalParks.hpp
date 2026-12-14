#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/PlotUnit.hpp"

namespace Simulation::Harvest { struct World; }
namespace GameCore::Game { struct NationalParks; }

namespace Simulation::CultureOperations {
GameCore::Game::NationalParks* ResolveParks(Harvest::World&);
}

namespace GameEffects::Requirements {

class UnitPlotHasNationalPark final : public Simulation::Requirements::PlotPairRequirement {
public:
    explicit UnitPlotHasNationalPark(Simulation::Requirements::PlotConditions&);
    ~UnitPlotHasNationalPark() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnNationalParkBuiltOrDestroyed(Int, Simulation::PlotCoord);
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&, Simulation::PlotCoord from, Simulation::PlotCoord to);
    void VisitParkPlot(const Simulation::Requirements::PlotUnit&, const GameCore::Map::IInstance::Plot& center, const GameCore::Map::IInstance::Plot&, bool& found) const;
private:
    bool same_owner_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

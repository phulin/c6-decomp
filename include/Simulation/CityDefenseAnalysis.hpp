#pragma once

#include "GameCore/City/Commands/RangeAttack.hpp"

namespace Simulation::AICities {

const GameCore::AI::CityKnowledge* KnownCity(const GameCore::AI::GameModifierAnalysis&);
GameCore::FixedPoint ObservedCityValue(const GameCore::AI::GameModifierAnalysis&,
                                      const GameCore::AI::CityKnowledge&);

// The district borrows the defense inputs for one valuation only.
struct CityDefenseAnalysis {
private:
    CityDefenses defenses;
    std::vector<std::optional<int>> hitPoints;
    std::vector<int> walls;
    std::optional<CityRangeAttack::DistrictStrength> strength;

public:
    explicit CityDefenseAnalysis(const GameCore::City::Instance&);
    CityDefenseAnalysis(const CityDefenseAnalysis&) = delete;
    CityDefenseAnalysis& operator=(const CityDefenseAnalysis&) = delete;
    std::optional<CityRangeAttack::District> center;
    [[nodiscard]] std::optional<int> DefenseStrength(bool ignoreGarrison) const;
};

} // namespace Simulation::AICities

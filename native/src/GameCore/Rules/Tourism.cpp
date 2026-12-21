#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/FixedPoint.hpp"
#include "FixedPointT.inl"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Rules {

static constexpr int iThreeDieSixProb[] = {
    0, 0, 0, 1, 3, 6, 10, 15, 21, 25, 27, 27, 25, 21, 15, 10, 6, 3, 1
};

// Linux XP2 RVA 0x2bf28a0
int Tourism::GetTourismBombValueBuilding(BuildingTypes type) {
    const auto* building = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(type));
    if (!building) return 0;
    const auto* row = Definitions::GetBuilding_TourismBomb_XP2Definitions().Find(building->GetTypeHash());
    return row ? row->GetTourismBombValue() : 0;
}

// Linux XP2 RVA 0x2bf2900
int Tourism::GetTourismBombValueWonders() {
    return Context::Globals::GetParameters()->TOURISM_BOMB_WONDER_ADDITIONAL();
}

// Linux XP2 RVA 0x2bf3670
int Tourism::CalculateTourismBonusYield(int tourism, int modifier) {
    return static_cast<int>(static_cast<uint>(tourism) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2bf3a30
int Tourism::ComputeDieRollModifier(const Unit::Instance* band, const PlotCoord& location) {
    if (!band->GetPlot()) return 0;
    Context::Globals::GetPlayer(band->GetOwner());
    return CalculateLevel(band, location) - 1;
}

// Linux XP2 RVA 0x2bf3a70
int Tourism::GetNumRollsForResult(int low, int high) {
    int sum = 0;
    for (int roll = low; roll <= high; ++roll) sum += iThreeDieSixProb[roll];
    return sum;
}

} // namespace GameCore::Rules

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bf37a0
eastl::vector<int> Tourism::GetResultsArray(const Unit::Instance* band, const PlotCoord& location) {
    const auto& results = Definitions::GetUnit_RockbandResult_XP2Definitions();
    eastl::vector<int> weights;
    weights.resize(results.GetCount(), 0);
    int previous = 19;
    for (auto it = results.begin(), end = results.end(); it != end; ++it) {
        const int modifier = ComputeDieRollModifier(band, location);
        int threshold = static_cast<int>(static_cast<uint>((*it)->GetBaseProbability()) - modifier);
        previous -= 1;
        const int high = previous;
        if (threshold > high) threshold = high;
        const int minimum = static_cast<int>(results.GetCount() + 2 - (*it)->GetCollectionIndex());
        if (threshold < minimum) threshold = minimum;
        previous = threshold;
        weights[(*it)->GetCollectionIndex()] = GetNumRollsForResult(previous, high);
    }
    return weights;
}

// Linux XP2 RVA 0x2bf38d0
int Tourism::GetProbabilityUnitDies(const Unit::Instance* band, const PlotCoord& location) {
    auto weights = GetResultsArray(band, location);
    const auto& results = Definitions::GetUnit_RockbandResult_XP2Definitions();
    FixedPoint survival(0);
    const int count = static_cast<int>(weights.size());
    for (int i = 0; i < count; ++i)
        if (!results.Find(static_cast<uint>(i))->IsDies()) survival += FixedPoint(weights[i]);
    survival = FixedPoint(100) - (survival / FixedPoint(216)) * FixedPoint(100);
    return survival.AsInt();
}

} // namespace GameCore::Rules

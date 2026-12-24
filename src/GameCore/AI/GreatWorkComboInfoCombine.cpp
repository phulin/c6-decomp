#include "FixedPointT.inl"
#include "GameCore/AI/GreatWorkComboInfo.hpp"
#include "Types/Vector.inl"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20542d0
GreatWorkComboInfo::GreatWorkComboInfo()
    : Index(-1), Building(-1), OriginalSlot(-1), ThemedByCreator(true), ThemedByEra(true),
      DuplicateCreators(0), DuplicateEras(0), BaseYieldScore(0), BaseTourismScore(0),
      WorkingScore(0), AssignedScore(0), GoalBuilding(-1) {}

// Linux XP2 RVA 0x2054730
bool GreatWorkComboInfo::CanCombine(const GreatWorkComboInfo& other) const {
    if (GreatWorkListIndices.size() == 0 || other.GreatWorkListIndices.size() == 0)
        return true;

    if (std::find(Creators.begin(), Creators.end(), GreatPersonIndividualTypes(-1)) == Creators.end() &&
        std::find(other.Creators.begin(), other.Creators.end(), GreatPersonIndividualTypes(-1)) == other.Creators.end())
        return true;

    if (std::find(Eras.begin(), Eras.end(), EraTypes(-1)) == Eras.end() &&
        std::find(other.Eras.begin(), other.Eras.end(), EraTypes(-1)) == other.Eras.end())
        return true;

    return ObjectTypes[0] == other.ObjectTypes[0];
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.parts/GreatWorkComboInfo.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/GreatWorkComboInfoCombine.cpp.h"

#include <algorithm>

namespace GameCore::AI {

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

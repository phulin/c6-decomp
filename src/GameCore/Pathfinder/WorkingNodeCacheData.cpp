#include "GameCore/Pathfinder/WorkingNodeCacheData.hpp"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x294a940
unsigned int WorkingNodeCacheData::GetNumFriendlyUnitsOfType() const {
    return uiNumFriendlyUnitsOfType;
}

// Linux XP2 RVA 0x294ad40
void WorkingNodeCacheData::SetNumFriendlyUnitsOfType(unsigned int uiCount) {
    uiNumFriendlyUnitsOfType = static_cast<FriendlyUnitsOfTypeType>(uiCount);
}

} // namespace GameCore::Pathfinder

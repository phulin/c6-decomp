#pragma once
#include "GameCore/Pathfinder/WorkingNodeCacheData.hpp"
namespace GameCore::Pathfinder {
inline unsigned int WorkingNodeCacheData::GetNumFriendlyUnitsOfType() const {
    return uiNumFriendlyUnitsOfType;
}
}
namespace GameCore::Pathfinder {
inline void WorkingNodeCacheData::SetNumFriendlyUnitsOfType(unsigned int uiCount) {
    uiNumFriendlyUnitsOfType = static_cast<FriendlyUnitsOfTypeType>(uiCount);
}
}

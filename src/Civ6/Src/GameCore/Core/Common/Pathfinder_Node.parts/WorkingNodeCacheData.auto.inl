#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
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

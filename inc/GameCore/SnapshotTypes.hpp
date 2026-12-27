#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class SnapshotTypes : int { SNAPSHOTREASON_NONE = -1, SNAPSHOTREASON_HOTJOIN = 0, SNAPSHOTREASON_RESYNC = 1, SNAPSHOTREASON_LOADGAME = 2, };

} // namespace GameCore

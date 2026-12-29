#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Player::Visibility {

struct PlayerTypeCount {
    GameCore::PlayerTypes ePlayer;
    uint uCount;
};

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility { struct PlayerTypeCount; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Map::Player::Visibility {

using SharedVisibilityPlayerCount = ::Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility {

using SharedVisibilityPlayerList = ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility {

using RevealedStateArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility {

enum VisibilityGroup { EXPLICIT = 0, COMBINED = 1, GROUP_COUNT = 2, };

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility {

enum VisibilityChangeResult { VISIBILITY_CHANGE_NONE = 0, VISIBILITY_CHANGE_TO_INVISIBLE = 1, VISIBILITY_CHANGE_TO_VISIBLE = 2, };

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility {

enum VisibilityMask { VISIBILITY_MASK_PLOT = 1, VISIBILITY_MASK_FEATURES = 2, VISIBILITY_MASK_RESOURCES = 4, VISIBILITY_MASK_IMPROVEMENTS = 8, VISIBILITY_MASK_DISTRICTS = 16, VISIBILITY_MASK_BUILDINGS = 32, VISIBILITY_MASK_CITIES = 64, VISIBILITY_MASK_UNITS = 128, VISIBILITY_MASK_ALL = 255, };

} // namespace GameCore::Map::Player::Visibility

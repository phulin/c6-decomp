#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Profile::Parameters {

enum class ParameterTypes : uint { PROFILE_POINTS_ENABLED = static_cast<uint>(-485542114), PROFILE_POINT_LOGGING_DEPTH = static_cast<uint>(-2041274266), MESSAGE = 1980182938, ID = static_cast<uint>(-299066171), TIMER = 1652286293, NESTING = static_cast<uint>(-337143709), TURN = static_cast<uint>(-381024500), DATA0 = 319291831, DATA1 = 1678717217, };

} // namespace GameCore::Profile::Parameters

namespace GameCore::Profile::PointIDs {

enum class PointIDValues : uint { GAME_PROCESSOR_UPDATE = 597319428, GAME_PROCESSOR_BEGIN_TURN = static_cast<uint>(-522014686), PLAYER_PROCESSOR_UPDATE = 1982235864, };

} // namespace GameCore::Profile::PointIDs

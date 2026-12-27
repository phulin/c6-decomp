#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Session::MemberTypes {

enum class Type : int { INVALID = -1, AI_VS_AI = 0, AI_VS_HUMAN = 1, HUMAN_VS_HUMAN = 2, };

} // namespace GameCore::Diplomacy::Session::MemberTypes

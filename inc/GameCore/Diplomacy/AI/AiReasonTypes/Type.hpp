#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::AI::AiReasonTypes {

enum class Type : uint { OPPORTUNITY = 0, MODIFIER = 1, WAR_ANY = 2, MODIFIER_KUDO = 3, MODIFIER_WARNING = 4, NO_REASON = static_cast<uint>(-1), };

} // namespace GameCore::Diplomacy::AI::AiReasonTypes

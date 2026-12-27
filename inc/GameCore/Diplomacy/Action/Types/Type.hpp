#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Action::Types {

enum class Type : uint { MAKE_DEAL = static_cast<uint>(-2065048438), MAKE_PROMISE = 2052853792, DENOUNCE = static_cast<uint>(-1778523048), SET_WAR_STATE = 1140857447, SET_DELEGATION = static_cast<uint>(-1064487821), SET_EMBASSY = static_cast<uint>(-407189263), SET_OPEN_BORDERS = static_cast<uint>(-1258728403), DECLARE_FRIEND = static_cast<uint>(-1061902145), ALLY = static_cast<uint>(-890731962), STATEMENT_RESULT = 1858814240, RENEW_ALLIANCE = 256275071, NO_DIPLOMACY_ACTION_TYPE = static_cast<uint>(-1), };

} // namespace GameCore::Diplomacy::Action::Types

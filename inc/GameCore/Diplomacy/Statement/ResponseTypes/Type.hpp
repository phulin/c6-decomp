#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Statement::ResponseTypes {

enum class Type : uint { NONE = 0, INITIAL = 2124225610, ACKNOWLEDGE = static_cast<uint>(-889253693), POSITIVE = 1932720086, NEGATIVE = 373588173, REJECTED_PERMANENT = static_cast<uint>(-1884027395), RESPONSE_IGNORE = 895251213, };

} // namespace GameCore::Diplomacy::Statement::ResponseTypes

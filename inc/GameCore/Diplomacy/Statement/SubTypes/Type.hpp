#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Statement::SubTypes {

enum class Type : uint { NONE = static_cast<uint>(-1225125244), POSITIVE = 1932720086, NEGATIVE = 373588173, AI_ACCEPT_DEAL = static_cast<uint>(-1735766092), AI_REFUSE_DEAL = 1842225918, HUMAN_ACCEPT_DEAL = static_cast<uint>(-1039206401), HUMAN_REFUSE_DEAL = 927636149, };

} // namespace GameCore::Diplomacy::Statement::SubTypes

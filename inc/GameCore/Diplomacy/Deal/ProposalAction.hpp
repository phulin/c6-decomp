#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Deal {

enum class ProposalAction : uint { NONE = 0, ACCEPTED = 1, REJECTED = 2, ADJUSTED = 3, PROPOSED = 4, DEMANDED = 5, EQUALIZE = 6, INSPECT = 7, CLOSED = 8, PENDING = 9, EQUALIZE_FAILED = 10, GIFTED = 11, REJECTED_PERMANENT = 12, };

} // namespace GameCore::Diplomacy::Deal

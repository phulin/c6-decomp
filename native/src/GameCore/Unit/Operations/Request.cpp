#include "GameCore/Unit/Operations/Request.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213c5b0
Request::Request(GameCore::UnitOperationTypes eOperation)
    : Operation(eOperation), bAppend(false), bFromUser(false) {}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213cad0
Request::Request()
    : Operation(), bAppend(false), bFromUser(false) {}

} // namespace GameCore::Unit::Operations

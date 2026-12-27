#pragma once
#include "GameCore/Unit/Operations/Request.hpp"
namespace GameCore::Unit::Operations {
inline Request::Request(GameCore::UnitOperationTypes eOperation)
    : Operation(eOperation), bAppend(false), bFromUser(false) {}
}
namespace GameCore::Unit::Operations {
inline Request::Request()
    : Operation(), bAppend(false), bFromUser(false) {}
}

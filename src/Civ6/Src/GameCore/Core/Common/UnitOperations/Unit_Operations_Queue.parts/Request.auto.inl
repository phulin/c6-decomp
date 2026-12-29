#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
namespace GameCore::Unit::Operations {
inline Request::Request(GameCore::UnitOperationTypes eOperation)
    : Operation(eOperation), bAppend(false), bFromUser(false) {}
}
namespace GameCore::Unit::Operations {
inline Request::Request()
    : Operation(), bAppend(false), bFromUser(false) {}
}

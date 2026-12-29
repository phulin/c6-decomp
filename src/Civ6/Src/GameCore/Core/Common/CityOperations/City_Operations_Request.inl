#pragma once

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
namespace GameCore::City::Operations {
inline Operation::Operation() : eOperation(CityOperationTypes::NO_CITY_OPERATION), eDirective(~0u), iFlags(0) {}
}

namespace GameCore::City::Operations {
inline Request::Request()
    : Operation(),
      eInsertMode(APPEND),
      iQueueDestinationLocation(-1),
      iQueueSourceLocation(-1),
      bFromUser(false) {}
}

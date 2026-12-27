#pragma once
#include "GameCore/City/Operations/Request.hpp"
namespace GameCore::City::Operations {
inline Request::Request()
    : Operation(),
      eInsertMode(APPEND),
      iQueueDestinationLocation(-1),
      iQueueSourceLocation(-1),
      bFromUser(false) {}
}

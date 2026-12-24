#include "GameCore/City/Operations/Request.hpp"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe4a50
Request::Request()
    : Operation(),
      eInsertMode(APPEND),
      iQueueDestinationLocation(-1),
      iQueueSourceLocation(-1),
      bFromUser(false) {}

} // namespace GameCore::City::Operations

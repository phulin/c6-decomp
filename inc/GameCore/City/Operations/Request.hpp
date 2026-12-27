#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/CityOperationTypes.hpp"

namespace GameCore::City::Operations {

struct Request : public GameCore::City::Operations::Operation {
    enum InsertMode { USE_REQUEST = 0, EXCLUSIVE = 1, PREPEND = 2, APPEND = 3, INSERT_AT = 4, POP_FRONT = 5, POP_BACK = 6, REMOVE_AT = 7, CLEAR = 8, SWAP = 9, MOVE_TO = 10, REPLACE_AT = 11, };
    GameCore::City::Operations::Request::InsertMode eInsertMode;
    int iQueueDestinationLocation;
    int iQueueSourceLocation;
    bool bFromUser;
    // XP2 declaration 0x1fe4a50
    Request();
    Request(GameCore::CityOperationTypes);
    AutoVariableString toString() const;
};

} // namespace GameCore::City::Operations

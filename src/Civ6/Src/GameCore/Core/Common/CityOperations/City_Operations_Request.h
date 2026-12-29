#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Operations {

struct Operation {
    GameCore::CityOperationTypes eOperation;
    uint eDirective;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x1fe6f30
    Operation();
    Operation(GameCore::CityOperationTypes);
    // XP2 declaration 0x2824260
    AutoVariableString toString() const;
};

} // namespace GameCore::City::Operations

class AutoVariableString;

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

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/AI/Operation/OperationDefList.hpp"

namespace GameCore::AI::Operation {

class OperationsListReader {
public:
    // XP2 declaration 0x21693b0
    static const char * GetBaseListQuery();
    // XP2 declaration 0x2169380
    static const char * GetListSizeQuery();
    // XP2 declaration 0x21693c0
    static const char * GetValueQuery();
    // XP2 declaration 0x21693d0
    static void Apply(::Database::IDatabaseQuery1 * query, GameCore::AI::Operation::OperationDefList & curList);
};

} // namespace GameCore::AI::Operation

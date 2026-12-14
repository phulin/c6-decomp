#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Operation {

class OperationsListReader {
public:
    // XP2 declaration 0x2169380
    static const char * GetListSizeQuery();
    // XP2 declaration 0x21693b0
    static const char * GetBaseListQuery();
    // XP2 declaration 0x21693c0
    static const char * GetValueQuery();
    // XP2 declaration 0x21693d0
    static void Apply(Database::IDatabaseQuery1 * query, GameCore::AI::Operation::OperationDefList & curList);
};

} // namespace xp2::GameCore::AI::Operation

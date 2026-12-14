#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::Operation {

class OperationsListReader {
public:
    static const char * GetListSizeQuery();
    static const char * GetBaseListQuery();
    static const char * GetValueQuery();
    static void Apply(Database::IDatabaseQuery1 * query, GameCore::AI::Operation::OperationDefList & curList);
};

} // namespace GameCore::AI::Operation

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AiOperationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21e8c30
    static GameCore::Definition::AiOperationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

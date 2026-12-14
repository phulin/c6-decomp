#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MomentDataTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203070
    static GameCore::Definition::MomentDataType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

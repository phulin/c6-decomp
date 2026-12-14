#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MomentDataTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203070
    static GameCore::Definition::MomentDataType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203160
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203170
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

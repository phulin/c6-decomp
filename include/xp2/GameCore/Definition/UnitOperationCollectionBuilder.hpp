#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitOperationCollectionBuilder {
public:
    // XP2 declaration 0x221d410
    static GameCore::Definition::UnitOperation * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d810
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

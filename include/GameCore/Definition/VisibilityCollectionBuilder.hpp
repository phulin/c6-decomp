#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class VisibilityCollectionBuilder {
public:
    // XP2 declaration 0x221f010
    static GameCore::Definition::Visibility * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

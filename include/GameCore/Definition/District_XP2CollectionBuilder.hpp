#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class District_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f5c20
    static GameCore::Definition::District_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

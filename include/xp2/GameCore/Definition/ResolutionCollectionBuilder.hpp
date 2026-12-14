#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ResolutionCollectionBuilder {
public:
    // XP2 declaration 0x2214d40
    static GameCore::Definition::Resolution * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215010
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

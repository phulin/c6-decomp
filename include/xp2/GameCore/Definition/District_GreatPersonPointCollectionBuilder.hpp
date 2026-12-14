#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class District_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21f5970
    static GameCore::Definition::District_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5a40
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

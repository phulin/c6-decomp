#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ObsoletePolicyCollectionBuilder {
public:
    // XP2 declaration 0x2204f60
    static GameCore::Definition::ObsoletePolicy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205060
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205070
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

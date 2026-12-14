#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ObsoletePolicyCollectionBuilder {
public:
    // XP2 declaration 0x2204f60
    static GameCore::Definition::ObsoletePolicy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

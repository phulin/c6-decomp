#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BoostCollectionBuilder {
public:
    // XP2 declaration 0x21ebb60
    static GameCore::Definition::Boost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

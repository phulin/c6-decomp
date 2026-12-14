#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BoostHandlerCollectionBuilder {
public:
    // XP2 declaration 0x21ec330
    static GameCore::Definition::BoostHandler * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

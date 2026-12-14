#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BoostHandlerCollectionBuilder {
public:
    // XP2 declaration 0x21ec330
    static GameCore::Definition::BoostHandler * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec550
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

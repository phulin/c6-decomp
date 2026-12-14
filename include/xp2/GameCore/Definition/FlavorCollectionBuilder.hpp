#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class FlavorCollectionBuilder {
public:
    // XP2 declaration 0x21f99b0
    static GameCore::Definition::Flavor * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9a40
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

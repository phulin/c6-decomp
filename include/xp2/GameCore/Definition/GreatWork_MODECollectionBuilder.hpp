#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_MODECollectionBuilder {
public:
    // XP2 declaration 0x21fe040
    static GameCore::Definition::GreatWork_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe100
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe110
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

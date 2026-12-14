#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class HappinessCollectionBuilder {
public:
    // XP2 declaration 0x21fe410
    static GameCore::Definition::Happiness * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe670
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

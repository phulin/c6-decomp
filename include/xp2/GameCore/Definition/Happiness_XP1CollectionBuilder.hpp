#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Happiness_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21fe6c0
    static GameCore::Definition::Happiness_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe760
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe770
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

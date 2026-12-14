#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class HeroClassProgressionCollectionBuilder {
public:
    // XP2 declaration 0x21fec90
    static GameCore::Definition::HeroClassProgression * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fee60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fee70
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class HeroClassProgressionCollectionBuilder {
public:
    // XP2 declaration 0x21fec90
    static GameCore::Definition::HeroClassProgression * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

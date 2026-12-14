#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class HeroClassProgressionCollectionBuilder {
public:
    static GameCore::Definition::HeroClassProgression * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

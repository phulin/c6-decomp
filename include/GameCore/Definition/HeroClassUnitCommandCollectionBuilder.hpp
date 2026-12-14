#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class HeroClassUnitCommandCollectionBuilder {
public:
    static GameCore::Definition::HeroClassUnitCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

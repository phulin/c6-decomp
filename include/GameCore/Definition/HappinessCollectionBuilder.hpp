#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class HappinessCollectionBuilder {
public:
    static GameCore::Definition::Happiness * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

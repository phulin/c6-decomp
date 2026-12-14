#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GreatWork_ImprovementTypeCollectionBuilder {
public:
    static GameCore::Definition::GreatWork_ImprovementType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

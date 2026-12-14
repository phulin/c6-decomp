#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class ExcludedGreatPersonClassCollectionBuilder {
public:
    static GameCore::Definition::ExcludedGreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

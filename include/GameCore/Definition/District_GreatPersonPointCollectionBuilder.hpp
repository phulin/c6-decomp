#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class District_GreatPersonPointCollectionBuilder {
public:
    static GameCore::Definition::District_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitOperationCollectionBuilder {
public:
    static UnitOperation* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

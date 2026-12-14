#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Feature_RemoveCollectionBuilder {
public:
    static GameCore::Definition::Feature_Remove * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

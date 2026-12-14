#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class TechnologyPrereqCollectionBuilder {
public:
    static TechnologyPrereq* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

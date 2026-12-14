#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Building_XP2CollectionBuilder {
public:
    static Building_XP2* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

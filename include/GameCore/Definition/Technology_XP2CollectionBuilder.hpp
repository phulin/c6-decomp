#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Technology_XP2CollectionBuilder {
public:
    static Technology_XP2* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

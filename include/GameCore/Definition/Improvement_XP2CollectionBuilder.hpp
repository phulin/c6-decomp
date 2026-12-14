#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_XP2CollectionBuilder {
public:
    static Improvement_XP2* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class FavoredReligionCollectionBuilder {
public:
    // XP2 declaration 0x21f8820
    static GameCore::Definition::FavoredReligion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ReligionCollectionBuilder {
public:
    // XP2 declaration 0x220a110
    static GameCore::Definition::Religion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

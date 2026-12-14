#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AppealHousingChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e9310
    static GameCore::Definition::AppealHousingChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

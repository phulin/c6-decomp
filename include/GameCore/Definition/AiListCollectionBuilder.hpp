#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AiListCollectionBuilder {
public:
    // XP2 declaration 0x21e8a10
    static GameCore::Definition::AiList * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

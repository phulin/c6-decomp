#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class AiListCollectionBuilder {
public:
    // XP2 declaration 0x21e8a10
    static GameCore::Definition::AiList * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8bc0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

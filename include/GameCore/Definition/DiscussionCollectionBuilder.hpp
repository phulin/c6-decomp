#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiscussionCollectionBuilder {
public:
    // XP2 declaration 0x21f46f0
    static GameCore::Definition::Discussion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

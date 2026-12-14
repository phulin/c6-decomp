#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Feature_RemoveCollectionBuilder {
public:
    // XP2 declaration 0x21f9470
    static GameCore::Definition::Feature_Remove * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9530
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9540
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

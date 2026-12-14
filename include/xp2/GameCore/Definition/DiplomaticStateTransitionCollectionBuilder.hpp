#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f38f0
    static GameCore::Definition::DiplomaticStateTransition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3bd0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

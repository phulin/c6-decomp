#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticAction_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f3120
    static GameCore::Definition::DiplomaticAction_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3290
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f32a0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

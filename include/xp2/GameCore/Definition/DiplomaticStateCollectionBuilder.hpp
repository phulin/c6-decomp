#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3480
    static GameCore::Definition::DiplomaticState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3580
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

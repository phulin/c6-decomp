#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3480
    static GameCore::Definition::DiplomaticState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticActionCollectionBuilder {
public:
    // XP2 declaration 0x21f2780
    static GameCore::Definition::DiplomaticAction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

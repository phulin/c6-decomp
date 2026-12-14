#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedVolcanoCollectionBuilder {
public:
    // XP2 declaration 0x2204580
    static GameCore::Definition::NamedVolcano * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

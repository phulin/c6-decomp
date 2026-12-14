#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NamedVolcanoCollectionBuilder {
public:
    // XP2 declaration 0x2204580
    static GameCore::Definition::NamedVolcano * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204630
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204640
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

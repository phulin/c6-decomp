#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21fc360
    static GameCore::Definition::GreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc580
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class CityNameCollectionBuilder {
public:
    // XP2 declaration 0x21eef60
    static GameCore::Definition::CityName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef130
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CityNameCollectionBuilder {
public:
    // XP2 declaration 0x21eef60
    static GameCore::Definition::CityName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

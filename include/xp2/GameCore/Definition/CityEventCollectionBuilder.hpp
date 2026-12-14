#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class CityEventCollectionBuilder {
public:
    // XP2 declaration 0x21eed80
    static GameCore::Definition::CityEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eee00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eee10
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

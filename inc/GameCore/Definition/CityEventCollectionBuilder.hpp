#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CityEvent; }

namespace GameCore::Definition {

class CityEventCollectionBuilder {
public:
    // XP2 declaration 0x21eed80
    static GameCore::Definition::CityEvent * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eee00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eee10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

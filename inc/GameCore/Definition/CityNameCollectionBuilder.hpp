#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CityName; }

namespace GameCore::Definition {

class CityNameCollectionBuilder {
public:
    // XP2 declaration 0x21eef60
    static GameCore::Definition::CityName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef130
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

namespace GameCore::Definition {

class BuildingCollectionBuilder {
public:
    // XP2 declaration 0x21ecd30
    static GameCore::Definition::Building * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed550
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitCommand; }

namespace GameCore::Definition {

class UnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x221cca0
    static GameCore::Definition::UnitCommand * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221cfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221cfd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

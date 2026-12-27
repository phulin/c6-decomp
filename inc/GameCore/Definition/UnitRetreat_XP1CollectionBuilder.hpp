#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitRetreat_XP1; }

namespace GameCore::Definition {

class UnitRetreat_XP1CollectionBuilder {
public:
    // XP2 declaration 0x221e110
    static GameCore::Definition::UnitRetreat_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e240
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_CitizenYieldChange; }

namespace GameCore::Definition {

class Building_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21edc00
    static GameCore::Definition::Building_CitizenYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edcc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edcd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

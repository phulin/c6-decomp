#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLeader; }

namespace GameCore::Definition {

class CivilizationLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21efe30
    static GameCore::Definition::CivilizationLeader * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efef0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eff00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_YieldChange; }

namespace GameCore::Definition {

class Resource_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2216760
    static GameCore::Definition::Resource_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216830
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

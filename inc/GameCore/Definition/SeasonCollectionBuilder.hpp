#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Season; }

namespace GameCore::Definition {

class SeasonCollectionBuilder {
public:
    // XP2 declaration 0x2217690
    static GameCore::Definition::Season * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217740
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

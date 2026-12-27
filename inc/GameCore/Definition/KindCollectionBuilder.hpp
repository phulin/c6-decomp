#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Kind; }

namespace GameCore::Definition {

class KindCollectionBuilder {
public:
    // XP2 declaration 0x2201290
    static GameCore::Definition::Kind * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201330
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201340
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

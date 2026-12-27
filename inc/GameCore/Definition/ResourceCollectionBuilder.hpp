#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }

namespace GameCore::Definition {

class ResourceCollectionBuilder {
public:
    // XP2 declaration 0x22152e0
    static GameCore::Definition::Resource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215530
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

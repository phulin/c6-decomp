#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_SeaLuxury; }

namespace GameCore::Definition {

class Resource_SeaLuxuryCollectionBuilder {
public:
    // XP2 declaration 0x2215fa0
    static GameCore::Definition::Resource_SeaLuxury * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216240
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

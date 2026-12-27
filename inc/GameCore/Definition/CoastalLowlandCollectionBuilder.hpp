#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CoastalLowland; }

namespace GameCore::Definition {

class CoastalLowlandCollectionBuilder {
public:
    // XP2 declaration 0x21f0370
    static GameCore::Definition::CoastalLowland * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0480
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedSea; }

namespace GameCore::Definition {

class NamedSeaCollectionBuilder {
public:
    // XP2 declaration 0x2204330
    static GameCore::Definition::NamedSea * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22043e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22043f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

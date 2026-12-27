#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribeForce; }

namespace GameCore::Definition {

class BarbarianTribeForceCollectionBuilder {
public:
    // XP2 declaration 0x21ea050
    static GameCore::Definition::BarbarianTribeForce * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea160
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

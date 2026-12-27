#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkSlotType; }

namespace GameCore::Definition {

class GreatWorkSlotTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fdc80
    static GameCore::Definition::GreatWorkSlotType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdd00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdd10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernmentSlot; }

namespace GameCore::Definition {

class GovernmentSlotCollectionBuilder {
public:
    // XP2 declaration 0x21faf90
    static GameCore::Definition::GovernmentSlot * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb060
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

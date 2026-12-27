#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionModifier; }

namespace GameCore::Definition {

class GovernorPromotionModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fbd10
    static GameCore::Definition::GovernorPromotionModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbdc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

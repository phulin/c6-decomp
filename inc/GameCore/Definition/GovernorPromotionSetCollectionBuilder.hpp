#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionSet; }

namespace GameCore::Definition {

class GovernorPromotionSetCollectionBuilder {
public:
    // XP2 declaration 0x21fbf20
    static GameCore::Definition::GovernorPromotionSet * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbfd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionPrereq; }

namespace GameCore::Definition {

class GovernorPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21fbe20
    static GameCore::Definition::GovernorPromotionPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbed0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

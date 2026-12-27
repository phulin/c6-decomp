#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotion; }

namespace GameCore::Definition {

class GovernorPromotionCollectionBuilder {
public:
    // XP2 declaration 0x21fb9c0
    static GameCore::Definition::GovernorPromotion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbae0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbaf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

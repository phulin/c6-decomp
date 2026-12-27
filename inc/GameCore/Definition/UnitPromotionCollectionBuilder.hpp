#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotion; }

namespace GameCore::Definition {

class UnitPromotionCollectionBuilder {
public:
    // XP2 declaration 0x221daa0
    static GameCore::Definition::UnitPromotion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221dc20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221dc30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

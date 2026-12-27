#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernmentBonusName; }

namespace GameCore::Definition {

class GovernmentBonusNameCollectionBuilder {
public:
    // XP2 declaration 0x21fae90
    static GameCore::Definition::GovernmentBonusName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21faf10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21faf20
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

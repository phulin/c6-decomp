#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernmentTier; }

namespace GameCore::Definition {

class GovernmentTierCollectionBuilder {
public:
    // XP2 declaration 0x21fb0b0
    static GameCore::Definition::GovernmentTier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb160
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

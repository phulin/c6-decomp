#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AllianceEffect; }

namespace GameCore::Definition {

class AllianceEffectCollectionBuilder {
public:
    // XP2 declaration 0x21e9070
    static GameCore::Definition::AllianceEffect * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9170
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9180
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

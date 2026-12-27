#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Policy_GovernmentExclusive_XP2; }

namespace GameCore::Definition {

class Policy_GovernmentExclusive_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22058f0
    static GameCore::Definition::Policy_GovernmentExclusive_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22059d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22059e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

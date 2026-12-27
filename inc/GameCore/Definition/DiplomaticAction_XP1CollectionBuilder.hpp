#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction_XP1; }

namespace GameCore::Definition {

class DiplomaticAction_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f2e40
    static GameCore::Definition::DiplomaticAction_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2fa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2fb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

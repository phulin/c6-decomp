#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorReplace; }

namespace GameCore::Definition {

class GovernorReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21fc020
    static GameCore::Definition::GovernorReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc0c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc0d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

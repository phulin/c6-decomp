#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor; }

namespace GameCore::Definition {

class GovernorCollectionBuilder {
public:
    // XP2 declaration 0x21fb540
    static GameCore::Definition::Governor * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

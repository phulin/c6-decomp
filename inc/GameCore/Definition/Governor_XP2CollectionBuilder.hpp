#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor_XP2; }

namespace GameCore::Definition {

class Governor_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fc140
    static GameCore::Definition::Governor_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc1e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc1f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

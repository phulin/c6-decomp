#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Happiness; }

namespace GameCore::Definition {

class HappinessCollectionBuilder {
public:
    // XP2 declaration 0x21fe410
    static GameCore::Definition::Happiness * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe670
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

namespace GameCore::Definition {

class EraCollectionBuilder {
public:
    // XP2 declaration 0x21f7bf0
    static GameCore::Definition::Era * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7e90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

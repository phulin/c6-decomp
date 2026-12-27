#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MomentIllustration; }

namespace GameCore::Definition {

class MomentIllustrationCollectionBuilder {
public:
    // XP2 declaration 0x2203200
    static GameCore::Definition::MomentIllustration * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22032e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22032f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ResolutionEffect; }

namespace GameCore::Definition {

class ResolutionEffectCollectionBuilder {
public:
    // XP2 declaration 0x2215060
    static GameCore::Definition::ResolutionEffect * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215150
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

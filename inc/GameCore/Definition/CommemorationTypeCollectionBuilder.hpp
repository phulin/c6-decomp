#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CommemorationType; }

namespace GameCore::Definition {

class CommemorationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21f0810
    static GameCore::Definition::CommemorationType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0a40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

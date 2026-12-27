#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ResourceCorporation; }

namespace GameCore::Definition {

class ResourceCorporationCollectionBuilder {
public:
    // XP2 declaration 0x2215640
    static GameCore::Definition::ResourceCorporation * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215750
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

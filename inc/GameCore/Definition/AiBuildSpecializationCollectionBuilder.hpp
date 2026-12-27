#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiBuildSpecialization; }

namespace GameCore::Definition {

class AiBuildSpecializationCollectionBuilder {
public:
    // XP2 declaration 0x21e85b0
    static GameCore::Definition::AiBuildSpecialization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8740
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

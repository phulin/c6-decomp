#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaFirstExclusionsPropertyBuilder : public CollectionPropertyBuilder<AgendaFirstExclusionsPropertyBuilder, AgendaReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions);
};

} // namespace GameCore::Definition

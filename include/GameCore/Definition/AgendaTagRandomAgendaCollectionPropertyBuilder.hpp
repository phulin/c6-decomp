#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaTagRandomAgendaCollectionPropertyBuilder : public CollectionPropertyBuilder<AgendaTagRandomAgendaCollectionPropertyBuilder, AgendaReferenceCollection> {
public:
    // XP2 declaration 0x2282dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e10
    static void AssignProperty(GameCore::Definition::AgendaTag * agendaTag, GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
};

} // namespace GameCore::Definition

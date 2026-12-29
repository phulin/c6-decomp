#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
namespace GameCore::Definition {
inline const char * AgendaTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join AgendaTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void AgendaTraitCollectionPropertyBuilder::AssignProperty(Agenda * agenda, TraitReferenceCollection && traitCollection) {
    agenda->SetTraitCollection(std::move(traitCollection));
}
}

#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Agenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Agenda.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x21e7f80
void Agenda::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}





// Linux XP2 RVA 0x21e8000
void Agenda::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}









// Linux XP2 RVA 0x2278180
// Linux XP2 RVA 0x22781f0
Agenda::~Agenda() = default;









// Linux XP2 RVA 0x2915650
const TraitReferenceCollection & Agenda::GetTraitCollection() const {
    return m_TraitCollection;
}



} // namespace GameCore::Definition

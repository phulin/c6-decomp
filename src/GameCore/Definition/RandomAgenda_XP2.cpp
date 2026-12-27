#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomAgenda_XP2.cpp.h"











namespace GameCore::Definition {



// Linux XP2 RVA 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}





// Linux XP2 RVA 0x231d8f0
const char * RandomAgenda_XP2::GetTypeName() const {
    return m_AgendaType.c_str();
}





} // namespace GameCore::Definition

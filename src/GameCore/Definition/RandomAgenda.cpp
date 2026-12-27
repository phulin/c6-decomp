#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomAgenda.cpp.h"











namespace GameCore::Definition {







// Linux XP2 RVA 0x231d8b0
const char * RandomAgenda::GetTypeName() const {
    return m_AgendaType.c_str();
}





} // namespace GameCore::Definition

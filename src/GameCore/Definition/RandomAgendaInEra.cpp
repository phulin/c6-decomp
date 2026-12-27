#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomAgendaInEra.cpp.h"













namespace GameCore::Definition {











// Linux XP2 RVA 0x231d9d0
const char * RandomAgendaInEra::GetTypeName() const {
    return m_EraType.c_str();
}











} // namespace GameCore::Definition

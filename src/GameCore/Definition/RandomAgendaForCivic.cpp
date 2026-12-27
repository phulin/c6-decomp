#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomAgendaForCivic.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x22080b0
void RandomAgendaForCivic::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(civicType);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}









// Linux XP2 RVA 0x231d990
const char * RandomAgendaForCivic::GetTypeName() const {
    return m_CivicType.c_str();
}











} // namespace GameCore::Definition

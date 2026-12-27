#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Alliance.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Alliance.cpp.h"







namespace GameCore::Definition {



// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
    m_AllianceTypeHash = allianceType ? GameCore::Utilities::MakeHash(allianceType) : 0;
}















} // namespace GameCore::Definition

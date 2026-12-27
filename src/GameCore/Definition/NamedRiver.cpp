#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedRiver.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedRiver.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x22040a0
void NamedRiver::SetNamedRiverType(const char * namedRiverType) {
    if (namedRiverType) {
        m_NamedRiverType = namedRiverType;
        m_NamedRiverTypeHash = GameCore::Utilities::MakeHash(namedRiverType);
    } else {
        m_NamedRiverType.Empty();
        m_NamedRiverTypeHash = 0;
    }
}











} // namespace GameCore::Definition

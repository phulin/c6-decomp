#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedDesert.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedDesert.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x2203760
void NamedDesert::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
        m_NamedDesertTypeHash = GameCore::Utilities::MakeHash(namedDesertType);
    } else {
        m_NamedDesertType.Empty();
        m_NamedDesertTypeHash = 0;
    }
}











} // namespace GameCore::Definition

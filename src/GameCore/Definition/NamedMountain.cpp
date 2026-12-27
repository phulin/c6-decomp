#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedMountain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedMountain.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x2203c00
void NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
        m_NamedMountainTypeHash = GameCore::Utilities::MakeHash(namedMountainType);
    } else {
        m_NamedMountainType.Empty();
        m_NamedMountainTypeHash = 0;
    }
}











} // namespace GameCore::Definition

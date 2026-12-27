#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedOcean.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedOcean.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x2203e50
void NamedOcean::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
        m_NamedOceanTypeHash = GameCore::Utilities::MakeHash(namedOceanType);
    } else {
        m_NamedOceanType.Empty();
        m_NamedOceanTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231d210
const char * NamedOcean::GetTypeName() const {
    return m_NamedOceanType.c_str();
}







} // namespace GameCore::Definition

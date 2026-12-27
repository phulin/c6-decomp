#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedSea.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedSea.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x22042f0
void NamedSea::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
        m_NamedSeaTypeHash = GameCore::Utilities::MakeHash(namedSeaType);
    } else {
        m_NamedSeaType.Empty();
        m_NamedSeaTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231d2b0
const char * NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}







} // namespace GameCore::Definition

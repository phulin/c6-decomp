#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedVolcano.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedVolcano.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
        m_NamedVolcanoTypeHash = GameCore::Utilities::MakeHash(namedVolcanoType);
    } else {
        m_NamedVolcanoType.Empty();
        m_NamedVolcanoTypeHash = 0;
    }
}











} // namespace GameCore::Definition

#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/AgendaTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AgendaTag.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x231aa10
const char * AgendaTag::GetTypeName() const {
    return m_AgendaTagType.c_str();
}





} // namespace GameCore::Definition

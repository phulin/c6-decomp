#include "GameCore/Definition/BarbarianTribe.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe.cpp.h"































namespace GameCore::Definition {













// Linux XP2 RVA 0x21e9a90
void BarbarianTribe::SetRequiredResource(const char * requiredResource) {
    if (requiredResource) m_RequiredResource = requiredResource;
    else m_RequiredResource.Clear();
}







// Linux XP2 RVA 0x21e9b60
void BarbarianTribe::SetSupportTag(const char * supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.Clear();
}

// Linux XP2 RVA 0x21e9bd0
void BarbarianTribe::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}





// Linux XP2 RVA 0x231ad30
const char * BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}





















// Linux XP2 RVA 0x2278790
// Linux XP2 RVA 0x2278840
BarbarianTribe::~BarbarianTribe() = default;







} // namespace GameCore::Definition

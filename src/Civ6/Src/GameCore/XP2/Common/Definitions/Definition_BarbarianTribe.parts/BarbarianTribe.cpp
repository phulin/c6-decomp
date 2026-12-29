#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

// Linux XP2 RVA 0x231ad30
const char * BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}

// Linux XP2 RVA 0x2278790
// Linux XP2 RVA 0x2278840

} // namespace GameCore::Definition

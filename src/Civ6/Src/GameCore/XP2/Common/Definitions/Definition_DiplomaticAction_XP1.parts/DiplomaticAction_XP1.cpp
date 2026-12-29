#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticAction_XP1.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
}

// Linux XP2 RVA 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType) {
    if (requiresGoldenAgeCommemorationType) m_RequiresGoldenAgeCommemorationType = requiresGoldenAgeCommemorationType;
    else m_RequiresGoldenAgeCommemorationType.Clear();
}

// Linux XP2 RVA 0x231b830
const char * DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition

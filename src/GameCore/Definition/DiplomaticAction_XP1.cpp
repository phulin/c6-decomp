#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticAction_XP1.cpp.h"

















namespace GameCore::Definition {



// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
}

// Linux XP2 RVA 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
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

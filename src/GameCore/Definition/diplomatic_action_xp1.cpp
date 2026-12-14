#include "GameCore/Definition/diplomatic_action_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
}

// Linux XP2 RVA 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? c6::initialization::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char* requiresGoldenAgeCommemorationType) {
    if (requiresGoldenAgeCommemorationType) m_RequiresGoldenAgeCommemorationType = requiresGoldenAgeCommemorationType;
    else m_RequiresGoldenAgeCommemorationType.reset();
}

// Linux XP2 RVA 0x222c2c0
DiplomaticAction_XP1::DiplomaticAction_XP1() = default;

// Linux XP2 RVA 0x227a720
// Linux XP2 RVA 0x227a760
DiplomaticAction_XP1::~DiplomaticAction_XP1() = default;

// Linux XP2 RVA 0x231b800
void DiplomaticAction_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b830
const char* DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition

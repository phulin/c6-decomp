#include "GameCore/Definition/diplomatic_action.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206f030
const char* DiplomaticAction::GetDiplomaticActionType() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x21f23a0
void DiplomaticAction::SetCivilopediaKey(const char* civilopediaKey) {
    if (civilopediaKey) m_CivilopediaKey = civilopediaKey;
    else m_CivilopediaKey.reset();
}

// Linux XP2 RVA 0x21f2400
void DiplomaticAction::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f2460
void DiplomaticAction::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? c6::initialization::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f24a0
void DiplomaticAction::SetInitiatorObsoleteCivic(const char* initiatorObsoleteCivic) {
    if (initiatorObsoleteCivic) m_InitiatorObsoleteCivic = initiatorObsoleteCivic;
    else m_InitiatorObsoleteCivic.reset();
}

// Linux XP2 RVA 0x21f2500
void DiplomaticAction::SetInitiatorPrereqCivic(const char* initiatorPrereqCivic) {
    if (initiatorPrereqCivic) m_InitiatorPrereqCivic = initiatorPrereqCivic;
    else m_InitiatorPrereqCivic.reset();
}

// Linux XP2 RVA 0x21f2560
void DiplomaticAction::SetInitiatorPrereqTech(const char* initiatorPrereqTech) {
    if (initiatorPrereqTech) m_InitiatorPrereqTech = initiatorPrereqTech;
    else m_InitiatorPrereqTech.reset();
}

// Linux XP2 RVA 0x21f25c0
void DiplomaticAction::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x21f2630
void DiplomaticAction::SetTargetPrereqCivic(const char* targetPrereqCivic) {
    if (targetPrereqCivic) m_TargetPrereqCivic = targetPrereqCivic;
    else m_TargetPrereqCivic.reset();
}

// Linux XP2 RVA 0x21f26a0
void DiplomaticAction::SetTargetPrereqTech(const char* targetPrereqTech) {
    if (targetPrereqTech) m_TargetPrereqTech = targetPrereqTech;
    else m_TargetPrereqTech.reset();
}

// Linux XP2 RVA 0x21f2710
void DiplomaticAction::SetUIGroup(const char* uIGroup) {
    if (uIGroup) m_UIGroup = uIGroup;
    else m_UIGroup.reset();
}

// Linux XP2 RVA 0x222b850
DiplomaticAction::DiplomaticAction() = default;

// Linux XP2 RVA 0x227a640
// Linux XP2 RVA 0x227a6d0
DiplomaticAction::~DiplomaticAction() = default;

// Linux XP2 RVA 0x231b7c0
void DiplomaticAction::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition

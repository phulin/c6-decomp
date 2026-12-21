#include "GameCore/AI/Functions.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"
#include "Data/VariantKey.hpp"
#include "GameCore/Configuration/Predicates.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace Platform { int _stricmp(const char*, const char*); }

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ec200
bool Instance::IsInUse() const {
    return IsPossibleParticipant() || IsObserver();
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ead70
Instance::Instance()
    : m_eID(PlayerTypes::NO_PLAYER), m_pkParent(nullptr), m_pkVariants(nullptr), m_pkParentManager(nullptr) {}

} // namespace GameCore::Configuration::Player

// Linux XP2 RVA 0x263d860
GameCore::PlayerTypes GameCore::Configuration::Player::Instance::GetID() const { return m_eID; }

namespace GameCore::Configuration::Player {

extern Data::VariantKey Key_AgendaTypeID;
extern Data::VariantKey Key_AgendaTypeName;
extern Data::VariantKey Key_CivilizationAdjective;
extern Data::VariantKey Key_CivilizationDescription;
extern Data::VariantKey Key_CivilizationLevelTypeID;
extern Data::VariantKey Key_CivilizationLevelTypeName;
extern Data::VariantKey Key_CivilizationShortDescription;
extern Data::VariantKey Key_CivilizationTypeID;
extern Data::VariantKey Key_CivilizationTypeName;
extern Data::VariantKey Key_HumanRequired;
extern Data::VariantKey Key_IsAlive;
extern Data::VariantKey Key_IsHidden;
extern Data::VariantKey Key_LeaderDescription;
extern Data::VariantKey Key_LeaderName;
extern Data::VariantKey Key_LeaderRandomPoolID;
extern Data::VariantKey Key_LeaderShortDescription;
extern Data::VariantKey Key_LeaderTypeID;
extern Data::VariantKey Key_LeaderTypeName;
extern Data::VariantKey Key_NickName;
extern Data::VariantKey Key_PlayerColorType;
extern Data::VariantKey Key_StartingEraTypeName;
extern Data::VariantKey Key_StartingPosition;
extern Data::VariantKey Key_Team;

// Linux XP2 RVA 0x28eae80
void Instance::UnInitialize() {
    SetSlotStatus(SlotStatus::SS_CLOSED);
    m_pkVariants->RemoveVariant(Key_CivilizationTypeID);
    m_pkVariants->RemoveVariant(Key_CivilizationTypeName);
    m_pkVariants->RemoveVariant(Key_CivilizationTypeID); // Repeated at 0x28eaec8.
    m_pkVariants->RemoveVariant(Key_CivilizationDescription);
    m_pkVariants->RemoveVariant(Key_CivilizationShortDescription);
    m_pkVariants->RemoveVariant(Key_LeaderTypeID);
    m_pkVariants->RemoveVariant(Key_LeaderTypeName);
    m_pkVariants->RemoveVariant(Key_LeaderDescription);
    m_pkVariants->RemoveVariant(Key_LeaderShortDescription);
    m_pkVariants->RemoveVariant(Key_LeaderName);
    m_pkVariants->RemoveVariant(Key_LeaderRandomPoolID);
    m_pkVariants->RemoveVariant(Key_Team);
    m_pkVariants->RemoveVariant(Key_NickName);
}

// Linux XP2 RVA 0x28eb070
const char* Instance::GetCivilizationTypeName(bool bReturnUnresolvedTypes) const {
    if (!bReturnUnresolvedTypes) return m_pkVariants->GetVariant(Key_CivilizationTypeName);
    const auto* value = m_pkVariants->FindVariant(Key_CivilizationTypeName);
    if (!value) return "UNDEFINED";
    const char* name = value->GetAs<char>();
    return name && *name ? name : "RANDOM";
}

// Linux XP2 RVA 0x28eb2f0
const char* Instance::GetCivilizationLevelTypeName() const {
    return m_pkVariants->GetVariant(Key_CivilizationLevelTypeName);
}

// Linux XP2 RVA 0x28eb740
const char* Instance::GetLeaderTypeName(bool bReturnUnresolvedTypes) const {
    if (!bReturnUnresolvedTypes) return m_pkVariants->GetVariant(Key_LeaderTypeName);
    const auto* value = m_pkVariants->FindVariant(Key_LeaderTypeName);
    if (!value) return "UNDEFINED";
    const char* name = value->GetAs<char>();
    return name && *name ? name : "RANDOM";
}

// Linux XP2 RVA 0x28ec020
PlayerColorTypes Instance::GetColor() const {
    const auto* color = m_pkVariants->FindVariant(Key_PlayerColorType);
    return color ? PlayerColorTypes(int(*color)) : PlayerColorTypes::PLAYER_COLOR_UNDEFINED;
}

// Linux XP2 RVA 0x28ec0b0
const char* Instance::GetStartingEraTypeName(bool bReturnUnresolvedTypes) const {
    if (!bReturnUnresolvedTypes) return m_pkVariants->GetVariant(Key_StartingEraTypeName);
    const auto* value = m_pkVariants->FindVariant(Key_StartingEraTypeName);
    if (!value) return "UNDEFINED";
    const char* name = value->GetAs<char>();
    return name && *name ? name : "DEFAULT";
}

// Linux XP2 RVA 0x28ebea0
bool Instance::IsHumanRequired() const {
    return m_pkVariants->GetVariant(Key_HumanRequired);
}

// Linux XP2 RVA 0x28ec130
PlotCoord Instance::GetStartingPosition() const {
    const auto* position = m_pkVariants->GetVariant(Key_StartingPosition).GetAs<PlotCoord>();
    return position ? *position : PlotCoord();
}

// Linux XP2 RVA 0x28ec1a0
bool Instance::IsParticipant() const {
    return (static_cast<int>(GetSlotStatus()) | 2) == 3;
}

// Linux XP2 RVA 0x28ec1c0
bool Instance::IsPossibleParticipant() const {
    switch (GetSlotStatus()) {
    case SlotStatus::SS_OPEN:
    case SlotStatus::SS_COMPUTER:
    case SlotStatus::SS_TAKEN:
    case SlotStatus::SS_CANDIDATE_COMPUTER:
        return true;
    default:
        return false;
    }
}

// Linux XP2 RVA 0x28ec1e0
bool Instance::IsAvailable() const {
    const auto status = GetSlotStatus();
    return status == SlotStatus::SS_OPEN || status == SlotStatus::SS_CANDIDATE_COMPUTER;
}

// Linux XP2 RVA 0x28ec230
bool Instance::IsHuman() const {
    return GetSlotStatus() == SlotStatus::SS_TAKEN;
}

// Linux XP2 RVA 0x28ec220
bool Instance::IsObserver() const {
    return GetSlotStatus() == SlotStatus::SS_OBSERVER;
}

// Linux XP2 RVA 0x28ec2a0
bool Instance::IsHidden() const {
    return IsParticipant() && bool(m_pkVariants->GetVariant(Key_IsHidden));
}

// Linux XP2 RVA 0x28ec2d0
void Instance::SetHidden(bool bState) {
    m_pkVariants->SetVariant(Key_IsHidden, bState);
}

// Linux XP2 RVA 0x28ec2f0
void Instance::SetAlive(bool bIsAlive) {
    m_pkVariants->SetVariant(Key_IsAlive, bIsAlive);
}

// Linux XP2 RVA 0x28ec350
bool Instance::IsMinor() const {
    return GetCivilizationLevelTypeID() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
}

// Linux XP2 RVA 0x28eb9c0
bool Instance::IsMajor() const {
    return GetCivilizationLevelTypeID() == CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV;
}

// Linux XP2 RVA 0x28ec110
void Instance::SetHumanRequired(bool newHuman) {
    m_pkVariants->SetVariant(Key_HumanRequired, newHuman);
}

// Linux XP2 RVA 0x28eb0d0
void Instance::SetCivilizationTypeName(const char* pszTypeName) {
    if (!pszTypeName || !*pszTypeName || Platform::_stricmp(pszTypeName, "RANDOM") == 0) {
        m_pkVariants->SetVariant(Key_CivilizationTypeName, "");
        m_pkVariants->SetVariant(Key_CivilizationTypeID, -1);
    } else if (Platform::_stricmp(pszTypeName, "UNDEFINED") == 0) {
        m_pkVariants->RemoveVariant(Key_CivilizationTypeName);
        m_pkVariants->RemoveVariant(Key_CivilizationTypeID);
    } else {
        m_pkVariants->SetVariant(Key_CivilizationTypeName, pszTypeName);
        m_pkVariants->SetVariant(Key_CivilizationTypeID, int(Utilities::MakeHash(pszTypeName)));
    }
}

// Linux XP2 RVA 0x28eb200
void Instance::SetCivilizationDescription(const char* pszText) {
    m_pkVariants->SetVariant(Key_CivilizationDescription, pszText);
}

// Linux XP2 RVA 0x28eb250
void Instance::SetCivilizationShortDescription(const char* pszText) {
    m_pkVariants->SetVariant(Key_CivilizationShortDescription, pszText);
}

// Linux XP2 RVA 0x28eb2a0
void Instance::SetCivilizationAdjective(const char* pszText) {
    m_pkVariants->SetVariant(Key_CivilizationAdjective, pszText);
}

// Linux XP2 RVA 0x28eb310
void Instance::SetCivilizationLevelTypeName(const char* pszTypeName) {
    if (!pszTypeName || !*pszTypeName) {
        m_pkVariants->SetVariant(Key_CivilizationLevelTypeName, "");
        m_pkVariants->SetVariant(Key_CivilizationLevelTypeID, -1);
    } else {
        m_pkVariants->SetVariant(Key_CivilizationLevelTypeName, pszTypeName);
        m_pkVariants->SetVariant(Key_CivilizationLevelTypeID, int(Utilities::MakeHash(pszTypeName)));
    }
}

// Linux XP2 RVA 0x28eb7a0
void Instance::SetLeaderTypeName(const char* pszTypeName) {
    if (!pszTypeName || !*pszTypeName || Platform::_stricmp(pszTypeName, "RANDOM") == 0) {
        m_pkVariants->SetVariant(Key_LeaderTypeName, "");
        m_pkVariants->SetVariant(Key_LeaderTypeID, uint(-1));
        m_pkVariants->SetVariant(Key_LeaderRandomPoolID, uint(LeaderRandomPoolTypes::LEADER_RANDOM_POOL_DEFAULT));
        return;
    }
    if (Platform::_stricmp(pszTypeName, "RANDOM_POOL1") == 0) {
        m_pkVariants->SetVariant(Key_LeaderTypeName, "");
        m_pkVariants->SetVariant(Key_LeaderTypeID, uint(-1));
        m_pkVariants->SetVariant(Key_LeaderRandomPoolID, uint(LeaderRandomPoolTypes::LEADER_RANDOM_POOL_1));
        return;
    }
    if (Platform::_stricmp(pszTypeName, "RANDOM_POOL2") == 0) {
        m_pkVariants->SetVariant(Key_LeaderTypeName, "");
        m_pkVariants->SetVariant(Key_LeaderTypeID, uint(-1));
        m_pkVariants->SetVariant(Key_LeaderRandomPoolID, uint(LeaderRandomPoolTypes::LEADER_RANDOM_POOL_2));
        return;
    }
    if (Platform::_stricmp(pszTypeName, "UNDEFINED") == 0) {
        m_pkVariants->RemoveVariant(Key_LeaderTypeName);
        m_pkVariants->RemoveVariant(Key_LeaderTypeID);
    } else {
        m_pkVariants->SetVariant(Key_LeaderTypeName, pszTypeName);
        m_pkVariants->SetVariant(Key_LeaderTypeID, int(Utilities::MakeHash(pszTypeName)));
    }
    m_pkVariants->RemoveVariant(Key_LeaderRandomPoolID);
}

// Linux XP2 RVA 0x28eb9f0
void Instance::SetAgendaTypeName(const char* pszTypeName) {
    if (!pszTypeName || !*pszTypeName) {
        m_pkVariants->SetVariant(Key_AgendaTypeName, "");
        m_pkVariants->SetVariant(Key_AgendaTypeID, uint(-1));
    } else if (Platform::_stricmp("UNDEFINED", pszTypeName) == 0) {
        m_pkVariants->RemoveVariant(Key_AgendaTypeName);
        m_pkVariants->RemoveVariant(Key_AgendaTypeID);
    } else {
        m_pkVariants->SetVariant(Key_AgendaTypeName, pszTypeName);
        m_pkVariants->SetVariant(Key_AgendaTypeID, int(Utilities::MakeHash(pszTypeName)));
    }
}

// Linux XP2 RVA 0x28ebf60
void Instance::SetStartingEraTypeName(const char* pszTypeName) {
    if (!pszTypeName || !*pszTypeName)
        m_pkVariants->SetVariant(Key_StartingEraTypeName, "");
    else if (Platform::_stricmp("UNDEFINED", pszTypeName) == 0)
        m_pkVariants->RemoveVariant(Key_StartingEraTypeName);
    else
        m_pkVariants->SetVariant(Key_StartingEraTypeName, pszTypeName);
}

// Linux XP2 RVA 0x28ebc50
void Instance::SetLeaderName(const char* leaderName) {
    m_pkVariants->SetVariant(Key_LeaderName, leaderName);
}

// Linux XP2 RVA 0x28ebd80
void Instance::SetAsHuman() {
    SetSlotStatus(SlotStatus::SS_TAKEN);
}

// Linux XP2 RVA 0x28ebd90
void Instance::SetAsAI() {
    SetSlotStatus(SlotStatus::SS_COMPUTER);
}

// Linux XP2 RVA 0x28ec170
void Instance::SetStartingPosition(PlotCoord kLocation) {
    m_pkVariants->SetVariant(Key_StartingPosition, kLocation,
                             Data::VariantValueType::dvt_Coord2DInt32, 0x1000000u);
}

} // namespace GameCore::Configuration::Player

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyReward.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::EmergencyReward::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyReward::SetIsBottomTier(bool bottomTier) {
    this->m_BottomTier = bottomTier;
}
inline void GameCore::Definition::EmergencyReward::SetIsFirstPlace(bool firstPlace) {
    this->m_FirstPlace = firstPlace;
}
inline void GameCore::Definition::EmergencyReward::SetIsOnSuccess(bool onSuccess) {
    this->m_OnSuccess = onSuccess;
}
inline void GameCore::Definition::EmergencyReward::SetIsTopTier(bool topTier) {
    this->m_TopTier = topTier;
}
inline int32 GameCore::Definition::EmergencyReward::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyReward::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void EmergencyReward::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyReward::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
        m_ModifierIDHash = GameCore::Utilities::MakeHash(modifierID);
    } else {
        m_ModifierID.Empty();
        m_ModifierIDHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyReward::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * EmergencyReward::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyReward::GetModifierID() const { return m_ModifierID.c_str(); }
}
namespace GameCore::Definition {
}

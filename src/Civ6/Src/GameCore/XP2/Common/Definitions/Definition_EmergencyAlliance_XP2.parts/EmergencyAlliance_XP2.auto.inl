#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::EmergencyAlliance_XP2::GetTypeHash() const {
    return m_EmergencyTypeHash;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetIsHostile(bool hostile) {
    this->m_Hostile = hostile;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetIsNoCongress(bool noCongress) {
    this->m_NoCongress = noCongress;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetIsNoTarget(bool noTarget) {
    this->m_NoTarget = noTarget;
}
inline int32 GameCore::Definition::EmergencyAlliance_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::EmergencyAlliance_XP2::IsNoCongress() const {
    return m_NoCongress;
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) { m_EmergencyReference = emergencyReference; }
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const DiscussionReferenceCollection & EmergencyAlliance_XP2::GetDiscussionCollectionReference() const {
    return m_DiscussionCollectionReference;
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::SetDiscussionCollectionReference(DiscussionReferenceCollection && discussionCollectionReference) {
    m_DiscussionCollectionReference = std::move(discussionCollectionReference);
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::SetScoreSources(EmergencyScoreSourceReferenceCollection && scoreSources) {
    m_ScoreSources = std::move(scoreSources);
}
}

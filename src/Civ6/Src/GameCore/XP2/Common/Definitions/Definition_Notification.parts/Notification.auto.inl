#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Notification::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Notification::SetIsAutoActivate(bool autoActivate) {
    this->m_AutoActivate = autoActivate;
}
inline void GameCore::Definition::Notification::SetIsAutoNotify(bool autoNotify) {
    this->m_AutoNotify = autoNotify;
}
inline void GameCore::Definition::Notification::SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn) {
    this->m_ExpiresEndOfNextTurn = expiresEndOfNextTurn;
}
inline void GameCore::Definition::Notification::SetIsExpiresEndOfTurn(bool expiresEndOfTurn) {
    this->m_ExpiresEndOfTurn = expiresEndOfTurn;
}
inline void GameCore::Definition::Notification::SetIsShowIconSinglePlayer(bool showIconSinglePlayer) {
    this->m_ShowIconSinglePlayer = showIconSinglePlayer;
}
inline void GameCore::Definition::Notification::SetIsVisibleInUI(bool visibleInUI) {
    this->m_VisibleInUI = visibleInUI;
}
inline void GameCore::Definition::Notification::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Notification::GetTypeHash() const {
    return m_NotificationTypeHash;
}
inline uint32 GameCore::Definition::Notification::GetSeverityTypeHash() const {
    return m_SeverityTypeHash;
}
inline uint32 GameCore::Definition::Notification::GetGroupTypeHash() const {
    return m_GroupTypeHash;
}
inline bool GameCore::Definition::Notification::IsAutoActivate() const {
    return m_AutoActivate;
}
inline bool GameCore::Definition::Notification::IsExpiresEndOfTurn() const {
    return m_ExpiresEndOfTurn;
}
inline bool GameCore::Definition::Notification::IsExpiresEndOfNextTurn() const {
    return m_ExpiresEndOfNextTurn;
}
inline bool GameCore::Definition::Notification::IsShowIconSinglePlayer() const {
    return m_ShowIconSinglePlayer;
}
inline bool GameCore::Definition::Notification::IsAutoNotify() const {
    return m_AutoNotify;
}
namespace GameCore::Definition {
inline void Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Notification::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Notification::GetTypeName() const {
    return m_NotificationType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Notification::GetSeverityType() const { return m_SeverityType.IsValid() ? m_SeverityType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Notification::GetGroupType() const { return m_GroupType.IsValid() ? m_GroupType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Notification::GetMessageA() const { return m_Message.IsValid() ? m_Message.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Notification::GetSummary() const { return m_Summary.IsValid() ? m_Summary.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}

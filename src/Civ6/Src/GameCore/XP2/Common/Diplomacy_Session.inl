#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Diplomacy::Session {
inline SessionID Instance::GetID() const { return m_id; }
}
namespace GameCore::Diplomacy::Session {
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }
}
namespace GameCore::Diplomacy::Session {
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }
}
namespace GameCore::Diplomacy::Session {
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }
}
namespace GameCore::Diplomacy::Session {
inline void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }
}
namespace GameCore::Diplomacy::Session {
inline void Instance::SetID(SessionID id) { m_id = id; }
}
namespace GameCore::Diplomacy::Session {
inline uint Instance::GetPendingStatementCount(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kPendingStatements.size();
    uint count = 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kPendingStatements) {
            if (statement->GetFromPlayer() == ePlayer) ++count;
        }
    } else {
        for (const auto* statement : m_kPendingStatements) {
            if (statement->GetToPlayer() == ePlayer) ++count;
        }
    }
    return count;
}
}
namespace GameCore::Diplomacy::Session {
inline uint Instance::GetQueuedStatementCount(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kQueuedStatements.size();
    uint count = 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetFromPlayer() == ePlayer) ++count;
        }
    } else {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetToPlayer() == ePlayer) ++count;
        }
    }
    return count;
}
}
namespace GameCore::Diplomacy::Session {
inline bool Instance::HasQueuedStatement(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kQueuedStatements.size() != 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetFromPlayer() == ePlayer) return true;
        }
    } else {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetToPlayer() == ePlayer) return true;
        }
    }
    return false;
}
}

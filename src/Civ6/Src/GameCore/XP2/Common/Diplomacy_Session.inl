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

#pragma once
#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Game/Instance.hpp"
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

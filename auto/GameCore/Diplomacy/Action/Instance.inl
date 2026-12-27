#pragma once
#include "GameCore/Diplomacy/Action/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline void Instance::SetSubType(uint eSubType) { m_eSubType = eSubType; }
}
namespace GameCore::Diplomacy::Action {
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }
}
namespace GameCore::Diplomacy::Action {
inline void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }
}
namespace GameCore::Diplomacy::Action {
inline void Instance::SetFlags(uint uiFlags) { m_uiOptionFlags = uiFlags; }
}
namespace GameCore::Diplomacy::Action {
inline const AI::AiStateInformation& Instance::GetAiState() const { return m_xAiState; }
}
namespace GameCore::Diplomacy::Action {
inline void Instance::SetAiState(const AI::AiStateInformation& info) { m_xAiState = info; }
}
namespace GameCore::Diplomacy::Action {
inline bool Instance::ShowUI() const { return (m_uiOptionFlags & 1u) == 0; }
}

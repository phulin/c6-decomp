#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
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
namespace GameCore::Diplomacy::Action {
inline void Instance::Process() {}
}
namespace GameCore::Diplomacy::Action {
inline Instance::Instance()
    : m_eType(Types::Type::NO_DIPLOMACY_ACTION_TYPE), m_eSubType(~0u),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_uiOptionFlags(0) {}
}
namespace GameCore::Diplomacy::Action {
inline Instance::Instance(Types::Type eType, uint eSubType)
    : m_eType(eType), m_eSubType(eSubType),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_uiOptionFlags(0) {}
}

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x206f8f0
inline Types::Type Instance::GetType() const {
    return m_eType;
}

// Linux XP2 RVA 0x206f920
inline uint Instance::GetSubType() const {
    return m_eSubType;
}

// Linux XP2 RVA 0x206f930
inline PlayerTypes Instance::GetFromPlayer() const {
    return m_eFromPlayer;
}

// Linux XP2 RVA 0x290e8a0
inline PlayerTypes Instance::GetToPlayer() const {
    return m_eToPlayer;
}

// Linux XP2 RVA 0x29155a0
inline uint Instance::GetFlags() const {
    return m_uiOptionFlags;
}

} // namespace GameCore::Diplomacy::Action

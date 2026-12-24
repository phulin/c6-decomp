#pragma once

#include "GameCore/Definition/DiplomaticStateAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x208c4d0
inline const DiplomaticAction * DiplomaticStateAction::GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }

// Linux XP2 RVA 0x2096be0
inline const DiplomaticState * DiplomaticStateAction::GetTransitionStateReference() const { return m_TransitionStateReference; }

// Linux XP2 RVA 0x2096bd0
inline bool DiplomaticStateAction::IsAiAllowed() const {
    return m_AiAllowed;
}

} // namespace GameCore::Definition

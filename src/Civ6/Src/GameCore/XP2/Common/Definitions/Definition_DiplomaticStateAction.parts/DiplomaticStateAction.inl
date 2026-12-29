#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"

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

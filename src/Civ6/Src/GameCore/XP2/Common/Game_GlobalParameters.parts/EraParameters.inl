#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x299de50
inline int GlobalParameters::NEXT_ERA_TURN_COUNTDOWN() const {
    return m_NEXT_ERA_TURN_COUNTDOWN;
}

// Linux XP2 RVA 0x299e3b0
inline int GlobalParameters::COMMEMORATE_OPTIONS_MAX() const {
    return m_COMMEMORATE_OPTIONS_MAX;
}

// Linux XP2 RVA 0x299d820
inline int GlobalParameters::GOLDEN_AGE_SCORE_BASE_THRESHOLD() const {
    return m_GOLDEN_AGE_SCORE_BASE_THRESHOLD;
}

// Linux XP2 RVA 0x299d830
inline int GlobalParameters::DARK_AGE_SCORE_BASE_THRESHOLD() const {
    return m_DARK_AGE_SCORE_BASE_THRESHOLD;
}

// Linux XP2 RVA 0x278e9a0
inline int GlobalParameters::THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE() const {
    return m_THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE;
}

// Linux XP2 RVA 0x278e9b0
inline int GlobalParameters::THRESHOLD_SHIFT_PER_PAST_DARK_AGE() const {
    return m_THRESHOLD_SHIFT_PER_PAST_DARK_AGE;
}

// Linux XP2 RVA 0x299ded0
inline int GlobalParameters::COMMEMORATE_BASE_CHOICES_ALLOWED() const {
    return m_COMMEMORATE_BASE_CHOICES_ALLOWED;
}

} // namespace GameCore::Game

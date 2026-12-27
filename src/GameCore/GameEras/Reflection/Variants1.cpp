#include "GameCore/GameEras/Reflection/Variants1.hpp"
#include "Types/StaticArray.inl"
#include "au/GameCore/GameEras/Reflection/Variants1.cpp.h"

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274bc90
bool Variants1::operator==(const Variants1& rhs) const {
    if (m_eCurrentEra != rhs.m_eCurrentEra) return false;
    if (m_eFinalEra != rhs.m_eFinalEra) return false;
    if (m_iCurrentEraStartTurn != rhs.m_iCurrentEraStartTurn) return false;
    if (m_iCurrentEraMinimumEndTurn != rhs.m_iCurrentEraMinimumEndTurn) return false;
    if (m_iCurrentEraMaximumEndTurn != rhs.m_iCurrentEraMaximumEndTurn) return false;
    if (m_iCurrentEraNumPlayersMoreAdvanced != rhs.m_iCurrentEraNumPlayersMoreAdvanced) return false;
    if (m_iCurrentEraNumPlayersAsOrLessAdvanced != rhs.m_iCurrentEraNumPlayersAsOrLessAdvanced) return false;
    if (m_iNextEraCountdown != rhs.m_iNextEraCountdown) return false;
    if (m_abCurrentGoldenAges.size() != rhs.m_abCurrentGoldenAges.size()) return false;
    if (m_abCurrentHeroicGoldenAges.size() != rhs.m_abCurrentHeroicGoldenAges.size()) return false;
    if (m_abCurrentDarkAges.size() != rhs.m_abCurrentDarkAges.size()) return false;
    if (m_abAlwaysAllowCommemorationQuest.size() != rhs.m_abAlwaysAllowCommemorationQuest.size()) return false;
    if (m_akCurrentPlayerScores.size() != rhs.m_akCurrentPlayerScores.size()) return false;
    if (m_akPreviousPlayerScores.size() != rhs.m_akPreviousPlayerScores.size()) return false;
    if (m_akPreviousPreviousPlayerScores.size() != rhs.m_akPreviousPreviousPlayerScores.size()) return false;
    if (m_akCurrentPlayerChoices.size() != rhs.m_akCurrentPlayerChoices.size()) return false;
    if (m_akCurrentPlayerThresholds.size() != rhs.m_akCurrentPlayerThresholds.size()) return false;
    if (m_akPreviousPlayerThresholds.size() != rhs.m_akPreviousPlayerThresholds.size()) return false;
    for (uint i = 0; i < m_abCurrentGoldenAges.size(); ++i)
        if (m_abCurrentGoldenAges[i] != rhs.m_abCurrentGoldenAges[i]) return false;
    for (uint i = 0; i < m_abCurrentHeroicGoldenAges.size(); ++i)
        if (m_abCurrentHeroicGoldenAges[i] != rhs.m_abCurrentHeroicGoldenAges[i]) return false;
    for (uint i = 0; i < m_abCurrentDarkAges.size(); ++i)
        if (m_abCurrentDarkAges[i] != rhs.m_abCurrentDarkAges[i]) return false;
    for (uint i = 0; i < m_abAlwaysAllowCommemorationQuest.size(); ++i)
        if (m_abAlwaysAllowCommemorationQuest[i] != rhs.m_abAlwaysAllowCommemorationQuest[i]) return false;
    for (uint i = 0; i < m_akCurrentPlayerScores.size(); ++i)
        if (m_akCurrentPlayerScores[i] != rhs.m_akCurrentPlayerScores[i]) return false;
    for (uint i = 0; i < m_akPreviousPlayerScores.size(); ++i)
        if (m_akPreviousPlayerScores[i] != rhs.m_akPreviousPlayerScores[i]) return false;
    for (uint i = 0; i < m_akPreviousPreviousPlayerScores.size(); ++i)
        if (m_akPreviousPreviousPlayerScores[i] != rhs.m_akPreviousPreviousPlayerScores[i]) return false;
    for (uint i = 0; i < m_akCurrentPlayerChoices.size(); ++i)
        if (m_akCurrentPlayerChoices[i] != rhs.m_akCurrentPlayerChoices[i]) return false;
    for (uint i = 0; i < m_akCurrentPlayerThresholds.size(); ++i)
        if (m_akCurrentPlayerThresholds[i] != rhs.m_akCurrentPlayerThresholds[i]) return false;
    for (uint i = 0; i < m_akPreviousPlayerThresholds.size(); ++i)
        if (m_akPreviousPlayerThresholds[i] != rhs.m_akPreviousPlayerThresholds[i]) return false;
    return true;
}

} // namespace GameCore::GameEras::Reflection

#include "GameCore/Game/Eras.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 30;

// Linux XP2 RVA 0x2993d70
OStream& operator<<(OStream& stream, const GameCore::Game::Eras& value) {
    stream << CurrentVersion;
    stream << value.m_eCurrentGameEra;
    stream << value.m_iCurrentEraStartTurn;
    stream << value.m_iNextEraCountdown;
    stream << value.m_bPlayerErasChanged;
    stream << value.m_bStartingThresholdsCalculated;
    stream << value.m_vCurrentGoldenAges;
    stream << value.m_vCurrentDarkAges;
    stream << value.m_vCurrentChoices;
    stream << value.m_vCurrentScores;
    stream << value.m_vPreviousScores;
    stream << value.m_vPreviousPreviousScores;
    stream << value.m_vCurrentThresholds;
    stream << value.m_vSuperGoldenAgeCredits;
    stream << value.m_vAlwaysAllowCommemorationQuestCounts;
    stream << value.m_vExtraEraScorePerPrideMoment;
    stream << value.m_vMinScoreForExtraEraScore;
    stream << value.m_vPreviousThresholds;
    return stream;
}

} // namespace Serialization

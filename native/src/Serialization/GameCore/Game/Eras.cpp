#include "GameCore/Game/Eras.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 30;

// Linux XP2 RVA 0x2993ae0
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerChoices& value) {
    stream << CurrentVersion;
    stream << value.vCommemorateOptions;
    stream << value.vComplimentOptions;
    stream << value.vActiveCommemorations;
    stream << value.iNumAllowedCommemorations;
    return stream;
}

// Linux XP2 RVA 0x2993b40
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerChoices& value) {
    int version;
    stream >> version;
    if (version >= 3 && version < 6) {
        for (int i = 0; i < 3; ++i) {
            int unused;
            stream >> unused;
        }
    }
    ReadVersioned(stream, value.vCommemorateOptions, version, 6, value.vCommemorateOptions);
    ReadVersioned(stream, value.vComplimentOptions, version, 6, value.vComplimentOptions);
    ReadVersioned(stream, value.vActiveCommemorations, version, 10, value.vActiveCommemorations);
    ReadVersioned(stream, value.iNumAllowedCommemorations, version, 10,
                  value.vCommemorateOptions.empty() ? 0 : 1);
    if (version >= 6 && version < 17) value.vCommemorateOptions.clear();
    if (version >= 10 && version < 17) value.vActiveCommemorations.clear();
    return stream;
}

// Linux XP2 RVA 0x2993c70
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerThresholds& value) {
    stream << CurrentVersion;
    stream << value.iGoldenAgeBaseThreshold;
    stream << value.iDarkAgeBaseThreshold;
    stream << value.iBaseline;
    stream << value.vThresholdShifts;
    return stream;
}

// Linux XP2 RVA 0x2993cd0
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerThresholds& value) {
    int version;
    stream >> version;
    stream >> value.iGoldenAgeBaseThreshold;
    stream >> value.iDarkAgeBaseThreshold;
    ReadVersioned(stream, value.iBaseline, version, 25, 0);
    ReadVersioned(stream, value.vThresholdShifts, version, 18, value.vThresholdShifts);
    value.vThresholdShifts.resize(11, 0);
    return stream;
}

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

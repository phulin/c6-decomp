#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 50;

// Linux XP2 RVA 0x2a9bca0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploVisibilityAddition& value) {
    stream << CurrentVersion;
    stream << value.m_iAmount;
    stream << value.m_eSource;
    stream << value.m_eSourceType;
    return stream;
}

// Linux XP2 RVA 0x2a9bcf0
IStream& operator>>(IStream& stream, GameCore::Player::DiploVisibilityAddition& value) {
    int version;
    stream >> version;
    stream >> value.m_iAmount;
    stream >> value.m_eSource;
    stream >> value.m_eSourceType;
    return stream;
}

// Linux XP2 RVA 0x2a9be20
OStream& operator<<(OStream& stream, const GameCore::Player::PromiseData& value) {
    stream << CurrentVersion;
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    stream << value.m_bPromiseBrokenNotificationSent;
    stream << value.m_bPromiseReportRepeatOffense;
    stream << value.m_TurnBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bf60
OStream& operator<<(OStream& stream, const GameCore::Player::CasusBelliData& value) {
    stream << CurrentVersion;
    stream << value.m_bColonialWar;
    stream << value.m_bHolyWar;
    stream << value.m_bLiberationWar;
    stream << value.m_bProtectorateWar;
    stream << value.m_bReconquestWar;
    stream << value.m_bTerritorialWar;
    stream << value.m_bGoldenAgeWar;
    stream << value.m_bRetributionWar;
    stream << value.m_bIdeologicalWar;
    return stream;
}

} // namespace Serialization

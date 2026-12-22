#include "GameCore/Unit/Espionage.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2c15aa0
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageBonus& value) {
    stream << CurrentVersion;
    stream << value.m_eOperationType;
    stream << value.m_bOffensive;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15af0
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageBonus& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_bOffensive;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15b40
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageTimeReduction& value) {
    stream << CurrentVersion;
    stream << value.m_eOperationType;
    stream << value.m_iReductionPercent;
    return stream;
}

// Linux XP2 RVA 0x2c15b80
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageTimeReduction& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_iReductionPercent;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2c15bc0
OStream& operator<<(OStream& stream, const GameCore::Unit::Espionage& value) {
    stream << CurrentVersion;
    stream << value.m_aEspionageBonuses;
    stream << value.m_aEspionageTimeReductions;
    stream << value.m_eOperation;
    stream << value.m_iOperationEndTurn;
    stream << value.m_kOperationEndDestination;
    stream << value.m_iEstablishInCityTimeReduction;
    stream << value.m_iEscapeBoost;
    stream << value.m_iBoostAllSpies;
    stream << value.m_iNerfAllEnemySpies;
    stream << value.m_iVisibilityReductionAllCities;
    stream << value.m_bCounterSpyEntireCity;
    stream << value.m_iCounterSpyAdjacentLevelBoost;
    stream << value.m_eEscapeRoute;
    stream << value.m_bEscaping;
    stream << value.m_eStolenBoost;
    stream << value.m_iSiphonedGold;
    stream << value.m_iStolenGreatWorkIndex;
    return stream;
}

} // namespace Serialization

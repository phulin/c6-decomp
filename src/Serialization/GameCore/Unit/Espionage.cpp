#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/Espionage.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Unit/Espionage.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Espionage = 7;

// Linux XP2 RVA 0x2c15aa0
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageBonus& value) {
    stream << CurrentVersion_Unit_Espionage;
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
    stream << CurrentVersion_Unit_Espionage;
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
    stream << CurrentVersion_Unit_Espionage;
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

namespace Serialization {

// Linux XP2 RVA 0x2c15cc0
IStream& operator>>(IStream& stream, GameCore::Unit::Espionage& value) {
    int version;
    stream >> version;
    stream >> value.m_aEspionageBonuses;
    ReadVersioned(stream, value.m_aEspionageTimeReductions, version, 2,
                  value.m_aEspionageTimeReductions);
    ReadVersioned(stream, value.m_eOperation, version, 6,
                  static_cast<GameCore::UnitOperationTypes>(-1));
    ReadVersioned(stream, value.m_iOperationEndTurn, version, 2, 0);
    ReadVersioned(stream, value.m_kOperationEndDestination, version, 3,
                  GameCore::PlotCoord(-9999, -9999));
    ReadVersioned(stream, value.m_iEstablishInCityTimeReduction, version, 2, 0);
    ReadVersioned(stream, value.m_iEscapeBoost, version, 2, 0);
    ReadVersioned(stream, value.m_iBoostAllSpies, version, 2, 0);
    ReadVersioned(stream, value.m_iNerfAllEnemySpies, version, 7, 0);
    ReadVersioned(stream, value.m_iVisibilityReductionAllCities, version, 2, 0);
    ReadVersioned(stream, value.m_bCounterSpyEntireCity, version, 2, false);
    ReadVersioned(stream, value.m_iCounterSpyAdjacentLevelBoost, version, 7, 0);
    ReadVersioned(stream, value.m_eEscapeRoute, version, 4,
                  static_cast<GameCore::DistrictTypes>(-1));
    ReadVersioned(stream, value.m_bEscaping, version, 5, false);
    ReadVersioned(stream, value.m_eStolenBoost, version, 2,
                  static_cast<GameCore::TechTypes>(-1));
    ReadVersioned(stream, value.m_iSiphonedGold, version, 2, 0);
    ReadVersioned(stream, value.m_iStolenGreatWorkIndex, version, 2,
                  static_cast<GameCore::GreatWorkListIndex>(-1));
    return stream;
}

} // namespace Serialization

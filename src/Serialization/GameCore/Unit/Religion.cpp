#include "GameCore/Unit/Religion.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Unit/InitiationYieldPopulation.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Unit/Religion.cpp.h"

namespace Serialization {

static const int InitiationYieldPopulation_CurrentVersion = 1;

// Linux XP2 RVA 0x2c43db0
OStream& operator<<(OStream& stream, const GameCore::Unit::InitiationYieldPopulation& value) {
    stream << InitiationYieldPopulation_CurrentVersion;
    stream << value.m_eYieldType;
    stream << value.m_iPopulationAmount;
    return stream;
}

// Linux XP2 RVA 0x2c43df0
IStream& operator>>(IStream& stream, GameCore::Unit::InitiationYieldPopulation& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPopulationAmount;
    return stream;
}

} // namespace Serialization

namespace Serialization {

static const int CurrentVersion_Unit_Religion = 8;

// Linux XP2 RVA 0x2c43ad0
OStream& operator<<(OStream& stream, const GameCore::Unit::Religion& value) {
    stream << CurrentVersion_Unit_Religion;
    stream << value.m_iReligiousStrength;
    stream << value.m_eReligionType;
    stream << value.m_iSpreadCharges;
    stream << value.m_iReligiousHealCharges;
    stream << value.m_iNWDeferredCharges;
    stream << value.m_eInitiationYield;
    stream << value.m_iInitiationAmount;
    stream << value.m_iEvictPercent;
    stream << value.m_iForeignSpreadModifier;
    stream << value.m_bConvertsBarbarians;
    stream << value.m_bNoForeignSpread;
    stream << value.m_bRelicUponDeath;
    stream << value.m_bLandVictorySpread;
    stream << value.m_iLandVictorySpread;
    stream << value.m_iPlunderImprovementFaithYield;
    stream << value.m_iPlunderDistrictFaithYield;
    stream << value.m_aInitiationYieldPopulation;
    stream << value.m_eRelicSource;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2c43bd0
IStream& operator>>(IStream& stream, GameCore::Unit::Religion& value) {
    int version;
    stream >> version;
    stream >> value.m_iReligiousStrength;
    stream >> value.m_eReligionType;
    stream >> value.m_iSpreadCharges;
    ReadVersioned(stream, value.m_iReligiousHealCharges, version, 3, false);
    stream >> value.m_iNWDeferredCharges;
    stream >> value.m_eInitiationYield;
    stream >> value.m_iInitiationAmount;
    stream >> value.m_iEvictPercent;
    stream >> value.m_iForeignSpreadModifier;
    stream >> value.m_bConvertsBarbarians;
    stream >> value.m_bNoForeignSpread;
    ReadVersioned(stream, value.m_bRelicUponDeath, version, 2, false);
    ReadVersioned(stream, value.m_bLandVictorySpread, version, 4, false);
    ReadVersioned(stream, value.m_iLandVictorySpread, version, 7, 0);
    ReadVersioned(stream, value.m_iPlunderImprovementFaithYield, version, 5, 0);
    ReadVersioned(stream, value.m_iPlunderDistrictFaithYield, version, 5, 0);
    ReadVersioned(stream, value.m_aInitiationYieldPopulation, version, 6, value.m_aInitiationYieldPopulation);
    ReadVersioned(stream, value.m_eRelicSource, version, 8, static_cast<GameCore::RelicSource>(-1));
    return stream;
}

} // namespace Serialization

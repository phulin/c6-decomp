#include "FixedPointT.inl"
#include "GameCore/City/Power.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/City/FreePowerSource.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/City/Power.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Power = 10;

// Linux XP2 RVA 0x28bdf70
OStream& operator<<(OStream& stream, const GameCore::City::FreePowerSource& value) {
    stream << CurrentVersion_City_Power;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_iNumUniqueSources;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28be070
OStream& operator<<(OStream& stream, const GameCore::City::TemporaryPowerSource& value) {
    stream << CurrentVersion_City_Power;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_kFromCity;
    return stream;
}

// Linux XP2 RVA 0x28be120
OStream& operator<<(OStream& stream, const GameCore::City::RequiredPowerSource& value) {
    stream << CurrentVersion_City_Power;
    stream << value.m_xAmount;
    stream << value.m_eBuildingSource;
    stream << value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be170
IStream& operator>>(IStream& stream, GameCore::City::RequiredPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eBuildingSource;
    stream >> value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be1c0
OStream& operator<<(OStream& stream, const GameCore::City::GeneratedPowerSource& value) {
    stream << CurrentVersion_City_Power;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_xSourceConsumed;
    stream << value.m_kToCity;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28bdfd0
IStream& operator>>(IStream& stream, GameCore::City::FreePowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_iNumUniqueSources, version, 7, 0);
    ReadVersioned(stream, value.m_kLocation, version, 9, GameCore::PlotCoord());
    return stream;
}

// Linux XP2 RVA 0x28be220
IStream& operator>>(IStream& stream, GameCore::City::GeneratedPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_xSourceConsumed, version, 9, 0);
    stream >> value.m_kToCity;
    ReadVersioned(stream, value.m_kLocation, version, 9, GameCore::PlotCoord());
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x28be2d0
OStream& operator<<(OStream& stream, const GameCore::City::Power& value) {
    stream << CurrentVersion_City_Power;
    stream << value.m_xFreePower;
    stream << value.m_xTemporaryPower;
    stream << value.m_xRequiredPowerTotal;
    stream << value.m_xRequiredPowerFromModifiers;
    stream << value.m_bEverGeneratedPower;
    stream << value.m_iTurnLastNotifiedNeedPower;
    stream << value.m_vFreePowerSources;
    stream << value.m_vTemporaryPowerSources;
    stream << value.m_vRequiredPowerSources;
    stream << value.m_vGeneratedPowerSources;
    stream << value.m_iModifiedFreePower;
    return stream;
}

// Linux XP2 RVA 0x28be390
IStream& operator>>(IStream& stream, GameCore::City::Power& value) {
    value.InitializeLists();

    int version;
    stream >> version;
    stream >> value.m_xFreePower;
    stream >> value.m_xTemporaryPower;
    ReadVersioned(stream, value.m_xRequiredPowerTotal, version, 2, 0);
    ReadVersioned(stream, value.m_xRequiredPowerFromModifiers, version, 3, 0);
    ReadVersioned(stream, value.m_bEverGeneratedPower, version, 4, 0);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedPower, version, 5, 0);
    ReadVersioned(stream, value.m_vFreePowerSources, version, 6, value.m_vFreePowerSources);
    ReadVersioned(stream, value.m_vTemporaryPowerSources, version, 6, value.m_vTemporaryPowerSources);
    ReadVersioned(stream, value.m_vRequiredPowerSources, version, 6, value.m_vRequiredPowerSources);
    ReadVersioned(stream, value.m_vGeneratedPowerSources, version, 8, value.m_vGeneratedPowerSources);
    ReadVersioned(stream, value.m_iModifiedFreePower, version, 10, 0);
    return stream;
}

} // namespace Serialization

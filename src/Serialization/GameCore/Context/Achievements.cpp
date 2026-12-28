#include "GameCore/Context/Achievements.hpp"
#include "Types/Vector.inl"
#include "GameCore/Player/ComponentID.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Context/Achievements.cpp.h"

static const char* const Achievements_SectionName = "CONTEXT_ACHIEVEMENTS";

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream& stream, const std::map<Key, Value>& value);
template<class Key, class Value>
IStream& operator>>(IStream& stream, std::map<Key, Value>& value);

static const int Achivements_CurrentVersion = 17;

// Linux XP2 RVA 0x28ec5d0
OStream& operator<<(OStream& saveTo, const GameCore::Context::Achievements& readFrom) {
    std::string sectionName(Achievements_SectionName);
    saveTo << sectionName;
    saveTo << Achivements_CurrentVersion;
    saveTo << readFrom.m_aiTurnLastCivicBoost;
    saveTo << readFrom.m_aiTurnLastTechBoost;
    saveTo << readFrom.m_aiNumCivicBoostsThisTurn;
    saveTo << readFrom.m_aiNumTechBoostsThisTurn;
    saveTo << readFrom.m_aiTurnFormalWar;
    saveTo << readFrom.m_aiTurnSurpriseWar;
    saveTo << readFrom.m_aiEmergencies;
    saveTo << readFrom.m_aiGoldenAges;
    saveTo << readFrom.m_aiGoldenAgeEra;
    saveTo << readFrom.m_bDarwin;
    saveTo << readFrom.m_bNewton;
    saveTo << readFrom.m_DidoMoveContinents;
    saveTo << readFrom.m_aiUnitsTrained;
    saveTo << readFrom.m_aiCitiesConquered;
    saveTo << readFrom.m_aiCarbonRecaptures;
    saveTo << readFrom.m_aiNobelBits;
    saveTo << readFrom.m_DistrictsPillagedByRandomEvents;
    saveTo << readFrom.m_aiPlagueDoctorsTrained;
    saveTo << readFrom.m_bCometStrike;
    saveTo << readFrom.m_iPlayerCitiesLostInDarkAge;
    saveTo << readFrom.m_iPlayerTechBoostsPastCurrentEra;
    saveTo << sectionName;
    return saveTo;
}

// Linux XP2 RVA 0x28ec790
IStream& operator>>(IStream& loadFrom, GameCore::Context::Achievements& writeTo) {
    writeTo.m_DistrictsPillagedByRandomEvents.clear();

    const std::string guard = Achievements_SectionName;
    std::string startGuardValue;
    loadFrom >> startGuardValue;

    int iVersion;
    loadFrom >> iVersion;
    ReadVersioned(loadFrom, writeTo.m_aiTurnLastCivicBoost, iVersion, 1,
                  writeTo.m_aiTurnLastCivicBoost);
    ReadVersioned(loadFrom, writeTo.m_aiTurnLastTechBoost, iVersion, 1,
                  writeTo.m_aiTurnLastTechBoost);
    ReadVersioned(loadFrom, writeTo.m_aiNumCivicBoostsThisTurn, iVersion, 1,
                  writeTo.m_aiNumCivicBoostsThisTurn);
    ReadVersioned(loadFrom, writeTo.m_aiNumTechBoostsThisTurn, iVersion, 1,
                  writeTo.m_aiNumTechBoostsThisTurn);
    ReadVersioned(loadFrom, writeTo.m_aiTurnFormalWar, iVersion, 4,
                  writeTo.m_aiTurnFormalWar);
    ReadVersioned(loadFrom, writeTo.m_aiTurnSurpriseWar, iVersion, 3,
                  writeTo.m_aiTurnSurpriseWar);
    ReadVersioned(loadFrom, writeTo.m_aiEmergencies, iVersion, 5, writeTo.m_aiEmergencies);
    ReadVersioned(loadFrom, writeTo.m_aiGoldenAges, iVersion, 6, writeTo.m_aiGoldenAges);
    if (iVersion <= 6) {
        ReadVersioned(loadFrom, writeTo.m_aiGoldenAges, iVersion, 6,
                      writeTo.m_aiGoldenAgeEra);
    } else {
        ReadVersioned(loadFrom, writeTo.m_aiGoldenAgeEra, iVersion, 7,
                      writeTo.m_aiGoldenAgeEra);
    }
    ReadVersioned(loadFrom, writeTo.m_bDarwin, iVersion, 2, writeTo.m_bDarwin);
    ReadVersioned(loadFrom, writeTo.m_bNewton, iVersion, 2, writeTo.m_bNewton);
    ReadVersioned(loadFrom, writeTo.m_DidoMoveContinents, iVersion, 8,
                  writeTo.m_DidoMoveContinents);
    ReadVersioned(loadFrom, writeTo.m_aiUnitsTrained, iVersion, 9, writeTo.m_aiUnitsTrained);
    ReadVersioned(loadFrom, writeTo.m_aiCitiesConquered, iVersion, 9,
                  writeTo.m_aiCitiesConquered);
    ReadVersioned(loadFrom, writeTo.m_aiCarbonRecaptures, iVersion, 11,
                  writeTo.m_aiCarbonRecaptures);
    ReadVersioned(loadFrom, writeTo.m_aiNobelBits, iVersion, 12, writeTo.m_aiNobelBits);
    ReadVersioned(loadFrom, writeTo.m_DistrictsPillagedByRandomEvents, iVersion, 13,
                  writeTo.m_DistrictsPillagedByRandomEvents);
    ReadVersioned(loadFrom, writeTo.m_aiPlagueDoctorsTrained, iVersion, 14,
                  writeTo.m_aiPlagueDoctorsTrained);
    // XP2 uses Newton as the fallback for saves without the comet flag.
    ReadVersioned(loadFrom, writeTo.m_bCometStrike, iVersion, 15, writeTo.m_bNewton);
    ReadVersioned(loadFrom, writeTo.m_iPlayerCitiesLostInDarkAge, iVersion, 16, 0);
    ReadVersioned(loadFrom, writeTo.m_iPlayerTechBoostsPastCurrentEra, iVersion, 17, 0);

    if ((iVersion & ~1) == 8) {
        writeTo.m_DidoMoveContinents.resize(5);
        writeTo.m_DidoMoveContinents[4] = 0xffffffffu;
    }

    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization

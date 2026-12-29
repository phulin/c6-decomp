#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/Espionage.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Espionage = 17;

// Linux XP2 RVA 0x2af0150
OStream& operator<<(OStream& stream, const GameCore::Player::CityWithSources& value) {
    stream << CurrentVersion_Player_Espionage;
    stream << value.m_ePlayer;
    stream << value.m_uiID;
    stream << value.m_iExpireTurn;
    return stream;
}

// Linux XP2 RVA 0x2af01a0
IStream& operator>>(IStream& stream, GameCore::Player::CityWithSources& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_uiID;
    stream >> value.m_iExpireTurn;
    return stream;
}

// Linux XP2 RVA 0x2af03a0
OStream& operator<<(OStream& stream, const GameCore::Player::CounterSpyYieldAward& value) {
    stream << CurrentVersion_Player_Espionage;
    stream << value.m_eYieldType;
    stream << value.m_iAmount;
    stream << value.m_iPerXLevel;
    return stream;
}

// Linux XP2 RVA 0x2af03f0
IStream& operator>>(IStream& stream, GameCore::Player::CounterSpyYieldAward& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iAmount;
    stream >> value.m_iPerXLevel;
    return stream;
}

// Linux XP2 RVA 0x2af0440
OStream& operator<<(OStream& stream, const GameCore::Player::TargetCitySpyYieldPercent& value) {
    stream << CurrentVersion_Player_Espionage;
    stream << value.m_eYieldType;
    stream << value.m_iPercent;
    return stream;
}

// Linux XP2 RVA 0x2af0480
IStream& operator>>(IStream& stream, GameCore::Player::TargetCitySpyYieldPercent& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPercent;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2af04c0
OStream& operator<<(OStream& stream, const GameCore::Player::Espionage& value) {
    stream << CurrentVersion_Player_Espionage;
    stream << value.m_iSpyCapacity;
    stream << value.m_CapturedSpies;
    stream << value.m_OffMapSpies;
    stream << value.m_CitiesWithSources;
    stream << value.m_iGlobalOffenseBonus;
    stream << value.m_iGlobalDefenseBonus;
    stream << value.m_iExtraStealTechBoosts;
    stream << value.m_MissionHistories;
    stream << value.m_aCounterSpyYieldAward;
    stream << value.m_aTargetCitySpyYieldPercent;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2af0580
IStream& operator>>(IStream& stream, GameCore::Player::Espionage& value) {
    int version;
    stream >> version;
    stream >> value.m_iSpyCapacity;
    stream >> value.m_CapturedSpies;
    ReadVersioned(stream, value.m_OffMapSpies, version, 3, value.m_OffMapSpies);
    ReadVersioned(stream, value.m_CitiesWithSources, version, 4, value.m_CitiesWithSources);
    ReadVersioned(stream, value.m_iGlobalOffenseBonus, version, 2, 0);
    ReadVersioned(stream, value.m_iGlobalDefenseBonus, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraStealTechBoosts, version, 6, 0);
    ReadVersioned(stream, value.m_MissionHistories, version, 10, value.m_MissionHistories);
    ReadVersioned(stream, value.m_aCounterSpyYieldAward, version, 16, value.m_aCounterSpyYieldAward);
    ReadVersioned(stream, value.m_aTargetCitySpyYieldPercent, version, 17, value.m_aTargetCitySpyYieldPercent);
    return stream;
}

} // namespace Serialization

#include "GameCore/Barbarian/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/Serialization/GameCore/Barbarian/Instance.cpp.h"

namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
}

namespace Serialization {
template<class T, int N>
IStream& operator>>(IStream&, GameCore::Utilities::WeightedVector<T, N>&);
template<class T, int N>
OStream& operator<<(OStream&, const GameCore::Utilities::WeightedVector<T, N>&);
}
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Hash.inl"
#include "Types/Vector.inl"

namespace Serialization {

static const int CurrentVersion_Barbarian_Instance = 15;

// Linux XP2 RVA 0x2825230
OStream& operator<<(OStream& stream,
                    const GameCore::Barbarian::Instance::ClanPlayerStats& value) {
    stream << CurrentVersion_Barbarian_Instance;
    stream << value.m_iRaidCount;
    stream << value.m_iHireCount;
    stream << value.m_iBribeCount;
    stream << value.m_iInciteCount;
    stream << value.m_iRansomCount;
    stream << value.m_aUnitTypesHired;
    stream << value.m_iLastTurnRaided;
    stream << value.m_iLastTurnHired;
    stream << value.m_iLastTurnBribed;
    stream << value.m_iLastTurnIncited;
    stream << value.m_iLastTurnRansomed;
    return stream;
}

// Linux XP2 RVA 0x28252e0
IStream& operator>>(IStream& stream,
                    GameCore::Barbarian::Instance::ClanPlayerStats& value) {
    int version;
    stream >> version;
    stream >> value.m_iRaidCount;
    stream >> value.m_iHireCount;
    stream >> value.m_iBribeCount;
    stream >> value.m_iInciteCount;
    stream >> value.m_iRansomCount;
    stream >> value.m_aUnitTypesHired;
    ReadVersioned(stream, value.m_iLastTurnRaided, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnHired, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnBribed, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnIncited, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnRansomed, version, 15, -1);
    return stream;
}

// Linux XP2 RVA 0x2824c40
OStream& operator<<(OStream& stream, const GameCore::Barbarian::Instance& value) {
    stream << CurrentVersion_Barbarian_Instance;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_tribeName),
                     GameCore::Definitions::GetBarbarianTribeNameDefinitions());
    stream << value.m_tribeIndex;
    stream << value.m_campLocation;
    stream << value.m_living;
    stream << value.m_rampageTarget;
    stream << value.m_boldness;
    stream << value.m_maxNumScouts;
    stream << value.m_curNumScouts;
    stream << value.m_turnsSinceScoutDeath;
    stream << value.m_maxStandardMilitaryUnits;
    stream << value.m_numStandardMilitaryUnits;
    stream << value.m_turnsSinceLastWarriorSpawn;
    stream << value.m_percentRangedUnits;
    stream << value.m_turnsBetweenWarriorSpawn;
    stream << value.m_requiredMeleeSpawn;
    stream << value.m_requiredRangedSpawn;
    stream << value.m_requiredSiegeSpawn;
    stream << value.m_requiredSupportSpawn;
    stream << value.m_neededUnitTags;
    stream << value.m_scoutingBehaviorTree;
    stream << value.m_raidingBehaviorTree;
    stream << value.m_cityAttackBehaviorTree;
    stream << value.m_scoutedCities;
    stream << value.m_raidedCities;
    stream << value.m_raidingScore;
    stream << value.m_turnsInEnemyTerritory;
    stream << value.m_kProperties;
    stream << value.m_clanTechs;
    stream << value.m_iTechStealTurnsCooldown;
    stream << value.m_iConversionPoints;
    stream << value.m_aPlayerBribeTurnsRemaining;
    stream << value.m_aClanPlayerStats;
    stream << value.m_aInciteTargets;
    return stream;
}

// Linux XP2 RVA 0x2824e50
IStream& operator>>(IStream& stream, GameCore::Barbarian::Instance& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_tribeName = static_cast<GameCore::BarbarianNameTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBarbarianTribeNameDefinitions()));
    stream >> value.m_tribeIndex;
    stream >> value.m_campLocation;
    stream >> value.m_living;
    ReadVersioned(stream, value.m_rampageTarget, version, 8, GameCore::PlayerTypes(-1));
    stream >> value.m_boldness;
    stream >> value.m_maxNumScouts;
    stream >> value.m_curNumScouts;
    stream >> value.m_turnsSinceScoutDeath;
    ReadVersioned(stream, value.m_maxStandardMilitaryUnits, version, 6, 0);
    ReadVersioned(stream, value.m_numStandardMilitaryUnits, version, 6, 0);
    stream >> value.m_turnsSinceLastWarriorSpawn;
    stream >> value.m_percentRangedUnits;
    stream >> value.m_turnsBetweenWarriorSpawn;
    ReadVersioned(stream, value.m_requiredMeleeSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_requiredRangedSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_requiredSiegeSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_requiredSupportSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_neededUnitTags, version, 7, value.m_neededUnitTags);
    stream >> value.m_scoutingBehaviorTree;
    stream >> value.m_raidingBehaviorTree;
    ReadVersioned(stream, value.m_cityAttackBehaviorTree, version, 4, GameCore::INVALID_ID);
    stream >> value.m_scoutedCities;
    ReadVersioned(stream, value.m_raidedCities, version, 5, value.m_raidedCities);
    value.m_raidingScore = 0;
    value.m_turnsInEnemyTerritory = 0;
    ReadVersioned(stream, value.m_raidingScore, version, 2, 0);
    ReadVersioned(stream, value.m_turnsInEnemyTerritory, version, 2, 0);
    ReadVersioned(stream, value.m_kProperties, version, 11, value.m_kProperties);
    ReadVersioned(stream, value.m_clanTechs, version, 9, value.m_clanTechs);
    ReadVersioned(stream, value.m_iTechStealTurnsCooldown, version, 9, -1);
    ReadVersioned(stream, value.m_iConversionPoints, version, 10, 0);
    ReadVersioned(stream, value.m_aPlayerBribeTurnsRemaining, version, 12,
                  value.m_aPlayerBribeTurnsRemaining);
    ReadVersioned(stream, value.m_aClanPlayerStats, version, 13, value.m_aClanPlayerStats);
    ReadVersioned(stream, value.m_aInciteTargets, version, 14, value.m_aInciteTargets);
    return stream;
}

} // namespace Serialization

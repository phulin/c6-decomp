#pragma once
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::AI::ArmyKnowledge& value) {
    const unsigned int version = 4;
    stream << version;
    const bool hasUnits = value.m_armySize.size() != 0;
    stream << hasUnits;
    if (hasUnits) {
        WriteIndexHashArray(stream, &value.m_armySize.front(), GameCore::Definitions::GetUnitDefinitions());
    }
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Barbarian::UniqueUnitClaimData& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnitType;
    stream >> value.m_iTribeIndex;
    stream >> value.m_iTurnClaimed;
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::Congress::ResolutionTarget& value) {
    const int version = 1;
    stream << version;
    return value.Write(stream);
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Game::Economic::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_aPlayerControlledResources;
    stream >> value.m_aResourceMonopolies;
    stream >> value.m_aPlayerIndustries;
    stream >> value.m_aPlayerCorporations;
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Game::SecretSocietyManager& value) {
    int version;
    stream >> version;
    stream >> value.m_vSecretSocieties.edit();
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::HeroClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetHeroClassDefinitions());
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::HeroClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HeroClassTypes>(HashToIndex(hash, GameCore::Definitions::GetHeroClassDefinitions()));
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::Map::FeatureLayout& value) {
    stream << value.m_uiLowestPlot;
    stream << value.m_kPlots;
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Map::FeatureLayout& value) {
    stream >> value.m_uiLowestPlot;
    stream >> value.m_kPlots;
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::Notifications::Types& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Notifications::Types& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::Notifications::Types>(raw);
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::Notifications::Severity::Types& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Notifications::Severity::Types& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::Notifications::Severity::Types>(raw);
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::Player::CasusBelliData& value) {
    int version;
    stream >> version;
    stream >> value.m_bColonialWar;
    stream >> value.m_bHolyWar;
    stream >> value.m_bLiberationWar;
    stream >> value.m_bProtectorateWar;
    stream >> value.m_bReconquestWar;
    stream >> value.m_bTerritorialWar;
    ReadVersioned(stream, value.m_bGoldenAgeWar, version, 31, false);
    ReadVersioned(stream, value.m_bRetributionWar, version, 35, false);
    ReadVersioned(stream, value.m_bIdeologicalWar, version, 35, false);
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::RelicSource& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::RelicSource& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::RelicSource>(raw);
    return stream;
}
}
namespace Serialization {
inline OStream& operator<<(OStream& stream, const GameCore::SecretSocietyTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetSecretSocietyDefinitions());
    return stream;
}
}
namespace Serialization {
inline IStream& operator>>(IStream& stream, GameCore::SecretSocietyTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::SecretSocietyTypes>(HashToIndex(hash, GameCore::Definitions::GetSecretSocietyDefinitions()));
    return stream;
}
}

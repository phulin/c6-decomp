#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Civilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Civilization::SetRandomCityNameDepth(int32 randomCityNameDepth) {
    this->m_RandomCityNameDepth = randomCityNameDepth;
}
inline int32 GameCore::Definition::Civilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Civilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Civilization::GetRandomCityNameDepth() const {
    return m_RandomCityNameDepth;
}
namespace GameCore::Definition {
inline const char * Civilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
inline void Civilization::SetAdjective(const char * adjective) {
    if (adjective) {
        m_Adjective = adjective;
    } else {
        m_Adjective.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Civilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Civilization::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Civilization::SetStartingCivilizationLevelType(const char * startingCivilizationLevelType) {
    if (startingCivilizationLevelType) {
        m_StartingCivilizationLevelType = startingCivilizationLevelType;
    } else {
        m_StartingCivilizationLevelType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Civilization::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Civilization::GetTypeName() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Civilization::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Civilization::GetDescription() const { return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Civilization::GetAdjective() const { return m_Adjective.c_str(); }
}
namespace GameCore::Definition {
inline void Civilization::SetCitizenNameCollection(CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    m_CitizenNameCollection = std::move(citizenNameCollection);
}
}
namespace GameCore::Definition {
inline void Civilization::SetCityNameCollection(CityNameReferenceCollection && cityNameCollection) {
    m_CityNameCollection = std::move(cityNameCollection);
}
}
namespace GameCore::Definition {
inline const ReligionReferenceCollection & Civilization::GetReligionCollection() const {
    return m_ReligionCollection;
}
}
namespace GameCore::Definition {
inline void Civilization::SetReligionCollection(ReligionReferenceCollection && religionCollection) {
    m_ReligionCollection = std::move(religionCollection);
}
}
namespace GameCore::Definition {
inline void Civilization::SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection);
}
}
namespace GameCore::Definition {
inline void Civilization::SetStartBiasResourceCollection(StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    m_StartBiasResourceCollection = std::move(startBiasResourceCollection);
}
}
namespace GameCore::Definition {
inline void Civilization::SetStartBiasRiverCollection(StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    m_StartBiasRiverCollection = std::move(startBiasRiverCollection);
}
}
namespace GameCore::Definition {
inline void Civilization::SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection);
}
}
namespace GameCore::Definition {
inline void Civilization::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}
}

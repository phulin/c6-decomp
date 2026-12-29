#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Civilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_RandomCityNameDepth;
    ::String::Basic m_Adjective;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_StartingCivilizationLevelType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Ethnicity;
    ::String::Basic m_Name;
    GameCore::Definition::CivilizationCitizenNameReferenceCollection m_CitizenNameCollection;
    GameCore::Definition::CityNameReferenceCollection m_CityNameCollection;
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;
    GameCore::Definition::StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection;
    GameCore::Definition::StartBiasResourceReferenceCollection m_StartBiasResourceCollection;
    GameCore::Definition::StartBiasRiverReferenceCollection m_StartBiasRiverCollection;
    GameCore::Definition::StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection;
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;
public:
    // XP2 declaration 0x2229950
    Civilization() = default;
    // XP2 declaration 0x2279d90
    // XP2 declaration 0x2279e40
    Civilization(const GameCore::Definition::Civilization &);
    Civilization(GameCore::Definition::Civilization &&);
    GameCore::Definition::Civilization & operator=(const GameCore::Definition::Civilization &);
    GameCore::Definition::Civilization & operator=(GameCore::Definition::Civilization &&);
    // XP2 declaration 0x2289700
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2229a80
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x25e6f70
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b7500
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fce710
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b360
    const char * GetTypeName() const;
    // XP2 declaration 0x28e8a60
    const char * GetAdjective() const;
    // XP2 declaration 0x21ef930
    void SetAdjective(const char * adjective);
    // XP2 declaration 0x1fce2b0
    const char * GetCivilizationType() const;
    // XP2 declaration 0x263d690
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x21ef950
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x28e8a20
    const char * GetDescription() const;
    // XP2 declaration 0x21ef990
    void SetDescription(const char * description);
    const char * GetEthnicity() const;
    // XP2 declaration 0x21ef9f0
    void SetEthnicity(const char * ethnicity);
    // XP2 declaration 0x264cfe0
    const char * GetName() const;
    // XP2 declaration 0x21efa50
    void SetName(const char * name);
    // XP2 declaration 0x2a02110
    int32 GetRandomCityNameDepth() const;
    // XP2 declaration 0x2229a90
    void SetRandomCityNameDepth(int32 randomCityNameDepth);
    // XP2 declaration 0x28e8a50
    const char * GetStartingCivilizationLevelType() const;
    // XP2 declaration 0x21efa70
    void SetStartingCivilizationLevelType(const char * startingCivilizationLevelType);
    // XP2 declaration 0x29b3640
    const GameCore::Definition::CivilizationCitizenNameReferenceCollection & GetCitizenNameCollection() const;
    // XP2 declaration 0x22899e0
    void SetCitizenNameCollection(GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
    const GameCore::Definition::CityNameReferenceCollection & GetCityNameCollection() const;
    // XP2 declaration 0x2289d60
    void SetCityNameCollection(GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
    // XP2 declaration 0x217a4a0
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
    // XP2 declaration 0x228a0e0
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    const GameCore::Definition::StartBiasFeatureReferenceCollection & GetStartBiasFeatureCollection() const;
    // XP2 declaration 0x228a460
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    const GameCore::Definition::StartBiasResourceReferenceCollection & GetStartBiasResourceCollection() const;
    // XP2 declaration 0x228a7e0
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    const GameCore::Definition::StartBiasRiverReferenceCollection & GetStartBiasRiverCollection() const;
    // XP2 declaration 0x228ab60
    void SetStartBiasRiverCollection(GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
    const GameCore::Definition::StartBiasTerrainReferenceCollection & GetStartBiasTerrainCollection() const;
    // XP2 declaration 0x228aee0
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    // XP2 declaration 0x2425a00
    const GameCore::Definition::TraitReferenceCollection & GetTraitCollection() const;
    // XP2 declaration 0x228afa0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231b330
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }

namespace GameCore::Definition {

class CivilizationCollectionBuilder {
public:
    // XP2 declaration 0x21efa90
    static GameCore::Definition::Civilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efbf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21efc00
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x263d690
inline uint32 Civilization::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x1fce710
inline uint32 GameCore::Definition::Civilization::GetTypeHash() const {
    return m_CivilizationTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x25e6f70
inline uint32 Civilization::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x28e8a50
inline const char* Civilization::GetStartingCivilizationLevelType() const {
    return m_StartingCivilizationLevelType.c_str();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x2425a00
inline const TraitReferenceCollection & Civilization::GetTraitCollection() const {
    return m_TraitCollection;
}

// Linux XP2 RVA 0x29b3640
inline const CivilizationCitizenNameReferenceCollection & Civilization::GetCitizenNameCollection() const {
    return m_CitizenNameCollection;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21efc10
void ResolveReferences_CivilizationCitizenNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::CivilizationCitizenNameCollection & civilizationCitizenNameDefinitions);
// XP2 declaration 0x21efc20
void ResolveReferences_CivilizationCityNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::CityNameCollection & cityNameDefinitions);
// XP2 declaration 0x21efc30
void ResolveReferences_CivilizationReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::ReligionCollection & religionDefinitions);
// XP2 declaration 0x21efc40
void ResolveReferences_CivilizationStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::StartBiasFeatureCollection & startBiasFeatureDefinitions);
// XP2 declaration 0x21efc50
void ResolveReferences_CivilizationStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::StartBiasResourceCollection & startBiasResourceDefinitions);
// XP2 declaration 0x21efc60
void ResolveReferences_CivilizationStartBiasRiverCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::StartBiasRiverCollection & startBiasRiverDefinitions);
// XP2 declaration 0x21efc70
void ResolveReferences_CivilizationStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::StartBiasTerrainCollection & startBiasTerrainDefinitions);
// XP2 declaration 0x21efc80
void ResolveReferences_CivilizationTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & civilization, const GameCore::Definition::TraitCollection & traitDefinitions);

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition

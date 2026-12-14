#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Civilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x217a4a0
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
    // XP2 declaration 0x21ef930
    void SetAdjective(const char * adjective);
    // XP2 declaration 0x21ef950
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21ef990
    void SetDescription(const char * description);
    // XP2 declaration 0x21ef9f0
    void SetEthnicity(const char * ethnicity);
    // XP2 declaration 0x21efa50
    void SetName(const char * name);
    // XP2 declaration 0x21efa70
    void SetStartingCivilizationLevelType(const char * startingCivilizationLevelType);
    // XP2 declaration 0x2229950
    Civilization();
    // XP2 declaration 0x2229a80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2229a90
    void SetRandomCityNameDepth(int32_t randomCityNameDepth);
    // XP2 declaration 0x2279d90
    // XP2 declaration 0x2279e40
    virtual ~Civilization();
    // XP2 declaration 0x2289700
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22899e0
    void SetCitizenNameCollection(GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
    // XP2 declaration 0x2289d60
    void SetCityNameCollection(GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
    // XP2 declaration 0x228a0e0
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    // XP2 declaration 0x228a460
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    // XP2 declaration 0x228a7e0
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    // XP2 declaration 0x228ab60
    void SetStartBiasRiverCollection(GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
    // XP2 declaration 0x228aee0
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    // XP2 declaration 0x228afa0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x22b7500
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b330
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivilizationTypeHash;  // 0x18
    int32_t m_RandomCityNameDepth;  // 0x1c
    String::Basic m_Adjective;  // 0x20
    String::Basic m_CivilizationType;  // 0x28
    String::Basic m_StartingCivilizationLevelType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Ethnicity;  // 0x48
    String::Basic m_Name;  // 0x58
    GameCore::Definition::CivilizationCitizenNameReferenceCollection m_CitizenNameCollection;  // 0x60
    GameCore::Definition::CityNameReferenceCollection m_CityNameCollection;  // 0x78
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;  // 0x90
    GameCore::Definition::StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection;  // 0xa8
    GameCore::Definition::StartBiasResourceReferenceCollection m_StartBiasResourceCollection;  // 0xc0
    GameCore::Definition::StartBiasRiverReferenceCollection m_StartBiasRiverCollection;  // 0xd8
    GameCore::Definition::StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection;  // 0xf0
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;  // 0x108
};

} // namespace xp2::GameCore::Definition

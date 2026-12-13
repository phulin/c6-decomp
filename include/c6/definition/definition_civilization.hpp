#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Civilization : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivilizationTypeHash{};
    std::int32_t m_RandomCityNameDepth{};

    // Linux XP2 RVA 0x263d690
    [[nodiscard]] std::uint32_t GetCivilizationTypeHash() const { return m_CivilizationTypeHash; }
    // Linux XP2 RVA 0x25e6f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2a02110
    [[nodiscard]] std::int32_t GetRandomCityNameDepth() const { return m_RandomCityNameDepth; }
    // Linux XP2 RVA 0x1fce710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivilizationTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Civilization
    // XP2 declaration 0x2229950
    Civilization();
    // XP2 declaration 0x2279d90
    // XP2 declaration 0x2279e40
    virtual ~Civilization();  // virtual slot 0
    // No separate body
    Civilization(const GameCore::Definition::Civilization &);
    // No separate body
    Civilization(GameCore::Definition::Civilization &&);
    // No separate body
    GameCore::Definition::Civilization & operator=(const GameCore::Definition::Civilization &);
    // No separate body
    GameCore::Definition::Civilization & operator=(GameCore::Definition::Civilization &&);
    // XP2 declaration 0x2289700
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2229a80
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22b7500
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b360  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x28e8a60  stock definition
    const char * GetAdjective() const;
    // XP2 declaration 0x21ef930
    void SetAdjective(const char * adjective);
    // XP2 declaration 0x1fce2b0  stock definition
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21ef950
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x28e8a20
    const char * GetDescription() const;
    // XP2 declaration 0x21ef990
    void SetDescription(const char * description);
    // No separate body
    const char * GetEthnicity() const;
    // XP2 declaration 0x21ef9f0
    void SetEthnicity(const char * ethnicity);
    // XP2 declaration 0x264cfe0
    const char * GetName() const;
    // XP2 declaration 0x21efa50
    void SetName(const char * name);
    // XP2 declaration 0x2229a90
    void SetRandomCityNameDepth(int32 randomCityNameDepth);
    // XP2 declaration 0x28e8a50  stock definition
    const char * GetStartingCivilizationLevelType() const;
    // XP2 declaration 0x21efa70
    void SetStartingCivilizationLevelType(const char * startingCivilizationLevelType);
    // XP2 declaration 0x29b3640  stock definition
    const GameCore::Definition::CivilizationCitizenNameReferenceCollection & GetCitizenNameCollection() const;
    // XP2 declaration 0x22899e0
    void SetCitizenNameCollection(GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
    // No separate body
    const GameCore::Definition::CityNameReferenceCollection & GetCityNameCollection() const;
    // XP2 declaration 0x2289d60
    void SetCityNameCollection(GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
    // XP2 declaration 0x217a4a0
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
    // XP2 declaration 0x228a0e0
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    // No separate body
    const GameCore::Definition::StartBiasFeatureReferenceCollection & GetStartBiasFeatureCollection() const;
    // XP2 declaration 0x228a460
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    // No separate body
    const GameCore::Definition::StartBiasResourceReferenceCollection & GetStartBiasResourceCollection() const;
    // XP2 declaration 0x228a7e0
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    // No separate body
    const GameCore::Definition::StartBiasRiverReferenceCollection & GetStartBiasRiverCollection() const;
    // XP2 declaration 0x228ab60
    void SetStartBiasRiverCollection(GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
    // No separate body
    const GameCore::Definition::StartBiasTerrainReferenceCollection & GetStartBiasTerrainCollection() const;
    // XP2 declaration 0x228aee0
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    // XP2 declaration 0x2425a00  stock definition
    const GameCore::Definition::TraitReferenceCollection & GetTraitCollection() const;
    // XP2 declaration 0x228afa0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231b330
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Adjective;  // offset 0x20
    String::Basic m_CivilizationType;  // offset 0x28
    String::Basic m_StartingCivilizationLevelType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Ethnicity;  // offset 0x48
    String::Basic m_Name;  // offset 0x58
    GameCore::Definition::CivilizationCitizenNameReferenceCollection m_CitizenNameCollection;  // offset 0x60
    GameCore::Definition::CityNameReferenceCollection m_CityNameCollection;  // offset 0x78
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;  // offset 0x90
    GameCore::Definition::StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection;  // offset 0xa8
    GameCore::Definition::StartBiasResourceReferenceCollection m_StartBiasResourceCollection;  // offset 0xc0
    GameCore::Definition::StartBiasRiverReferenceCollection m_StartBiasRiverCollection;  // offset 0xd8
    GameCore::Definition::StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection;  // offset 0xf0
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;  // offset 0x108
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationCitizenNameCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName> > {
public:
    // XP2 declaration 0x22896d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289790
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationCityNameCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName> > {
public:
    // XP2 declaration 0x2289a80
    static const char * GetPropertySql();
    // XP2 declaration 0x2289b10
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCollectionBuilder
namespace GameCore::Definition {
class CivilizationCollectionBuilder {
public:
    // XP2 declaration 0x21efa90
    static GameCore::Definition::Civilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efbf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21efc00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationReligionCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
public:
    // XP2 declaration 0x2289e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2289e90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
public:
    // XP2 declaration 0x228a180
    static const char * GetPropertySql();
    // XP2 declaration 0x228a210
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
public:
    // XP2 declaration 0x228a500
    static const char * GetPropertySql();
    // XP2 declaration 0x228a590
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationStartBiasRiverCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> > {
public:
    // XP2 declaration 0x228a880
    static const char * GetPropertySql();
    // XP2 declaration 0x228a910
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationStartBiasTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> > {
public:
    // XP2 declaration 0x228ac00
    static const char * GetPropertySql();
    // XP2 declaration 0x228ac90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationTraitCollectionPropertyBuilder
namespace GameCore::Definition {
class CivilizationTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x228af80
    static const char * GetPropertySql();
    // XP2 declaration 0x228af90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::TraitReferenceCollection && traitCollection);
};
}
#endif // XP2 scaffold

#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Civilization : public IProperties {
public:
    std::string m_Adjective{};
    std::string m_CivilizationType{};
    std::string m_StartingCivilizationLevelType{};
    std::optional<std::string> m_Description{};
    std::string m_Name{};
    DefinitionReferenceCollection<CivilizationCitizenName> m_CitizenNameCollection{};
    DefinitionReferenceCollection<Trait> m_TraitCollection{};

    // Linux XP2 RVA 0x28e8a60
    [[nodiscard]] const char* GetAdjective() const { return m_Adjective.c_str(); }
    // Linux XP2 RVA 0x29b3640
    [[nodiscard]] const DefinitionReferenceCollection<CivilizationCitizenName>& GetCitizenNameCollection() const { return m_CitizenNameCollection; }
    // Linux XP2 RVA 0x1fce2b0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x28e8a20
    [[nodiscard]] const char* GetDescription() const { return m_Description ? m_Description->c_str() : nullptr; }
    // Linux XP2 RVA 0x264cfe0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x28e8a50
    [[nodiscard]] const char* GetStartingCivilizationLevelType() const { return m_StartingCivilizationLevelType.c_str(); }
    // Linux XP2 RVA 0x2425a00
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& GetTraitCollection() const { return m_TraitCollection; }
    // Linux XP2 RVA 0x231b360
    [[nodiscard]] const char* GetTypeName() const { return m_CivilizationType.c_str(); }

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
    // XP2 declaration 0x21ef930
    void SetAdjective(const char * adjective);
    // XP2 declaration 0x21ef950
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21ef990
    void SetDescription(const char * description);
    // No separate body
    const char * GetEthnicity() const;
    // XP2 declaration 0x21ef9f0
    void SetEthnicity(const char * ethnicity);
    // XP2 declaration 0x21efa50
    void SetName(const char * name);
    // XP2 declaration 0x2229a90
    void SetRandomCityNameDepth(int32 randomCityNameDepth);
    // XP2 declaration 0x21efa70
    void SetStartingCivilizationLevelType(const char * startingCivilizationLevelType);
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
    // XP2 declaration 0x228afa0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231b330
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Ethnicity;  // offset 0x48
    GameCore::Definition::CityNameReferenceCollection m_CityNameCollection;  // offset 0x78
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;  // offset 0x90
    GameCore::Definition::StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection;  // offset 0xa8
    GameCore::Definition::StartBiasResourceReferenceCollection m_StartBiasResourceCollection;  // offset 0xc0
    GameCore::Definition::StartBiasRiverReferenceCollection m_StartBiasRiverCollection;  // offset 0xd8
    GameCore::Definition::StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection;  // offset 0xf0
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

#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Era : public IProperties {
public:
    std::string m_EraType{};
    std::string m_Name{};
    DefinitionReferenceCollection<BonusMinorStartingUnit> m_BonusMinorStartingUnitCollection{};
    DefinitionReferenceCollection<Civic> m_CivicCollectionReference{};
    DefinitionReferenceCollection<MajorStartingUnit> m_MajorStartingUnitCollection{};
    DefinitionReferenceCollection<StartingBuilding> m_StartingBuildingCollection{};
    DefinitionReferenceCollection<StartingBoostedCivic> m_StartingCivicBoostedCollection{};
    DefinitionReferenceCollection<StartingCivic> m_StartingCivicCollection{};
    DefinitionReferenceCollection<StartingGovernment> m_StartingGovernmentCollection{};
    DefinitionReferenceCollection<StartingBoostedTechnology> m_StartingTechnologyBoostedCollection{};
    DefinitionReferenceCollection<Technology> m_TechCollectionReference{};

    // Linux XP2 RVA 0x2b2c3c0
    [[nodiscard]] const DefinitionReferenceCollection<BonusMinorStartingUnit>& GetBonusMinorStartingUnitCollection() const { return m_BonusMinorStartingUnitCollection; }
    // Linux XP2 RVA 0x20e0130
    [[nodiscard]] const DefinitionReferenceCollection<Civic>& GetCivicCollectionReference() const { return m_CivicCollectionReference; }
    // Linux XP2 RVA 0x2b2c2e0
    [[nodiscard]] const DefinitionReferenceCollection<MajorStartingUnit>& GetMajorStartingUnitCollection() const { return m_MajorStartingUnitCollection; }
    // Linux XP2 RVA 0x278e9d0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2b2c640
    [[nodiscard]] const DefinitionReferenceCollection<StartingBuilding>& GetStartingBuildingCollection() const { return m_StartingBuildingCollection; }
    // Linux XP2 RVA 0x2b2c510
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedCivic>& GetStartingCivicBoostedCollection() const { return m_StartingCivicBoostedCollection; }
    // Linux XP2 RVA 0x2b2c4c0
    [[nodiscard]] const DefinitionReferenceCollection<StartingCivic>& GetStartingCivicCollection() const { return m_StartingCivicCollection; }
    // Linux XP2 RVA 0x2b2c470
    [[nodiscard]] const DefinitionReferenceCollection<StartingGovernment>& GetStartingGovernmentCollection() const { return m_StartingGovernmentCollection; }
    // Linux XP2 RVA 0x2b2c550
    [[nodiscard]] const DefinitionReferenceCollection<StartingBoostedTechnology>& GetStartingTechnologyBoostedCollection() const { return m_StartingTechnologyBoostedCollection; }
    // Linux XP2 RVA 0x20dfcd0
    [[nodiscard]] const DefinitionReferenceCollection<Technology>& GetTechCollectionReference() const { return m_TechCollectionReference; }
    // Linux XP2 RVA 0x20e2c20
    [[nodiscard]] const char* GetTypeName() const { return m_EraType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_ChronologyIndex{};
    std::int32_t m_EmbarkedUnitStrength{};
    std::int32_t m_GreatPersonBaseCost{};
    std::int32_t m_WarmongerPoints{};

    // Linux XP2 RVA 0x20368d0
    [[nodiscard]] std::int32_t GetChronologyIndex() const { return m_ChronologyIndex; }
    // Linux XP2 RVA 0x2059240
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c2c4c0
    [[nodiscard]] std::int32_t GetEmbarkedUnitStrength() const { return m_EmbarkedUnitStrength; }
    // Linux XP2 RVA 0x24226e0
    [[nodiscard]] std::uint32_t GetEraTypeHash() const { return m_EraTypeHash; }
    // Linux XP2 RVA 0x29d4280
    [[nodiscard]] std::int32_t GetGreatPersonBaseCost() const { return m_GreatPersonBaseCost; }
    // Linux XP2 RVA 0x21df1a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }
    // Linux XP2 RVA 0x28e1270
    [[nodiscard]] std::int32_t GetWarmongerPoints() const { return m_WarmongerPoints; }

#if 0 // XP2 scaffold
// GameCore::Definition::Era
    // XP2 declaration 0x22320c0
    Era();
    // XP2 declaration 0x227b7f0
    // XP2 declaration 0x227b8c0
    virtual ~Era();  // virtual slot 0
    // No separate body
    Era(const GameCore::Definition::Era &);
    // No separate body
    Era(GameCore::Definition::Era &&);
    // No separate body
    GameCore::Definition::Era & operator=(const GameCore::Definition::Era &);
    // No separate body
    GameCore::Definition::Era & operator=(GameCore::Definition::Era &&);
    // XP2 declaration 0x22841e0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2232220
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22c8490
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2232230
    void SetChronologyIndex(int32 chronologyIndex);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f7a10
    void SetDescription(const char * description);
    // XP2 declaration 0x2232240
    void SetEmbarkedUnitStrength(int32 embarkedUnitStrength);
    // No separate body
    const char * GetEraCivicBackgroundTexture() const;
    // XP2 declaration 0x21f7a70
    void SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture);
    // No separate body
    int32 GetEraCivicBackgroundTextureOffsetX() const;
    // XP2 declaration 0x2232250
    void SetEraCivicBackgroundTextureOffsetX(int32 eraCivicBackgroundTextureOffsetX);
    // No separate body
    const char * GetEraTechBackgroundTexture() const;
    // XP2 declaration 0x21f7ad0
    void SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture);
    // No separate body
    int32 GetEraTechBackgroundTextureOffsetX() const;
    // XP2 declaration 0x2232260
    void SetEraTechBackgroundTextureOffsetX(int32 eraTechBackgroundTextureOffsetX);
    // XP2 declaration 0x21e3c50
    const char * GetEraType() const;
    // XP2 declaration 0x21f7b30
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232270
    void SetGreatPersonBaseCost(int32 greatPersonBaseCost);
    // XP2 declaration 0x21f7b70
    void SetName(const char * name);
    // No separate body
    GameCore::Optional<int> GetTechTreeLayoutMethod() const;
    // XP2 declaration 0x2232280
    void SetTechTreeLayoutMethod(const GameCore::Optional<int> & techTreeLayoutMethod);
    // XP2 declaration 0x2bf1ea0
    const char * GetWarmongerLevelDescription() const;
    // XP2 declaration 0x21f7b90
    void SetWarmongerLevelDescription(const char * warmongerLevelDescription);
    // XP2 declaration 0x2232290
    void SetWarmongerPoints(int32 warmongerPoints);
    // XP2 declaration 0x2290f30
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x2291250
    void SetCivicCollectionReference(GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
    // XP2 declaration 0x22915d0
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2291690
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x2291980
    void SetStartingCivicBoostedCollection(GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
    // XP2 declaration 0x2291a40
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    // No separate body
    const GameCore::Definition::StartEraReferenceCollection & GetStartingEraCollection() const;
    // XP2 declaration 0x2291d30
    void SetStartingEraCollection(GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
    // XP2 declaration 0x22920b0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x2292430
    void SetStartingTechnologyBoostedCollection(GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
    // XP2 declaration 0x2292750
    void SetTechCollectionReference(GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
    // XP2 declaration 0x231bda0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_EraCivicBackgroundTextureOffsetX;  // offset 0x24
    int32 m_EraTechBackgroundTextureOffsetX;  // offset 0x28
    GameCore::Optional<int> m_TechTreeLayoutMethod;  // offset 0x34
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EraCivicBackgroundTexture;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EraTechBackgroundTexture;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_WarmongerLevelDescription;  // offset 0x80
    GameCore::Definition::StartEraReferenceCollection m_StartingEraCollection;  // offset 0x120
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class EraBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2290c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2290cf0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraCivicCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class EraCivicCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraCivicCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic> > {
public:
    // XP2 declaration 0x2290fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291010
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraCollectionBuilder
namespace GameCore::Definition {
class EraCollectionBuilder {
public:
    // XP2 declaration 0x21f7bf0
    static GameCore::Definition::Era * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7e90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class EraMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x22912f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291380
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class EraStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x2291670
    static const char * GetPropertySql();
    // XP2 declaration 0x2291680
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder
namespace GameCore::Definition {
class EraStartingCivicBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> > {
public:
    // XP2 declaration 0x22916a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291730
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraStartingCivicCollectionPropertyBuilder
namespace GameCore::Definition {
class EraStartingCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
public:
    // XP2 declaration 0x2291a20
    static const char * GetPropertySql();
    // XP2 declaration 0x2291a30
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraStartingEraCollectionPropertyBuilder
namespace GameCore::Definition {
class EraStartingEraCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> > {
public:
    // XP2 declaration 0x2291a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2291ae0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder
namespace GameCore::Definition {
class EraStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
public:
    // XP2 declaration 0x2291dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291e60
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder
namespace GameCore::Definition {
class EraStartingTechnologyBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> > {
public:
    // XP2 declaration 0x2292150
    static const char * GetPropertySql();
    // XP2 declaration 0x22921e0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EraTechCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class EraTechCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> > {
public:
    // XP2 declaration 0x22924d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292510
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
};
}
#endif // XP2 scaffold

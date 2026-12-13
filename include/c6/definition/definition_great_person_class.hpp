#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GreatPersonClass : public IProperties {
public:
    std::optional<std::int32_t> m_MaxPlayerInstances{};
    std::string m_GreatPersonClassType{};
    std::string m_Name{};
    bool m_AvailableInTimeline{};
    bool m_GenerateDuplicateIndividuals{};
    const District* m_DistrictReference{};
    DefinitionReferenceCollection<ExcludedGreatPersonClass> m_ExclusionReference{};
    const PseudoYield* m_PseudoYieldReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x29d4110
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x29d3cc0
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedGreatPersonClass>& GetExclusionReference() const { return m_ExclusionReference; }
    // Linux XP2 RVA 0x26d76d0
    [[nodiscard]] const char* GetGreatPersonClassType() const { return m_GreatPersonClassType.c_str(); }
    // Linux XP2 RVA 0x2127c60
    [[nodiscard]] std::optional<std::int32_t> GetMaxPlayerInstances() const { return m_MaxPlayerInstances; }
    // Linux XP2 RVA 0x28e11b0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20ddcd0
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const { return m_PseudoYieldReference; }
    // Linux XP2 RVA 0x20e2c60
    [[nodiscard]] const char* GetTypeName() const { return m_GreatPersonClassType.c_str(); }
    // Linux XP2 RVA 0x29d3d30
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x27581d0
    [[nodiscard]] bool IsAvailableInTimeline() const { return m_AvailableInTimeline; }
    // Linux XP2 RVA 0x29d41b0
    [[nodiscard]] bool IsGenerateDuplicateIndividuals() const { return m_GenerateDuplicateIndividuals; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatPersonClassTypeHash{};
    std::uint32_t m_UnitTypeHash{};

    // Linux XP2 RVA 0x20a1080
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x29393b0
    [[nodiscard]] std::uint32_t GetGreatPersonClassTypeHash() const { return m_GreatPersonClassTypeHash; }
    // Linux XP2 RVA 0x20e2d20
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatPersonClassTypeHash; }
    // Linux XP2 RVA 0x2429d60
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClass
    // XP2 declaration 0x22376a0
    GreatPersonClass();
    // XP2 declaration 0x227cb90
    // XP2 declaration 0x227cc00
    virtual ~GreatPersonClass();  // virtual slot 0
    // No separate body
    GreatPersonClass(const GameCore::Definition::GreatPersonClass &);
    // No separate body
    GreatPersonClass(GameCore::Definition::GreatPersonClass &&);
    // No separate body
    GameCore::Definition::GreatPersonClass & operator=(const GameCore::Definition::GreatPersonClass &);
    // No separate body
    GameCore::Definition::GreatPersonClass & operator=(GameCore::Definition::GreatPersonClass &&);
    // XP2 declaration 0x2287690
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22377b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d7810
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetActionIcon() const;
    // XP2 declaration 0x21fc200
    void SetActionIcon(const char * actionIcon);
    // XP2 declaration 0x22377c0
    void SetIsAvailableInTimeline(bool availableInTimeline);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21fc220
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x22377d0
    void SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals);
    // XP2 declaration 0x21fc240
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2c970d0
    const char * GetIconString() const;
    // XP2 declaration 0x21fc280
    void SetIconString(const char * iconString);
    // XP2 declaration 0x22377e0
    void SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances);
    // XP2 declaration 0x21fc2a0
    void SetName(const char * name);
    // No separate body
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21fc2c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x21fc320
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2295b80
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2295e60
    void SetExclusionReference(GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
    // XP2 declaration 0x2295f20
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x2295f50
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231c6d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ActionIcon;  // offset 0x28
    String::Basic m_DistrictType;  // offset 0x30
    String::Basic m_IconString;  // offset 0x40
    String::Basic m_UnitType;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PseudoYieldType;  // offset 0x58
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassCollectionBuilder
namespace GameCore::Definition {
class GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21fc360
    static GameCore::Definition::GreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc580
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonClassDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b70
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonClassExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass> > {
public:
    // XP2 declaration 0x2295b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2295c20
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonClassPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f10
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f40
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold

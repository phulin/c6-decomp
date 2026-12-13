#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ExcludedDistrict : public IProperties {
public:
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2ae4820
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedDistrict
    // XP2 declaration 0x2233120
    ExcludedDistrict();
    // XP2 declaration 0x227bb50
    // XP2 declaration 0x227bb80
    virtual ~ExcludedDistrict();  // virtual slot 0
    // No separate body
    ExcludedDistrict(const GameCore::Definition::ExcludedDistrict &);
    // No separate body
    ExcludedDistrict(GameCore::Definition::ExcludedDistrict &&);
    // No separate body
    GameCore::Definition::ExcludedDistrict & operator=(const GameCore::Definition::ExcludedDistrict &);
    // No separate body
    GameCore::Definition::ExcludedDistrict & operator=(GameCore::Definition::ExcludedDistrict &&);
    // XP2 declaration 0x228e440
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2233180
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c9fe0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f8400
    void SetDistrictType(const char * districtType);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21f8420
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2292890
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231bea0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x18
    String::Basic m_TraitType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedDistrictCollectionBuilder
namespace GameCore::Definition {
class ExcludedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f8440
    static GameCore::Definition::ExcludedDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f84e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f84f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder
namespace GameCore::Definition {
class ExcludedDistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292850
    static const char * GetPropertySql();
    // XP2 declaration 0x2292880
    static void AssignProperty(GameCore::Definition::ExcludedDistrict * excludedDistrict, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

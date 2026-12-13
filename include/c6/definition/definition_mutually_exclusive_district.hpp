#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class MutuallyExclusiveDistrict : public IProperties {
public:
    const District* m_MutuallyExclusiveDistrictReference{};

    // Linux XP2 RVA 0x285fcd0
    [[nodiscard]] const District* GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrict
    // XP2 declaration 0x223f760
    MutuallyExclusiveDistrict();
    // XP2 declaration 0x227e1d0
    // XP2 declaration 0x227e200
    virtual ~MutuallyExclusiveDistrict();  // virtual slot 0
    // No separate body
    MutuallyExclusiveDistrict(const GameCore::Definition::MutuallyExclusiveDistrict &);
    // No separate body
    MutuallyExclusiveDistrict(GameCore::Definition::MutuallyExclusiveDistrict &&);
    // No separate body
    GameCore::Definition::MutuallyExclusiveDistrict & operator=(const GameCore::Definition::MutuallyExclusiveDistrict &);
    // No separate body
    GameCore::Definition::MutuallyExclusiveDistrict & operator=(GameCore::Definition::MutuallyExclusiveDistrict &&);
    // XP2 declaration 0x228eb40
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f7c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8b30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrict() const;
    // XP2 declaration 0x2203620
    void SetDistrict(const char * district);
    // No separate body
    const char * GetMutuallyExclusiveDistrict() const;
    // XP2 declaration 0x2203640
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    // No separate body
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2299eb0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2299ee0
    void SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x231d0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_District;  // offset 0x18
    String::Basic m_MutuallyExclusiveDistrict;  // offset 0x20
    const GameCore::Definition::District * m_DistrictReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder
namespace GameCore::Definition {
class MutuallyExclusiveDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2203660
    static GameCore::Definition::MutuallyExclusiveDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203710
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class MutuallyExclusiveDistrictDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ea0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ed0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
};
}
#endif // XP2 scaffold

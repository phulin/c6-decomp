#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class District_CitizenYieldChange : public IProperties {
public:
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6950
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6940
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChange
    // XP2 declaration 0x2230690
    District_CitizenYieldChange();
    // XP2 declaration 0x227b1e0
    // XP2 declaration 0x227b210
    virtual ~District_CitizenYieldChange();  // virtual slot 0
    // No separate body
    District_CitizenYieldChange(const GameCore::Definition::District_CitizenYieldChange &);
    // No separate body
    District_CitizenYieldChange(GameCore::Definition::District_CitizenYieldChange &&);
    // No separate body
    GameCore::Definition::District_CitizenYieldChange & operator=(const GameCore::Definition::District_CitizenYieldChange &);
    // No separate body
    GameCore::Definition::District_CitizenYieldChange & operator=(GameCore::Definition::District_CitizenYieldChange &&);
    // XP2 declaration 0x228e0c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22306f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3c50
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f57d0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2230700
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f57f0
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228fb70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x228fba0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    const GameCore::Definition::District * m_DistrictReference;  // offset 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChangeCollectionBuilder
namespace GameCore::Definition {
class District_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f5830
    static GameCore::Definition::District_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f58f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5900
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class District_CitizenYieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb60
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class District_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb90
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

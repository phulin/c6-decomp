#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DistrictReplace : public IProperties {
public:
    std::string m_ReplacesDistrictType{};
    const District* m_BaseDistrictReference{};
    const District* m_ReplacementDistrictReference{};

    // Linux XP2 RVA 0x20dd960
    [[nodiscard]] const District* GetBaseDistrictReference() const { return m_BaseDistrictReference; }
    // Linux XP2 RVA 0x20f32b0
    [[nodiscard]] const District* GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }
    // Linux XP2 RVA 0x2baaff0
    [[nodiscard]] const char* GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }

    std::uint32_t m_CivUniqueDistrictTypeHash{};

    // Linux XP2 RVA 0x2939440
    [[nodiscard]] std::uint32_t GetCivUniqueDistrictTypeHash() const { return m_CivUniqueDistrictTypeHash; }
    // Linux XP2 RVA 0x22c52c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivUniqueDistrictTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplace
    // XP2 declaration 0x222ffb0
    DistrictReplace();
    // XP2 declaration 0x227b0a0
    // XP2 declaration 0x227b0d0
    virtual ~DistrictReplace();  // virtual slot 0
    // No separate body
    DistrictReplace(const GameCore::Definition::DistrictReplace &);
    // No separate body
    DistrictReplace(GameCore::Definition::DistrictReplace &&);
    // No separate body
    GameCore::Definition::DistrictReplace & operator=(const GameCore::Definition::DistrictReplace &);
    // No separate body
    GameCore::Definition::DistrictReplace & operator=(GameCore::Definition::DistrictReplace &&);
    // XP2 declaration 0x228f240
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230010
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c4d90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231bb70
    const char * GetTypeName() const;
    // No separate body
    const char * GetCivUniqueDistrictType() const;
    // XP2 declaration 0x21f5320
    void SetCivUniqueDistrictType(const char * civUniqueDistrictType);
    // XP2 declaration 0x21f5360
    void SetReplacesDistrictType(const char * replacesDistrictType);
    // XP2 declaration 0x228f9d0
    void SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference);
    // XP2 declaration 0x228fa00
    void SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference);
    // XP2 declaration 0x231bb40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CivUniqueDistrictType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictReplaceBaseDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f990
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9c0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * baseDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplaceCollectionBuilder
namespace GameCore::Definition {
class DistrictReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21f5380
    static GameCore::Definition::DistrictReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5420
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5430
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictReplaceReplacementDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f9e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9f0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * replacementDistrictReference);
};
}
#endif // XP2 scaffold

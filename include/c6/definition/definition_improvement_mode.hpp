#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_MODE : public IProperties {
public:
    bool m_Industry{};

    // Linux XP2 RVA 0x264caa0
    [[nodiscard]] bool IsIndustry() const { return m_Industry; }

    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x22deee0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_MODE
    // XP2 declaration 0x223c050
    Improvement_MODE();
    // XP2 declaration 0x227d720
    // XP2 declaration 0x227d750
    virtual ~Improvement_MODE();  // virtual slot 0
    // No separate body
    Improvement_MODE(const GameCore::Definition::Improvement_MODE &);
    // No separate body
    Improvement_MODE(GameCore::Definition::Improvement_MODE &&);
    // No separate body
    GameCore::Definition::Improvement_MODE & operator=(const GameCore::Definition::Improvement_MODE &);
    // No separate body
    GameCore::Definition::Improvement_MODE & operator=(GameCore::Definition::Improvement_MODE &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223c090
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de9b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231cae0
    const char * GetTypeName() const;
    // XP2 declaration 0x264cab0
    bool IsCorporation() const;
    // XP2 declaration 0x223c0a0
    void SetIsCorporation(bool corporation);
    // No separate body
    const char * GetImprovementType() const;
    // No separate body
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2200150
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223c0b0
    void SetIsIndustry(bool industry);
    // XP2 declaration 0x231cab0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x20
    bool m_Corporation : 1;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_MODECollectionBuilder
namespace GameCore::Definition {
class Improvement_MODECollectionBuilder {
public:
    // XP2 declaration 0x2200190
    static GameCore::Definition::Improvement_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200260
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

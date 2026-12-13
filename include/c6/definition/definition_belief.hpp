#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Belief : public IProperties {
public:
    std::string m_BeliefType{};
    std::string m_Name{};

    // Linux XP2 RVA 0x2179690
    [[nodiscard]] const char* GetBeliefType() const { return m_BeliefType.c_str(); }
    // Linux XP2 RVA 0x242fbe0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x231aea0
    [[nodiscard]] const char* GetTypeName() const { return m_BeliefType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BeliefClassTypeHash{};
    std::uint32_t m_BeliefTypeHash{};

    // Linux XP2 RVA 0x29d4180
    [[nodiscard]] std::uint32_t GetBeliefClassTypeHash() const { return m_BeliefClassTypeHash; }
    // Linux XP2 RVA 0x20e9e70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20e90f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BeliefTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Belief
    // XP2 declaration 0x2222f20
    Belief();
    // XP2 declaration 0x2278bc0
    // XP2 declaration 0x2278c00
    virtual ~Belief();  // virtual slot 0
    // No separate body
    Belief(const GameCore::Definition::Belief &);
    // No separate body
    Belief(GameCore::Definition::Belief &&);
    // No separate body
    GameCore::Definition::Belief & operator=(const GameCore::Definition::Belief &);
    // No separate body
    GameCore::Definition::Belief & operator=(GameCore::Definition::Belief &&);
    // XP2 declaration 0x2284080
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222fb0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ae880
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBeliefClassType() const;
    // XP2 declaration 0x21eafe0
    void SetBeliefClassType(const char * beliefClassType);
    // No separate body
    uint32 GetBeliefTypeHash() const;
    // XP2 declaration 0x21eb020
    void SetBeliefType(const char * beliefType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21eb060
    void SetDescription(const char * description);
    // XP2 declaration 0x21eb080
    void SetName(const char * name);
    // XP2 declaration 0x2179670
    const GameCore::Definition::BeliefClass * GetBeliefClassTypeReference() const;
    // XP2 declaration 0x2284100
    void SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference);
    // XP2 declaration 0x231ae70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_BeliefClassType;  // offset 0x20
    String::Basic m_Description;  // offset 0x30
    const GameCore::Definition::BeliefClass * m_BeliefClassTypeReference;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder
namespace GameCore::Definition {
class BeliefBeliefClassTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284050
    static const char * GetPropertySql();
    // XP2 declaration 0x22840e0
    static void AssignProperty(GameCore::Definition::Belief * belief, const GameCore::Definition::BeliefClass * beliefClassTypeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BeliefCollectionBuilder
namespace GameCore::Definition {
class BeliefCollectionBuilder {
public:
    // XP2 declaration 0x21eb0a0
    static GameCore::Definition::Belief * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb190
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

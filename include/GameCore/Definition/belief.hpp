#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

public:
    // XP2 declaration 0x2179670
    const GameCore::Definition::BeliefClass * GetBeliefClassTypeReference() const;
    // XP2 declaration 0x21eafe0
    void SetBeliefClassType(const char * beliefClassType);
    // XP2 declaration 0x21eb020
    void SetBeliefType(const char * beliefType);
    // XP2 declaration 0x21eb060
    void SetDescription(const char * description);
    // XP2 declaration 0x21eb080
    void SetName(const char * name);
    // XP2 declaration 0x2222f20
    static void Construct();
    // XP2 declaration 0x2222fb0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278bc0
    // XP2 declaration 0x2278c00
    void Destruct();
    // XP2 declaration 0x2284080
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2284100
    void SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference);
    // XP2 declaration 0x22ae880
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ae70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}

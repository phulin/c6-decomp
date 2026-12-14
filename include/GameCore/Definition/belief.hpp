#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Belief : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BeliefClassTypeHash{};
    std::uint32_t m_BeliefTypeHash{};
    std::string m_BeliefClassType{};
    std::string m_BeliefType{};
    std::string m_Description{};
    std::string m_Name{};
    const BeliefClass* m_BeliefClassTypeReference{};

    // Linux XP2 RVA 0x2284080
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2222fb0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ae880
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2179670
    [[nodiscard]] const BeliefClass* GetBeliefClassTypeReference() const { return m_BeliefClassTypeReference; }
    // Linux XP2 RVA 0x2284100
    void SetBeliefClassTypeReference(const BeliefClass* beliefClassTypeReference) { m_BeliefClassTypeReference = beliefClassTypeReference; }

    // Linux XP2 RVA 0x2179690
    [[nodiscard]] const char* GetBeliefType() const { return m_BeliefType.c_str(); }
    // Linux XP2 RVA 0x242fbe0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x231aea0
    [[nodiscard]] const char* GetTypeName() const { return m_BeliefType.c_str(); }

    // Linux XP2 RVA 0x29d4180
    [[nodiscard]] std::uint32_t GetBeliefClassTypeHash() const { return m_BeliefClassTypeHash; }
    // Linux XP2 RVA 0x20e9e70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20e90f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BeliefTypeHash; }

    void SetBeliefClassType(const char * beliefClassType);
    void SetBeliefType(const char * beliefType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    Belief();
    ~Belief() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}

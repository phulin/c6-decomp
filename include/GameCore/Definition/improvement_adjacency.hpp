#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_Adjacency : public IProperties {
public:
    std::string m_ImprovementType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2296d30
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223b810
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22de090
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2298a20
    void SetYieldChangeReference(const Adjacency_YieldChange* yieldChangeReference) { m_YieldChangeReference = yieldChangeReference; }

    std::string m_YieldChangeId{};
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x2a41300
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
    // Linux XP2 RVA 0x21d5df0
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

    void SetImprovementType(const char * improvementType);
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x223b7b0
    static void Construct();
    // XP2 declaration 0x227d620
    // XP2 declaration 0x227d650
    void Destruct();
    // XP2 declaration 0x231ca60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_Adjacency : public IProperties {
public:
    std::string m_YieldChangeId{};
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x2a41300
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
    // Linux XP2 RVA 0x21d5df0
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

public:
    // XP2 declaration 0x21ffc60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21ffc80
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x223b7b0
    static void Construct();
    // XP2 declaration 0x223b810
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d620
    // XP2 declaration 0x227d650
    void Destruct();
    // XP2 declaration 0x2296d30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298a20
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x22de090
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

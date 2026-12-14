#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_Adjacency : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ffc60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21ffc80
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x223b7b0
    Improvement_Adjacency();
    // XP2 declaration 0x223b810
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d620
    // XP2 declaration 0x227d650
    virtual ~Improvement_Adjacency();
    // XP2 declaration 0x2296d30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298a20
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x22de090
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_YieldChangeId;  // 0x20
    const GameCore::Definition::Adjacency_YieldChange * m_YieldChangeReference;  // 0x28
};

} // namespace xp2::GameCore::Definition

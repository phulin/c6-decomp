#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Belief : public GameCore::Definition::IProperties {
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
    Belief();
    // XP2 declaration 0x2222fb0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278bc0
    // XP2 declaration 0x2278c00
    virtual ~Belief();
    // XP2 declaration 0x2284080
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2284100
    void SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference);
    // XP2 declaration 0x22ae880
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ae70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BeliefClassTypeHash;  // 0x18
    uint32_t m_BeliefTypeHash;  // 0x1c
    String::Basic m_BeliefClassType;  // 0x20
    String::Basic m_BeliefType;  // 0x28
    String::Basic m_Description;  // 0x30
    String::Basic m_Name;  // 0x38
    const GameCore::Definition::BeliefClass * m_BeliefClassTypeReference;  // 0x40
};

} // namespace xp2::GameCore::Definition

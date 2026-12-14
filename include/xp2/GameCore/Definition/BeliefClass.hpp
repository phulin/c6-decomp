#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BeliefClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2179680
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x21eb1b0
    void SetBeliefClassType(const char * beliefClassType);
    // XP2 declaration 0x21eb1f0
    void SetName(const char * name);
    // XP2 declaration 0x22230c0
    BeliefClass();
    // XP2 declaration 0x2223120
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2223130
    void SetAdoptionOrder(int32_t adoptionOrder);
    // XP2 declaration 0x2223140
    void SetMaxInReligion(int32_t maxInReligion);
    // XP2 declaration 0x2278c20
    // XP2 declaration 0x2278c50
    virtual ~BeliefClass();
    // XP2 declaration 0x22840f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22af090
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22af5c0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231aed0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231af00
    const char * GetTypeName() const;
    // XP2 declaration 0x2a17d70
    int32_t GetMaxInReligion() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BeliefClassTypeHash;  // 0x18
    int32_t m_AdoptionOrder;  // 0x1c
    int32_t m_MaxInReligion;  // 0x20
    String::Basic m_BeliefClassType;  // 0x28
    String::Basic m_Name;  // 0x30
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DeforestationLevel : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f20e0
    void SetDeforestationType(const char * deforestationType);
    // XP2 declaration 0x21f2120
    void SetDescription(const char * description);
    // XP2 declaration 0x21f2140
    void SetName(const char * name);
    // XP2 declaration 0x222b730
    DeforestationLevel();
    // XP2 declaration 0x222b7b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b7c0
    void SetDeforestationPointsPerTurn(int32_t deforestationPointsPerTurn);
    // XP2 declaration 0x222b7d0
    void SetMaxDeforestationPercent(int32_t maxDeforestationPercent);
    // XP2 declaration 0x227a580
    // XP2 declaration 0x227a5c0
    virtual ~DeforestationLevel();
    // XP2 declaration 0x22bcb50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22bd080
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231b720
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b750
    const char * GetTypeName() const;
    // XP2 declaration 0x295e590
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DeforestationTypeHash;  // 0x18
    int32_t m_DeforestationPointsPerTurn;  // 0x1c
    int32_t m_MaxDeforestationPercent;  // 0x20
    String::Basic m_DeforestationType;  // 0x28
    String::Basic m_Description;  // 0x30
    String::Basic m_Name;  // 0x38
};

} // namespace xp2::GameCore::Definition

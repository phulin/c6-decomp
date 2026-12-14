#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitAiInfo : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x216a5e0
    uint32_t GetAiTypeHash() const;
    // XP2 declaration 0x21c0ff0
    const GameCore::Definition::UnitAiType * GetUnitAiTypeReference() const;
    // XP2 declaration 0x221c520
    void SetAiType(const char * aiType);
    // XP2 declaration 0x221c560
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2275480
    UnitAiInfo();
    // XP2 declaration 0x22754e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281530
    // XP2 declaration 0x2281560
    virtual ~UnitAiInfo();
    // XP2 declaration 0x2312870
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231eef0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2323900
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2324da0
    void SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference);
    // XP2 declaration 0x2702be0
    const char * GetUnitType() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AiTypeHash;  // 0x18
    String::Basic m_AiType;  // 0x20
    String::Basic m_UnitType;  // 0x28
    const GameCore::Definition::UnitAiType * m_UnitAiTypeReference;  // 0x30
};

} // namespace xp2::GameCore::Definition

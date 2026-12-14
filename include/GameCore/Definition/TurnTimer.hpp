#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class TurnTimer : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22732a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230e680
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x230ebb0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TurnTimerTypeHash; }

    // XP2 declaration 0x221aca0
    void SetDescription(const char * description);
    // XP2 declaration 0x221acc0
    void SetName(const char * name);
    // XP2 declaration 0x221ace0
    void SetTurnTimerType(const char * turnTimerType);
    TurnTimer();
    virtual ~TurnTimer();
    // XP2 declaration 0x231ebe0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ec10
    const char * GetTypeName() const;
    // XP2 declaration 0x2c85530
    const char * GetName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TurnTimerTypeHash;  // 0x18
    std::string m_Description;  // 0x20
    std::string m_Name;  // 0x28
    std::string m_TurnTimerType;  // 0x30
};

} // namespace GameCore::Definition

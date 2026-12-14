#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Strategy_YieldPriority : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2321b60
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2270750
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2309040
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x21dd580
    [[nodiscard]] std::int32_t GetPercentageDelta() const { return m_PercentageDelta; }
    // Linux XP2 RVA 0x2270760
    void SetPercentageDelta(std::int32_t percentageDelta) { m_PercentageDelta = percentageDelta; }
    // Linux XP2 RVA 0x21dd590
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const { return m_PseudoYieldReference; }
    // Linux XP2 RVA 0x2321e90
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
    // Linux XP2 RVA 0x21dd570
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2321ec0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // XP2 declaration 0x2219160
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x22191c0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x2219220
    void SetYieldType(const char * yieldType);
    Strategy_YieldPriority();
    virtual ~Strategy_YieldPriority();
    // XP2 declaration 0x231e7a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_PercentageDelta;  // 0x18
    std::optional<std::string> m_PseudoYieldType;  // 0x20
    std::optional<std::string> m_StrategyType;  // 0x30
    std::optional<std::string> m_YieldType;  // 0x40
    const PseudoYield* m_PseudoYieldReference;  // 0x50
    const Yield* m_YieldReference;  // 0x58
};

} // namespace GameCore::Definition

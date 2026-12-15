#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Strategy_YieldPriority : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::int32_t GetPercentageDelta() const;
    void SetPercentageDelta(std::int32_t percentageDelta);
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const;
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference);
    [[nodiscard]] const Yield* GetYieldReference() const;
    void SetYieldReference(const Yield* yieldReference);

    void SetPseudoYieldType(const char * pseudoYieldType);
    void SetStrategyType(const char * strategyType);
    void SetYieldType(const char * yieldType);
    Strategy_YieldPriority();
    virtual ~Strategy_YieldPriority();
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

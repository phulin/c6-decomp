#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticStateTransition : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228c630
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222d190
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x20971e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22c01e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2096b80
    [[nodiscard]] std::uint32_t GetAllowTransitionCheckHash() const { return m_AllowTransitionCheckHash; }
    // Linux XP2 RVA 0x2096b00
    [[nodiscard]] std::optional<std::int32_t> GetAllowTransitionMax() const { return m_AllowTransitionMax; }
    // Linux XP2 RVA 0x222d1a0
    void SetAllowTransitionMax(const std::optional<std::int32_t>& allowTransitionMax) { m_AllowTransitionMax = allowTransitionMax; }
    // Linux XP2 RVA 0x2096b20
    [[nodiscard]] std::optional<std::int32_t> GetAllowTransitionMin() const { return m_AllowTransitionMin; }
    // Linux XP2 RVA 0x222d1b0
    void SetAllowTransitionMin(const std::optional<std::int32_t>& allowTransitionMin) { m_AllowTransitionMin = allowTransitionMin; }
    // Linux XP2 RVA 0x2096bc0
    [[nodiscard]] std::uint32_t GetOnTransitionActionHash() const { return m_OnTransitionActionHash; }
    // Linux XP2 RVA 0x2096ac0
    [[nodiscard]] std::optional<std::int32_t> GetRequireTransitionMax() const { return m_RequireTransitionMax; }
    // Linux XP2 RVA 0x222d1c0
    void SetRequireTransitionMax(const std::optional<std::int32_t>& requireTransitionMax) { m_RequireTransitionMax = requireTransitionMax; }
    // Linux XP2 RVA 0x2096ae0
    [[nodiscard]] std::optional<std::int32_t> GetRequireTransitionMin() const { return m_RequireTransitionMin; }
    // Linux XP2 RVA 0x222d1d0
    void SetRequireTransitionMin(const std::optional<std::int32_t>& requireTransitionMin) { m_RequireTransitionMin = requireTransitionMin; }
    // Linux XP2 RVA 0x2096b40
    [[nodiscard]] std::int32_t GetThrottleTurns() const { return m_ThrottleTurns; }
    // Linux XP2 RVA 0x222d1e0
    void SetThrottleTurns(std::int32_t throttleTurns) { m_ThrottleTurns = throttleTurns; }
    // Linux XP2 RVA 0x228ca00
    void SetBaseStateReference(const DiplomaticState* baseStateReference) { m_BaseStateReference = baseStateReference; }
    // Linux XP2 RVA 0x2096aa0
    [[nodiscard]] const DiplomaticState* GetTransitionStateReference() const { return m_TransitionStateReference; }
    // Linux XP2 RVA 0x228ca30
    void SetTransitionStateReference(const DiplomaticState* transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

    // XP2 declaration 0x2096a90
    const char * GetTransitionState() const;
    // XP2 declaration 0x2096b50
    const char * GetAllowTransitionCheck() const;
    // XP2 declaration 0x2096b90
    const char * GetOnTransitionAction() const;
    // XP2 declaration 0x21f37b0
    void SetAllowTransitionCheck(const char * allowTransitionCheck);
    // XP2 declaration 0x21f3830
    void SetBaseState(const char * baseState);
    // XP2 declaration 0x21f3850
    void SetOnTransitionAction(const char * onTransitionAction);
    // XP2 declaration 0x21f38d0
    void SetTransitionState(const char * transitionState);
    DiplomaticStateTransition();
    virtual ~DiplomaticStateTransition();
    // XP2 declaration 0x231b900
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AllowTransitionCheckHash;  // 0x18
    std::uint32_t m_OnTransitionActionHash;  // 0x1c
    std::int32_t m_ThrottleTurns;  // 0x20
    std::optional<std::int32_t> m_AllowTransitionMax;  // 0x24
    std::optional<std::int32_t> m_AllowTransitionMin;  // 0x2c
    std::optional<std::int32_t> m_RequireTransitionMax;  // 0x34
    std::optional<std::int32_t> m_RequireTransitionMin;  // 0x3c
    std::string m_BaseState;  // 0x48
    std::string m_TransitionState;  // 0x50
    std::optional<std::string> m_AllowTransitionCheck;  // 0x58
    std::optional<std::string> m_OnTransitionAction;  // 0x68
    const DiplomaticState* m_BaseStateReference;  // 0x78
    const DiplomaticState* m_TransitionStateReference;  // 0x80
};
}

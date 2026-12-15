#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticStateTransition : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetAllowTransitionCheckHash() const;
    [[nodiscard]] std::optional<std::int32_t> GetAllowTransitionMax() const;
    void SetAllowTransitionMax(const std::optional<std::int32_t>& allowTransitionMax);
    [[nodiscard]] std::optional<std::int32_t> GetAllowTransitionMin() const;
    void SetAllowTransitionMin(const std::optional<std::int32_t>& allowTransitionMin);
    [[nodiscard]] std::uint32_t GetOnTransitionActionHash() const;
    [[nodiscard]] std::optional<std::int32_t> GetRequireTransitionMax() const;
    void SetRequireTransitionMax(const std::optional<std::int32_t>& requireTransitionMax);
    [[nodiscard]] std::optional<std::int32_t> GetRequireTransitionMin() const;
    void SetRequireTransitionMin(const std::optional<std::int32_t>& requireTransitionMin);
    [[nodiscard]] std::int32_t GetThrottleTurns() const;
    void SetThrottleTurns(std::int32_t throttleTurns);
    void SetBaseStateReference(const DiplomaticState* baseStateReference);
    [[nodiscard]] const DiplomaticState* GetTransitionStateReference() const;
    void SetTransitionStateReference(const DiplomaticState* transitionStateReference);

    const char * GetTransitionState() const;
    const char * GetAllowTransitionCheck() const;
    const char * GetOnTransitionAction() const;
    void SetAllowTransitionCheck(const char * allowTransitionCheck);
    void SetBaseState(const char * baseState);
    void SetOnTransitionAction(const char * onTransitionAction);
    void SetTransitionState(const char * transitionState);
    DiplomaticStateTransition();
    virtual ~DiplomaticStateTransition();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const DiplomaticState* base_state_reference() const;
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

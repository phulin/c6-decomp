#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class CongressAiChange : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228bb10
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222b010
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ba470
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x203bbe0
    [[nodiscard]] std::int32_t GetValue() const { return m_Value; }
    // Linux XP2 RVA 0x222b020
    void SetValue(std::int32_t value) { m_Value = value; }
    // Linux XP2 RVA 0x228bb30
    void SetDiscussionReference(const Discussion* discussionReference) { m_DiscussionReference = discussionReference; }
    // Linux XP2 RVA 0x203bbd0
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const { return m_PseudoYieldReference; }
    // Linux XP2 RVA 0x228bb60
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
    // Linux XP2 RVA 0x228bb90
    void SetResolutionReference(const Resolution* resolutionReference) { m_ResolutionReference = resolutionReference; }
    // Linux XP2 RVA 0x228bbc0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    void SetDiscussionType(const char * discussionType);
    void SetPseudoYieldType(const char * pseudoYieldType);
    void SetResolutionType(const char * resolutionType);
    void SetYieldType(const char * yieldType);
    CongressAiChange();
    virtual ~CongressAiChange();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Discussion* discussion_reference() const { return m_DiscussionReference; }
    [[nodiscard]] const Resolution* resolution_reference() const { return m_ResolutionReference; }
    [[nodiscard]] const Yield* yield_reference() const { return m_YieldReference; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_Value;  // 0x18
    std::optional<std::string> m_DiscussionType;  // 0x20
    std::optional<std::string> m_PseudoYieldType;  // 0x30
    std::optional<std::string> m_ResolutionType;  // 0x40
    std::optional<std::string> m_YieldType;  // 0x50
    const Discussion* m_DiscussionReference;  // 0x60
    const PseudoYield* m_PseudoYieldReference;  // 0x68
    const Resolution* m_ResolutionReference;  // 0x70
    const Yield* m_YieldReference;  // 0x78
};

} // namespace GameCore::Definition

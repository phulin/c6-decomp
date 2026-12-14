#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class CongressAiChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x203bbd0
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x203bbe0
    int32_t GetValue() const;
    // XP2 declaration 0x21f0b90
    void SetDiscussionType(const char * discussionType);
    // XP2 declaration 0x21f0bf0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x21f0c50
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x21f0cb0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x222af80
    CongressAiChange();
    // XP2 declaration 0x222b010
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b020
    void SetValue(int32_t value);
    // XP2 declaration 0x227a370
    // XP2 declaration 0x227a3b0
    virtual ~CongressAiChange();
    // XP2 declaration 0x228bb10
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228bb30
    void SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference);
    // XP2 declaration 0x228bb60
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x228bb90
    void SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference);
    // XP2 declaration 0x228bbc0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22ba470
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b540
    void ResolveProperties(Database::IDatabaseQuery1 * db);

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

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class CongressAiChange : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::int32_t GetValue() const;
    void SetValue(std::int32_t value);
    void SetDiscussionReference(const Discussion* discussionReference);
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const;
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference);
    void SetResolutionReference(const Resolution* resolutionReference);
    void SetYieldReference(const Yield* yieldReference);

    void SetDiscussionType(const char * discussionType);
    void SetPseudoYieldType(const char * pseudoYieldType);
    void SetResolutionType(const char * resolutionType);
    void SetYieldType(const char * yieldType);
    CongressAiChange();
    virtual ~CongressAiChange();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Discussion* discussion_reference() const;
    [[nodiscard]] const Resolution* resolution_reference() const;
    [[nodiscard]] const Yield* yield_reference() const;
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

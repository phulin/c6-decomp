#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class EmergencyText : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22900c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22320b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c7c60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22c8190
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TypeHash; }

    // XP2 declaration 0x21f7570
    void SetDescription(const char * description);
    // XP2 declaration 0x21f75d0
    void SetDescriptionShorter(const char * descriptionShorter);
    // XP2 declaration 0x21f7630
    void SetExtraEffects(const char * extraEffects);
    // XP2 declaration 0x21f7690
    void SetExtraFailureRewards(const char * extraFailureRewards);
    // XP2 declaration 0x21f76f0
    void SetExtraRewards(const char * extraRewards);
    // XP2 declaration 0x21f7750
    void SetFlavor(const char * flavor);
    // XP2 declaration 0x21f77b0
    void SetType(const char * type);
    EmergencyText();
    virtual ~EmergencyText();
    // XP2 declaration 0x231bd60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bd90
    const char * GetTypeName() const;
    // XP2 declaration 0x272ea40
    const char * GetDescription() const;
    // XP2 declaration 0x272ea70
    const char * GetDescriptionShorter() const;
    // XP2 declaration 0x272ebd0
    const char * GetFlavor() const;
    // XP2 declaration 0x272ec00
    const char * GetExtraEffects() const;
    // XP2 declaration 0x272ec30
    const char * GetExtraRewards() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TypeHash;  // 0x18
    std::string m_Type;  // 0x20
    std::optional<std::string> m_Description;  // 0x28
    std::optional<std::string> m_DescriptionShorter;  // 0x38
    std::optional<std::string> m_ExtraEffects;  // 0x48
    std::optional<std::string> m_ExtraFailureRewards;  // 0x58
    std::optional<std::string> m_ExtraRewards;  // 0x68
    std::optional<std::string> m_Flavor;  // 0x78
};

} // namespace GameCore::Definition

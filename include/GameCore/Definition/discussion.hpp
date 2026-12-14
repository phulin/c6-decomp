#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Discussion : public IProperties {
public:
    std::optional<std::string> m_EmergencyType{};

    // Linux XP2 RVA 0x2c4f9a0
    [[nodiscard]] const char* GetEmergencyType() const { return m_EmergencyType ? m_EmergencyType->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiscussionTypeHash{};
    std::uint32_t m_EmergencyTypeHash{};

    // Linux XP2 RVA 0x2038e00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c4f9d0
    [[nodiscard]] std::uint32_t GetDiscussionTypeHash() const { return m_DiscussionTypeHash; }
    // Linux XP2 RVA 0x27ba8c0
    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }
    // Linux XP2 RVA 0x20511f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiscussionTypeHash; }

public:
    // XP2 declaration 0x2038dd0
    const GameCore::Definition::EmergencyAlliance * GetEmergencyReference() const;
    // XP2 declaration 0x203bba0
    const GameCore::Definition::CongressAiChangeReferenceCollection & GetAiChangeCollectionReference() const;
    // XP2 declaration 0x210e4b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21f45b0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f45d0
    void SetDiscussionType(const char * discussionType);
    // XP2 declaration 0x21f4610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f4690
    void SetName(const char * name);
    // XP2 declaration 0x21f46b0
    void SetProposalType(const char * proposalType);
    // XP2 declaration 0x222e170
    static void Construct();
    // XP2 declaration 0x222e230
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227abc0
    // XP2 declaration 0x227ac20
    void Destruct();
    // XP2 declaration 0x228d0b0
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    // XP2 declaration 0x228d1d0
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x22c2350
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b9f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ba20
    const char * GetTypeName() const;
    // XP2 declaration 0x27ba890
    uint32_t GetProposalTypeHash() const;
    // XP2 declaration 0x27ba8b0
    const char * GetName() const;
    // XP2 declaration 0x27ba8d0
    const char * GetDescription() const;
    // XP2 declaration 0x2c4feb0
    const char * GetDiscussionType() const;
};
}

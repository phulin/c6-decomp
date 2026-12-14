#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Discussion : public IProperties {
public:
    std::string m_Description{};
    std::string m_DiscussionType{};
    std::string m_Name{};
    std::string m_ProposalType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_ProposalTypeHash{};
    CongressAiChangeReferenceCollection m_AiChangeCollectionReference{};
    const EmergencyAlliance* m_EmergencyReference{};

    // Linux XP2 RVA 0x210e4b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222e230
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c2350
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x27ba890
    [[nodiscard]] std::uint32_t GetProposalTypeHash() const { return m_ProposalTypeHash; }
    // Linux XP2 RVA 0x203bba0
    [[nodiscard]] const CongressAiChangeReferenceCollection& GetAiChangeCollectionReference() const { return m_AiChangeCollectionReference; }
    // Linux XP2 RVA 0x228d0b0
    void SetAiChangeCollectionReference(CongressAiChangeReferenceCollection&& aiChangeCollectionReference) { m_AiChangeCollectionReference = std::move(aiChangeCollectionReference); }
    // Linux XP2 RVA 0x2038dd0
    [[nodiscard]] const EmergencyAlliance* GetEmergencyReference() const { return m_EmergencyReference; }
    // Linux XP2 RVA 0x228d1d0
    void SetEmergencyReference(const EmergencyAlliance* emergencyReference) { m_EmergencyReference = emergencyReference; }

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

    void SetDescription(const char * description);
    void SetDiscussionType(const char * discussionType);
    void SetEmergencyType(const char * emergencyType);
    void SetName(const char * name);
    void SetProposalType(const char * proposalType);
    // XP2 declaration 0x222e170
    static void Construct();
    // XP2 declaration 0x227abc0
    // XP2 declaration 0x227ac20
    void Destruct();
    // XP2 declaration 0x231b9f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
    const char * GetDescription() const;
    const char * GetDiscussionType() const;
};
}

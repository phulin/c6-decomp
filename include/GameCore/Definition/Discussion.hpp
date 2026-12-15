#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Discussion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiscussionTypeHash{};
    std::uint32_t m_ProposalTypeHash{};
    std::uint32_t m_EmergencyTypeHash{};
    std::string m_Description{};
    std::string m_DiscussionType{};
    std::string m_Name{};
    std::string m_ProposalType{};
    std::optional<std::string> m_EmergencyType{};
    CongressAiChangeReferenceCollection m_AiChangeCollectionReference{};
    const EmergencyAlliance* m_EmergencyReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetProposalTypeHash() const;
    [[nodiscard]] const CongressAiChangeReferenceCollection& GetAiChangeCollectionReference() const;
    void SetAiChangeCollectionReference(CongressAiChangeReferenceCollection&& aiChangeCollectionReference);
    [[nodiscard]] const EmergencyAlliance* GetEmergencyReference() const;
    void SetEmergencyReference(const EmergencyAlliance* emergencyReference);

    [[nodiscard]] const char* GetEmergencyType() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetDiscussionTypeHash() const;
    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetDiscussionType(const char * discussionType);
    void SetEmergencyType(const char * emergencyType);
    void SetName(const char * name);
    void SetProposalType(const char * proposalType);
    Discussion();
    ~Discussion() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
    const char * GetDescription() const;
    const char * GetDiscussionType() const;
};
}

#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyAlliance_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_UITypeHash{};
    std::optional<std::string> m_EmergencyType{};
    std::optional<std::string> m_UIBackgroundPrefix{};
    std::optional<std::string> m_UIType{};
    bool m_Hostile{};
    bool m_NoCongress{};
    bool m_NoTarget{};
    DiscussionReferenceCollection m_DiscussionCollectionReference{};
    const EmergencyAlliance* m_EmergencyReference{};
    EmergencyScoreSourceReferenceCollection m_ScoreSources{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsHostile(bool hostile);
    void SetIsNoCongress(bool noCongress);
    void SetIsNoTarget(bool noTarget);
    [[nodiscard]] const DiscussionReferenceCollection& GetDiscussionCollectionReference() const;
    void SetDiscussionCollectionReference(DiscussionReferenceCollection&& discussionCollectionReference);
    void SetEmergencyReference(const EmergencyAlliance* emergencyReference);
    [[nodiscard]] const EmergencyScoreSourceReferenceCollection& GetScoreSources() const;
    void SetScoreSources(EmergencyScoreSourceReferenceCollection&& scoreSources);

    [[nodiscard]] bool IsHostile() const;
    [[nodiscard]] bool IsNoCongress() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetEmergencyType(const char * emergencyType);
    void SetUIBackgroundPrefix(const char * uIBackgroundPrefix);
    void SetUIType(const char * uIType);
    EmergencyAlliance_XP2();
    ~EmergencyAlliance_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

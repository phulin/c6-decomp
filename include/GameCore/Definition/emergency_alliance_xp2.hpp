#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyAlliance_XP2 : public IProperties {
public:
    std::optional<std::string> m_EmergencyType{};
    std::optional<std::string> m_UIBackgroundPrefix{};
    std::optional<std::string> m_UIType{};
    std::uint32_t m_UITypeHash{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_NoTarget{};
    DiscussionReferenceCollection m_DiscussionCollectionReference{};
    const EmergencyAlliance* m_EmergencyReference{};
    EmergencyScoreSourceReferenceCollection m_ScoreSources{};

    // Linux XP2 RVA 0x2290520
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22315e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c5de0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22315f0
    void SetIsHostile(bool hostile) { m_Hostile = hostile; }
    // Linux XP2 RVA 0x2231600
    void SetIsNoCongress(bool noCongress) { m_NoCongress = noCongress; }
    // Linux XP2 RVA 0x2231610
    void SetIsNoTarget(bool noTarget) { m_NoTarget = noTarget; }
    // Linux XP2 RVA 0x203bb70
    [[nodiscard]] const DiscussionReferenceCollection& GetDiscussionCollectionReference() const { return m_DiscussionCollectionReference; }
    // Linux XP2 RVA 0x22907a0
    void SetDiscussionCollectionReference(DiscussionReferenceCollection&& discussionCollectionReference) { m_DiscussionCollectionReference = std::move(discussionCollectionReference); }
    // Linux XP2 RVA 0x2290860
    void SetEmergencyReference(const EmergencyAlliance* emergencyReference) { m_EmergencyReference = emergencyReference; }
    // Linux XP2 RVA 0x206dde0
    [[nodiscard]] const EmergencyScoreSourceReferenceCollection& GetScoreSources() const { return m_ScoreSources; }
    // Linux XP2 RVA 0x2290b50
    void SetScoreSources(EmergencyScoreSourceReferenceCollection&& scoreSources) { m_ScoreSources = std::move(scoreSources); }

    bool m_Hostile{};
    bool m_NoCongress{};

    // Linux XP2 RVA 0x21d5ad0
    [[nodiscard]] bool IsHostile() const { return m_Hostile; }
    // Linux XP2 RVA 0x2938be0
    [[nodiscard]] bool IsNoCongress() const { return m_NoCongress; }

    std::uint32_t m_EmergencyTypeHash{};

    // Linux XP2 RVA 0x2053d00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EmergencyTypeHash; }

    void SetEmergencyType(const char * emergencyType);
    void SetUIBackgroundPrefix(const char * uIBackgroundPrefix);
    void SetUIType(const char * uIType);
    // XP2 declaration 0x2231550
    static void Construct();
    // XP2 declaration 0x227b460
    // XP2 declaration 0x227b4b0
    void Destruct();
    // XP2 declaration 0x231bbc0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

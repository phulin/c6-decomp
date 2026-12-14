#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyAlliance_XP2 : public IProperties {
public:
    bool m_Hostile{};
    bool m_NoCongress{};

    // Linux XP2 RVA 0x21d5ad0
    [[nodiscard]] bool IsHostile() const { return m_Hostile; }
    // Linux XP2 RVA 0x2938be0
    [[nodiscard]] bool IsNoCongress() const { return m_NoCongress; }

    std::uint32_t m_EmergencyTypeHash{};

    // Linux XP2 RVA 0x2053d00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EmergencyTypeHash; }

public:
    // XP2 declaration 0x203bb70
    const GameCore::Definition::DiscussionReferenceCollection & GetDiscussionCollectionReference() const;
    // XP2 declaration 0x206dde0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetScoreSources() const;
    // XP2 declaration 0x21f6270
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f62f0
    void SetUIBackgroundPrefix(const char * uIBackgroundPrefix);
    // XP2 declaration 0x21f6350
    void SetUIType(const char * uIType);
    // XP2 declaration 0x2231550
    static void Construct();
    // XP2 declaration 0x22315e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22315f0
    void SetIsHostile(bool hostile);
    // XP2 declaration 0x2231600
    void SetIsNoCongress(bool noCongress);
    // XP2 declaration 0x2231610
    void SetIsNoTarget(bool noTarget);
    // XP2 declaration 0x227b460
    // XP2 declaration 0x227b4b0
    void Destruct();
    // XP2 declaration 0x2290520
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22907a0
    void SetDiscussionCollectionReference(GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
    // XP2 declaration 0x2290860
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x2290b50
    void SetScoreSources(GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
    // XP2 declaration 0x22c5de0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bbc0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bbf0
    const char * GetTypeName() const;
};
}

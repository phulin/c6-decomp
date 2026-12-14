#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAlliance_XP2 : public GameCore::Definition::IProperties {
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
    EmergencyAlliance_XP2();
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
    virtual ~EmergencyAlliance_XP2();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EmergencyTypeHash;  // 0x18
    uint32_t m_UITypeHash;  // 0x1c
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EmergencyType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_UIBackgroundPrefix;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_UIType;  // 0x40
    bool m_Hostile;  // 0x50
    bool m_NoCongress;  // 0x50
    bool m_NoTarget;  // 0x50
    GameCore::Definition::DiscussionReferenceCollection m_DiscussionCollectionReference;  // 0x58
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;  // 0x70
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_ScoreSources;  // 0x78
};

} // namespace xp2::GameCore::Definition

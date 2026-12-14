#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Discussion : public GameCore::Definition::IProperties {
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
    Discussion();
    // XP2 declaration 0x222e230
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227abc0
    // XP2 declaration 0x227ac20
    virtual ~Discussion();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DiscussionTypeHash;  // 0x18
    uint32_t m_ProposalTypeHash;  // 0x1c
    uint32_t m_EmergencyTypeHash;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_DiscussionType;  // 0x30
    String::Basic m_Name;  // 0x38
    String::Basic m_ProposalType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EmergencyType;  // 0x48
    GameCore::Definition::CongressAiChangeReferenceCollection m_AiChangeCollectionReference;  // 0x58
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;  // 0x70
};

} // namespace xp2::GameCore::Definition

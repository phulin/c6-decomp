#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::Discussion
    // XP2 declaration 0x222e170
    Discussion();
    // XP2 declaration 0x227abc0
    // XP2 declaration 0x227ac20
    virtual ~Discussion();  // virtual slot 0
    // No separate body
    Discussion(const GameCore::Definition::Discussion &);
    // No separate body
    Discussion(GameCore::Definition::Discussion &&);
    // No separate body
    GameCore::Definition::Discussion & operator=(const GameCore::Definition::Discussion &);
    // No separate body
    GameCore::Definition::Discussion & operator=(GameCore::Definition::Discussion &&);
    // XP2 declaration 0x210e4b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222e230
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22c2350
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ba20
    const char * GetTypeName() const;
    // XP2 declaration 0x27ba8d0
    const char * GetDescription() const;
    // XP2 declaration 0x21f45b0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c4feb0
    const char * GetDiscussionType() const;
    // XP2 declaration 0x21f45d0
    void SetDiscussionType(const char * discussionType);
    // XP2 declaration 0x21f4610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x27ba8b0
    const char * GetName() const;
    // XP2 declaration 0x21f4690
    void SetName(const char * name);
    // No separate body
    const char * GetProposalType() const;
    // XP2 declaration 0x27ba890
    uint32 GetProposalTypeHash() const;
    // XP2 declaration 0x21f46b0
    void SetProposalType(const char * proposalType);
    // XP2 declaration 0x203bba0
    const GameCore::Definition::CongressAiChangeReferenceCollection & GetAiChangeCollectionReference() const;
    // XP2 declaration 0x228d0b0
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    // XP2 declaration 0x2038dd0
    const GameCore::Definition::EmergencyAlliance * GetEmergencyReference() const;
    // XP2 declaration 0x228d1d0
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x231b9f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_ProposalTypeHash;  // offset 0x1c
    String::Basic m_Description;  // offset 0x28
    String::Basic m_DiscussionType;  // offset 0x30
    String::Basic m_Name;  // offset 0x38
    String::Basic m_ProposalType;  // offset 0x40
    GameCore::Definition::CongressAiChangeReferenceCollection m_AiChangeCollectionReference;  // offset 0x58
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;  // offset 0x70
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class DiscussionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> > {
public:
    // XP2 declaration 0x228cdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x228ce70
    static void AssignProperty(GameCore::Definition::Discussion * discussion, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiscussionCollectionBuilder
namespace GameCore::Definition {
class DiscussionCollectionBuilder {
public:
    // XP2 declaration 0x21f46f0
    static GameCore::Definition::Discussion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f4820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f4830
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder
namespace GameCore::Definition {
class DiscussionEmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228d150
    static const char * GetPropertySql();
    // XP2 declaration 0x228d1b0
    static void AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};
}
#endif // XP2 scaffold

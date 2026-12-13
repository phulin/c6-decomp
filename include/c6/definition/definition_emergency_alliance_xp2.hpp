#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance_XP2
    // XP2 declaration 0x2231550
    EmergencyAlliance_XP2();
    // XP2 declaration 0x227b460
    // XP2 declaration 0x227b4b0
    virtual ~EmergencyAlliance_XP2();  // virtual slot 0
    // No separate body
    EmergencyAlliance_XP2(const GameCore::Definition::EmergencyAlliance_XP2 &);
    // No separate body
    EmergencyAlliance_XP2(GameCore::Definition::EmergencyAlliance_XP2 &&);
    // No separate body
    GameCore::Definition::EmergencyAlliance_XP2 & operator=(const GameCore::Definition::EmergencyAlliance_XP2 &);
    // No separate body
    GameCore::Definition::EmergencyAlliance_XP2 & operator=(GameCore::Definition::EmergencyAlliance_XP2 &&);
    // XP2 declaration 0x2290520
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22315e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c5de0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231bbf0
    const char * GetTypeName() const;
    // No separate body
    const char * GetEmergencyType() const;
    // No separate body
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6270
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x22315f0
    void SetIsHostile(bool hostile);
    // XP2 declaration 0x2231600
    void SetIsNoCongress(bool noCongress);
    // No separate body
    bool IsNoTarget() const;
    // XP2 declaration 0x2231610
    void SetIsNoTarget(bool noTarget);
    // No separate body
    const char * GetUIBackgroundPrefix() const;
    // XP2 declaration 0x21f62f0
    void SetUIBackgroundPrefix(const char * uIBackgroundPrefix);
    // No separate body
    const char * GetUIType() const;
    // No separate body
    uint32 GetUITypeHash() const;
    // XP2 declaration 0x21f6350
    void SetUIType(const char * uIType);
    // XP2 declaration 0x203bb70
    const GameCore::Definition::DiscussionReferenceCollection & GetDiscussionCollectionReference() const;
    // XP2 declaration 0x22907a0
    void SetDiscussionCollectionReference(GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
    // No separate body
    const GameCore::Definition::EmergencyAlliance * GetEmergencyReference() const;
    // XP2 declaration 0x2290860
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x206dde0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetScoreSources() const;
    // XP2 declaration 0x2290b50
    void SetScoreSources(GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
    // XP2 declaration 0x231bbc0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_UITypeHash;  // offset 0x1c
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EmergencyType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_UIBackgroundPrefix;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_UIType;  // offset 0x40
    bool m_NoTarget : 1;  // offset 0x50
    GameCore::Definition::DiscussionReferenceCollection m_DiscussionCollectionReference;  // offset 0x58
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;  // offset 0x70
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_ScoreSources;  // offset 0x78
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder
namespace GameCore::Definition {
class EmergencyAlliance_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f63d0
    static GameCore::Definition::EmergencyAlliance_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6560
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6570
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion> > {
public:
    // XP2 declaration 0x22904f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290560
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder
namespace GameCore::Definition {
class EmergencyAlliance_XP2EmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2290840
    static const char * GetPropertySql();
    // XP2 declaration 0x2290850
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder
namespace GameCore::Definition {
class EmergencyAlliance_XP2ScoreSourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> > {
public:
    // XP2 declaration 0x2290870
    static const char * GetPropertySql();
    // XP2 declaration 0x2290900
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
};
}
#endif // XP2 scaffold

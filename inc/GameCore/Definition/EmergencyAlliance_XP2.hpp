#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiscussionReferenceCollection.hpp"
#include "GameCore/Definition/EmergencyScoreSourceReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class EmergencyAlliance_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EmergencyTypeHash;
    uint32 m_UITypeHash;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EmergencyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_UIBackgroundPrefix;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_UIType;
    bool m_Hostile : 1;
    bool m_NoCongress : 1;
    bool m_NoTarget : 1;
    GameCore::Definition::DiscussionReferenceCollection m_DiscussionCollectionReference;
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_ScoreSources;
public:
    // XP2 declaration 0x2231550
    EmergencyAlliance_XP2() = default;
    // XP2 declaration 0x227b460
    // XP2 declaration 0x227b4b0
    virtual ~EmergencyAlliance_XP2();
    EmergencyAlliance_XP2(const GameCore::Definition::EmergencyAlliance_XP2 &);
    EmergencyAlliance_XP2(GameCore::Definition::EmergencyAlliance_XP2 &&);
    GameCore::Definition::EmergencyAlliance_XP2 & operator=(const GameCore::Definition::EmergencyAlliance_XP2 &);
    GameCore::Definition::EmergencyAlliance_XP2 & operator=(GameCore::Definition::EmergencyAlliance_XP2 &&);
    // XP2 declaration 0x2290520
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22315e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c5de0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2053d00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bbf0
    const char * GetTypeName() const;
    const char * GetEmergencyType() const;
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6270
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21d5ad0
    bool IsHostile() const;
    // XP2 declaration 0x22315f0
    void SetIsHostile(bool hostile);
    // XP2 declaration 0x2938be0
    bool IsNoCongress() const;
    // XP2 declaration 0x2231600
    void SetIsNoCongress(bool noCongress);
    bool IsNoTarget() const;
    // XP2 declaration 0x2231610
    void SetIsNoTarget(bool noTarget);
    const char * GetUIBackgroundPrefix() const;
    // XP2 declaration 0x21f62f0
    void SetUIBackgroundPrefix(const char * uIBackgroundPrefix);
    const char * GetUIType() const;
    uint32 GetUITypeHash() const;
    // XP2 declaration 0x21f6350
    void SetUIType(const char * uIType);
    // XP2 declaration 0x203bb70
    const GameCore::Definition::DiscussionReferenceCollection & GetDiscussionCollectionReference() const;
    // XP2 declaration 0x22907a0
    void SetDiscussionCollectionReference(GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
    const GameCore::Definition::EmergencyAlliance * GetEmergencyReference() const;
    // XP2 declaration 0x2290860
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x206dde0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetScoreSources() const;
    // XP2 declaration 0x2290b50
    void SetScoreSources(GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
    // XP2 declaration 0x231bbc0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

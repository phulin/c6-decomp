#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Quest final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_QuestTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_QuestType;
    ::String::Basic m_Reward;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InstanceDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InstanceName;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InstanceReward;
public:
    // XP2 declaration 0x2244210
    Quest() = default;
    // XP2 declaration 0x227f050
    // XP2 declaration 0x227f0c0
    virtual ~Quest();
    Quest(const GameCore::Definition::Quest &);
    Quest(GameCore::Definition::Quest &&);
    GameCore::Definition::Quest & operator=(const GameCore::Definition::Quest &);
    GameCore::Definition::Quest & operator=(GameCore::Definition::Quest &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244330
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295ce10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f5940
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f5e70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d870
    const char * GetTypeName() const;
    // XP2 declaration 0x2c95770
    const char * GetDescription() const;
    // XP2 declaration 0x22079c0
    void SetDescription(const char * description);
    const char * GetIconString() const;
    // XP2 declaration 0x22079e0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x2c970a0
    const char * GetInstanceDescription() const;
    // XP2 declaration 0x2207a00
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2c97070
    const char * GetInstanceName() const;
    // XP2 declaration 0x2207a60
    void SetInstanceName(const char * instanceName);
    // XP2 declaration 0x2c95780
    const char * GetInstanceReward() const;
    // XP2 declaration 0x2207ac0
    void SetInstanceReward(const char * instanceReward);
    // XP2 declaration 0x2c95760
    const char * GetName() const;
    // XP2 declaration 0x2207b20
    void SetName(const char * name);
    const char * GetQuestType() const;
    uint32 GetQuestTypeHash() const;
    // XP2 declaration 0x2207b40
    void SetQuestType(const char * questType);
    // XP2 declaration 0x2c957b0
    const char * GetReward() const;
    // XP2 declaration 0x2207b80
    void SetReward(const char * reward);
    // XP2 declaration 0x231d840
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

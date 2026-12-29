#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Quest; }

namespace GameCore::Definition {

class QuestCollectionBuilder {
public:
    // XP2 declaration 0x2207ba0
    static GameCore::Definition::Quest * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207d70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Quest::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Quest::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Quest::GetTypeHash() const {
    return m_QuestTypeHash;
}
inline uint32 GameCore::Definition::Quest::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void Quest::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::SetQuestType(const char * questType) {
    if (questType) {
        m_QuestType = questType;
        m_QuestTypeHash = GameCore::Utilities::MakeHash(questType);
    } else {
        m_QuestType.Empty();
        m_QuestTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Quest::SetReward(const char * reward) {
    if (reward) m_Reward = reward;
    else m_Reward.Empty();
}
}
namespace GameCore::Definition {
inline void Quest::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Quest::GetTypeName() const {
    return m_QuestType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Quest::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Quest::GetDescription() const {
    return m_Description.c_str();
}
}
namespace GameCore::Definition {
inline const char * Quest::GetInstanceReward() const { return m_InstanceReward.IsValid() ? m_InstanceReward.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Quest::GetReward() const { return m_Reward.c_str(); }
}
namespace GameCore::Definition {
inline const char * Quest::GetInstanceName() const { return m_InstanceName.IsValid() ? m_InstanceName.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Quest::GetInstanceDescription() const {
    return m_InstanceDescription.IsValid() ? m_InstanceDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}

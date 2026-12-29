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

class EmergencyGoalText final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GoalTypeHash;
    ::String::Basic m_GoalType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GoalDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ListGoal;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ShortGoalDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ShortTargetGoalDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TargetListGoal;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TentativeGoalDescription;
public:
    // XP2 declaration 0x2231b10
    EmergencyGoalText() = default;
    // XP2 declaration 0x227b590
    // XP2 declaration 0x227b5f0
    EmergencyGoalText(const GameCore::Definition::EmergencyGoalText &);
    EmergencyGoalText(GameCore::Definition::EmergencyGoalText &&);
    GameCore::Definition::EmergencyGoalText & operator=(const GameCore::Definition::EmergencyGoalText &);
    GameCore::Definition::EmergencyGoalText & operator=(GameCore::Definition::EmergencyGoalText &&);
    // XP2 declaration 0x2290150
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2231c10
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c6900
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c6e30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bc80
    const char * GetTypeName() const;
    // XP2 declaration 0x272eab0
    const char * GetGoalDescription() const;
    // XP2 declaration 0x21f67a0
    void SetGoalDescription(const char * goalDescription);
    const char * GetGoalType() const;
    uint32 GetGoalTypeHash() const;
    // XP2 declaration 0x21f6800
    void SetGoalType(const char * goalType);
    // XP2 declaration 0x272ec80
    const char * GetListGoal() const;
    // XP2 declaration 0x21f6840
    void SetListGoal(const char * listGoal);
    // XP2 declaration 0x272eb10
    const char * GetShortGoalDescription() const;
    // XP2 declaration 0x21f68a0
    void SetShortGoalDescription(const char * shortGoalDescription);
    // XP2 declaration 0x272eb40
    const char * GetShortTargetGoalDescription() const;
    // XP2 declaration 0x21f6900
    void SetShortTargetGoalDescription(const char * shortTargetGoalDescription);
    // XP2 declaration 0x272ecb0
    const char * GetTargetListGoal() const;
    // XP2 declaration 0x21f6960
    void SetTargetListGoal(const char * targetListGoal);
    // XP2 declaration 0x272eae0
    const char * GetTentativeGoalDescription() const;
    // XP2 declaration 0x21f69c0
    void SetTentativeGoalDescription(const char * tentativeGoalDescription);
    // XP2 declaration 0x231bc50
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyGoalText; }

namespace GameCore::Definition {

class EmergencyGoalTextCollectionBuilder {
public:
    // XP2 declaration 0x21f6a20
    static GameCore::Definition::EmergencyGoalText * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6c30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::EmergencyGoalText::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::EmergencyGoalText::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyGoalText::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::EmergencyGoalText::GetTypeHash() const {
    return m_GoalTypeHash;
}

namespace GameCore::Definition {
inline void EmergencyGoalText::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetGoalDescription() const {
    return m_GoalDescription.IsValid() ? m_GoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetTentativeGoalDescription() const {
    return m_TentativeGoalDescription.IsValid() ? m_TentativeGoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetShortGoalDescription() const {
    return m_ShortGoalDescription.IsValid() ? m_ShortGoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetShortTargetGoalDescription() const {
    return m_ShortTargetGoalDescription.IsValid() ? m_ShortTargetGoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetListGoal() const {
    return m_ListGoal.IsValid() ? m_ListGoal.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetTargetListGoal() const {
    return m_TargetListGoal.IsValid() ? m_TargetListGoal.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bc80
inline const char * EmergencyGoalText::GetTypeName() const {
    return m_GoalType.c_str();
}

} // namespace GameCore::Definition

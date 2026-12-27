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
    virtual ~EmergencyGoalText();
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

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class UnitOperation final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_OperationTypeHash;
    int32 m_BaseProbability;
    int32 m_EnemyLevelProbChange;
    int32 m_EnemyProbChange;
    int32 m_LevelProbChange;
    int32 m_Turns;
    ::String::Basic m_Description;
    ::String::Basic m_Icon;
    ::String::Basic m_OperationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CategoryInUI;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DisabledHelp;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Help;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_HotkeyId;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InterfaceMode;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Sound;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TargetDistrict;
    bool m_HoldCycling : 1;
    bool m_Offensive : 1;
    bool m_VisibleInUI : 1;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::District * m_TargetDistrictReference;
public:
    // XP2 declaration 0x2275be0
    UnitOperation() = default;
    // XP2 declaration 0x22816d0
    // XP2 declaration 0x2281770
    UnitOperation(const GameCore::Definition::UnitOperation &);
    UnitOperation(GameCore::Definition::UnitOperation &&);
    GameCore::Definition::UnitOperation & operator=(const GameCore::Definition::UnitOperation &);
    GameCore::Definition::UnitOperation & operator=(GameCore::Definition::UnitOperation &&);
    // XP2 declaration 0x2324e50
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2275d90
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20b42c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2313ed0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20b4900
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20b4050
    const char * GetTypeName() const;
    // XP2 declaration 0x2bea350
    int32 GetBaseProbability() const;
    // XP2 declaration 0x2275da0
    void SetBaseProbability(int32 baseProbability);
    const char * GetCategoryInUI() const;
    // XP2 declaration 0x221cfe0
    void SetCategoryInUI(const char * categoryInUI);
    // XP2 declaration 0x295c910
    const char * GetDescription() const;
    // XP2 declaration 0x221d040
    void SetDescription(const char * description);
    const char * GetDisabledHelp() const;
    // XP2 declaration 0x221d060
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x2bea3b0
    int32 GetEnemyLevelProbChange() const;
    // XP2 declaration 0x2275db0
    void SetEnemyLevelProbChange(int32 enemyLevelProbChange);
    // XP2 declaration 0x2bea3a0
    int32 GetEnemyProbChange() const;
    // XP2 declaration 0x2275dc0
    void SetEnemyProbChange(int32 enemyProbChange);
    const char * GetHelp() const;
    // XP2 declaration 0x221d0c0
    void SetHelp(const char * help);
    // XP2 declaration 0x2da3220
    bool IsHoldCycling() const;
    // XP2 declaration 0x2275dd0
    void SetIsHoldCycling(bool holdCycling);
    const char * GetHotkeyId() const;
    // XP2 declaration 0x221d120
    void SetHotkeyId(const char * hotkeyId);
    const char * GetIcon() const;
    // XP2 declaration 0x221d180
    void SetIcon(const char * icon);
    const char * GetInterfaceMode() const;
    // XP2 declaration 0x221d1a0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x2bea360
    int32 GetLevelProbChange() const;
    // XP2 declaration 0x2275df0
    void SetLevelProbChange(int32 levelProbChange);
    // XP2 declaration 0x2428e90
    bool IsOffensive() const;
    // XP2 declaration 0x2275e00
    void SetIsOffensive(bool offensive);
    // XP2 declaration 0x2704a30
    const char * GetOperationType() const;
    // XP2 declaration 0x2c60f70
    uint32 GetOperationTypeHash() const;
    // XP2 declaration 0x221d210
    void SetOperationType(const char * operationType);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x221d250
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x221d2c0
    void SetPrereqTech(const char * prereqTech);
    const char * GetSound() const;
    // XP2 declaration 0x221d330
    void SetSound(const char * sound);
    const char * GetTargetDistrict() const;
    // XP2 declaration 0x221d3a0
    void SetTargetDistrict(const char * targetDistrict);
    // XP2 declaration 0x20b3e00
    int32 GetTurns() const;
    // XP2 declaration 0x2275e20
    void SetTurns(int32 turns);
    bool IsVisibleInUI() const;
    // XP2 declaration 0x2275e30
    void SetIsVisibleInUI(bool visibleInUI);
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2324e70
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2324ea0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x20b3dd0
    const GameCore::Definition::District * GetTargetDistrictReference() const;
    // XP2 declaration 0x2324ed0
    void SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference);
    // XP2 declaration 0x231f010
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitOperation; }

namespace GameCore::Definition {

class UnitOperationCollectionBuilder {
public:
    // XP2 declaration 0x221d410
    static GameCore::Definition::UnitOperation * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d810
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20b42c0
inline uint32 UnitOperation::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20b3dd0
inline const District * UnitOperation::GetTargetDistrictReference() const {
    return m_TargetDistrictReference;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void UnitOperation::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 UnitOperation::GetTypeHash() const {
    return m_OperationTypeHash;
}
}
namespace GameCore::Definition {
inline const char * UnitOperation::GetTypeName() const {
    return m_OperationType.c_str();
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetBaseProbability() const {
    return m_BaseProbability;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetBaseProbability(int32 baseProbability) {
    m_BaseProbability = baseProbability;
}
}
namespace GameCore::Definition {
inline const char * UnitOperation::GetDescription() const {
    return m_Description.c_str();
}
}

namespace GameCore::Definition {
inline int32 UnitOperation::GetEnemyLevelProbChange() const {
    return m_EnemyLevelProbChange;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetEnemyLevelProbChange(int32 enemyLevelProbChange) {
    m_EnemyLevelProbChange = enemyLevelProbChange;
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetEnemyProbChange() const {
    return m_EnemyProbChange;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetEnemyProbChange(int32 enemyProbChange) {
    m_EnemyProbChange = enemyProbChange;
}
}
namespace GameCore::Definition {
inline bool UnitOperation::IsHoldCycling() const {
    return m_HoldCycling;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIsHoldCycling(bool holdCycling) {
    m_HoldCycling = holdCycling;
}
}

namespace GameCore::Definition {
inline int32 UnitOperation::GetLevelProbChange() const {
    return m_LevelProbChange;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetLevelProbChange(int32 levelProbChange) {
    m_LevelProbChange = levelProbChange;
}
}
namespace GameCore::Definition {
inline bool UnitOperation::IsOffensive() const {
    return m_Offensive;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIsOffensive(bool offensive) {
    m_Offensive = offensive;
}
}
namespace GameCore::Definition {
inline const char * UnitOperation::GetOperationType() const {
    return m_OperationType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 UnitOperation::GetOperationTypeHash() const {
    return m_OperationTypeHash;
}
}

namespace GameCore::Definition {
inline int32 UnitOperation::GetTurns() const {
    return m_Turns;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetTurns(int32 turns) {
    m_Turns = turns;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIsVisibleInUI(bool visibleInUI) {
    m_VisibleInUI = visibleInUI;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetTargetDistrictReference(const District * targetDistrictReference) {
    m_TargetDistrictReference = targetDistrictReference;
}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2212000
void ResolveReferences_UnitOperationPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & unitOperation, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2212010
void ResolveReferences_UnitOperationPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & unitOperation, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2212020
void ResolveReferences_UnitOperationTargetDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & unitOperation, const GameCore::Definition::DistrictCollection & districtDefinitions);

} // namespace GameCore::Definition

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

class DiplomaticAction_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DiplomaticActionTypeHash;
    uint32 m_PromiseTypeHash;
    uint32 m_RequiredPromiseHash;
    int32 m_FavorCost;
    int32 m_GrievanceCost;
    int32 m_GrievancesForRefusal;
    int32 m_GrievancesPerIncursion;
    ::String::Basic m_DiplomaticActionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PromiseType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiredPromise;
public:
    // XP2 declaration 0x222c580
    DiplomaticAction_XP2() = default;
    // XP2 declaration 0x227a780
    // XP2 declaration 0x227a7c0
    DiplomaticAction_XP2(const GameCore::Definition::DiplomaticAction_XP2 &);
    DiplomaticAction_XP2(GameCore::Definition::DiplomaticAction_XP2 &&);
    GameCore::Definition::DiplomaticAction_XP2 & operator=(const GameCore::Definition::DiplomaticAction_XP2 &);
    GameCore::Definition::DiplomaticAction_XP2 & operator=(GameCore::Definition::DiplomaticAction_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222c600
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bebc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bf0f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b890
    const char * GetTypeName() const;
    const char * GetDiplomaticActionType() const;
    uint32 GetDiplomaticActionTypeHash() const;
    // XP2 declaration 0x21f2fe0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x291cb00
    int32 GetFavorCost() const;
    // XP2 declaration 0x222c610
    void SetFavorCost(int32 favorCost);
    int32 GetGrievanceCost() const;
    // XP2 declaration 0x222c620
    void SetGrievanceCost(int32 grievanceCost);
    // XP2 declaration 0x2ab7f00
    int32 GetGrievancesForRefusal() const;
    // XP2 declaration 0x222c630
    void SetGrievancesForRefusal(int32 grievancesForRefusal);
    // XP2 declaration 0x2ab88d0
    int32 GetGrievancesPerIncursion() const;
    // XP2 declaration 0x222c640
    void SetGrievancesPerIncursion(int32 grievancesPerIncursion);
    const char * GetPromiseType() const;
    // XP2 declaration 0x291caf0
    uint32 GetPromiseTypeHash() const;
    // XP2 declaration 0x21f3020
    void SetPromiseType(const char * promiseType);
    // XP2 declaration 0x2ab70a0
    const char * GetRequiredPromise() const;
    // XP2 declaration 0x2ab70d0
    uint32 GetRequiredPromiseHash() const;
    // XP2 declaration 0x21f30a0
    void SetRequiredPromise(const char * requiredPromise);
    // XP2 declaration 0x231b860
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction_XP2; }

namespace GameCore::Definition {

class DiplomaticAction_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f3120
    static GameCore::Definition::DiplomaticAction_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3290
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f32a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DiplomaticAction_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetFavorCost(int32 favorCost) {
    this->m_FavorCost = favorCost;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetGrievanceCost(int32 grievanceCost) {
    this->m_GrievanceCost = grievanceCost;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesForRefusal(int32 grievancesForRefusal) {
    this->m_GrievancesForRefusal = grievancesForRefusal;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesPerIncursion(int32 grievancesPerIncursion) {
    this->m_GrievancesPerIncursion = grievancesPerIncursion;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DiplomaticAction_XP2::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}
inline uint32 GameCore::Definition::DiplomaticAction_XP2::GetPromiseTypeHash() const {
    return m_PromiseTypeHash;
}
inline int32 GameCore::Definition::DiplomaticAction_XP2::GetFavorCost() const {
    return m_FavorCost;
}
inline uint32 GameCore::Definition::DiplomaticAction_XP2::GetRequiredPromiseHash() const {
    return m_RequiredPromiseHash;
}
inline int32 GameCore::Definition::DiplomaticAction_XP2::GetGrievancesForRefusal() const {
    return m_GrievancesForRefusal;
}
inline int32 GameCore::Definition::DiplomaticAction_XP2::GetGrievancesPerIncursion() const {
    return m_GrievancesPerIncursion;
}

namespace GameCore::Definition {
inline void DiplomaticAction_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP2::GetRequiredPromise() const { return m_RequiredPromise.IsValid() ? m_RequiredPromise.Get().c_str() : nullptr; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b890
inline const char * DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition

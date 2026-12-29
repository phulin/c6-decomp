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

class BarbarianTribeForce final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AttackForceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SpecificTribeType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TribeType;
public:
    // XP2 declaration 0x22224e0
    BarbarianTribeForce() = default;
    // XP2 declaration 0x22788c0
    // XP2 declaration 0x2278900
    BarbarianTribeForce(const GameCore::Definition::BarbarianTribeForce &);
    BarbarianTribeForce(GameCore::Definition::BarbarianTribeForce &&);
    GameCore::Definition::BarbarianTribeForce & operator=(const GameCore::Definition::BarbarianTribeForce &);
    GameCore::Definition::BarbarianTribeForce & operator=(GameCore::Definition::BarbarianTribeForce &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222560
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ada30
    void SetCollectionIndex(uint32 index);
    const char * GetAttackForceType() const;
    // XP2 declaration 0x21e9f70
    void SetAttackForceType(const char * attackForceType);
    const char * GetSpecificTribeType() const;
    // XP2 declaration 0x21e9f90
    void SetSpecificTribeType(const char * specificTribeType);
    const char * GetTribeType() const;
    // XP2 declaration 0x21e9ff0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x231ae10
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribeForce; }

namespace GameCore::Definition {

class BarbarianTribeForceCollectionBuilder {
public:
    // XP2 declaration 0x21ea050
    static GameCore::Definition::BarbarianTribeForce * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea160
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BarbarianTribeForce::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribeForce::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void BarbarianTribeForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
    } else {
        m_AttackForceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribeForce::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * BarbarianTribeForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeForces";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, SpecificTribeType, TribeType FROM BarbarianTribeForces ORDER BY rowid";
}
}

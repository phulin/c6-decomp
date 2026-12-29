#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class District_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DistrictTypeHash;
    int32 m_AttackRange;
    ::String::Basic m_DistrictType;
    bool m_Canal : 1;
    bool m_OnePerRiver : 1;
    bool m_PreventsDrought : 1;
    bool m_PreventsFloods : 1;
public:
    // XP2 declaration 0x2230e30
    District_XP2() = default;
    // XP2 declaration 0x227b2d0
    // XP2 declaration 0x227b300
    District_XP2(const GameCore::Definition::District_XP2 &);
    District_XP2(GameCore::Definition::District_XP2 &&);
    GameCore::Definition::District_XP2 & operator=(const GameCore::Definition::District_XP2 &);
    GameCore::Definition::District_XP2 & operator=(GameCore::Definition::District_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230e70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c4570
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d6dd0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bb30
    const char * GetTypeName() const;
    // XP2 declaration 0x2921af0
    int32 GetAttackRange() const;
    // XP2 declaration 0x2230e80
    void SetAttackRange(int32 attackRange);
    // XP2 declaration 0x21d5a40
    bool IsCanal() const;
    // XP2 declaration 0x2230e90
    void SetIsCanal(bool canal);
    const char * GetDistrictType() const;
    // XP2 declaration 0x288c610
    uint32 GetDistrictTypeHash() const;
    // XP2 declaration 0x21f5be0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x285fe60
    bool IsOnePerRiver() const;
    // XP2 declaration 0x2230ea0
    void SetIsOnePerRiver(bool onePerRiver);
    // XP2 declaration 0x288c600
    bool IsPreventsDrought() const;
    // XP2 declaration 0x2230eb0
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x21d5720
    bool IsPreventsFloods() const;
    // XP2 declaration 0x2230ec0
    void SetIsPreventsFloods(bool preventsFloods);
    // XP2 declaration 0x231bb00
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_XP2; }

namespace GameCore::Definition {

class District_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f5c20
    static GameCore::Definition::District_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5d30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5d40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

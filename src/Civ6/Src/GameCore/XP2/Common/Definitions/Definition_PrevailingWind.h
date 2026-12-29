#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class PrevailingWind final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_MaximumLatitude;
    int32 m_MinimumLatitude;
    int32 m_Weight;
    ::String::Basic m_DirectionType;
public:
    // XP2 declaration 0x2241f40
    PrevailingWind() = default;
    // XP2 declaration 0x227ea40
    // XP2 declaration 0x227ea70
    PrevailingWind(const GameCore::Definition::PrevailingWind &);
    PrevailingWind(GameCore::Definition::PrevailingWind &&);
    GameCore::Definition::PrevailingWind & operator=(const GameCore::Definition::PrevailingWind &);
    GameCore::Definition::PrevailingWind & operator=(GameCore::Definition::PrevailingWind &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241f80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0e30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2974800
    const char * GetDirectionType() const;
    // XP2 declaration 0x2205c70
    void SetDirectionType(const char * directionType);
    // XP2 declaration 0x2974820
    int32 GetMaximumLatitude() const;
    // XP2 declaration 0x2241f90
    void SetMaximumLatitude(int32 maximumLatitude);
    // XP2 declaration 0x2974810
    int32 GetMinimumLatitude() const;
    // XP2 declaration 0x2241fa0
    void SetMinimumLatitude(int32 minimumLatitude);
    // XP2 declaration 0x2974830
    int32 GetWeight() const;
    // XP2 declaration 0x2241fb0
    void SetWeight(int32 weight);
    // XP2 declaration 0x231d550
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PrevailingWind; }

namespace GameCore::Definition {

class PrevailingWindCollectionBuilder {
public:
    // XP2 declaration 0x2205c90
    static GameCore::Definition::PrevailingWind * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205d70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

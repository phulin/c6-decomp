#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class MinorCivBonus final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MinorCivBonusTypeHash;
    ::String::Basic m_MinorCivBonusType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x223ecc0
    MinorCivBonus() = default;
    // XP2 declaration 0x227df30
    // XP2 declaration 0x227df60
    MinorCivBonus(const GameCore::Definition::MinorCivBonus &);
    MinorCivBonus(GameCore::Definition::MinorCivBonus &&);
    GameCore::Definition::MinorCivBonus & operator=(const GameCore::Definition::MinorCivBonus &);
    GameCore::Definition::MinorCivBonus & operator=(GameCore::Definition::MinorCivBonus &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223ed20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9ef0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e5c80
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e95c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cf30
    const char * GetTypeName() const;
    // XP2 declaration 0x2c606f0
    const char * GetMinorCivBonusType() const;
    // XP2 declaration 0x2c607a0
    uint32 GetMinorCivBonusTypeHash() const;
    // XP2 declaration 0x2202740
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // XP2 declaration 0x295e370
    const char * GetName() const;
    // XP2 declaration 0x2202780
    void SetName(const char * name);
    // XP2 declaration 0x231cf00
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MinorCivBonus; }

namespace GameCore::Definition {

class MinorCivBonusCollectionBuilder {
public:
    // XP2 declaration 0x22027a0
    static GameCore::Definition::MinorCivBonus * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202840
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202850
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::MinorCivBonus::GetTypeHash() const {
    return m_MinorCivBonusTypeHash;
}
inline uint32 GameCore::Definition::MinorCivBonus::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::MinorCivBonus::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MinorCivBonus::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MinorCivBonus::GetMinorCivBonusTypeHash() const {
    return m_MinorCivBonusTypeHash;
}
namespace GameCore::Definition {
inline void MinorCivBonus::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) {
        m_MinorCivBonusType = minorCivBonusType;
        m_MinorCivBonusTypeHash = GameCore::Utilities::MakeHash(minorCivBonusType);
    } else {
        m_MinorCivBonusType.Empty();
        m_MinorCivBonusTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MinorCivBonus::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MinorCivBonus::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * MinorCivBonus::GetTypeName() const { return m_MinorCivBonusType.c_str(); }
}
namespace GameCore::Definition {
inline const char * MinorCivBonus::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * MinorCivBonus::GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }
}
namespace GameCore::Definition {
}

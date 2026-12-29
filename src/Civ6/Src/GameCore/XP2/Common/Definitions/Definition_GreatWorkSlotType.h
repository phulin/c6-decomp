#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GreatWorkSlotType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkSlotTypeHash;
    ::String::Basic m_GreatWorkSlotType;
public:
    // XP2 declaration 0x2239280
    GreatWorkSlotType() = default;
    // XP2 declaration 0x227cf40
    // XP2 declaration 0x227cf70
    GreatWorkSlotType(const GameCore::Definition::GreatWorkSlotType &);
    GreatWorkSlotType(GameCore::Definition::GreatWorkSlotType &&);
    GameCore::Definition::GreatWorkSlotType & operator=(const GameCore::Definition::GreatWorkSlotType &);
    GameCore::Definition::GreatWorkSlotType & operator=(GameCore::Definition::GreatWorkSlotType &&);
    // XP2 declaration 0x22969d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22392c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x205ae00
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22db1e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22db710
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c910
    const char * GetTypeName() const;
    const char * GetGreatWorkSlotType() const;
    uint32 GetGreatWorkSlotTypeHash() const;
    // XP2 declaration 0x21fdc40
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x231c8e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkSlotType; }

namespace GameCore::Definition {

class GreatWorkSlotTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fdc80
    static GameCore::Definition::GreatWorkSlotType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdd00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdd10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::GreatWorkSlotType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::GreatWorkSlotType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GreatWorkSlotType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWorkSlotType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWorkSlotType::GetTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}

namespace GameCore::Definition {
inline void GreatWorkSlotType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatWorkSlotType::GetTypeName() const {
    return m_GreatWorkSlotType.c_str();
}
}

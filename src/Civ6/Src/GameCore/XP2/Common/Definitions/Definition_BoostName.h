#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class BoostName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BoostTypeHash;
    int32 m_BoostValue;
    ::String::Basic m_BoostType;
public:
    // XP2 declaration 0x22245e0
    BoostName() = default;
    // XP2 declaration 0x2278e40
    // XP2 declaration 0x2278e70
    BoostName(const GameCore::Definition::BoostName &);
    BoostName(GameCore::Definition::BoostName &&);
    GameCore::Definition::BoostName & operator=(const GameCore::Definition::BoostName &);
    GameCore::Definition::BoostName & operator=(GameCore::Definition::BoostName &&);
    // XP2 declaration 0x2284330
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2224620
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b01c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b06e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231af90
    const char * GetTypeName() const;
    const char * GetBoostType() const;
    uint32 GetBoostTypeHash() const;
    // XP2 declaration 0x21ec570
    void SetBoostType(const char * boostType);
    // XP2 declaration 0x1fccba0
    int32 GetBoostValue() const;
    // XP2 declaration 0x2224630
    void SetBoostValue(int32 boostValue);
    // XP2 declaration 0x231af60
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BoostName; }

namespace GameCore::Definition {

class BoostNameCollectionBuilder {
public:
    // XP2 declaration 0x21ec5b0
    static GameCore::Definition::BoostName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec650
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec660
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::BoostName::GetBoostValue() const {
    return m_BoostValue;
}
inline void GameCore::Definition::BoostName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BoostName::SetBoostValue(int32 boostValue) {
    this->m_BoostValue = boostValue;
}
inline int32 GameCore::Definition::BoostName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BoostName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BoostName::GetTypeHash() const {
    return m_BoostTypeHash;
}

namespace GameCore::Definition {
inline void BoostName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af90
inline const char * BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class SavingType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SavingTypeHash;
    ::String::Basic m_SavingType;
public:
    // XP2 declaration 0x226dbc0
    SavingType() = default;
    // XP2 declaration 0x2280170
    // XP2 declaration 0x22801a0
    SavingType(const GameCore::Definition::SavingType &);
    SavingType(GameCore::Definition::SavingType &&);
    GameCore::Definition::SavingType & operator=(const GameCore::Definition::SavingType &);
    GameCore::Definition::SavingType & operator=(GameCore::Definition::SavingType &&);
    // XP2 declaration 0x210d560
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226dc00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210d550
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23020d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23025f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e1f0
    const char * GetTypeName() const;
    const char * GetSavingType() const;
    uint32 GetSavingTypeHash() const;
    // XP2 declaration 0x2216ec0
    void SetSavingType(const char * savingType);
    // XP2 declaration 0x231e1c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class SavingType; }

namespace GameCore::Definition {

class SavingTypeCollectionBuilder {
public:
    // XP2 declaration 0x2216f00
    static GameCore::Definition::SavingType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::SavingType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::SavingType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::SavingType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::SavingType::GetTypeHash() const {
    return m_SavingTypeHash;
}

namespace GameCore::Definition {
inline void SavingType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

// Linux XP2 RVA 0x210d560
inline int32 GameCore::Definition::SavingType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e1f0
inline const char * SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

} // namespace GameCore::Definition

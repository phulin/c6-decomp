#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class MomentDataType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MomentDataTypeHash;
    GameCore::Optional<int> m_Name;
    ::String::Basic m_MomentDataType;
public:
    // XP2 declaration 0x223f320
    MomentDataType() = default;
    // XP2 declaration 0x227e030
    // XP2 declaration 0x227e060
    MomentDataType(const GameCore::Definition::MomentDataType &);
    MomentDataType(GameCore::Definition::MomentDataType &&);
    GameCore::Definition::MomentDataType & operator=(const GameCore::Definition::MomentDataType &);
    GameCore::Definition::MomentDataType & operator=(GameCore::Definition::MomentDataType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f370
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e6cc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e71f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cfd0
    const char * GetTypeName() const;
    const char * GetMomentDataType() const;
    uint32 GetMomentDataTypeHash() const;
    // XP2 declaration 0x2203030
    void SetMomentDataType(const char * momentDataType);
    GameCore::Optional<int> GetName() const;
    // XP2 declaration 0x223f380
    void SetName(const GameCore::Optional<int> & name);
    // XP2 declaration 0x231cfa0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MomentDataType; }

namespace GameCore::Definition {

class MomentDataTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203070
    static GameCore::Definition::MomentDataType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203160
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203170
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::MomentDataType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MomentDataType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MomentDataType::GetTypeHash() const {
    return m_MomentDataTypeHash;
}
namespace GameCore::Definition {
inline void MomentDataType::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
        m_MomentDataTypeHash = GameCore::Utilities::MakeHash(momentDataType);
    } else {
        m_MomentDataType.Empty();
        m_MomentDataTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MomentDataType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void MomentDataType::SetName(const GameCore::Optional<int> & name) {
    m_Name = name;
}
}

namespace GameCore::Definition {
inline const char * MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentDataTypes";
}
}
namespace GameCore::Definition {
inline const char * MomentDataTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentDataType, Name FROM MomentDataTypes ORDER BY rowid";
}
}

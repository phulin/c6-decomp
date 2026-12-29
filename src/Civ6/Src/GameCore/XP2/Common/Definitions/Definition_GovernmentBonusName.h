#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GovernmentBonusName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentBonusTypeHash;
    ::String::Basic m_GovernmentBonusType;
public:
    // XP2 declaration 0x2236300
    GovernmentBonusName() = default;
    // XP2 declaration 0x227c5b0
    // XP2 declaration 0x227c5e0
    GovernmentBonusName(const GameCore::Definition::GovernmentBonusName &);
    GovernmentBonusName(GameCore::Definition::GovernmentBonusName &&);
    GameCore::Definition::GovernmentBonusName & operator=(const GameCore::Definition::GovernmentBonusName &);
    GameCore::Definition::GovernmentBonusName & operator=(GameCore::Definition::GovernmentBonusName &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236340
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295c9c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d2800
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d2d30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c400
    const char * GetTypeName() const;
    const char * GetGovernmentBonusType() const;
    uint32 GetGovernmentBonusTypeHash() const;
    // XP2 declaration 0x21fae50
    void SetGovernmentBonusType(const char * governmentBonusType);
    // XP2 declaration 0x231c3d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernmentBonusName; }

namespace GameCore::Definition {

class GovernmentBonusNameCollectionBuilder {
public:
    // XP2 declaration 0x21fae90
    static GameCore::Definition::GovernmentBonusName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21faf10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21faf20
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GovernmentBonusName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernmentBonusName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernmentBonusName::GetTypeHash() const {
    return m_GovernmentBonusTypeHash;
}
inline uint32 GameCore::Definition::GovernmentBonusName::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void GovernmentBonusName::SetGovernmentBonusType(const char * governmentBonusType) {
    if (governmentBonusType) {
        m_GovernmentBonusType = governmentBonusType;
        m_GovernmentBonusTypeHash = GameCore::Utilities::MakeHash(governmentBonusType);
    } else {
        m_GovernmentBonusType.Empty();
        m_GovernmentBonusTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GovernmentBonusName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GovernmentBonusName::GetTypeName() const {
    return m_GovernmentBonusType.c_str();
}
}
namespace GameCore::Definition {
}

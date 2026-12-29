#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GovernorCannotAssign final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorTypeHash;
    ::String::Basic m_GovernorType;
    bool m_CannotAssign : 1;
public:
    // XP2 declaration 0x2236c00
    GovernorCannotAssign() = default;
    // XP2 declaration 0x227c850
    // XP2 declaration 0x227c880
    GovernorCannotAssign(const GameCore::Definition::GovernorCannotAssign &);
    GovernorCannotAssign(GameCore::Definition::GovernorCannotAssign &&);
    GameCore::Definition::GovernorCannotAssign & operator=(const GameCore::Definition::GovernorCannotAssign &);
    GameCore::Definition::GovernorCannotAssign & operator=(GameCore::Definition::GovernorCannotAssign &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236c40
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d50b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d7130
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c590
    const char * GetTypeName() const;
    // XP2 declaration 0x21d5c90
    bool IsCannotAssign() const;
    // XP2 declaration 0x2236c50
    void SetIsCannotAssign(bool cannotAssign);
    const char * GetGovernorType() const;
    // XP2 declaration 0x242fac0
    uint32 GetGovernorTypeHash() const;
    // XP2 declaration 0x21fb740
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c560
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorCannotAssign; }

namespace GameCore::Definition {

class GovernorCannotAssignCollectionBuilder {
public:
    // XP2 declaration 0x21fb780
    static GameCore::Definition::GovernorCannotAssign * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb830
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorCannotAssign::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorCannotAssign::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline uint32 GovernorCannotAssign::GetTypeHash() const {
    return m_GovernorTypeHash;
}
}
namespace GameCore::Definition {
inline bool GovernorCannotAssign::IsCannotAssign() const {
    return m_CannotAssign;
}
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    m_CannotAssign = cannotAssign;
}
}
namespace GameCore::Definition {
inline uint32 GovernorCannotAssign::GetGovernorTypeHash() const {
    return m_GovernorTypeHash;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c590
inline const char * GovernorCannotAssign::GetTypeName() const {
    return m_GovernorType.c_str();
}

} // namespace GameCore::Definition

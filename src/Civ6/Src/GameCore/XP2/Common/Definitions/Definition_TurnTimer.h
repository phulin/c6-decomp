#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class TurnTimer final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TurnTimerTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    ::String::Basic m_TurnTimerType;
public:
    // XP2 declaration 0x2273220
    TurnTimer() = default;
    // XP2 declaration 0x22810e0
    // XP2 declaration 0x2281120
    TurnTimer(const GameCore::Definition::TurnTimer &);
    TurnTimer(GameCore::Definition::TurnTimer &&);
    GameCore::Definition::TurnTimer & operator=(const GameCore::Definition::TurnTimer &);
    GameCore::Definition::TurnTimer & operator=(GameCore::Definition::TurnTimer &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22732a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230e680
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230ebb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ec10
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x221aca0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c85530
    const char * GetName() const;
    // XP2 declaration 0x221acc0
    void SetName(const char * name);
    const char * GetTurnTimerType() const;
    uint32 GetTurnTimerTypeHash() const;
    // XP2 declaration 0x221ace0
    void SetTurnTimerType(const char * turnTimerType);
    // XP2 declaration 0x231ebe0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TurnTimer; }

namespace GameCore::Definition {

class TurnTimerCollectionBuilder {
public:
    // XP2 declaration 0x221ad20
    static GameCore::Definition::TurnTimer * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ade0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221adf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::TurnTimer::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TurnTimer::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::TurnTimer::GetTypeHash() const {
    return m_TurnTimerTypeHash;
}
namespace GameCore::Definition {
inline void TurnTimer::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TurnTimer::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TurnTimer::SetTurnTimerType(const char * turnTimerType) {
    if (turnTimerType) {
        m_TurnTimerType = turnTimerType;
        m_TurnTimerTypeHash = GameCore::Utilities::MakeHash(turnTimerType);
    } else {
        m_TurnTimerType.Empty();
        m_TurnTimerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TurnTimer::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * TurnTimer::GetTypeName() const {
    return m_TurnTimerType.c_str();
}
}
namespace GameCore::Definition {
inline const char * TurnTimer::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Strategy_Priority final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ListType;
    ::String::Basic m_StrategyType;
public:
    // XP2 declaration 0x2270660
    Strategy_Priority() = default;
    // XP2 declaration 0x2280960
    // XP2 declaration 0x2280990
    Strategy_Priority(const GameCore::Definition::Strategy_Priority &);
    Strategy_Priority(GameCore::Definition::Strategy_Priority &&);
    GameCore::Definition::Strategy_Priority & operator=(const GameCore::Definition::Strategy_Priority &);
    GameCore::Definition::Strategy_Priority & operator=(GameCore::Definition::Strategy_Priority &&);
    // XP2 declaration 0x2321750
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22706c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308d40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21dd5d0
    const char * GetListType() const;
    // XP2 declaration 0x2219060
    void SetListType(const char * listType);
    const char * GetStrategyType() const;
    // XP2 declaration 0x2219080
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x231e770
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy_Priority; }

namespace GameCore::Definition {

class Strategy_PriorityCollectionBuilder {
public:
    // XP2 declaration 0x22190a0
    static GameCore::Definition::Strategy_Priority * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219150
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Strategy_Priority::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Strategy_Priority::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Strategy_Priority::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * Strategy_Priority::GetListType() const {
    return m_ListType.c_str();
}
}
namespace GameCore::Definition {
inline void Strategy_Priority::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Strategy_Priority::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
    } else {
        m_StrategyType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Strategy_Priority::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

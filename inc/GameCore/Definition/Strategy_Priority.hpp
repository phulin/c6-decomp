#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Strategy_Priority();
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

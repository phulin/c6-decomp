#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class UnitOperation_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_OperationTypeHash;
    int32 m_CO2Production;
    ::String::Basic m_OperationType;
    bool m_IsDisabled : 1;
public:
    // XP2 declaration 0x2276150
    UnitOperation_XP2() = default;
    // XP2 declaration 0x2281790
    // XP2 declaration 0x22817c0
    UnitOperation_XP2(const GameCore::Definition::UnitOperation_XP2 &);
    UnitOperation_XP2(GameCore::Definition::UnitOperation_XP2 &&);
    GameCore::Definition::UnitOperation_XP2 & operator=(const GameCore::Definition::UnitOperation_XP2 &);
    GameCore::Definition::UnitOperation_XP2 & operator=(GameCore::Definition::UnitOperation_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276190
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23146e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2314c10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f090
    const char * GetTypeName() const;
    // XP2 declaration 0x2d99a30
    int32 GetCO2Production() const;
    // XP2 declaration 0x22761a0
    void SetCO2Production(int32 cO2Production);
    // XP2 declaration 0x2c2c270
    bool IsIsDisabled() const;
    // XP2 declaration 0x22761b0
    void SetIsIsDisabled(bool isDisabled);
    const char * GetOperationType() const;
    // XP2 declaration 0x2c2c240
    uint32 GetOperationTypeHash() const;
    // XP2 declaration 0x221d820
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x231f060
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitOperation_XP2; }

namespace GameCore::Definition {

class UnitOperation_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221d860
    static GameCore::Definition::UnitOperation_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d930
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitOperation_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitOperation_XP2::SetCO2Production(int32 cO2Production) {
    this->m_CO2Production = cO2Production;
}
inline void GameCore::Definition::UnitOperation_XP2::SetIsIsDisabled(bool isDisabled) {
    this->m_IsDisabled = isDisabled;
}
inline void GameCore::Definition::UnitOperation_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitOperation_XP2::GetTypeHash() const {
    return m_OperationTypeHash;
}
inline uint32 GameCore::Definition::UnitOperation_XP2::GetOperationTypeHash() const {
    return m_OperationTypeHash;
}
inline bool GameCore::Definition::UnitOperation_XP2::IsIsDisabled() const {
    return m_IsDisabled;
}

namespace GameCore::Definition {
inline void UnitOperation_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d99a30
inline int32 UnitOperation_XP2::GetCO2Production() const {
    return m_CO2Production;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f090
inline const char * UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition

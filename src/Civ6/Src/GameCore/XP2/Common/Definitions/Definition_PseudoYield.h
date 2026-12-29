#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class PseudoYield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PseudoYieldTypeHash;
    float m_DefaultValue;
    ::String::Basic m_PseudoYieldType;
public:
    // XP2 declaration 0x22441b0
    PseudoYield() = default;
    // XP2 declaration 0x227f000
    // XP2 declaration 0x227f030
    PseudoYield(const GameCore::Definition::PseudoYield &);
    PseudoYield(GameCore::Definition::PseudoYield &&);
    GameCore::Definition::PseudoYield & operator=(const GameCore::Definition::PseudoYield &);
    GameCore::Definition::PseudoYield & operator=(GameCore::Definition::PseudoYield &&);
    // XP2 declaration 0x210f090
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22441f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fe4ca0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f5130
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1ff8340
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d810
    const char * GetTypeName() const;
    // XP2 declaration 0x206f390
    float GetDefaultValue() const;
    // XP2 declaration 0x2244200
    void SetDefaultValue(float defaultValue);
    const char * GetPseudoYieldType() const;
    uint32 GetPseudoYieldTypeHash() const;
    // XP2 declaration 0x22078c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x231d7e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PseudoYield; }

namespace GameCore::Definition {

class PseudoYieldCollectionBuilder {
public:
    // XP2 declaration 0x2207900
    static GameCore::Definition::PseudoYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22079a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22079b0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x1fe4ca0
inline uint32 PseudoYield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::PseudoYield::GetTypeHash() const {
    return m_PseudoYieldTypeHash;
}
inline float GameCore::Definition::PseudoYield::GetDefaultValue() const {
    return m_DefaultValue;
}
inline int32 GameCore::Definition::PseudoYield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::PseudoYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::PseudoYield::SetDefaultValue(float defaultValue) {
    this->m_DefaultValue = defaultValue;
}
inline void GameCore::Definition::PseudoYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void PseudoYield::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * PseudoYield::GetTypeName() const {
    return m_PseudoYieldType.c_str();
}
}

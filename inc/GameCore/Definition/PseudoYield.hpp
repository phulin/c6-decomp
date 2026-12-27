#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~PseudoYield();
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

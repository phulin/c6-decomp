#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class BoostName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BoostTypeHash;
    int32 m_BoostValue;
    ::String::Basic m_BoostType;
public:
    // XP2 declaration 0x22245e0
    BoostName() = default;
    // XP2 declaration 0x2278e40
    // XP2 declaration 0x2278e70
    virtual ~BoostName();
    BoostName(const GameCore::Definition::BoostName &);
    BoostName(GameCore::Definition::BoostName &&);
    GameCore::Definition::BoostName & operator=(const GameCore::Definition::BoostName &);
    GameCore::Definition::BoostName & operator=(GameCore::Definition::BoostName &&);
    // XP2 declaration 0x2284330
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2224620
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b01c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b06e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231af90
    const char * GetTypeName() const;
    const char * GetBoostType() const;
    uint32 GetBoostTypeHash() const;
    // XP2 declaration 0x21ec570
    void SetBoostType(const char * boostType);
    // XP2 declaration 0x1fccba0
    int32 GetBoostValue() const;
    // XP2 declaration 0x2224630
    void SetBoostValue(int32 boostValue);
    // XP2 declaration 0x231af60
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

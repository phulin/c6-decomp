#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class ComplimentModifiers final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CommemorationType;
    ::String::Basic m_ModifierId;
public:
    // XP2 declaration 0x222af10
    ComplimentModifiers() = default;
    // XP2 declaration 0x227a320
    // XP2 declaration 0x227a350
    virtual ~ComplimentModifiers();
    ComplimentModifiers(const GameCore::Definition::ComplimentModifiers &);
    ComplimentModifiers(GameCore::Definition::ComplimentModifiers &&);
    GameCore::Definition::ComplimentModifiers & operator=(const GameCore::Definition::ComplimentModifiers &);
    GameCore::Definition::ComplimentModifiers & operator=(GameCore::Definition::ComplimentModifiers &&);
    // XP2 declaration 0x228b7a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222af70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba170
    void SetCollectionIndex(uint32 index);
    const char * GetCommemorationType() const;
    // XP2 declaration 0x21f0a90
    void SetCommemorationType(const char * commemorationType);
    const char * GetModifierId() const;
    // XP2 declaration 0x21f0ab0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231b530
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

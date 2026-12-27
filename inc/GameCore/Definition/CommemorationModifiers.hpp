#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class CommemorationModifiers final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CommemorationType;
    ::String::Basic m_ModifierId;
public:
    // XP2 declaration 0x222a920
    CommemorationModifiers() = default;
    // XP2 declaration 0x227a1b0
    // XP2 declaration 0x227a1e0
    virtual ~CommemorationModifiers();
    CommemorationModifiers(const GameCore::Definition::CommemorationModifiers &);
    CommemorationModifiers(GameCore::Definition::CommemorationModifiers &&);
    GameCore::Definition::CommemorationModifiers & operator=(const GameCore::Definition::CommemorationModifiers &);
    GameCore::Definition::CommemorationModifiers & operator=(GameCore::Definition::CommemorationModifiers &&);
    // XP2 declaration 0x228b420
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222a980
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b9650
    void SetCollectionIndex(uint32 index);
    const char * GetCommemorationType() const;
    // XP2 declaration 0x21f0490
    void SetCommemorationType(const char * commemorationType);
    const char * GetModifierId() const;
    // XP2 declaration 0x21f04b0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231b4c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

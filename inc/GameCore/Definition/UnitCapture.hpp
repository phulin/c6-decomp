#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class UnitCapture final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_BecomesUnitType;
    ::String::Basic m_CapturedUnitType;
    const GameCore::Definition::Unit * m_BecomeUnitReference;
public:
    // XP2 declaration 0x2275680
    UnitCapture() = default;
    // XP2 declaration 0x22815d0
    // XP2 declaration 0x2281600
    virtual ~UnitCapture();
    UnitCapture(const GameCore::Definition::UnitCapture &);
    UnitCapture(GameCore::Definition::UnitCapture &&);
    GameCore::Definition::UnitCapture & operator=(const GameCore::Definition::UnitCapture &);
    GameCore::Definition::UnitCapture & operator=(GameCore::Definition::UnitCapture &&);
    // XP2 declaration 0x2324030
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22756e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2313380
    void SetCollectionIndex(uint32 index);
    const char * GetBecomesUnitType() const;
    // XP2 declaration 0x221c7f0
    void SetBecomesUnitType(const char * becomesUnitType);
    const char * GetCapturedUnitType() const;
    // XP2 declaration 0x221c810
    void SetCapturedUnitType(const char * capturedUnitType);
    // XP2 declaration 0x21d65e0
    const GameCore::Definition::Unit * GetBecomeUnitReference() const;
    // XP2 declaration 0x2324dd0
    void SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference);
    // XP2 declaration 0x231ef80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

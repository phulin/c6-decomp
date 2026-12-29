#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitCapture; }

namespace GameCore::Definition {

class UnitCaptureCollectionBuilder {
public:
    // XP2 declaration 0x221c830
    static GameCore::Definition::UnitCapture * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c8d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c8e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::UnitCapture::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitCapture::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitCapture::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * UnitCapture::GetBecomeUnitReference() const { return m_BecomeUnitReference; }
}

namespace GameCore::Definition {
inline void UnitCapture::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitCapture::SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference) { m_BecomeUnitReference = becomeUnitReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211fd0
void ResolveReferences_UnitCaptureBecomeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCaptureCollection & unitCapture, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition

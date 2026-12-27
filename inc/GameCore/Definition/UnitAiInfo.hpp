#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAiType; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class UnitAiInfo final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AiTypeHash;
    ::String::Basic m_AiType;
    ::String::Basic m_UnitType;
    const GameCore::Definition::UnitAiType * m_UnitAiTypeReference;
public:
    // XP2 declaration 0x2275480
    UnitAiInfo() = default;
    // XP2 declaration 0x2281530
    // XP2 declaration 0x2281560
    virtual ~UnitAiInfo();
    UnitAiInfo(const GameCore::Definition::UnitAiInfo &);
    UnitAiInfo(GameCore::Definition::UnitAiInfo &&);
    GameCore::Definition::UnitAiInfo & operator=(const GameCore::Definition::UnitAiInfo &);
    GameCore::Definition::UnitAiInfo & operator=(GameCore::Definition::UnitAiInfo &&);
    // XP2 declaration 0x2323900
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22754e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312870
    void SetCollectionIndex(uint32 index);
    const char * GetAiType() const;
    // XP2 declaration 0x216a5e0
    uint32 GetAiTypeHash() const;
    // XP2 declaration 0x221c520
    void SetAiType(const char * aiType);
    // XP2 declaration 0x2702be0
    const char * GetUnitType() const;
    // XP2 declaration 0x221c560
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x21c0ff0
    const GameCore::Definition::UnitAiType * GetUnitAiTypeReference() const;
    // XP2 declaration 0x2324da0
    void SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference);
    // XP2 declaration 0x231eef0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

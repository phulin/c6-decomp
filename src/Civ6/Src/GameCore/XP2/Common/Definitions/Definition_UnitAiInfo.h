#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAiType; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAiInfo; }

namespace GameCore::Definition {

class UnitAiInfoCollectionBuilder {
public:
    // XP2 declaration 0x221c580
    static GameCore::Definition::UnitAiInfo * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c630
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAiInfo::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::UnitAiType * UnitAiInfo::GetUnitAiTypeReference() const { return m_UnitAiTypeReference; }
}

namespace GameCore::Definition {
inline void UnitAiInfo::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitAiInfo::SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference) { m_UnitAiTypeReference = unitAiTypeReference; }
}
namespace GameCore::Definition {
inline const char * UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}
}

// Linux XP2 RVA 0x216a5e0
inline uint32 GameCore::Definition::UnitAiInfo::GetAiTypeHash() const {
    return m_AiTypeHash;
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211fc0
void ResolveReferences_UnitAiInfoUnitAiTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAiInfoCollection & unitAiInfo, const GameCore::Definition::UnitAiTypeCollection & unitAiTypeDefinitions);

} // namespace GameCore::Definition

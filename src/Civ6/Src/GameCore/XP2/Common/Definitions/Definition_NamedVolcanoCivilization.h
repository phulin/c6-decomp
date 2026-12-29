#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedVolcano; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class NamedVolcanoCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedVolcanoType;
    const GameCore::Definition::NamedVolcano * m_NamedVolcanoReference;
public:
    // XP2 declaration 0x2240e40
    NamedVolcanoCivilization() = default;
    // XP2 declaration 0x227e6a0
    // XP2 declaration 0x227e6d0
    NamedVolcanoCivilization(const GameCore::Definition::NamedVolcanoCivilization &);
    NamedVolcanoCivilization(GameCore::Definition::NamedVolcanoCivilization &&);
    GameCore::Definition::NamedVolcanoCivilization & operator=(const GameCore::Definition::NamedVolcanoCivilization &);
    GameCore::Definition::NamedVolcanoCivilization & operator=(GameCore::Definition::NamedVolcanoCivilization &&);
    // XP2 declaration 0x229a5e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240ea0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ed980
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dd9650
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2204660
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedVolcanoType() const;
    // XP2 declaration 0x2204680
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2dd9660
    const GameCore::Definition::NamedVolcano * GetNamedVolcanoReference() const;
    // XP2 declaration 0x229a650
    void SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference);
    // XP2 declaration 0x231d310
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedVolcanoCivilization; }

namespace GameCore::Definition {

class NamedVolcanoCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22046a0
    static GameCore::Definition::NamedVolcanoCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204750
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2dd9660
inline const GameCore::Definition::NamedVolcano * NamedVolcanoCivilization::GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::NamedVolcanoCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedVolcanoCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedVolcanoCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void NamedVolcanoCivilization::SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference) { m_NamedVolcanoReference = namedVolcanoReference; }
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedVolcanoCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2204760
void ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCivilizationCollection & namedVolcanoCivilization, const GameCore::Definition::NamedVolcanoCollection & namedVolcanoDefinitions);

} // namespace GameCore::Definition

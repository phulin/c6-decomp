#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedRiver; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class NamedRiverCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedRiverType;
    const GameCore::Definition::NamedRiver * m_NamedRiverReference;
public:
    // XP2 declaration 0x2240800
    NamedRiverCivilization() = default;
    // XP2 declaration 0x227e540
    // XP2 declaration 0x227e570
    NamedRiverCivilization(const GameCore::Definition::NamedRiverCivilization &);
    NamedRiverCivilization(GameCore::Definition::NamedRiverCivilization &&);
    GameCore::Definition::NamedRiverCivilization & operator=(const GameCore::Definition::NamedRiverCivilization &);
    GameCore::Definition::NamedRiverCivilization & operator=(GameCore::Definition::NamedRiverCivilization &&);
    // XP2 declaration 0x229a3c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240860
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ec320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dea240
    const char * GetCivilizationType() const;
    // XP2 declaration 0x22041c0
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedRiverType() const;
    // XP2 declaration 0x22041e0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2dea250
    const GameCore::Definition::NamedRiver * GetNamedRiverReference() const;
    // XP2 declaration 0x229a430
    void SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference);
    // XP2 declaration 0x231d270
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedRiverCivilization; }

namespace GameCore::Definition {

class NamedRiverCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2204200
    static GameCore::Definition::NamedRiverCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22042a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22042b0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2dea250
inline const GameCore::Definition::NamedRiver * NamedRiverCivilization::GetNamedRiverReference() const { return m_NamedRiverReference; }

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::NamedRiverCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedRiverCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedRiverCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void NamedRiverCivilization::SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference) { m_NamedRiverReference = namedRiverReference; }
}
namespace GameCore::Definition {
inline void NamedRiverCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedRiverCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x22042c0
void ResolveReferences_NamedRiverCivilizationNamedRiverReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCivilizationCollection & namedRiverCivilization, const GameCore::Definition::NamedRiverCollection & namedRiverDefinitions);

} // namespace GameCore::Definition

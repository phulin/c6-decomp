#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedMountain; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class NamedMountainCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedMountainType;
    const GameCore::Definition::NamedMountain * m_NamedMountainReference;
public:
    // XP2 declaration 0x22401c0
    NamedMountainCivilization() = default;
    // XP2 declaration 0x227e3e0
    // XP2 declaration 0x227e410
    NamedMountainCivilization(const GameCore::Definition::NamedMountainCivilization &);
    NamedMountainCivilization(GameCore::Definition::NamedMountainCivilization &&);
    GameCore::Definition::NamedMountainCivilization & operator=(const GameCore::Definition::NamedMountainCivilization &);
    GameCore::Definition::NamedMountainCivilization & operator=(GameCore::Definition::NamedMountainCivilization &&);
    // XP2 declaration 0x229a1a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240220
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eacc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2ba0
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203d20
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedMountainType() const;
    // XP2 declaration 0x2203d40
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x2df2bb0
    const GameCore::Definition::NamedMountain * GetNamedMountainReference() const;
    // XP2 declaration 0x229a210
    void SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference);
    // XP2 declaration 0x231d1d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedMountainCivilization; }

namespace GameCore::Definition {

class NamedMountainCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203d60
    static GameCore::Definition::NamedMountainCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203e10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::NamedMountainCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedMountainCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedMountainCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void NamedMountainCivilization::SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference) { m_NamedMountainReference = namedMountainReference; }
}
namespace GameCore::Definition {
inline void NamedMountainCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedMountainCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2bb0
inline const GameCore::Definition::NamedMountain * NamedMountainCivilization::GetNamedMountainReference() const { return m_NamedMountainReference; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2203e20
void ResolveReferences_NamedMountainCivilizationNamedMountainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCivilizationCollection & namedMountainCivilization, const GameCore::Definition::NamedMountainCollection & namedMountainDefinitions);

} // namespace GameCore::Definition

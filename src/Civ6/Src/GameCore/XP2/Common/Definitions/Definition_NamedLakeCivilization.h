#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedLake; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class NamedLakeCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedLakeType;
    const GameCore::Definition::NamedLake * m_NamedLakeReference;
public:
    // XP2 declaration 0x223fea0
    NamedLakeCivilization() = default;
    // XP2 declaration 0x227e330
    // XP2 declaration 0x227e360
    NamedLakeCivilization(const GameCore::Definition::NamedLakeCivilization &);
    NamedLakeCivilization(GameCore::Definition::NamedLakeCivilization &&);
    GameCore::Definition::NamedLakeCivilization & operator=(const GameCore::Definition::NamedLakeCivilization &);
    GameCore::Definition::NamedLakeCivilization & operator=(GameCore::Definition::NamedLakeCivilization &&);
    // XP2 declaration 0x229a090
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223ff00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ea190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2cd0
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203ad0
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedLakeType() const;
    // XP2 declaration 0x2203af0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x2df2ce0
    const GameCore::Definition::NamedLake * GetNamedLakeReference() const;
    // XP2 declaration 0x229a100
    void SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference);
    // XP2 declaration 0x231d180
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedLakeCivilization; }

namespace GameCore::Definition {

class NamedLakeCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203b10
    static GameCore::Definition::NamedLakeCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203bc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedLakeCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedLakeCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedLakeCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
    } else {
        m_NamedLakeType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference) { m_NamedLakeReference = namedLakeReference; }
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedLakeCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2ce0
inline const GameCore::Definition::NamedLake * NamedLakeCivilization::GetNamedLakeReference() const { return m_NamedLakeReference; }

} // namespace GameCore::Definition

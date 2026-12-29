#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedDesert; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class NamedDesertCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedDesertType;
    const GameCore::Definition::NamedDesert * m_NamedDesertReference;
public:
    // XP2 declaration 0x223fb80
    NamedDesertCivilization() = default;
    // XP2 declaration 0x227e280
    // XP2 declaration 0x227e2b0
    NamedDesertCivilization(const GameCore::Definition::NamedDesertCivilization &);
    NamedDesertCivilization(GameCore::Definition::NamedDesertCivilization &&);
    GameCore::Definition::NamedDesertCivilization & operator=(const GameCore::Definition::NamedDesertCivilization &);
    GameCore::Definition::NamedDesertCivilization & operator=(GameCore::Definition::NamedDesertCivilization &&);
    // XP2 declaration 0x2299f80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223fbe0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e9660
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2a70
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203880
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedDesertType() const;
    // XP2 declaration 0x22038a0
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x2df2a80
    const GameCore::Definition::NamedDesert * GetNamedDesertReference() const;
    // XP2 declaration 0x2299ff0
    void SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference);
    // XP2 declaration 0x231d130
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedDesertCivilization; }

namespace GameCore::Definition {

class NamedDesertCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22038c0
    static GameCore::Definition::NamedDesertCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203970
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedDesertCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedDesertCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedDesertCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
    } else {
        m_NamedDesertType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference) { m_NamedDesertReference = namedDesertReference; }
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedDesertCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2a80
inline const GameCore::Definition::NamedDesert * NamedDesertCivilization::GetNamedDesertReference() const { return m_NamedDesertReference; }

} // namespace GameCore::Definition

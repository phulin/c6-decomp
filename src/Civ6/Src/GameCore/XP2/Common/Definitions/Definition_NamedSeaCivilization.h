#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedSea; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class NamedSeaCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedSeaType;
    const GameCore::Definition::NamedSea * m_NamedSeaReference;
public:
    // XP2 declaration 0x2240b20
    NamedSeaCivilization() = default;
    // XP2 declaration 0x227e5f0
    // XP2 declaration 0x227e620
    NamedSeaCivilization(const GameCore::Definition::NamedSeaCivilization &);
    NamedSeaCivilization(GameCore::Definition::NamedSeaCivilization &&);
    GameCore::Definition::NamedSeaCivilization & operator=(const GameCore::Definition::NamedSeaCivilization &);
    GameCore::Definition::NamedSeaCivilization & operator=(GameCore::Definition::NamedSeaCivilization &&);
    // XP2 declaration 0x229a4d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240b80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ece50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2f50
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2204410
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedSeaType() const;
    // XP2 declaration 0x2204430
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2df2f60
    const GameCore::Definition::NamedSea * GetNamedSeaReference() const;
    // XP2 declaration 0x229a540
    void SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference);
    // XP2 declaration 0x231d2c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedSeaCivilization; }

namespace GameCore::Definition {

class NamedSeaCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2204450
    static GameCore::Definition::NamedSeaCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22044f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204500
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedSeaCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedSeaCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedSeaCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
    } else {
        m_NamedSeaType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference) { m_NamedSeaReference = namedSeaReference; }
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedSeaCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2f60
inline const GameCore::Definition::NamedSea * NamedSeaCivilization::GetNamedSeaReference() const { return m_NamedSeaReference; }

} // namespace GameCore::Definition

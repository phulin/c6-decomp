#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedOcean; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class NamedOceanCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedOceanType;
    const GameCore::Definition::NamedOcean * m_NamedOceanReference;
public:
    // XP2 declaration 0x22404e0
    NamedOceanCivilization() = default;
    // XP2 declaration 0x227e490
    // XP2 declaration 0x227e4c0
    NamedOceanCivilization(const GameCore::Definition::NamedOceanCivilization &);
    NamedOceanCivilization(GameCore::Definition::NamedOceanCivilization &&);
    GameCore::Definition::NamedOceanCivilization & operator=(const GameCore::Definition::NamedOceanCivilization &);
    GameCore::Definition::NamedOceanCivilization & operator=(GameCore::Definition::NamedOceanCivilization &&);
    // XP2 declaration 0x229a2b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240540
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eb7f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2e10
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203f70
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedOceanType() const;
    // XP2 declaration 0x2203f90
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2df2e20
    const GameCore::Definition::NamedOcean * GetNamedOceanReference() const;
    // XP2 declaration 0x229a320
    void SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference);
    // XP2 declaration 0x231d220
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedOceanCivilization; }

namespace GameCore::Definition {

class NamedOceanCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203fb0
    static GameCore::Definition::NamedOceanCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204060
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

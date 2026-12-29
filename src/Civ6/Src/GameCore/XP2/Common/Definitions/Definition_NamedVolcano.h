#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class NamedVolcano final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedVolcanoTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedVolcanoType;
    GameCore::Definition::CivilizationReferenceCollection m_VolcanoCivilizations;
public:
    // XP2 declaration 0x2240c90
    NamedVolcano() = default;
    // XP2 declaration 0x227e640
    // XP2 declaration 0x227e680
    NamedVolcano(const GameCore::Definition::NamedVolcano &);
    NamedVolcano(GameCore::Definition::NamedVolcano &&);
    GameCore::Definition::NamedVolcano & operator=(const GameCore::Definition::NamedVolcano &);
    GameCore::Definition::NamedVolcano & operator=(GameCore::Definition::NamedVolcano &&);
    // XP2 declaration 0x229a580
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240d00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2907600
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ed170
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ed6a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d300
    const char * GetTypeName() const;
    // XP2 declaration 0x295dee0
    const char * GetName() const;
    // XP2 declaration 0x2204520
    void SetName(const char * name);
    const char * GetNamedVolcanoType() const;
    uint32 GetNamedVolcanoTypeHash() const;
    // XP2 declaration 0x2204540
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2dd96e0
    const GameCore::Definition::CivilizationReferenceCollection & GetVolcanoCivilizations() const;
    // XP2 declaration 0x229a5a0
    void SetVolcanoCivilizations(GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
    // XP2 declaration 0x231d2d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedVolcano; }

namespace GameCore::Definition {

class NamedVolcanoCollectionBuilder {
public:
    // XP2 declaration 0x2204580
    static GameCore::Definition::NamedVolcano * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204630
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204640
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

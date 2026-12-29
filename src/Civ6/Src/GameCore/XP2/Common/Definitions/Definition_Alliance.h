#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Alliance final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AllianceTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AllianceType;
    GameCore::Definition::DiplomaticActionReferenceCollection m_ActionCollection;
public:
    // XP2 declaration 0x2221860
    Alliance() = default;
    // XP2 declaration 0x2278570
    // XP2 declaration 0x22785b0
    Alliance(const GameCore::Definition::Alliance &);
    Alliance(GameCore::Definition::Alliance &&);
    GameCore::Definition::Alliance & operator=(const GameCore::Definition::Alliance &);
    GameCore::Definition::Alliance & operator=(GameCore::Definition::Alliance &&);
    // XP2 declaration 0x2112910
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22218f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x208ed30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22aa2a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2082e90
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231abc0
    const char * GetTypeName() const;
    // XP2 declaration 0x2104270
    const char * GetAllianceType() const;
    // XP2 declaration 0x208ebd0
    uint32 GetAllianceTypeHash() const;
    // XP2 declaration 0x21e8dd0
    void SetAllianceType(const char * allianceType);
    const char * GetDescription() const;
    // XP2 declaration 0x21e8e50
    void SetDescription(const char * description);
    // XP2 declaration 0x295c0b0
    const char * GetName() const;
    // XP2 declaration 0x21e8e70
    void SetName(const char * name);
    // XP2 declaration 0x206de60
    const GameCore::Definition::DiplomaticActionReferenceCollection & GetActionCollection() const;
    // XP2 declaration 0x2283240
    void SetActionCollection(GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
    // XP2 declaration 0x231ab90
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Alliance; }

namespace GameCore::Definition {

class AllianceCollectionBuilder {
public:
    // XP2 declaration 0x21e8e90
    static GameCore::Definition::Alliance * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

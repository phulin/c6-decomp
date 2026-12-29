#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

// Linux XP2 RVA 0x2082e90
inline uint32 Alliance::GetTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x208ed30
inline uint32 Alliance::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x208ebd0
inline uint32 Alliance::GetAllianceTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x206de60
inline const DiplomaticActionReferenceCollection & Alliance::GetActionCollection() const {
    return m_ActionCollection;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Alliance::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Alliance::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Alliance::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * Alliance::GetAllianceType() const { return m_AllianceType.IsValid() ? m_AllianceType.Get().c_str() : nullptr; }
}

namespace GameCore::Definition {
inline void Alliance::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Alliance::GetTypeName() const { return m_AllianceType ? m_AllianceType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Alliance::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Alliance::SetActionCollection(DiplomaticActionReferenceCollection && actionCollection) {
    m_ActionCollection = std::move(actionCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21e8fa0
void ResolveReferences_AllianceActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AllianceCollection & alliance, const GameCore::Definition::DiplomaticActionCollection & diplomaticActionDefinitions);

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ProposalType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ProposalTypeHash;
    int32 m_Sort;
    GameCore::Optional<int> m_Icon;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ProposalType;
    bool m_BigVersion : 1;
public:
    // XP2 declaration 0x22440e0
    ProposalType() = default;
    // XP2 declaration 0x227efa0
    // XP2 declaration 0x227efe0
    ProposalType(const GameCore::Definition::ProposalType &);
    ProposalType(GameCore::Definition::ProposalType &&);
    GameCore::Definition::ProposalType & operator=(const GameCore::Definition::ProposalType &);
    GameCore::Definition::ProposalType & operator=(GameCore::Definition::ProposalType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244170
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f4900
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f4e30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d790
    const char * GetTypeName() const;
    bool IsBigVersion() const;
    // XP2 declaration 0x2244180
    void SetIsBigVersion(bool bigVersion);
    const char * GetDescription() const;
    // XP2 declaration 0x2207660
    void SetDescription(const char * description);
    GameCore::Optional<int> GetIcon() const;
    // XP2 declaration 0x2244190
    void SetIcon(const GameCore::Optional<int> & icon);
    const char * GetName() const;
    // XP2 declaration 0x2207680
    void SetName(const char * name);
    const char * GetProposalType() const;
    // XP2 declaration 0x27ba8a0
    uint32 GetProposalTypeHash() const;
    // XP2 declaration 0x22076a0
    void SetProposalType(const char * proposalType);
    int32 GetSort() const;
    // XP2 declaration 0x22441a0
    void SetSort(int32 sort);
    // XP2 declaration 0x231d760
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ProposalType; }

namespace GameCore::Definition {

class ProposalTypeCollectionBuilder {
public:
    // XP2 declaration 0x2207720
    static GameCore::Definition::ProposalType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22078a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22078b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
inline void GameCore::Definition::ProposalType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ProposalType::SetIsBigVersion(bool bigVersion) {
    this->m_BigVersion = bigVersion;
}
inline void GameCore::Definition::ProposalType::SetSort(int32 sort) {
    this->m_Sort = sort;
}
inline void GameCore::Definition::ProposalType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ProposalType::GetTypeHash() const {
    return m_ProposalTypeHash;
}
namespace GameCore::Definition {
inline void ProposalType::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProposalType::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProposalType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void ProposalType::SetIcon(const GameCore::Optional<int> & icon) {
    m_Icon = icon;
}
}

namespace GameCore::Definition {
inline const char * ProposalTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalTypes";
}
}
namespace GameCore::Definition {
inline const char * ProposalTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BigVersion, Description, Icon, Name, ProposalType, Sort FROM ProposalTypes ORDER BY "
           "rowid";
}
}

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ProposalBlocker final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ProposalBlockerTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_ProposalBlockerType;
public:
    // XP2 declaration 0x2244070
    ProposalBlocker() = default;
    // XP2 declaration 0x227ef50
    // XP2 declaration 0x227ef80
    ProposalBlocker(const GameCore::Definition::ProposalBlocker &);
    ProposalBlocker(GameCore::Definition::ProposalBlocker &&);
    GameCore::Definition::ProposalBlocker & operator=(const GameCore::Definition::ProposalBlocker &);
    GameCore::Definition::ProposalBlocker & operator=(GameCore::Definition::ProposalBlocker &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22440d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f40d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f4600
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d730
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x2207540
    void SetDescription(const char * description);
    const char * GetProposalBlockerType() const;
    uint32 GetProposalBlockerTypeHash() const;
    // XP2 declaration 0x2207560
    void SetProposalBlockerType(const char * proposalBlockerType);
    // XP2 declaration 0x231d700
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ProposalBlocker; }

namespace GameCore::Definition {

class ProposalBlockerCollectionBuilder {
public:
    // XP2 declaration 0x22075a0
    static GameCore::Definition::ProposalBlocker * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207650
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::ProposalBlocker::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ProposalBlocker::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ProposalBlocker::GetTypeHash() const {
    return m_ProposalBlockerTypeHash;
}
namespace GameCore::Definition {
inline void ProposalBlocker::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProposalBlocker::SetProposalBlockerType(const char * proposalBlockerType) {
    if (proposalBlockerType) {
        m_ProposalBlockerType = proposalBlockerType;
        m_ProposalBlockerTypeHash = GameCore::Utilities::MakeHash(proposalBlockerType);
    } else {
        m_ProposalBlockerType.Empty();
        m_ProposalBlockerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void ProposalBlocker::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * ProposalBlockerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalBlockers";
}
}
namespace GameCore::Definition {
inline const char * ProposalBlockerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ProposalBlockerType FROM ProposalBlockers ORDER BY rowid";
}
}

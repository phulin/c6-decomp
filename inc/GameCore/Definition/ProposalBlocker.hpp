#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~ProposalBlocker();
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

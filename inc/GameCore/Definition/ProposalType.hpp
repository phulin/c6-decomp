#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~ProposalType();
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

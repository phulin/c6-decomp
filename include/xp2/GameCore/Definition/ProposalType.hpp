#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ProposalType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2207660
    void SetDescription(const char * description);
    // XP2 declaration 0x2207680
    void SetName(const char * name);
    // XP2 declaration 0x22076a0
    void SetProposalType(const char * proposalType);
    // XP2 declaration 0x22440e0
    ProposalType();
    // XP2 declaration 0x2244170
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244180
    void SetIsBigVersion(bool bigVersion);
    // XP2 declaration 0x2244190
    // DWARF: void SetIcon(const GameCore::Optional<int> & icon);
    void SetIcon(const xp2::Type<"GameCore::Optional<int>"> & icon);
    // XP2 declaration 0x22441a0
    void SetSort(int32_t sort);
    // XP2 declaration 0x227efa0
    // XP2 declaration 0x227efe0
    virtual ~ProposalType();
    // XP2 declaration 0x22f4900
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22f4e30
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d760
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d790
    const char * GetTypeName() const;
    // XP2 declaration 0x27ba8a0
    uint32_t GetProposalTypeHash() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ProposalTypeHash;  // 0x18
    int32_t m_Sort;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_Icon;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_Name;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ProposalType;  // 0x38
    bool m_BigVersion;  // 0x48
};

} // namespace xp2::GameCore::Definition

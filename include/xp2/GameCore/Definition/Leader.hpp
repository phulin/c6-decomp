#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Leader : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2104020
    bool IsIsBarbarianLeader() const;
    // XP2 declaration 0x214f660
    const char * GetOperationList() const;
    // XP2 declaration 0x217a460
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
    // XP2 declaration 0x2201350
    void SetInheritFrom(const char * inheritFrom);
    // XP2 declaration 0x22013b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22013f0
    void SetName(const char * name);
    // XP2 declaration 0x2201410
    void SetOperationList(const char * operationList);
    // XP2 declaration 0x2201470
    void SetSex(const char * sex);
    // XP2 declaration 0x223d960
    Leader();
    // XP2 declaration 0x223da40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223da50
    void SetIsIsBarbarianLeader(bool isBarbarianLeader);
    // XP2 declaration 0x223da60
    void SetSameSexPercentage(int32_t sameSexPercentage);
    // XP2 declaration 0x223da70
    void SetSceneLayers(int32_t sceneLayers);
    // XP2 declaration 0x227db30
    // XP2 declaration 0x227dbb0
    virtual ~Leader();
    // XP2 declaration 0x2282d80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299330
    void SetCivilizationCollection(GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
    // XP2 declaration 0x22993f0
    void SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference);
    // XP2 declaration 0x22996d0
    void SetPreferredAgendaCollection(GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
    // XP2 declaration 0x2299790
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    // XP2 declaration 0x22997c0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x22e2270
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_LeaderTypeHash;  // 0x18
    int32_t m_SameSexPercentage;  // 0x1c
    int32_t m_SceneLayers;  // 0x20
    String::Basic m_LeaderType;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_Sex;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InheritFrom;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_OperationList;  // 0x50
    bool m_IsBarbarianLeader;  // 0x60
    GameCore::Definition::CivilizationReferenceCollection m_CivilizationCollection;  // 0x68
    const GameCore::Definition::Leader * m_InheritLeaderReference;  // 0x80
    GameCore::Definition::AgendaPreferredLeaderReferenceCollection m_PreferredAgendaCollection;  // 0x88
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;  // 0xa0
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;  // 0xb8
};

} // namespace xp2::GameCore::Definition

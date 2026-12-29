#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Leader final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_LeaderTypeHash;
    int32 m_SameSexPercentage;
    int32 m_SceneLayers;
    ::String::Basic m_LeaderType;
    ::String::Basic m_Name;
    ::String::Basic m_Sex;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InheritFrom;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_OperationList;
    bool m_IsBarbarianLeader : 1;
    GameCore::Definition::CivilizationReferenceCollection m_CivilizationCollection;
    const GameCore::Definition::Leader * m_InheritLeaderReference;
    GameCore::Definition::AgendaPreferredLeaderReferenceCollection m_PreferredAgendaCollection;
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;
public:
    // XP2 declaration 0x223d960
    Leader() = default;
    // XP2 declaration 0x227db30
    // XP2 declaration 0x227dbb0
    Leader(const GameCore::Definition::Leader &);
    Leader(GameCore::Definition::Leader &&);
    GameCore::Definition::Leader & operator=(const GameCore::Definition::Leader &);
    GameCore::Definition::Leader & operator=(GameCore::Definition::Leader &&);
    // XP2 declaration 0x2282d80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223da40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2104030
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e2270
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e2790
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ccc0
    const char * GetTypeName() const;
    const char * GetInheritFrom() const;
    // XP2 declaration 0x2201350
    void SetInheritFrom(const char * inheritFrom);
    // XP2 declaration 0x2104020
    bool IsIsBarbarianLeader() const;
    // XP2 declaration 0x223da50
    void SetIsIsBarbarianLeader(bool isBarbarianLeader);
    // XP2 declaration 0x1fcc310
    const char * GetLeaderType() const;
    // XP2 declaration 0x2426500
    uint32 GetLeaderTypeHash() const;
    // XP2 declaration 0x22013b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2792a40
    const char * GetName() const;
    // XP2 declaration 0x22013f0
    void SetName(const char * name);
    // XP2 declaration 0x214f660
    const char * GetOperationList() const;
    // XP2 declaration 0x2201410
    void SetOperationList(const char * operationList);
    int32 GetSameSexPercentage() const;
    // XP2 declaration 0x223da60
    void SetSameSexPercentage(int32 sameSexPercentage);
    int32 GetSceneLayers() const;
    // XP2 declaration 0x223da70
    void SetSceneLayers(int32 sceneLayers);
    // XP2 declaration 0x242a3d0
    const char * GetSex() const;
    // XP2 declaration 0x2201470
    void SetSex(const char * sex);
    // XP2 declaration 0x21043a0
    const GameCore::Definition::CivilizationReferenceCollection & GetCivilizationCollection() const;
    // XP2 declaration 0x2299330
    void SetCivilizationCollection(GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
    // XP2 declaration 0x214f690
    const GameCore::Definition::Leader * GetInheritLeaderReference() const;
    // XP2 declaration 0x22993f0
    void SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference);
    // XP2 declaration 0x29fbc40
    const GameCore::Definition::AgendaPreferredLeaderReferenceCollection & GetPreferredAgendaCollection() const;
    // XP2 declaration 0x22996d0
    void SetPreferredAgendaCollection(GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
    // XP2 declaration 0x217a460
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
    // XP2 declaration 0x2299790
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    // XP2 declaration 0x2425a40
    const GameCore::Definition::TraitReferenceCollection & GetTraitCollection() const;
    // XP2 declaration 0x22997c0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231cc90
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Leader; }

namespace GameCore::Definition {

class LeaderCollectionBuilder {
public:
    // XP2 declaration 0x2201490
    static GameCore::Definition::Leader * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201650
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

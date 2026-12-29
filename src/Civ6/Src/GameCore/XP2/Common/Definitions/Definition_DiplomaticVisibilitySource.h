#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonIndividual; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticVisibilitySource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VisibilitySourceTypeHash;
    int32 m_LevelRequired;
    ::String::Basic m_ActionDescription;
    ::String::Basic m_Description;
    ::String::Basic m_GossipString;
    ::String::Basic m_VisibilitySourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GreatPersonIndividualType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TraitType;
    bool m_Ally : 1;
    bool m_Delegate : 1;
    bool m_FromCitizen : 1;
    bool m_Spy : 1;
    bool m_Trader : 1;
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonIndividualReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x222db90
    DiplomaticVisibilitySource() = default;
    // XP2 declaration 0x227aae0
    // XP2 declaration 0x227ab40
    DiplomaticVisibilitySource(const GameCore::Definition::DiplomaticVisibilitySource &);
    DiplomaticVisibilitySource(GameCore::Definition::DiplomaticVisibilitySource &&);
    GameCore::Definition::DiplomaticVisibilitySource & operator=(const GameCore::Definition::DiplomaticVisibilitySource &);
    GameCore::Definition::DiplomaticVisibilitySource & operator=(GameCore::Definition::DiplomaticVisibilitySource &&);
    // XP2 declaration 0x228cc70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222dc90
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x21b6fa0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c1310
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21b6f80
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b9a0
    const char * GetTypeName() const;
    const char * GetActionDescription() const;
    // XP2 declaration 0x21f3fc0
    void SetActionDescription(const char * actionDescription);
    // XP2 declaration 0x2ab76a0
    bool IsAlly() const;
    // XP2 declaration 0x222dca0
    void SetIsAlly(bool ally);
    // XP2 declaration 0x2ab7690
    bool IsDelegate() const;
    // XP2 declaration 0x222dcb0
    void SetIsDelegate(bool delegate);
    const char * GetDescription() const;
    // XP2 declaration 0x21f3fe0
    void SetDescription(const char * description);
    // XP2 declaration 0x29b36d0
    bool IsFromCitizen() const;
    // XP2 declaration 0x222dcc0
    void SetIsFromCitizen(bool fromCitizen);
    // XP2 declaration 0x29b36c0
    const char * GetGossipString() const;
    // XP2 declaration 0x21f4000
    void SetGossipString(const char * gossipString);
    const char * GetGreatPersonIndividualType() const;
    // XP2 declaration 0x21f4020
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x2ab76b0
    int32 GetLevelRequired() const;
    // XP2 declaration 0x222dcd0
    void SetLevelRequired(int32 levelRequired);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21f4080
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x29b34a0
    bool IsSpy() const;
    // XP2 declaration 0x222dce0
    void SetIsSpy(bool spy);
    // XP2 declaration 0x2ab7680
    bool IsTrader() const;
    // XP2 declaration 0x222dcf0
    void SetIsTrader(bool trader);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f40e0
    void SetTraitType(const char * traitType);
    const char * GetVisibilitySourceType() const;
    uint32 GetVisibilitySourceTypeHash() const;
    // XP2 declaration 0x21f4140
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x2ab76c0
    const GameCore::Definition::GreatPersonIndividual * GetGreatPersonIndividualReference() const;
    // XP2 declaration 0x228ccf0
    void SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
    // XP2 declaration 0x29b34b0
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x228cd20
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x29b34c0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x228cd50
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231b970
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticVisibilitySource; }

namespace GameCore::Definition {

class DiplomaticVisibilitySourceCollectionBuilder {
public:
    // XP2 declaration 0x21f4180
    static GameCore::Definition::DiplomaticVisibilitySource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f43d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f43e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x21b6f80
inline uint32 GameCore::Definition::DiplomaticVisibilitySource::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}

// Linux XP2 RVA 0x21b6fa0
inline uint32 GameCore::Definition::DiplomaticVisibilitySource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::DiplomaticVisibilitySource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsAlly(bool ally) {
    this->m_Ally = ally;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsDelegate(bool delegate) {
    this->m_Delegate = delegate;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsFromCitizen(bool fromCitizen) {
    this->m_FromCitizen = fromCitizen;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetLevelRequired(int32 levelRequired) {
    this->m_LevelRequired = levelRequired;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsSpy(bool spy) {
    this->m_Spy = spy;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsTrader(bool trader) {
    this->m_Trader = trader;
}
inline int32 GameCore::Definition::DiplomaticVisibilitySource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsSpy() const {
    return m_Spy;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsFromCitizen() const {
    return m_FromCitizen;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsTrader() const {
    return m_Trader;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsDelegate() const {
    return m_Delegate;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsAlly() const {
    return m_Ally;
}
inline int32 GameCore::Definition::DiplomaticVisibilitySource::GetLevelRequired() const {
    return m_LevelRequired;
}

namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference) { m_GreatPersonIndividualReference = greatPersonIndividualReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * DiplomaticVisibilitySource::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Trait * DiplomaticVisibilitySource::GetTraitReference() const { return m_TraitReference; }
}
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySource::GetGossipString() const {
    return m_GossipString.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonIndividual * DiplomaticVisibilitySource::GetGreatPersonIndividualReference() const { return m_GreatPersonIndividualReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b9a0
inline const char * DiplomaticVisibilitySource::GetTypeName() const { return m_VisibilitySourceType.c_str(); }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f43f0
void ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & diplomaticVisibilitySource, const GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividualDefinitions);
// XP2 declaration 0x21f4400
void ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & diplomaticVisibilitySource, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21f4410
void ResolveReferences_DiplomaticVisibilitySourceTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & diplomaticVisibilitySource, const GameCore::Definition::TraitCollection & traitDefinitions);

} // namespace GameCore::Definition

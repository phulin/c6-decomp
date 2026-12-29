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

class Governor final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorTypeHash;
    uint32 m_TraitTypeHash;
    int32 m_IdentityPressure;
    int32 m_TransitionStrength;
    ::String::Basic m_GovernorType;
    ::String::Basic m_Image;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TraitType;
    bool m_AssignCityState : 1;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    ::String::Basic m_ShortTitle;
    ::String::Basic m_Title;
    GameCore::Definition::GovernorPromotionReferenceCollection m_PromotionCollection;
    GameCore::Definition::SecretSocietyReferenceCollection m_SecretSocietyCollection;
public:
    // XP2 declaration 0x2236850
    Governor() = default;
    // XP2 declaration 0x227c760
    // XP2 declaration 0x227c7d0
    Governor(const GameCore::Definition::Governor &);
    Governor(GameCore::Definition::Governor &&);
    GameCore::Definition::Governor & operator=(const GameCore::Definition::Governor &);
    GameCore::Definition::Governor & operator=(GameCore::Definition::Governor &&);
    // XP2 declaration 0x2294f30
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2236960
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9f30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d4070
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e9870
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c4d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2118f20
    bool IsAssignCityState() const;
    // XP2 declaration 0x2236970
    void SetIsAssignCityState(bool assignCityState);
    const char * GetDescription() const;
    // XP2 declaration 0x21fb3e0
    void SetDescription(const char * description);
    // XP2 declaration 0x2104340
    const char * GetGovernorType() const;
    // XP2 declaration 0x21d5c80
    uint32 GetGovernorTypeHash() const;
    // XP2 declaration 0x21fb400
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x21d5ca0
    int32 GetIdentityPressure() const;
    // XP2 declaration 0x2236980
    void SetIdentityPressure(int32 identityPressure);
    const char * GetImage() const;
    // XP2 declaration 0x21fb440
    void SetImage(const char * image);
    // XP2 declaration 0x295d3d0
    const char * GetName() const;
    // XP2 declaration 0x21fb460
    void SetName(const char * name);
    // XP2 declaration 0x29e1300
    const char * GetShortTitle() const;
    // XP2 declaration 0x21fb480
    void SetShortTitle(const char * shortTitle);
    // XP2 declaration 0x2b0d540
    const char * GetTitle() const;
    // XP2 declaration 0x21fb4a0
    void SetTitle(const char * title);
    // XP2 declaration 0x2b0d5d0
    const char * GetTraitType() const;
    // XP2 declaration 0x2b0d600
    uint32 GetTraitTypeHash() const;
    // XP2 declaration 0x21fb4c0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x27d8130
    int32 GetTransitionStrength() const;
    // XP2 declaration 0x2236990
    void SetTransitionStrength(int32 transitionStrength);
    // XP2 declaration 0x21192f0
    const GameCore::Definition::GovernorPromotionReferenceCollection & GetPromotionCollection() const;
    // XP2 declaration 0x2295210
    void SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
    // XP2 declaration 0x2118eb0
    const GameCore::Definition::SecretSocietyReferenceCollection & GetSecretSocietyCollection() const;
    // XP2 declaration 0x2295590
    void SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
    // XP2 declaration 0x231c4a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor; }

namespace GameCore::Definition {

class GovernorCollectionBuilder {
public:
    // XP2 declaration 0x21fb540
    static GameCore::Definition::Governor * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Moment final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MomentTypeHash;
    int32 m_InterestLevel;
    GameCore::Optional<int> m_EraScore;
    GameCore::Optional<int> m_RepeatTurnCooldown;
    ::String::Basic m_MomentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BackgroundTexture;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CommemorationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_IconTexture;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MaximumGameEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinimumGameEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MomentIllustrationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoleteEra;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InstanceDescription;
    const GameCore::Definition::CommemorationType * m_CommemorationReference;
    const GameCore::Definition::Era * m_MaximumGameEraReference;
    const GameCore::Definition::Era * m_MinimumGameEraReference;
    const GameCore::Definition::Era * m_ObsoleteEraReference;
public:
    // XP2 declaration 0x223ed30
    Moment() = default;
    // XP2 declaration 0x227df80
    // XP2 declaration 0x227e010
    Moment(const GameCore::Definition::Moment &);
    Moment(GameCore::Definition::Moment &&);
    GameCore::Definition::Moment & operator=(const GameCore::Definition::Moment &);
    GameCore::Definition::Moment & operator=(GameCore::Definition::Moment &&);
    // XP2 declaration 0x2299d30
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223eee0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295be90
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e6490
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e69c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cf70
    const char * GetTypeName() const;
    const char * GetBackgroundTexture() const;
    // XP2 declaration 0x2202860
    void SetBackgroundTexture(const char * backgroundTexture);
    // XP2 declaration 0x242fb40
    const char * GetCommemorationType() const;
    // XP2 declaration 0x22028c0
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x29e12f0
    const char * GetDescription() const;
    // XP2 declaration 0x2202920
    void SetDescription(const char * description);
    // XP2 declaration 0x29db630
    GameCore::Optional<int> GetEraScore() const;
    // XP2 declaration 0x223eef0
    void SetEraScore(const GameCore::Optional<int> & eraScore);
    const char * GetIconTexture() const;
    // XP2 declaration 0x2202940
    void SetIconTexture(const char * iconTexture);
    // XP2 declaration 0x29e12c0
    const char * GetInstanceDescription() const;
    // XP2 declaration 0x22029a0
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2792100
    int32 GetInterestLevel() const;
    // XP2 declaration 0x223ef00
    void SetInterestLevel(int32 interestLevel);
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x2202a10
    void SetMaximumGameEra(const char * maximumGameEra);
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x2202a70
    void SetMinimumGameEra(const char * minimumGameEra);
    const char * GetMomentIllustrationType() const;
    // XP2 declaration 0x2202ad0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x2792530
    const char * GetMomentType() const;
    uint32 GetMomentTypeHash() const;
    // XP2 declaration 0x2202b40
    void SetMomentType(const char * momentType);
    // XP2 declaration 0x295bea0
    const char * GetName() const;
    // XP2 declaration 0x2202b80
    void SetName(const char * name);
    const char * GetObsoleteEra() const;
    // XP2 declaration 0x2202ba0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x29db6a0
    GameCore::Optional<int> GetRepeatTurnCooldown() const;
    // XP2 declaration 0x223ef10
    void SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown);
    const GameCore::Definition::CommemorationType * GetCommemorationReference() const;
    // XP2 declaration 0x2299d50
    void SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference);
    // XP2 declaration 0x29db680
    const GameCore::Definition::Era * GetMaximumGameEraReference() const;
    // XP2 declaration 0x2299d80
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x29db670
    const GameCore::Definition::Era * GetMinimumGameEraReference() const;
    // XP2 declaration 0x2299db0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x29db690
    const GameCore::Definition::Era * GetObsoleteEraReference() const;
    // XP2 declaration 0x2299de0
    void SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference);
    // XP2 declaration 0x231cf40
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2792100
inline int32 GameCore::Definition::Moment::GetInterestLevel() const {
    return m_InterestLevel;
}

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Moment; }

namespace GameCore::Definition {

class MomentCollectionBuilder {
public:
    // XP2 declaration 0x2202c10
    static GameCore::Definition::Moment * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202fd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202fe0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Moment::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Moment::SetInterestLevel(int32 interestLevel) {
    this->m_InterestLevel = interestLevel;
}
inline int32 GameCore::Definition::Moment::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Moment::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Moment::GetTypeHash() const {
    return m_MomentTypeHash;
}
inline uint32 GameCore::Definition::Moment::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {
inline void Moment::SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference) { m_CommemorationReference = commemorationReference; }
}
namespace GameCore::Definition {
inline void Moment::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
}
namespace GameCore::Definition {
inline void Moment::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }
}
namespace GameCore::Definition {
inline void Moment::SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference) { m_ObsoleteEraReference = obsoleteEraReference; }
}
namespace GameCore::Definition {
inline void Moment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Moment::GetTypeName() const {
    return m_MomentType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Moment::GetCommemorationType() const {
    return m_CommemorationType.IsValid() ? m_CommemorationType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Moment::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Moment::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Moment::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Moment::GetObsoleteEraReference() const { return m_ObsoleteEraReference; }
}
namespace GameCore::Definition {
inline const char * Moment::GetInstanceDescription() const { return m_InstanceDescription.IsValid() ? m_InstanceDescription.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Moment::GetDescription() const { return m_Description.c_str(); }
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Moment::GetEraScore() const {
    return m_EraScore;
}
}
namespace GameCore::Definition {
inline void Moment::SetEraScore(const GameCore::Optional<int> & eraScore) {
    m_EraScore = eraScore;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Moment::GetRepeatTurnCooldown() const {
    return m_RepeatTurnCooldown;
}
}
namespace GameCore::Definition {
inline void Moment::SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown) {
    m_RepeatTurnCooldown = repeatTurnCooldown;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2792530
inline const char * Moment::GetMomentType() const {
    return m_MomentType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2202ff0
void ResolveReferences_MomentCommemorationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & moment, const GameCore::Definition::CommemorationTypeCollection & commemorationTypeDefinitions);
// XP2 declaration 0x2203000
void ResolveReferences_MomentMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & moment, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x2203010
void ResolveReferences_MomentMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & moment, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x2203020
void ResolveReferences_MomentObsoleteEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & moment, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition

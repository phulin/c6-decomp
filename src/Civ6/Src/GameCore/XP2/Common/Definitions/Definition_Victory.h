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

class Victory final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VictoryTypeHash;
    int32 m_CriticalPercentage;
    ::String::Basic m_Blurb;
    ::String::Basic m_Name;
    ::String::Basic m_RequirementSetId;
    ::String::Basic m_VictoryType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Icon;
    bool m_EnabledByDefault : 1;
    bool m_RequiresMultipleTeams : 1;
    GameCore::Optional<bool> m_OneMoreTurn;
public:
    // XP2 declaration 0x2277620
    Victory() = default;
    // XP2 declaration 0x2281c30
    // XP2 declaration 0x2281c90
    Victory(const GameCore::Definition::Victory &);
    Victory(GameCore::Definition::Victory &&);
    GameCore::Definition::Victory & operator=(const GameCore::Definition::Victory &);
    GameCore::Definition::Victory & operator=(GameCore::Definition::Victory &&);
    // XP2 declaration 0x2321aa0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2277700
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x206df20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2317080
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23175b0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f290
    const char * GetTypeName() const;
    const char * GetBlurb() const;
    // XP2 declaration 0x221ec10
    void SetBlurb(const char * blurb);
    // XP2 declaration 0x206df30
    int32 GetCriticalPercentage() const;
    // XP2 declaration 0x2277710
    void SetCriticalPercentage(int32 criticalPercentage);
    const char * GetDescription() const;
    // XP2 declaration 0x221ec30
    void SetDescription(const char * description);
    // XP2 declaration 0x2a349f0
    bool IsEnabledByDefault() const;
    // XP2 declaration 0x2277720
    void SetIsEnabledByDefault(bool enabledByDefault);
    const char * GetIcon() const;
    // XP2 declaration 0x221ec90
    void SetIcon(const char * icon);
    // XP2 declaration 0x295c900
    const char * GetName() const;
    // XP2 declaration 0x221ecf0
    void SetName(const char * name);
    GameCore::Optional<bool> IsOneMoreTurn() const;
    // XP2 declaration 0x2277730
    void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    // XP2 declaration 0x2a34a80
    const char * GetRequirementSetId() const;
    // XP2 declaration 0x221ed10
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x2a34ad0
    bool IsRequiresMultipleTeams() const;
    // XP2 declaration 0x2277740
    void SetIsRequiresMultipleTeams(bool requiresMultipleTeams);
    // XP2 declaration 0x2907470
    const char * GetVictoryType() const;
    // XP2 declaration 0x20a0f60
    uint32 GetVictoryTypeHash() const;
    // XP2 declaration 0x221ed30
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x231f260
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Victory; }

namespace GameCore::Definition {

class VictoryCollectionBuilder {
public:
    // XP2 declaration 0x221ed70
    static GameCore::Definition::Victory * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ef90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221efa0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x23175b0
inline uint32 Victory::GetTypeHash() const {
    return m_VictoryTypeHash;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::Victory::GetCriticalPercentage() const {
    return m_CriticalPercentage;
}
inline uint32 GameCore::Definition::Victory::GetVictoryTypeHash() const {
    return m_VictoryTypeHash;
}
inline void GameCore::Definition::Victory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Victory::SetCriticalPercentage(int32 criticalPercentage) {
    this->m_CriticalPercentage = criticalPercentage;
}
inline void GameCore::Definition::Victory::SetIsEnabledByDefault(bool enabledByDefault) {
    this->m_EnabledByDefault = enabledByDefault;
}
inline void GameCore::Definition::Victory::SetIsRequiresMultipleTeams(bool requiresMultipleTeams) {
    this->m_RequiresMultipleTeams = requiresMultipleTeams;
}
inline void GameCore::Definition::Victory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Victory::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::Victory::IsEnabledByDefault() const {
    return m_EnabledByDefault;
}

namespace GameCore::Definition {
inline void Victory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Victory::GetTypeName() const { return m_VictoryType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Victory::GetVictoryType() const {
    return m_VictoryType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Victory::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * Victory::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
}
namespace GameCore::Definition {
inline void Victory::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    m_OneMoreTurn = oneMoreTurn;
}
}

// Linux XP2 RVA 0x206df20
inline uint32 GameCore::Definition::Victory::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a34ad0
inline bool GameCore::Definition::Victory::IsRequiresMultipleTeams() const {
    return m_RequiresMultipleTeams;
}

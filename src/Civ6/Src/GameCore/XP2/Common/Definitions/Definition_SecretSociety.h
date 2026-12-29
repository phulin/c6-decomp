#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class SecretSociety final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SecretSocietyTypeHash;
    int32 m_DiscoverAtBarbarianCampBaseChance;
    int32 m_DiscoverAtCityStateBaseChance;
    int32 m_DiscoverAtGoodyHutBaseChance;
    int32 m_DiscoverAtNaturalWonderBaseChance;
    ::String::Basic m_IconString;
    ::String::Basic m_SecretSocietyType;
    ::String::Basic m_SmallIcon;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GovernorType;
    ::String::Basic m_Description;
    ::String::Basic m_DiscoveryText;
    ::String::Basic m_MembershipText;
    ::String::Basic m_Name;
    const GameCore::Definition::Governor * m_GovernorReference;
public:
    // XP2 declaration 0x226e250
    SecretSociety() = default;
    // XP2 declaration 0x2280370
    // XP2 declaration 0x22803e0
    SecretSociety(const GameCore::Definition::SecretSociety &);
    SecretSociety(GameCore::Definition::SecretSociety &&);
    GameCore::Definition::SecretSociety & operator=(const GameCore::Definition::SecretSociety &);
    GameCore::Definition::SecretSociety & operator=(GameCore::Definition::SecretSociety &&);
    // XP2 declaration 0x2295350
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226e370
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2118ee0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2304480
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23049a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e3a0
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x2217750
    void SetDescription(const char * description);
    // XP2 declaration 0x2dcec40
    int32 GetDiscoverAtBarbarianCampBaseChance() const;
    // XP2 declaration 0x226e380
    void SetDiscoverAtBarbarianCampBaseChance(int32 discoverAtBarbarianCampBaseChance);
    // XP2 declaration 0x2dcec50
    int32 GetDiscoverAtCityStateBaseChance() const;
    // XP2 declaration 0x226e390
    void SetDiscoverAtCityStateBaseChance(int32 discoverAtCityStateBaseChance);
    // XP2 declaration 0x2dcec60
    int32 GetDiscoverAtGoodyHutBaseChance() const;
    // XP2 declaration 0x226e3a0
    void SetDiscoverAtGoodyHutBaseChance(int32 discoverAtGoodyHutBaseChance);
    // XP2 declaration 0x2dcec30
    int32 GetDiscoverAtNaturalWonderBaseChance() const;
    // XP2 declaration 0x226e3b0
    void SetDiscoverAtNaturalWonderBaseChance(int32 discoverAtNaturalWonderBaseChance);
    const char * GetDiscoveryText() const;
    // XP2 declaration 0x2217770
    void SetDiscoveryText(const char * discoveryText);
    const char * GetGovernorType() const;
    // XP2 declaration 0x2217790
    void SetGovernorType(const char * governorType);
    const char * GetIconString() const;
    // XP2 declaration 0x22177f0
    void SetIconString(const char * iconString);
    const char * GetMembershipText() const;
    // XP2 declaration 0x2217810
    void SetMembershipText(const char * membershipText);
    // XP2 declaration 0x295d800
    const char * GetName() const;
    // XP2 declaration 0x2217830
    void SetName(const char * name);
    const char * GetSecretSocietyType() const;
    uint32 GetSecretSocietyTypeHash() const;
    // XP2 declaration 0x2217850
    void SetSecretSocietyType(const char * secretSocietyType);
    const char * GetSmallIcon() const;
    // XP2 declaration 0x2217890
    void SetSmallIcon(const char * smallIcon);
    // XP2 declaration 0x2dceba0
    const GameCore::Definition::Governor * GetGovernorReference() const;
    // XP2 declaration 0x2320f60
    void SetGovernorReference(const GameCore::Definition::Governor * governorReference);
    // XP2 declaration 0x231e370
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class SecretSociety; }

namespace GameCore::Definition {

class SecretSocietyCollectionBuilder {
public:
    // XP2 declaration 0x22178b0
    static GameCore::Definition::SecretSociety * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217ab0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::SecretSociety::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::SecretSociety::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int32 discoverAtBarbarianCampBaseChance) {
    this->m_DiscoverAtBarbarianCampBaseChance = discoverAtBarbarianCampBaseChance;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtCityStateBaseChance(int32 discoverAtCityStateBaseChance) {
    this->m_DiscoverAtCityStateBaseChance = discoverAtCityStateBaseChance;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtGoodyHutBaseChance(int32 discoverAtGoodyHutBaseChance) {
    this->m_DiscoverAtGoodyHutBaseChance = discoverAtGoodyHutBaseChance;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int32 discoverAtNaturalWonderBaseChance) {
    this->m_DiscoverAtNaturalWonderBaseChance = discoverAtNaturalWonderBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::SecretSociety::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::SecretSociety::GetTypeHash() const {
    return m_SecretSocietyTypeHash;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtNaturalWonderBaseChance() const {
    return m_DiscoverAtNaturalWonderBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtBarbarianCampBaseChance() const {
    return m_DiscoverAtBarbarianCampBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtCityStateBaseChance() const {
    return m_DiscoverAtCityStateBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtGoodyHutBaseChance() const {
    return m_DiscoverAtGoodyHutBaseChance;
}

namespace GameCore::Definition {
inline void SecretSociety::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * SecretSociety::GetTypeName() const {
    return m_SecretSocietyType.c_str();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetGovernorReference(const GameCore::Definition::Governor * governorReference) { m_GovernorReference = governorReference; }
}
namespace GameCore::Definition {
inline const char * SecretSociety::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Governor * SecretSociety::GetGovernorReference() const { return m_GovernorReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211ab0
void ResolveReferences_SecretSocietyGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::SecretSocietyCollection & secretSociety, const GameCore::Definition::GovernorCollection & governorDefinitions);

} // namespace GameCore::Definition

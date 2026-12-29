#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class CivilizationLevel final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationLevelTypeHash;
    int32 m_StartingTilesForCity;
    ::String::Basic m_CivilizationLevelType;
    bool m_CanAnnexTilesWithCulture : 1;
    bool m_CanAnnexTilesWithGold : 1;
    bool m_CanAnnexTilesWithReceivedInfluence : 1;
    bool m_CanBuildWonders : 1;
    bool m_CanEarnGreatPeople : 1;
    bool m_CanFoundCities : 1;
    bool m_CanGiveInfluence : 1;
    bool m_CanReceiveInfluence : 1;
    bool m_IgnoresUnitStrategicResourceRequirements : 1;
    GameCore::Definition::DiplomaticStartStateReferenceCollection m_DiplomaticStartCollection;
public:
    // XP2 declaration 0x222a540
    CivilizationLevel() = default;
    // XP2 declaration 0x227a070
    // XP2 declaration 0x227a0a0
    CivilizationLevel(const GameCore::Definition::CivilizationLevel &);
    CivilizationLevel(GameCore::Definition::CivilizationLevel &&);
    GameCore::Definition::CivilizationLevel & operator=(const GameCore::Definition::CivilizationLevel &);
    GameCore::Definition::CivilizationLevel & operator=(GameCore::Definition::CivilizationLevel &&);
    // XP2 declaration 0x228afe0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222a590
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295ba50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe8360
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b400
    const char * GetTypeName() const;
    // XP2 declaration 0x2882d40
    bool IsCanAnnexTilesWithCulture() const;
    // XP2 declaration 0x222a5a0
    void SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture);
    // XP2 declaration 0x28897f0
    bool IsCanAnnexTilesWithGold() const;
    // XP2 declaration 0x222a5b0
    void SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold);
    // XP2 declaration 0x2883140
    bool IsCanAnnexTilesWithReceivedInfluence() const;
    // XP2 declaration 0x222a5d0
    void SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence);
    // XP2 declaration 0x1fe2310
    bool IsCanBuildWonders() const;
    // XP2 declaration 0x222a5f0
    void SetIsCanBuildWonders(bool canBuildWonders);
    // XP2 declaration 0x2b144e0
    bool IsCanEarnGreatPeople() const;
    // XP2 declaration 0x222a610
    void SetIsCanEarnGreatPeople(bool canEarnGreatPeople);
    // XP2 declaration 0x2bab5f0
    bool IsCanFoundCities() const;
    // XP2 declaration 0x222a630
    void SetIsCanFoundCities(bool canFoundCities);
    // XP2 declaration 0x2b25850
    bool IsCanGiveInfluence() const;
    // XP2 declaration 0x222a650
    void SetIsCanGiveInfluence(bool canGiveInfluence);
    // XP2 declaration 0x2b259a0
    bool IsCanReceiveInfluence() const;
    // XP2 declaration 0x222a670
    void SetIsCanReceiveInfluence(bool canReceiveInfluence);
    const char * GetCivilizationLevelType() const;
    // XP2 declaration 0x2097220
    uint32 GetCivilizationLevelTypeHash() const;
    // XP2 declaration 0x21eff10
    void SetCivilizationLevelType(const char * civilizationLevelType);
    // XP2 declaration 0x2bcd3b0
    bool IsIgnoresUnitStrategicResourceRequirements() const;
    // XP2 declaration 0x222a690
    void SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements);
    // XP2 declaration 0x2882d10
    int32 GetStartingTilesForCity() const;
    // XP2 declaration 0x222a6b0
    void SetStartingTilesForCity(int32 startingTilesForCity);
    // XP2 declaration 0x2096e30
    const GameCore::Definition::DiplomaticStartStateReferenceCollection & GetDiplomaticStartCollection() const;
    // XP2 declaration 0x228b2c0
    void SetDiplomaticStartCollection(GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
    // XP2 declaration 0x231b3d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLevel; }

namespace GameCore::Definition {

class CivilizationLevelCollectionBuilder {
public:
    // XP2 declaration 0x21eff50
    static GameCore::Definition::CivilizationLevel * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0100
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0110
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline bool GameCore::Definition::CivilizationLevel::IsCanBuildWonders() const {
    return m_CanBuildWonders;
}
inline uint32 GameCore::Definition::CivilizationLevel::GetTypeHash() const {
    return m_CivilizationLevelTypeHash;
}
inline uint32 GameCore::Definition::CivilizationLevel::GetCivilizationLevelTypeHash() const {
    return m_CivilizationLevelTypeHash;
}
inline void GameCore::Definition::CivilizationLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) {
    this->m_CanAnnexTilesWithCulture = canAnnexTilesWithCulture;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) {
    this->m_CanAnnexTilesWithGold = canAnnexTilesWithGold;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) {
    this->m_CanAnnexTilesWithReceivedInfluence = canAnnexTilesWithReceivedInfluence;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanBuildWonders(bool canBuildWonders) {
    this->m_CanBuildWonders = canBuildWonders;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanEarnGreatPeople(bool canEarnGreatPeople) {
    this->m_CanEarnGreatPeople = canEarnGreatPeople;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanFoundCities(bool canFoundCities) {
    this->m_CanFoundCities = canFoundCities;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanGiveInfluence(bool canGiveInfluence) {
    this->m_CanGiveInfluence = canGiveInfluence;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanReceiveInfluence(bool canReceiveInfluence) {
    this->m_CanReceiveInfluence = canReceiveInfluence;
}
inline void GameCore::Definition::CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) {
    this->m_IgnoresUnitStrategicResourceRequirements = ignoresUnitStrategicResourceRequirements;
}
inline void GameCore::Definition::CivilizationLevel::SetStartingTilesForCity(int32 startingTilesForCity) {
    this->m_StartingTilesForCity = startingTilesForCity;
}
inline int32 GameCore::Definition::CivilizationLevel::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivilizationLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::CivilizationLevel::GetStartingTilesForCity() const {
    return m_StartingTilesForCity;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanAnnexTilesWithReceivedInfluence() const {
    return m_CanAnnexTilesWithReceivedInfluence;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanAnnexTilesWithGold() const {
    return m_CanAnnexTilesWithGold;
}
inline uint32 GameCore::Definition::CivilizationLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanEarnGreatPeople() const {
    return m_CanEarnGreatPeople;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanGiveInfluence() const {
    return m_CanGiveInfluence;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanFoundCities() const {
    return m_CanFoundCities;
}
inline bool GameCore::Definition::CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const {
    return m_IgnoresUnitStrategicResourceRequirements;
}

namespace GameCore::Definition {
inline void CivilizationLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CivilizationLevel::GetTypeName() const {
    return m_CivilizationLevelType.c_str();
}
}
namespace GameCore::Definition {
inline bool CivilizationLevel::IsCanAnnexTilesWithCulture() const { return m_CanAnnexTilesWithCulture; }
}
namespace GameCore::Definition {
inline bool CivilizationLevel::IsCanReceiveInfluence() const { return m_CanReceiveInfluence; }
}
namespace GameCore::Definition {
inline const DiplomaticStartStateReferenceCollection & CivilizationLevel::GetDiplomaticStartCollection() const {
    return m_DiplomaticStartCollection;
}
}
namespace GameCore::Definition {
inline void CivilizationLevel::SetDiplomaticStartCollection(DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    m_DiplomaticStartCollection = std::move(diplomaticStartCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f0120
void ResolveReferences_CivilizationLevelDiplomaticStartCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationLevelCollection & civilizationLevel, const GameCore::Definition::DiplomaticStartStateCollection & diplomaticStartStateDefinitions);

} // namespace GameCore::Definition

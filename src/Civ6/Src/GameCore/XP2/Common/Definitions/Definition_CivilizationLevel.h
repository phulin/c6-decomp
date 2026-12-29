#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

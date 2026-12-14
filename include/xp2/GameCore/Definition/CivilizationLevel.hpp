#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CivilizationLevel : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x1fe2310
    bool IsCanBuildWonders() const;
    // XP2 declaration 0x2096e30
    const GameCore::Definition::DiplomaticStartStateReferenceCollection & GetDiplomaticStartCollection() const;
    // XP2 declaration 0x2097220
    uint32_t GetCivilizationLevelTypeHash() const;
    // XP2 declaration 0x21eff10
    void SetCivilizationLevelType(const char * civilizationLevelType);
    // XP2 declaration 0x222a540
    CivilizationLevel();
    // XP2 declaration 0x222a590
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222a5a0
    void SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture);
    // XP2 declaration 0x222a5b0
    void SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold);
    // XP2 declaration 0x222a5d0
    void SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence);
    // XP2 declaration 0x222a5f0
    void SetIsCanBuildWonders(bool canBuildWonders);
    // XP2 declaration 0x222a610
    void SetIsCanEarnGreatPeople(bool canEarnGreatPeople);
    // XP2 declaration 0x222a630
    void SetIsCanFoundCities(bool canFoundCities);
    // XP2 declaration 0x222a650
    void SetIsCanGiveInfluence(bool canGiveInfluence);
    // XP2 declaration 0x222a670
    void SetIsCanReceiveInfluence(bool canReceiveInfluence);
    // XP2 declaration 0x222a690
    void SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements);
    // XP2 declaration 0x222a6b0
    void SetStartingTilesForCity(int32_t startingTilesForCity);
    // XP2 declaration 0x227a070
    // XP2 declaration 0x227a0a0
    virtual ~CivilizationLevel();
    // XP2 declaration 0x228afe0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228b2c0
    void SetDiplomaticStartCollection(GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
    // XP2 declaration 0x22b8320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b400
    const char * GetTypeName() const;
    // XP2 declaration 0x295ba50
    uint32_t GetCollectionIndex() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivilizationLevelTypeHash;  // 0x18
    int32_t m_StartingTilesForCity;  // 0x1c
    String::Basic m_CivilizationLevelType;  // 0x20
    bool m_CanAnnexTilesWithCulture;  // 0x28
    bool m_CanAnnexTilesWithGold;  // 0x28
    bool m_CanAnnexTilesWithReceivedInfluence;  // 0x28
    bool m_CanBuildWonders;  // 0x28
    bool m_CanEarnGreatPeople;  // 0x28
    bool m_CanFoundCities;  // 0x28
    bool m_CanGiveInfluence;  // 0x28
    bool m_CanReceiveInfluence;  // 0x28
    bool m_IgnoresUnitStrategicResourceRequirements;  // 0x29
    GameCore::Definition::DiplomaticStartStateReferenceCollection m_DiplomaticStartCollection;  // 0x30
};

} // namespace xp2::GameCore::Definition

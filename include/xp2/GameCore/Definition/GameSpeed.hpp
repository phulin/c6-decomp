#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e3cd0
    const char * GetGameSpeedType() const;
    // XP2 declaration 0x21f9a50
    void SetDescription(const char * description);
    // XP2 declaration 0x21f9ab0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x21f9af0
    void SetName(const char * name);
    // XP2 declaration 0x22350a0
    GameSpeed();
    // XP2 declaration 0x2235130
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235140
    void SetCivicUnlockMaxCost(int32_t civicUnlockMaxCost);
    // XP2 declaration 0x2235150
    void SetCivicUnlockMinCost(int32_t civicUnlockMinCost);
    // XP2 declaration 0x2235160
    void SetCivicUnlockPerTurnDrop(int32_t civicUnlockPerTurnDrop);
    // XP2 declaration 0x2235170
    void SetCostMultiplier(int32_t costMultiplier);
    // XP2 declaration 0x227c100
    // XP2 declaration 0x227c150
    virtual ~GameSpeed();
    // XP2 declaration 0x2293a80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2293d60
    void SetGameSpeedScalingCollection(GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
    // XP2 declaration 0x22940e0
    void SetGameSpeedTurnCollection(GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
    // XP2 declaration 0x22cddc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c0e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c110
    const char * GetTypeName() const;
    // XP2 declaration 0x295bd70
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GameSpeedTypeHash;  // 0x18
    int32_t m_CivicUnlockMaxCost;  // 0x1c
    int32_t m_CivicUnlockMinCost;  // 0x20
    int32_t m_CivicUnlockPerTurnDrop;  // 0x24
    int32_t m_CostMultiplier;  // 0x28
    String::Basic m_GameSpeedType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x48
    GameCore::Definition::GameSpeed_ScalingReferenceCollection m_GameSpeedScalingCollection;  // 0x58
    GameCore::Definition::GameSpeed_TurnReferenceCollection m_GameSpeedTurnCollection;  // 0x70
};

} // namespace xp2::GameCore::Definition

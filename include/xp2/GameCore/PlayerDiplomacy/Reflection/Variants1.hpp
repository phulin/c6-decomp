#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::PlayerDiplomacy::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27cf120
    Variants1();
    // XP2 declaration 0x27cf130
    ~Variants1();
    // XP2 declaration 0x27cf150
    GameCore::PlayerDiplomacy::Reflection::Variants1 & operator=(const GameCore::PlayerDiplomacy::Reflection::Variants1 &);
    // XP2 declaration 0x27d0180
    Variants1(GameCore::PlayerDiplomacy::Reflection::Variants1 &&);
    // XP2 declaration 0x27d0850
    Variants1(const GameCore::PlayerDiplomacy::Reflection::Variants1 &);
private:
    xp2::Type<"Types::StaticArray<bool, 64>"> m_bAtWarWith;  // 0x0
    xp2::Type<"Types::StaticArray<int, 64>"> m_iMetTurn;  // 0x40
    xp2::Type<"Types::StaticArray<bool, 64>"> m_bCanDeclareWarOn;  // 0x140
    xp2::Type<"Types::StaticArray<bool, 64>"> m_bCanLiberateCityTo;  // 0x180
    xp2::Type<"Types::StaticArray<bool, 64>"> m_bCanMakePeaceWith;  // 0x1c0
    xp2::Type<"Types::StaticArray<bool, 64>"> m_bIsEnforcingBorders;  // 0x200
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAtWarChangeTurn;  // 0x240
    xp2::Type<"Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64>"> m_diplomaticVisibility;  // 0x340
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAllianceLevel;  // 0x440
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAlliancePoints;  // 0x540
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAlliancePointsForLevel;  // 0x640
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAlliancePointsPerTurn;  // 0x740
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAllianceType;  // 0x840
    xp2::Type<"Types::StaticArray<int, 64>"> m_iAllianceTurnsToExpiration;  // 0x940
    xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> m_sAlliancePointTooltips;  // 0xa40
    xp2::Type<"Types::StaticArray<int, 64>"> m_iGrievances;  // 0xc40
    int m_iSpyCapacity;  // 0xd40
};

} // namespace xp2::GameCore::PlayerDiplomacy::Reflection

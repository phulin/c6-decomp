#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerDiplomacy::Reflection::Variants1
namespace GameCore::PlayerDiplomacy::Reflection {
struct Variants1 {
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
    Types::StaticArray<bool, 64> m_bAtWarWith;  // offset 0x0
    Types::StaticArray<int, 64> m_iMetTurn;  // offset 0x40
    Types::StaticArray<bool, 64> m_bCanDeclareWarOn;  // offset 0x140
    Types::StaticArray<bool, 64> m_bCanLiberateCityTo;  // offset 0x180
    Types::StaticArray<bool, 64> m_bCanMakePeaceWith;  // offset 0x1c0
    Types::StaticArray<bool, 64> m_bIsEnforcingBorders;  // offset 0x200
    Types::StaticArray<int, 64> m_iAtWarChangeTurn;  // offset 0x240
    Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64> m_diplomaticVisibility;  // offset 0x340
    Types::StaticArray<int, 64> m_iAllianceLevel;  // offset 0x440
    Types::StaticArray<int, 64> m_iAlliancePoints;  // offset 0x540
    Types::StaticArray<int, 64> m_iAlliancePointsForLevel;  // offset 0x640
    Types::StaticArray<int, 64> m_iAlliancePointsPerTurn;  // offset 0x740
    Types::StaticArray<int, 64> m_iAllianceType;  // offset 0x840
    Types::StaticArray<int, 64> m_iAllianceTurnsToExpiration;  // offset 0x940
    Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> m_sAlliancePointTooltips;  // offset 0xa40
    Types::StaticArray<int, 64> m_iGrievances;  // offset 0xc40
    int m_iSpyCapacity;  // offset 0xd40
};
}
#endif // XP2 scaffold

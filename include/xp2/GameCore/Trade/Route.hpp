#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class Route {
public:
    // XP2 declaration 0x2c117a0
    ~Route();
    // XP2 declaration 0x2c11a50
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2c11b40
    String::Basic toLogString() const;
private:
    int m_iID;  // 0x0
    int m_iStartTurn;  // 0x4
    xp2::Type<"GameCore::Player::UnitID"> m_kTraderUnit;  // 0x8
    xp2::Type<"GameCore::Player::CityID"> m_Origin;  // 0x10
    xp2::Type<"GameCore::Player::CityID"> m_Destination;  // 0x18
    GameCore::ResourceTypes m_eResourceType;  // 0x20
    int m_iResourceQuantity;  // 0x24
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axOriginYields;  // 0x28
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axDestinationYields;  // 0x48
    bool m_bFinalizing;  // 0x68
};

} // namespace xp2::GameCore::Trade

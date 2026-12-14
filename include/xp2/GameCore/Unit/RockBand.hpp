#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class RockBand {
public:
    // XP2 declaration 0x2c2d2e0
    GameCore::Unit::RockBand & operator=(const GameCore::Unit::RockBand &);
    // XP2 declaration 0x2c3d4b0
    ~RockBand();
    // XP2 declaration 0x2c3d510
    GameCore::Unit::RockBand & operator=(GameCore::Unit::RockBand &&);
    // XP2 declaration 0x2c454e0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    bool m_bMaxLevel;  // 0x8
    bool m_bMaxPromotions;  // 0x9
    int m_iLevel;  // 0xc
    int m_iAlbumSales;  // 0x10
    int m_iPostTourismBombForeignLoyalty;  // 0x14
    int m_iModifiedRockbandLevelNationalPark;  // 0x18
    int m_iModifiedTourismBombValueNationalPark;  // 0x1c
    int m_iModifiedRockbandLevelNaturalWonder;  // 0x20
    int m_iModifiedTourismBombValueNaturalWonder;  // 0x24
    int m_iModifiedTourismBombPlayerRange;  // 0x28
    int m_iModifiedTourismBombValueAtRange;  // 0x2c
    int m_iModifiedTourismBombConvertCity;  // 0x30
    int m_iModifiedTourismBombValueTargetPeace;  // 0x34
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiModifiedRockbandLevelDistrict;  // 0x38
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiModifiedRockbandLevelImprovement;  // 0x50
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiModifiedTourismBombValueDistrict;  // 0x68
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiModifiedTourismBombValueImprovement;  // 0x80
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiConcertPlots;  // 0x98
    xp2::Type<"GameCore::Unit::RockBand::YieldArray"> m_aModifiedYieldPerTourismBomb;  // 0xb0
};

} // namespace xp2::GameCore::Unit

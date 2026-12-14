#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Trade {
public:
    // XP2 declaration 0x20e0370
    Trade(const GameCore::City::Trade &);
    // XP2 declaration 0x28b3840
    GameCore::City::Trade & operator=(const GameCore::City::Trade &);
    // XP2 declaration 0x28c7c20
    ~Trade();
    // XP2 declaration 0x28c8850
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axFlatYieldBonusToOthersForDomestic;  // 0x8
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axFlatYieldBonusToOthers;  // 0x28
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axFlatYieldBonusFromOthers;  // 0x48
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axFlatYieldBonusForDomestic;  // 0x68
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axFlatYieldBonusForInternational;  // 0x88
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerLocalBonusResourceForDomestic;  // 0xa8
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerLocalBonusResourceForInternational;  // 0xc8
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerDestinationLuxuryResourceForInternational;  // 0xe8
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerDestinationStrategicResourceForDomestic;  // 0x108
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerDestinationStrategicResourceForInternational;  // 0x128
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldFromForeignRoutesPassingThrough;  // 0x148
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerLocalLuxuryResourceForInternational;  // 0x168
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerLocalStrategicResourceForInternational;  // 0x188
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axYieldPerMajorTradePartner;  // 0x1a8
    xp2::Type<"GameCore::City::Trade::TradingPostArray"> m_vbConstructedTradingPosts;  // 0x1c8
    int m_iNumForeignRoutesPassingThrough;  // 0x230
};

} // namespace xp2::GameCore::City

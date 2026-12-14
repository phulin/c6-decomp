#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Resources {
public:
    // XP2 declaration 0x28b2d10
    GameCore::City::Resources & operator=(const GameCore::City::Resources &);
    // XP2 declaration 0x28c6740
    ~Resources();
    // XP2 declaration 0x28c6a40
    // DWARF: void GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const;
    void GetLocalResourceTypes(xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & resourceCounts, bool improved) const;
    // XP2 declaration 0x28c6d10
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    int m_HarvestBonusModifier;  // 0x8
    int m_iExtraAccumulationModifier;  // 0xc
    int m_iExtraAccumulationForStrategicDiversityModifier;  // 0x10
    int m_iExtraAmenityModifier;  // 0x14
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiExtraAccumulationTerrainModifier;  // 0x18
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiExtraAccumulationSpecificResourceModifier;  // 0x30
    xp2::Type<"GameCore::City::Resources::YieldArray"> m_aResourceYieldByCount;  // 0x48
    xp2::Type<"GameCore::City::Resources::YieldArray"> m_aYieldByNumberOfResources;  // 0x68
};

} // namespace xp2::GameCore::City

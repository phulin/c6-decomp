#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitRockBand::EventStream { class Entry; }
namespace GameCore::Unit { class RockBand; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Unit_PlotList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"

namespace GameCore::Cache::Unit {

class RockBand {
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;
    GameCore::UnitRockBand::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x2807f10
    RockBand(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x2807f20
    void Initialize(const GameCore::Unit::RockBand * pkUnitRockBand, bool bInitailizeChildObjects);
    // XP2 declaration 0x2807f30
    void Update(const GameCore::Unit::RockBand * pkUnitRockBand, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2807fc0
    void Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2807fe0
    int GetRockBandLevel() const;
    // XP2 declaration 0x2807ff0
    int GetAlbumSales() const;
    // XP2 declaration 0x2808000
    bool IsMaxLevel() const;
    // XP2 declaration 0x2808010
    bool IsMaxPromotions() const;
    // XP2 declaration 0x2808020
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    // XP2 declaration 0x2808080
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
    // XP2 declaration 0x2808070
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2807f80
    static void Fill(const GameCore::Unit::RockBand * pkUnitRockBand, GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#ifndef _MSC_VER
namespace GameCore::Cache::Unit {
inline int RockBand::GetRockBandLevel() const {
    return m_Variants.m_iRockBandLevel;
}
}
namespace GameCore::Cache::Unit {
inline int RockBand::GetAlbumSales() const {
    return m_Variants.m_iAlbumSales;
}
}
#endif

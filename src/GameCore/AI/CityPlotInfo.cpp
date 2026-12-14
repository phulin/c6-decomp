#include "GameCore/AI/CityPlotInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd5890
CityPlotInfo::CityPlotInfo()
    : Resource{-1}, Feature{-1}, Location(PlotCoord::Default()), Neighbors{},
      DistrictPresentValue{}, BuildingAdjacencyBonuses{}, ImprovementPresentValue{},
      ProjectPresentValue{}, UnitPresentValue{}, Reservation{}, HasImprovement{},
      HasDistrict{}, HasPillagedImprovement{}, FeatureRemovable{}, CanBuildImprovement{},
      CanBuildDistrict{}, CanPlaceBuilding{}, CanPurchase{}, NeighborCanHaveDistrict{},
      Revealed{}, Owned{}, Worked{} {}

// XP2 pending 0x1ff8e20
CityPlotInfo::CityPlotInfo(GameCore::AI::CityPlotInfo &&) {
    /* XP2 assembly
    0x1ff8e20: push   r14
    0x1ff8e22: push   rbx
    0x1ff8e23: push   rax
    0x1ff8e24: mov    rbx,rsi
    0x1ff8e27: mov    r14,rdi
    0x1ff8e2a: mov    rax,QWORD PTR [rbx]
    0x1ff8e2d: mov    QWORD PTR [r14],rax
    0x1ff8e30: lea    rdi,[r14+0x8]
    0x1ff8e34: lea    rsi,[rbx+0x8]
    0x1ff8e38: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x1ff8e3d: movups xmm0,XMMWORD PTR [rbx+0x4c]
    0x1ff8e41: movups XMMWORD PTR [r14+0x4c],xmm0
    0x1ff8e46: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x1ff8e4a: movups xmm1,XMMWORD PTR [rbx+0x20]
    0x1ff8e4e: movups xmm2,XMMWORD PTR [rbx+0x30]
    0x1ff8e52: movups xmm3,XMMWORD PTR [rbx+0x40]
    0x1ff8e56: movups XMMWORD PTR [r14+0x40],xmm3
    0x1ff8e5b: movups XMMWORD PTR [r14+0x30],xmm2
    0x1ff8e60: movups XMMWORD PTR [r14+0x20],xmm1
    0x1ff8e65: movups XMMWORD PTR [r14+0x10],xmm0
    0x1ff8e6a: add    rsp,0x8
    0x1ff8e6e: pop    rbx
    0x1ff8e6f: pop    r14
    0x1ff8e71: ret
    */
    xp2::unimplemented(0x1ff8e20);
}

// XP2 pending 0x1ffb730
CityPlotInfo::CityPlotInfo(const GameCore::AI::CityPlotInfo &) {
    /* XP2 assembly
    0x1ffb730: push   r14
    0x1ffb732: push   rbx
    0x1ffb733: push   rax
    0x1ffb734: mov    rbx,rsi
    0x1ffb737: mov    r14,rdi
    0x1ffb73a: mov    rax,QWORD PTR [rbx]
    0x1ffb73d: mov    QWORD PTR [r14],rax
    0x1ffb740: lea    rdi,[r14+0x8]
    0x1ffb744: lea    rsi,[rbx+0x8]
    0x1ffb748: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x1ffb74d: movups xmm0,XMMWORD PTR [rbx+0x4c]
    0x1ffb751: movups XMMWORD PTR [r14+0x4c],xmm0
    0x1ffb756: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x1ffb75a: movups xmm1,XMMWORD PTR [rbx+0x20]
    0x1ffb75e: movups xmm2,XMMWORD PTR [rbx+0x30]
    0x1ffb762: movups xmm3,XMMWORD PTR [rbx+0x40]
    0x1ffb766: movups XMMWORD PTR [r14+0x40],xmm3
    0x1ffb76b: movups XMMWORD PTR [r14+0x30],xmm2
    0x1ffb770: movups XMMWORD PTR [r14+0x20],xmm1
    0x1ffb775: movups XMMWORD PTR [r14+0x10],xmm0
    0x1ffb77a: add    rsp,0x8
    0x1ffb77e: pop    rbx
    0x1ffb77f: pop    r14
    0x1ffb781: ret
    */
    xp2::unimplemented(0x1ffb730);
}

} // namespace GameCore::AI

#include "GameCore/Exports/MapCityPlots.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8aae0
void MapCityPlots::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8aaf0
void* MapCityPlots::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8ab00
MapCityPlots::MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots)
    : m_pkMapCityPlots(pkMapCityPlots), m_pkCacheMapCityPlots(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ab40
MapCityPlots::MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots)
    : m_pkMapCityPlots(nullptr), m_pkCacheMapCityPlots(pkMapCityPlots), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ab80
MapCityPlots::~MapCityPlots() = default;

// Linux XP2 RVA 0x2c8ab90
void * MapCityPlots::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapCityPlots1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapCityPlots1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8abf0
void MapCityPlots::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c8ac00
GameCore::Player::CityID MapCityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c8ac00: push   r15
    0x2c8ac02: push   r14
    0x2c8ac04: push   rbx
    0x2c8ac05: sub    rsp,0x10
    0x2c8ac09: mov    r14,rdi
    0x2c8ac0c: mov    rbx,QWORD PTR [rsi+0x8]
    0x2c8ac10: test   rbx,rbx
    0x2c8ac13: je     2c8ac35
    0x2c8ac15: lea    r15,[rsp+0x8]
    0x2c8ac1a: mov    rdi,r15
    0x2c8ac1d: mov    rsi,rdx
    0x2c8ac20: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8ac25: mov    rdi,r14
    0x2c8ac28: mov    rsi,rbx
    0x2c8ac2b: mov    rdx,r15
    0x2c8ac2e: call   1f0fd10 <GameCore::Map::CityPlots::GetWorkingCityID(GameCore::PlotCoord) const@plt>
    0x2c8ac33: jmp    2c8ac4d
    0x2c8ac35: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8ac39: mov    rdi,r14
    0x2c8ac3c: test   rsi,rsi
    0x2c8ac3f: je     2c8ac48
    0x2c8ac41: call   1e4ec50 <GameCore::Cache::Map::CityPlots::GetWorkingCityID(GameCore::PlotCoord const&) const@plt>
    0x2c8ac46: jmp    2c8ac4d
    0x2c8ac48: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2c8ac4d: mov    rax,r14
    0x2c8ac50: add    rsp,0x10
    0x2c8ac54: pop    rbx
    0x2c8ac55: pop    r14
    0x2c8ac57: pop    r15
    0x2c8ac59: ret
    */
    xp2::unimplemented(0x2c8ac00);
}

// XP2 pending 0x2c8ac60
GameCore::Player::CityID MapCityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c8ac60: push   r15
    0x2c8ac62: push   r14
    0x2c8ac64: push   rbx
    0x2c8ac65: sub    rsp,0x10
    0x2c8ac69: mov    r14,rdi
    0x2c8ac6c: mov    rbx,QWORD PTR [rsi+0x8]
    0x2c8ac70: test   rbx,rbx
    0x2c8ac73: je     2c8ac95
    0x2c8ac75: lea    r15,[rsp+0x8]
    0x2c8ac7a: mov    rdi,r15
    0x2c8ac7d: mov    rsi,rdx
    0x2c8ac80: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8ac85: mov    rdi,r14
    0x2c8ac88: mov    rsi,rbx
    0x2c8ac8b: mov    rdx,r15
    0x2c8ac8e: call   1e99170 <GameCore::Map::CityPlots::GetPurchasedByCityID(GameCore::PlotCoord) const@plt>
    0x2c8ac93: jmp    2c8acad
    0x2c8ac95: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8ac99: mov    rdi,r14
    0x2c8ac9c: test   rsi,rsi
    0x2c8ac9f: je     2c8aca8
    0x2c8aca1: call   1fb05b0 <GameCore::Cache::Map::CityPlots::GetPurchasedByCityID(GameCore::PlotCoord const&) const@plt>
    0x2c8aca6: jmp    2c8acad
    0x2c8aca8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2c8acad: mov    rax,r14
    0x2c8acb0: add    rsp,0x10
    0x2c8acb4: pop    rbx
    0x2c8acb5: pop    r14
    0x2c8acb7: pop    r15
    0x2c8acb9: ret
    */
    xp2::unimplemented(0x2c8ac60);
}

// XP2 pending 0x2c8acc0
unsigned int MapCityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, xp2::Type<"GameCore::Interfaces::IMapCityPlots1::CityPlotArray"> & kOutput) const {
    /* XP2 assembly
    0x2c8acc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8acc4: test   rax,rax
    0x2c8acc7: je     2c8acd1
    0x2c8acc9: mov    rdi,rax
    0x2c8accc: jmp    1ec8090 <GameCore::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c8acd1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8acd5: test   rdi,rdi
    0x2c8acd8: je     2c8acdf
    0x2c8acda: jmp    1f5da10 <GameCore::Cache::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c8acdf: xor    eax,eax
    0x2c8ace1: ret
    */
    xp2::unimplemented(0x2c8acc0);
}

// Linux XP2 RVA 0x2c8ad10
unsigned int MapCityPlots::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ad20
unsigned int MapCityPlots::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

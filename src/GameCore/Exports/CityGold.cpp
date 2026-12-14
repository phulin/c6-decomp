#include "GameCore/Exports/CityGold.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ba10
void CityGold::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7ba20
void* CityGold::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7ba30
CityGold::CityGold(GameCore::City::Gold * pkGold)
    : m_pkGold(pkGold), m_pkCacheGold(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ba70
CityGold::CityGold(const GameCore::Cache::City::Gold * pkGold)
    : m_pkGold(nullptr), m_pkCacheGold(pkGold), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bab0
CityGold::~CityGold() = default;

// Linux XP2 RVA 0x2c7bac0
void * CityGold::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityGold1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityGold1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7bb20
void CityGold::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c7bb30
int CityGold::GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) {
    /* XP2 assembly
    0x2c7bb30: push   rbp
    0x2c7bb31: push   r14
    0x2c7bb33: push   rbx
    0x2c7bb34: sub    rsp,0x10
    0x2c7bb38: mov    r14d,ecx
    0x2c7bb3b: mov    ebp,esi
    0x2c7bb3d: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c7bb41: test   rbx,rbx
    0x2c7bb44: je     2c7bb6c
    0x2c7bb46: lea    rdi,[rsp+0x8]
    0x2c7bb4b: mov    esi,edx
    0x2c7bb4d: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c7bb52: mov    edx,DWORD PTR [rsp+0x8]
    0x2c7bb56: mov    rdi,rbx
    0x2c7bb59: mov    esi,ebp
    0x2c7bb5b: mov    ecx,r14d
    0x2c7bb5e: call   1f23900 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const@plt>
    0x2c7bb63: add    rsp,0x10
    0x2c7bb67: pop    rbx
    0x2c7bb68: pop    r14
    0x2c7bb6a: pop    rbp
    0x2c7bb6b: ret
    0x2c7bb6c: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7bb70: mov    esi,ebp
    0x2c7bb72: mov    ecx,r14d
    0x2c7bb75: add    rsp,0x10
    0x2c7bb79: pop    rbx
    0x2c7bb7a: pop    r14
    0x2c7bb7c: pop    rbp
    0x2c7bb7d: jmp    1edd220 <GameCore::Cache::City::Gold::GetPurchaseCost(GameCore::YieldTypes, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    */
    xp2::unimplemented(0x2c7bb30);
}

// XP2 pending 0x2c7bb90
int CityGold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord) {
    /* XP2 assembly
    0x2c7bb90: push   r14
    0x2c7bb92: push   rbx
    0x2c7bb93: sub    rsp,0x18
    0x2c7bb97: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c7bb9b: test   rbx,rbx
    0x2c7bb9e: je     2c7bbbc
    0x2c7bba0: lea    r14,[rsp+0x10]
    0x2c7bba5: mov    rdi,r14
    0x2c7bba8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c7bbad: xor    edx,edx
    0x2c7bbaf: mov    rdi,rbx
    0x2c7bbb2: mov    rsi,r14
    0x2c7bbb5: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x2c7bbba: jmp    2c7bbd8
    0x2c7bbbc: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c7bbc0: lea    r14,[rsp+0x8]
    0x2c7bbc5: mov    rdi,r14
    0x2c7bbc8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c7bbcd: mov    rdi,rbx
    0x2c7bbd0: mov    rsi,r14
    0x2c7bbd3: call   1f67bf0 <GameCore::Cache::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord) const@plt>
    0x2c7bbd8: add    rsp,0x18
    0x2c7bbdc: pop    rbx
    0x2c7bbdd: pop    r14
    0x2c7bbdf: ret
    */
    xp2::unimplemented(0x2c7bb90);
}

// XP2 pending 0x2c7bbe0
bool CityGold::CanPlaceUnit(unsigned int unitHash) {
    /* XP2 assembly
    0x2c7bbe0: push   rbx
    0x2c7bbe1: sub    rsp,0x10
    0x2c7bbe5: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c7bbe9: test   rbx,rbx
    0x2c7bbec: je     2c7bc0a
    0x2c7bbee: lea    rdi,[rsp+0x8]
    0x2c7bbf3: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c7bbf8: mov    esi,DWORD PTR [rsp+0x8]
    0x2c7bbfc: mov    rdi,rbx
    0x2c7bbff: call   1dfe7d0 <GameCore::City::Gold::CanPlaceUnitByHash(GameCore::HashID) const@plt>
    0x2c7bc04: add    rsp,0x10
    0x2c7bc08: pop    rbx
    0x2c7bc09: ret
    0x2c7bc0a: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7bc0e: add    rsp,0x10
    0x2c7bc12: pop    rbx
    0x2c7bc13: jmp    1e650a0 <GameCore::Cache::City::Gold::CanPlaceUnit(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c7bbe0);
}

// XP2 pending 0x2c7bc20
void CityGold::FillCache(xp2::Type<"GameCore::CityGold::Reflection::Constants1"> * pkData) {
    /* XP2 assembly
    0x2c7bc20: ret
    */
    xp2::unimplemented(0x2c7bc20);
}

// XP2 pending 0x2c7bc30
void CityGold::FillCache(xp2::Type<"GameCore::CityGold::Reflection::Variants1"> * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7bc30: ret
    */
    xp2::unimplemented(0x2c7bc30);
}

// Linux XP2 RVA 0x2c7bc80
unsigned int CityGold::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7bc90
unsigned int CityGold::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

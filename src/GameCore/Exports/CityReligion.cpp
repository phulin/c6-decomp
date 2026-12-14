#include "GameCore/Exports/CityReligion.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c3e0
void CityReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7c3f0
void* CityReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7c400
CityReligion::CityReligion(GameCore::City::Religion * pkInstance)
    : m_pkInstance(pkInstance), m_pkCacheInstance(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c440
CityReligion::CityReligion(const GameCore::Cache::City::Religion * pkInstance)
    : m_pkInstance(nullptr), m_pkCacheInstance(pkInstance), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c480
CityReligion::~CityReligion() = default;

// Linux XP2 RVA 0x2c7c490
void * CityReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityReligion1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7c4f0
void CityReligion::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c7c500
GameCore::ReligionTypes CityReligion::GetMajorityReligion() const {
    /* XP2 assembly
    0x2c7c500: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c504: test   rax,rax
    0x2c7c507: je     2c7c511
    0x2c7c509: mov    rdi,rax
    0x2c7c50c: jmp    1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x2c7c511: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c515: jmp    1fb8d40 <GameCore::Cache::City::Religion::GetMajorityReligion() const@plt>
    */
    xp2::unimplemented(0x2c7c500);
}

// XP2 pending 0x2c7c520
GameCore::BeliefTypes CityReligion::GetActivePantheon() const {
    /* XP2 assembly
    0x2c7c520: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c524: test   rax,rax
    0x2c7c527: je     2c7c531
    0x2c7c529: mov    rdi,rax
    0x2c7c52c: jmp    1fb8bb8 <GameCore::City::Religion::GetActivePantheon() const@plt>
    0x2c7c531: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c535: jmp    1fb9278 <GameCore::Cache::City::Religion::GetActivePantheon() const@plt>
    */
    xp2::unimplemented(0x2c7c520);
}

// XP2 pending 0x2c7c540
GameCore::FixedPoint CityReligion::GetPressureFromCity() const {
    /* XP2 assembly
    0x2c7c540: push   rbx
    0x2c7c541: mov    rbx,rdi
    0x2c7c544: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c548: test   rax,rax
    0x2c7c54b: je     2c7c55a
    0x2c7c54d: mov    rdi,rbx
    0x2c7c550: mov    rsi,rax
    0x2c7c553: call   1ebc560 <GameCore::City::Religion::GetPressureFromCity() const@plt>
    0x2c7c558: jmp    2c7c566
    0x2c7c55a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c55e: mov    rdi,rbx
    0x2c7c561: call   1fb9578 <GameCore::Cache::City::Religion::GetPressureFromCity() const@plt>
    0x2c7c566: mov    rax,rbx
    0x2c7c569: pop    rbx
    0x2c7c56a: ret
    */
    xp2::unimplemented(0x2c7c540);
}

// XP2 pending 0x2c7c570
GameCore::FixedPoint CityReligion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c7c570: push   rbx
    0x2c7c571: mov    rbx,rdi
    0x2c7c574: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c578: test   rax,rax
    0x2c7c57b: je     2c7c58a
    0x2c7c57d: mov    rdi,rbx
    0x2c7c580: mov    rsi,rax
    0x2c7c583: call   1e3f4c0 <GameCore::City::Religion::GetTotalPressureOnCity(GameCore::ReligionTypes) const@plt>
    0x2c7c588: jmp    2c7c596
    0x2c7c58a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c58e: mov    rdi,rbx
    0x2c7c591: call   1fb97d8 <GameCore::Cache::City::Religion::GetTotalPressureOnCity(GameCore::ReligionTypes) const@plt>
    0x2c7c596: mov    rax,rbx
    0x2c7c599: pop    rbx
    0x2c7c59a: ret
    */
    xp2::unimplemented(0x2c7c570);
}

// XP2 pending 0x2c7c5a0
GameCore::FixedPoint CityReligion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    /* XP2 assembly
    0x2c7c5a0: push   rbx
    0x2c7c5a1: mov    rbx,rdi
    0x2c7c5a4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c5a8: test   rax,rax
    0x2c7c5ab: je     2c7c5ba
    0x2c7c5ad: mov    rdi,rbx
    0x2c7c5b0: mov    rsi,rax
    0x2c7c5b3: call   1e28830 <GameCore::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::Player::ComponentID const&) const@plt>
    0x2c7c5b8: jmp    2c7c5c6
    0x2c7c5ba: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c5be: mov    rdi,rbx
    0x2c7c5c1: call   1f5c2d0 <GameCore::Cache::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::Player::ComponentID const&) const@plt>
    0x2c7c5c6: mov    rax,rbx
    0x2c7c5c9: pop    rbx
    0x2c7c5ca: ret
    */
    xp2::unimplemented(0x2c7c5a0);
}

// XP2 pending 0x2c7c5d0
GameCore::ReligionTypes CityReligion::GetNextReligion() const {
    /* XP2 assembly
    0x2c7c5d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c5d4: test   rax,rax
    0x2c7c5d7: je     2c7c5e1
    0x2c7c5d9: mov    rdi,rax
    0x2c7c5dc: jmp    1f69fd0 <GameCore::City::Religion::GetNextReligion() const@plt>
    0x2c7c5e1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c5e5: jmp    1fb8890 <GameCore::Cache::City::Religion::GetNextReligion() const@plt>
    */
    xp2::unimplemented(0x2c7c5d0);
}

// XP2 pending 0x2c7c5f0
int CityReligion::GetTurnsToNextReligion() const {
    /* XP2 assembly
    0x2c7c5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c5f4: test   rax,rax
    0x2c7c5f7: je     2c7c601
    0x2c7c5f9: mov    rdi,rax
    0x2c7c5fc: jmp    1f7ff30 <GameCore::City::Religion::GetTurnsToNextReligion() const@plt>
    0x2c7c601: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c605: jmp    1fb9170 <GameCore::Cache::City::Religion::GetTurnsToNextReligion() const@plt>
    */
    xp2::unimplemented(0x2c7c5f0);
}

// Linux XP2 RVA 0x2c7c650
unsigned int CityReligion::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7c660
unsigned int CityReligion::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

#include "GameCore/Exports/CityPower.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c170
void CityPower::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7c180
void* CityPower::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7c190
CityPower::CityPower(GameCore::City::Power * pkPower)
    : m_pkPower(pkPower), m_pkCachePower(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c1d0
CityPower::CityPower(const GameCore::Cache::City::Power * pkPower)
    : m_pkPower(nullptr), m_pkCachePower(pkPower), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c210
CityPower::~CityPower() = default;

// Linux XP2 RVA 0x2c7c220
void * CityPower::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityPower1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityPower1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7c280
void CityPower::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c7c290
GameCore::FixedPoint CityPower::GetFreePower() const {
    /* XP2 assembly
    0x2c7c290: push   rbx
    0x2c7c291: mov    rbx,rdi
    0x2c7c294: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c298: test   rax,rax
    0x2c7c29b: je     2c7c2aa
    0x2c7c29d: mov    rdi,rbx
    0x2c7c2a0: mov    rsi,rax
    0x2c7c2a3: call   1f76220 <GameCore::City::Power::GetFreePower() const@plt>
    0x2c7c2a8: jmp    2c7c2b6
    0x2c7c2aa: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c2ae: mov    rdi,rbx
    0x2c7c2b1: call   1fb8eb8 <GameCore::Cache::City::Power::GetFreePower() const@plt>
    0x2c7c2b6: mov    rax,rbx
    0x2c7c2b9: pop    rbx
    0x2c7c2ba: ret
    */
    xp2::unimplemented(0x2c7c290);
}

// XP2 pending 0x2c7c2c0
GameCore::FixedPoint CityPower::GetTemporaryPower() const {
    /* XP2 assembly
    0x2c7c2c0: push   rbx
    0x2c7c2c1: mov    rbx,rdi
    0x2c7c2c4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c2c8: test   rax,rax
    0x2c7c2cb: je     2c7c2da
    0x2c7c2cd: mov    rdi,rbx
    0x2c7c2d0: mov    rsi,rax
    0x2c7c2d3: call   1ebcc00 <GameCore::City::Power::GetTemporaryPower() const@plt>
    0x2c7c2d8: jmp    2c7c2e6
    0x2c7c2da: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c2de: mov    rdi,rbx
    0x2c7c2e1: call   1fb8fa0 <GameCore::Cache::City::Power::GetTemporaryPower() const@plt>
    0x2c7c2e6: mov    rax,rbx
    0x2c7c2e9: pop    rbx
    0x2c7c2ea: ret
    */
    xp2::unimplemented(0x2c7c2c0);
}

// XP2 pending 0x2c7c2f0
GameCore::FixedPoint CityPower::GetRequiredPower() const {
    /* XP2 assembly
    0x2c7c2f0: push   rbx
    0x2c7c2f1: mov    rbx,rdi
    0x2c7c2f4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c2f8: test   rax,rax
    0x2c7c2fb: je     2c7c30a
    0x2c7c2fd: mov    rdi,rbx
    0x2c7c300: mov    rsi,rax
    0x2c7c303: call   1e36230 <GameCore::City::Power::GetRequiredPower() const@plt>
    0x2c7c308: jmp    2c7c316
    0x2c7c30a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c30e: mov    rdi,rbx
    0x2c7c311: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x2c7c316: mov    rax,rbx
    0x2c7c319: pop    rbx
    0x2c7c31a: ret
    */
    xp2::unimplemented(0x2c7c2f0);
}

// XP2 pending 0x2c7c320
GameCore::FixedPoint CityPower::GetMissingPower() const {
    /* XP2 assembly
    0x2c7c320: push   rbx
    0x2c7c321: mov    rbx,rdi
    0x2c7c324: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c328: test   rax,rax
    0x2c7c32b: je     2c7c33a
    0x2c7c32d: mov    rdi,rbx
    0x2c7c330: mov    rsi,rax
    0x2c7c333: call   1f70b80 <GameCore::City::Power::GetMissingPower() const@plt>
    0x2c7c338: jmp    2c7c346
    0x2c7c33a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c33e: mov    rdi,rbx
    0x2c7c341: call   1fb8820 <GameCore::Cache::City::Power::GetMissingPower() const@plt>
    0x2c7c346: mov    rax,rbx
    0x2c7c349: pop    rbx
    0x2c7c34a: ret
    */
    xp2::unimplemented(0x2c7c320);
}

// XP2 pending 0x2c7c350
bool CityPower::IsFullyPowered() const {
    /* XP2 assembly
    0x2c7c350: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c354: test   rax,rax
    0x2c7c357: je     2c7c361
    0x2c7c359: mov    rdi,rax
    0x2c7c35c: jmp    1eda9e0 <GameCore::City::Power::IsFullyPowered() const@plt>
    0x2c7c361: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c365: jmp    1fb9228 <GameCore::Cache::City::Power::IsFullyPowered() const@plt>
    */
    xp2::unimplemented(0x2c7c350);
}

// Linux XP2 RVA 0x2c7c3b0
unsigned int CityPower::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7c3c0
unsigned int CityPower::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

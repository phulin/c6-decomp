#include "GameCore/Exports/MapCities.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a8f0
void MapCities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8a900
void* MapCities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8a910
MapCities::MapCities(const GameCore::Map::CityContainer * pkMapCities)
    : m_pkMapCities(pkMapCities), m_pkCacheMapCities(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8a950
MapCities::MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities)
    : m_pkMapCities(nullptr), m_pkCacheMapCities(pkMapCities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8a990
MapCities::~MapCities() = default;

// Linux XP2 RVA 0x2c8a9a0
void * MapCities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapCities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapCities1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8aa00
void MapCities::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c8aa10
const GameCore::Player::ComponentID MapCities::GetCity(int iX, int iY) const {
    /* XP2 assembly
    0x2c8aa10: push   rbx
    0x2c8aa11: mov    rbx,rdi
    0x2c8aa14: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8aa18: test   rax,rax
    0x2c8aa1b: je     2c8aa25
    0x2c8aa1d: mov    rdi,rbx
    0x2c8aa20: mov    rsi,rax
    0x2c8aa23: jmp    2c8aa2c
    0x2c8aa25: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8aa29: mov    rdi,rbx
    0x2c8aa2c: call   1e28270 <GameCore::Map::CityContainer::GetCity(int, int) const@plt>
    0x2c8aa31: mov    rax,rbx
    0x2c8aa34: pop    rbx
    0x2c8aa35: ret
    */
    xp2::unimplemented(0x2c8aa10);
}

// XP2 pending 0x2c8aa40
const GameCore::Player::ComponentID MapCities::GetDistrict(int iX, int iY) const {
    /* XP2 assembly
    0x2c8aa40: push   rbx
    0x2c8aa41: mov    rbx,rdi
    0x2c8aa44: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8aa48: test   rax,rax
    0x2c8aa4b: je     2c8aa55
    0x2c8aa4d: mov    rdi,rbx
    0x2c8aa50: mov    rsi,rax
    0x2c8aa53: jmp    2c8aa5c
    0x2c8aa55: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8aa59: mov    rdi,rbx
    0x2c8aa5c: call   1f60a20 <GameCore::Map::CityContainer::GetDistrict(int, int) const@plt>
    0x2c8aa61: mov    rax,rbx
    0x2c8aa64: pop    rbx
    0x2c8aa65: ret
    */
    xp2::unimplemented(0x2c8aa40);
}

// Linux XP2 RVA 0x2c8aab0
unsigned int MapCities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8aac0
unsigned int MapCities::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

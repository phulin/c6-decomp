#include "GameCore/Exports/MapUnits.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c030
void MapUnits::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8c040
void* MapUnits::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8c050
MapUnits::MapUnits(const GameCore::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(pkMapUnits), m_pkCacheMapUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c090
MapUnits::MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(nullptr), m_pkCacheMapUnits(pkMapUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c0d0
MapUnits::~MapUnits() = default;

// Linux XP2 RVA 0x2c8c0e0
void * MapUnits::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapUnits1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapUnits1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8c140
void MapUnits::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c8c150
int MapUnits::GetLayerCount() const {
    /* XP2 assembly
    0x2c8c150: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c154: test   rax,rax
    0x2c8c157: je     2c8c161
    0x2c8c159: mov    rdi,rax
    0x2c8c15c: jmp    1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2c8c161: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c165: jmp    1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    */
    xp2::unimplemented(0x2c8c150);
}

// XP2 pending 0x2c8c170
int MapUnits::GetLayerIDIndex(unsigned int uiLayerID) const {
    /* XP2 assembly
    0x2c8c170: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c174: test   rax,rax
    0x2c8c177: je     2c8c181
    0x2c8c179: mov    rdi,rax
    0x2c8c17c: jmp    1e0d220 <GameCore::Map::UnitContainer::GetLayerIDIndex(unsigned int) const@plt>
    0x2c8c181: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c185: jmp    1e0d220 <GameCore::Map::UnitContainer::GetLayerIDIndex(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c8c170);
}

// XP2 pending 0x2c8c190
unsigned int MapUnits::GetLayerIndexID(int iLayerIndex) const {
    /* XP2 assembly
    0x2c8c190: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c194: test   rax,rax
    0x2c8c197: je     2c8c1a1
    0x2c8c199: mov    rdi,rax
    0x2c8c19c: jmp    1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    0x2c8c1a1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c1a5: jmp    1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    */
    xp2::unimplemented(0x2c8c190);
}

// XP2 pending 0x2c8c1b0
const GameCore::Map::ComponentIDFixedVector & MapUnits::GetUnits(int iX, int iY, unsigned int uiLayerID) const {
    /* XP2 assembly
    0x2c8c1b0: push   rax
    0x2c8c1b1: mov    rax,rdi
    0x2c8c1b4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8c1b8: test   rdi,rdi
    0x2c8c1bb: jne    2c8c1c1
    0x2c8c1bd: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8c1c1: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x2c8c1c6: pop    rcx
    0x2c8c1c7: ret
    */
    xp2::unimplemented(0x2c8c1b0);
}

// XP2 pending 0x2c8c1d0
const GameCore::Map::ComponentIDFixedVector & MapUnits::GetUnitsByIndex(int iX, int iY, int iLayerIndex) const {
    /* XP2 assembly
    0x2c8c1d0: push   rax
    0x2c8c1d1: mov    rax,rdi
    0x2c8c1d4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8c1d8: test   rdi,rdi
    0x2c8c1db: jne    2c8c1e1
    0x2c8c1dd: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8c1e1: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x2c8c1e6: pop    rcx
    0x2c8c1e7: ret
    */
    xp2::unimplemented(0x2c8c1d0);
}

// XP2 pending 0x2c8c1f0
unsigned int MapUnits::GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const {
    /* XP2 assembly
    0x2c8c1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c1f4: test   rax,rax
    0x2c8c1f7: je     2c8c201
    0x2c8c1f9: mov    rdi,rax
    0x2c8c1fc: jmp    1f6a680 <GameCore::Map::UnitContainer::GetUnitLayerID(GameCore::Player::ComponentID const&, int, int) const@plt>
    0x2c8c201: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c205: jmp    1f6a680 <GameCore::Map::UnitContainer::GetUnitLayerID(GameCore::Player::ComponentID const&, int, int) const@plt>
    */
    xp2::unimplemented(0x2c8c1f0);
}

// XP2 pending 0x2c8c210
int MapUnits::GetUnitCount(int iX, int iY, unsigned int uiLayerID) const {
    /* XP2 assembly
    0x2c8c210: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c214: test   rax,rax
    0x2c8c217: je     2c8c221
    0x2c8c219: mov    rdi,rax
    0x2c8c21c: jmp    1f0d7a0 <GameCore::Map::UnitContainer::GetUnitCount(int, int, unsigned int) const@plt>
    0x2c8c221: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c225: jmp    1f0d7a0 <GameCore::Map::UnitContainer::GetUnitCount(int, int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c8c210);
}

// XP2 pending 0x2c8c230
int MapUnits::GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const {
    /* XP2 assembly
    0x2c8c230: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c234: test   rax,rax
    0x2c8c237: je     2c8c241
    0x2c8c239: mov    rdi,rax
    0x2c8c23c: jmp    1f2a450 <GameCore::Map::UnitContainer::GetUnitCountByIndex(int, int, int) const@plt>
    0x2c8c241: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c245: jmp    1f2a450 <GameCore::Map::UnitContainer::GetUnitCountByIndex(int, int, int) const@plt>
    */
    xp2::unimplemented(0x2c8c230);
}

// Linux XP2 RVA 0x2c8c290
unsigned int MapUnits::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8c2a0
unsigned int MapUnits::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

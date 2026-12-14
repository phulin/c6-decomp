#include "GameCore/Exports/MapTerrainManager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8bd20
void MapTerrainManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8bd30
void* MapTerrainManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8bd40
MapTerrainManager::MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager)
    : m_pkMapTerrainManager(pkMapTerrainManager), m_pkCacheMapTerrainManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8bd80
MapTerrainManager::MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager)
    : m_pkMapTerrainManager(nullptr), m_pkCacheMapTerrainManager(pkMapTerrainManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8bdc0
MapTerrainManager::~MapTerrainManager() = default;

// Linux XP2 RVA 0x2c8bdd0
void * MapTerrainManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapTerrainManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapTerrainManager1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8be30
void MapTerrainManager::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c8be40
GameCore::CoastalLowlandTypes MapTerrainManager::GetCoastalLowlandType(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8be40: push   rbx
    0x2c8be41: mov    ebx,esi
    0x2c8be43: mov    rax,rdi
    0x2c8be46: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8be4a: test   rdi,rdi
    0x2c8be4d: je     2c8be56
    0x2c8be4f: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8be54: jmp    2c8be64
    0x2c8be56: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8be5a: test   rdi,rdi
    0x2c8be5d: je     2c8be6f
    0x2c8be5f: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8be64: mov    rdi,rax
    0x2c8be67: mov    esi,ebx
    0x2c8be69: pop    rbx
    0x2c8be6a: jmp    1f95fe0 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowlandType(int) const@plt>
    0x2c8be6f: mov    eax,0xffffffff
    0x2c8be74: pop    rbx
    0x2c8be75: ret
    */
    xp2::unimplemented(0x2c8be40);
}

// XP2 pending 0x2c8be80
bool MapTerrainManager::IsFlooded(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8be80: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8be84: test   rax,rax
    0x2c8be87: je     2c8be91
    0x2c8be89: mov    rdi,rax
    0x2c8be8c: jmp    1e94770 <GameCore::Map::Terrain::Manager::IsFlooded(int) const@plt>
    0x2c8be91: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8be95: test   rdi,rdi
    0x2c8be98: je     2c8be9f
    0x2c8be9a: jmp    1fa3760 <GameCore::Cache::Map::Terrain::Manager::IsFlooded(int) const@plt>
    0x2c8be9f: xor    eax,eax
    0x2c8bea1: ret
    */
    xp2::unimplemented(0x2c8be80);
}

// XP2 pending 0x2c8beb0
bool MapTerrainManager::IsSubmerged(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8beb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8beb4: test   rax,rax
    0x2c8beb7: je     2c8bec1
    0x2c8beb9: mov    rdi,rax
    0x2c8bebc: jmp    1f5d3e0 <GameCore::Map::Terrain::Manager::IsSubmerged(int) const@plt>
    0x2c8bec1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bec5: test   rdi,rdi
    0x2c8bec8: je     2c8becf
    0x2c8beca: jmp    1f0d240 <GameCore::Cache::Map::Terrain::Manager::IsSubmerged(int) const@plt>
    0x2c8becf: xor    eax,eax
    0x2c8bed1: ret
    */
    xp2::unimplemented(0x2c8beb0);
}

// XP2 pending 0x2c8bee0
bool MapTerrainManager::GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    /* XP2 assembly
    0x2c8bee0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8bee4: test   rax,rax
    0x2c8bee7: je     2c8bef1
    0x2c8bee9: mov    rdi,rax
    0x2c8beec: jmp    1ea36d0 <GameCore::Map::Terrain::Manager::FillCache(int, GameCore::Map::Reflection::CoastalLowLand1*) const@plt>
    0x2c8bef1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bef5: test   rdi,rdi
    0x2c8bef8: je     2c8beff
    0x2c8befa: jmp    1eaa880 <GameCore::Cache::Map::Terrain::Manager::FillCache(int, GameCore::Map::Reflection::CoastalLowLand1*) const@plt>
    0x2c8beff: xor    eax,eax
    0x2c8bf01: ret
    */
    xp2::unimplemented(0x2c8bee0);
}

// XP2 pending 0x2c8bf10
bool MapTerrainManager::GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const {
    /* XP2 assembly
    0x2c8bf10: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bf14: test   rdi,rdi
    0x2c8bf17: je     2c8bf1e
    0x2c8bf19: jmp    1e6cda0 <GameCore::Cache::Map::Terrain::Manager::FillCache(int, GameCore::Map::Reflection::CoastalLowLandProtection1*) const@plt>
    0x2c8bf1e: xor    eax,eax
    0x2c8bf20: ret
    */
    xp2::unimplemented(0x2c8bf10);
}

// XP2 pending 0x2c8bf30
void MapTerrainManager::GetProtectedPlots(xp2::Type<"GameCore::Interfaces::IMapTerrainManager1::PlotArray"> & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const {
    /* XP2 assembly
    0x2c8bf30: push   rbp
    0x2c8bf31: push   r15
    0x2c8bf33: push   r14
    0x2c8bf35: push   rbx
    0x2c8bf36: push   rax
    0x2c8bf37: mov    r14d,ecx
    0x2c8bf3a: mov    r15,rdx
    0x2c8bf3d: mov    rbp,rsi
    0x2c8bf40: mov    rbx,rdi
    0x2c8bf43: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8bf47: test   rdi,rdi
    0x2c8bf4a: je     2c8bf62
    0x2c8bf4c: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8bf51: mov    rdi,rax
    0x2c8bf54: mov    rsi,rbp
    0x2c8bf57: mov    rdx,r15
    0x2c8bf5a: mov    ecx,r14d
    0x2c8bf5d: call   1ed0330 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetProtectedPlots(eastl::vector<int, eastl::allocator>&, GameCore::Player::CityID const&, GameCore::CoastalLowlandTypes) const@plt>
    0x2c8bf62: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8bf66: test   rdi,rdi
    0x2c8bf69: je     2c8bf8b
    0x2c8bf6b: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8bf70: mov    rdi,rax
    0x2c8bf73: mov    rsi,rbp
    0x2c8bf76: mov    rdx,r15
    0x2c8bf79: mov    ecx,r14d
    0x2c8bf7c: add    rsp,0x8
    0x2c8bf80: pop    rbx
    0x2c8bf81: pop    r14
    0x2c8bf83: pop    r15
    0x2c8bf85: pop    rbp
    0x2c8bf86: jmp    1ed0330 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetProtectedPlots(eastl::vector<int, eastl::allocator>&, GameCore::Player::CityID const&, GameCore::CoastalLowlandTypes) const@plt>
    0x2c8bf8b: add    rsp,0x8
    0x2c8bf8f: pop    rbx
    0x2c8bf90: pop    r14
    0x2c8bf92: pop    r15
    0x2c8bf94: pop    rbp
    0x2c8bf95: ret
    */
    xp2::unimplemented(0x2c8bf30);
}

// Linux XP2 RVA 0x2c8bfc0
unsigned int MapTerrainManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8bfd0
unsigned int MapTerrainManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

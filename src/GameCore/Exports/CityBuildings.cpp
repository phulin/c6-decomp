#include "GameCore/Exports/CityBuildings.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7acf0
void CityBuildings::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7ad00
void* CityBuildings::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7ad10
CityBuildings::CityBuildings(GameCore::City::Buildings * pkBuildings)
    : m_pkBuildings(pkBuildings), m_pkCacheBuildings(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ad50
CityBuildings::CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings)
    : m_pkBuildings(nullptr), m_pkCacheBuildings(pkBuildings), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ad90
CityBuildings::~CityBuildings() = default;

// Linux XP2 RVA 0x2c7ada0
void * CityBuildings::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityBuildings1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityBuildings1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7ae00
void CityBuildings::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c7ae10
void CityBuildings::FillCache(xp2::Type<"GameCore::CityBuildings::Reflection::Constants1"> * pkData) {
    /* XP2 assembly
    0x2c7ae10: ret
    */
    xp2::unimplemented(0x2c7ae10);
}

// XP2 pending 0x2c7ae20
void CityBuildings::FillCache(xp2::Type<"GameCore::CityBuildings::Reflection::Variants1"> * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7ae20: ret
    */
    xp2::unimplemented(0x2c7ae20);
}

// XP2 pending 0x2c7ae30
unsigned int CityBuildings::GetBuildingLocationListSize() const {
    /* XP2 assembly
    0x2c7ae30: mov    rax,rdi
    0x2c7ae33: mov    rdi,QWORD PTR [rax+0x8]
    0x2c7ae37: test   rdi,rdi
    0x2c7ae3a: je     2c7ae45
    0x2c7ae3c: add    rdi,0x8
    0x2c7ae40: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7ae45: mov    rdi,QWORD PTR [rax+0x10]
    0x2c7ae49: add    rdi,0x10
    0x2c7ae4d: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2c7ae30);
}

// XP2 pending 0x2c7ae60
unsigned int CityBuildings::GetBuildingLocationList(short * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x2c7ae60: push   rbp
    0x2c7ae61: push   r15
    0x2c7ae63: push   r14
    0x2c7ae65: push   rbx
    0x2c7ae66: push   rax
    0x2c7ae67: mov    ebp,edx
    0x2c7ae69: mov    r15,rsi
    0x2c7ae6c: mov    rbx,rdi
    0x2c7ae6f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7ae73: test   r15,r15
    0x2c7ae76: je     2c7aea4
    0x2c7ae78: test   rdi,rdi
    0x2c7ae7b: je     2c7aeaf
    0x2c7ae7d: add    rdi,0x8
    0x2c7ae81: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2c7ae86: mov    r14,rax
    0x2c7ae89: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7ae8d: add    rdi,0x8
    0x2c7ae91: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7ae96: cmp    eax,ebp
    0x2c7ae98: ja     2c7aedf
    0x2c7ae9a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7ae9e: add    rdi,0x8
    0x2c7aea2: jmp    2c7aed8
    0x2c7aea4: test   rdi,rdi
    0x2c7aea7: je     2c7af04
    0x2c7aea9: add    rdi,0x8
    0x2c7aead: jmp    2c7af0c
    0x2c7aeaf: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7aeb3: add    rdi,0x10
    0x2c7aeb7: call   1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2c7aebc: mov    r14,rax
    0x2c7aebf: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7aec3: add    rdi,0x10
    0x2c7aec7: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7aecc: cmp    eax,ebp
    0x2c7aece: ja     2c7aedf
    0x2c7aed0: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7aed4: add    rdi,0x10
    0x2c7aed8: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7aedd: mov    ebp,eax
    0x2c7aedf: test   ebp,ebp
    0x2c7aee1: je     2c7aef5
    0x2c7aee3: mov    edx,ebp
    0x2c7aee5: add    rdx,rdx
    0x2c7aee8: mov    rdi,r15
    0x2c7aeeb: mov    rsi,r14
    0x2c7aeee: call   1e25e30 <memcpy@plt>
    0x2c7aef3: jmp    2c7aef7
    0x2c7aef5: xor    ebp,ebp
    0x2c7aef7: mov    eax,ebp
    0x2c7aef9: add    rsp,0x8
    0x2c7aefd: pop    rbx
    0x2c7aefe: pop    r14
    0x2c7af00: pop    r15
    0x2c7af02: pop    rbp
    0x2c7af03: ret
    0x2c7af04: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7af08: add    rdi,0x10
    0x2c7af0c: add    rsp,0x8
    0x2c7af10: pop    rbx
    0x2c7af11: pop    r14
    0x2c7af13: pop    r15
    0x2c7af15: pop    rbp
    0x2c7af16: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x2c7ae60);
}

// XP2 pending 0x2c7af20
unsigned int CityBuildings::GetWonderCount() const {
    /* XP2 assembly
    0x2c7af20: push   rbp
    0x2c7af21: push   r15
    0x2c7af23: push   r14
    0x2c7af25: push   rbx
    0x2c7af26: push   rax
    0x2c7af27: mov    r14,QWORD PTR [rdi+0x8]
    0x2c7af2b: test   r14,r14
    0x2c7af2e: je     2c7af36
    0x2c7af30: add    r14,0x8
    0x2c7af34: jmp    2c7af3e
    0x2c7af36: mov    r14,QWORD PTR [rdi+0x10]
    0x2c7af3a: add    r14,0x10
    0x2c7af3e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7af43: mov    rbp,rax
    0x2c7af46: mov    rdi,rbp
    0x2c7af49: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c7af4e: mov    rdi,rbp
    0x2c7af51: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2c7af56: mov    rbx,rax
    0x2c7af59: mov    rdi,rbp
    0x2c7af5c: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2c7af61: mov    r15,rax
    0x2c7af64: xor    ebp,ebp
    0x2c7af66: cmp    rbx,r15
    0x2c7af69: je     2c7af9e
    0x2c7af6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c7af70: mov    rdi,QWORD PTR [rbx]
    0x2c7af73: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2c7af78: mov    esi,eax
    0x2c7af7a: mov    rdi,r14
    0x2c7af7d: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c7af82: cmp    WORD PTR [rax],0x0
    0x2c7af86: js     2c7af95
    0x2c7af88: mov    rdi,QWORD PTR [rbx]
    0x2c7af8b: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x2c7af90: movzx  eax,al
    0x2c7af93: add    ebp,eax
    0x2c7af95: add    rbx,0x8
    0x2c7af99: cmp    r15,rbx
    0x2c7af9c: jne    2c7af70
    0x2c7af9e: mov    eax,ebp
    0x2c7afa0: add    rsp,0x8
    0x2c7afa4: pop    rbx
    0x2c7afa5: pop    r14
    0x2c7afa7: pop    r15
    0x2c7afa9: pop    rbp
    0x2c7afaa: ret
    */
    xp2::unimplemented(0x2c7af20);
}

// XP2 pending 0x2c7afb0
bool CityBuildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7afb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7afb4: test   rax,rax
    0x2c7afb7: je     2c7afc1
    0x2c7afb9: mov    rdi,rax
    0x2c7afbc: jmp    1fb8f40 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x2c7afc1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7afc5: jmp    1eb8ca0 <GameCore::Cache::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    */
    xp2::unimplemented(0x2c7afb0);
}

// XP2 pending 0x2c7afd0
bool CityBuildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7afd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7afd4: test   rax,rax
    0x2c7afd7: je     2c7afe1
    0x2c7afd9: mov    rdi,rax
    0x2c7afdc: jmp    1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x2c7afe1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7afe5: jmp    1fb9260 <GameCore::Cache::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    */
    xp2::unimplemented(0x2c7afd0);
}

// XP2 pending 0x2c7aff0
int CityBuildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7aff0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aff4: test   rax,rax
    0x2c7aff7: je     2c7b001
    0x2c7aff9: mov    rdi,rax
    0x2c7affc: jmp    1fb93c8 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x2c7b001: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b005: jmp    1e10230 <GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    */
    xp2::unimplemented(0x2c7aff0);
}

// Linux XP2 RVA 0x2c7b050
unsigned int CityBuildings::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b060
unsigned int CityBuildings::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

#include "GameCore/Exports/CityDistricts.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b770
void CityDistricts::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b780
void* CityDistricts::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7b790
CityDistricts::CityDistricts(GameCore::City::Districts * pkCityDistricts)
    : m_pkCityDistricts(pkCityDistricts), m_pkCacheCityDistricts(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b7d0
CityDistricts::CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts)
    : m_pkCityDistricts(nullptr), m_pkCacheCityDistricts(pkCityDistricts), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b810
CityDistricts::~CityDistricts() = default;

// Linux XP2 RVA 0x2c7b820
void * CityDistricts::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityDistricts1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityDistricts1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7b880
void CityDistricts::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c7b890
bool CityDistricts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    /* XP2 assembly
    0x2c7b890: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7b894: test   rax,rax
    0x2c7b897: je     2c7b8a7
    0x2c7b899: movzx  edx,dl
    0x2c7b89c: movzx  ecx,cl
    0x2c7b89f: mov    rdi,rax
    0x2c7b8a2: jmp    1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x2c7b8a7: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b8ab: movzx  edx,dl
    0x2c7b8ae: movzx  ecx,cl
    0x2c7b8b1: jmp    1fb8850 <GameCore::Cache::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    */
    xp2::unimplemented(0x2c7b890);
}

// XP2 pending 0x2c7b8c0
int CityDistricts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const {
    /* XP2 assembly
    0x2c7b8c0: mov    rax,rdi
    0x2c7b8c3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c7b8c7: test   rdi,rdi
    0x2c7b8ca: je     2c7b8e2
    0x2c7b8cc: movzx  esi,sil
    0x2c7b8d0: movzx  edx,dl
    0x2c7b8d3: movzx  ecx,cl
    0x2c7b8d6: movzx  r8d,r8b
    0x2c7b8da: xor    r9d,r9d
    0x2c7b8dd: jmp    1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x2c7b8e2: mov    rdi,QWORD PTR [rax+0x10]
    0x2c7b8e6: movzx  esi,sil
    0x2c7b8ea: movzx  edx,dl
    0x2c7b8ed: movzx  ecx,cl
    0x2c7b8f0: movzx  r8d,r8b
    0x2c7b8f4: jmp    1fb8df0 <GameCore::Cache::City::Districts::GetNumDistricts(bool, bool, bool, bool) const@plt>
    */
    xp2::unimplemented(0x2c7b8c0);
}

// XP2 pending 0x2c7b900
GameCore::DistrictTypes CityDistricts::GetDistrictAt(int plotid, bool bMustBeComplete) const {
    /* XP2 assembly
    0x2c7b900: push   r14
    0x2c7b902: push   rbx
    0x2c7b903: push   rax
    0x2c7b904: mov    ebx,edx
    0x2c7b906: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7b90a: test   rax,rax
    0x2c7b90d: je     2c7b939
    0x2c7b90f: mov    rdi,rax
    0x2c7b912: call   1e90040 <GameCore::City::Districts::GetDistrictAt(int) const@plt>
    0x2c7b917: mov    r14,rax
    0x2c7b91a: test   bl,bl
    0x2c7b91c: je     2c7b92a
    0x2c7b91e: mov    rdi,r14
    0x2c7b921: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2c7b926: test   al,al
    0x2c7b928: je     2c7b964
    0x2c7b92a: mov    rdi,r14
    0x2c7b92d: add    rsp,0x8
    0x2c7b931: pop    rbx
    0x2c7b932: pop    r14
    0x2c7b934: jmp    1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2c7b939: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b93d: call   1e8a3d0 <GameCore::Cache::City::Districts::GetDistrictAt(int) const@plt>
    0x2c7b942: mov    r14,rax
    0x2c7b945: test   bl,bl
    0x2c7b947: je     2c7b955
    0x2c7b949: mov    rdi,r14
    0x2c7b94c: call   1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    0x2c7b951: test   al,al
    0x2c7b953: je     2c7b964
    0x2c7b955: mov    rdi,r14
    0x2c7b958: add    rsp,0x8
    0x2c7b95c: pop    rbx
    0x2c7b95d: pop    r14
    0x2c7b95f: jmp    1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x2c7b964: mov    eax,0xffffffff
    0x2c7b969: add    rsp,0x8
    0x2c7b96d: pop    rbx
    0x2c7b96e: pop    r14
    0x2c7b970: ret
    */
    xp2::unimplemented(0x2c7b900);
}

// XP2 pending 0x2c7b980
void CityDistricts::FillCache(xp2::Type<"GameCore::CityDistricts::Reflection::Constants1"> * pkData) {
    /* XP2 assembly
    0x2c7b980: ret
    */
    xp2::unimplemented(0x2c7b980);
}

// XP2 pending 0x2c7b990
void CityDistricts::FillCache(xp2::Type<"GameCore::CityDistricts::Reflection::Variants1"> * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7b990: ret
    */
    xp2::unimplemented(0x2c7b990);
}

// Linux XP2 RVA 0x2c7b9e0
unsigned int CityDistricts::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b9f0
unsigned int CityDistricts::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

#include "GameCore/Definition/StartEra.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226edf0
std::unique_ptr<StartEra> StartEra::Create() {
    /* XP2 assembly
    0x226edf0: push   r14
    0x226edf2: push   rbx
    0x226edf3: push   rax
    0x226edf4: mov    rbx,rdi
    0x226edf7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226edfc: mov    rax,QWORD PTR [rip+0x18a1005]        # 3b0fe08 <vtable for GameCore::Definition::StartEra+0xe86a0>
    0x226ee03: add    rax,0x10
    0x226ee07: mov    QWORD PTR [rbx],rax
    0x226ee0a: lea    rdi,[rbx+0x60]
    0x226ee0e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226ee13: add    rsp,0x8
    0x226ee17: pop    rbx
    0x226ee18: pop    r14
    0x226ee1a: ret
    0x226ee1b: mov    r14,rax
    0x226ee1e: mov    rdi,rbx
    0x226ee21: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ee26: mov    rdi,r14
    0x226ee29: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto row = std::make_unique<StartEra>();
    row->starting_housing_capital = row->starting_housing_other_cities = 0;
    row->starting_population_capital = row->starting_population_other_cities = 0;
    return row;
}

// Linux XP2 RVA 0x2280590
// Linux XP2 RVA 0x22805c0
StartEra::~StartEra() = default;
    /* XP2 assembly
    0x2280590: push   rbx
    0x2280591: mov    rbx,rdi
    0x2280594: mov    rax,QWORD PTR [rip+0x188f86d]        # 3b0fe08 <vtable for GameCore::Definition::StartEra+0xe86a0>
    0x228059b: add    rax,0x10
    0x228059f: mov    QWORD PTR [rbx],rax
    0x22805a2: lea    rdi,[rbx+0x60]
    0x22805a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22805ab: mov    rdi,rbx
    0x22805ae: pop    rbx
    0x22805af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22805c0: push   rbx
    0x22805c1: mov    rbx,rdi
    0x22805c4: call   1e05d60 <GameCore::Definition::StartEra::~StartEra()@plt>
    0x22805c9: mov    rdi,rbx
    0x22805cc: pop    rbx
    0x22805cd: jmp    1e79f60 <operator delete(void*)@plt>
    */

} // namespace GameCore::Definition

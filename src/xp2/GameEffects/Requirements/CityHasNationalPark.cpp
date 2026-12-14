#include "xp2/GameEffects/Requirements/CityHasNationalPark.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2376590
const char * CityHasNationalPark::GetTypeName() {
    /* XP2 assembly
    0x2376590: lea    rax,[rip+0xb255aa]        # 2e9bb41 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6411>
    0x2376597: ret
    */
    xp2::unimplemented(0x2376590);
}

// XP2 pending 0x23765a0
void CityHasNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23765a0: ret
    */
    xp2::unimplemented(0x23765a0);
}

// XP2 pending 0x2376660
// XP2 pending 0x23766c0
CityHasNationalPark::~CityHasNationalPark() {
    /* XP2 assembly
    0x2376660: push   r15
    0x2376662: push   r14
    0x2376664: push   rbx
    0x2376665: mov    rbx,rdi
    0x2376668: mov    rax,QWORD PTR [rip+0x17913f1]        # 3b07a60 <vtable for GameEffects::Requirements::CityHasNationalPark+0xdd130>
    0x237666f: add    rax,0x10
    0x2376673: mov    QWORD PTR [rbx],rax
    0x2376676: lea    r14,[rbx+0x88]
    0x237667d: mov    rdi,r14
    0x2376680: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376685: mov    rdi,r14
    0x2376688: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237668d: mov    rdi,rbx
    0x2376690: pop    rbx
    0x2376691: pop    r14
    0x2376693: pop    r15
    0x2376695: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237669a: mov    r15,rax
    0x237669d: mov    rdi,r14
    0x23766a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23766a5: mov    rdi,rbx
    0x23766a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23766ad: mov    rdi,r15
    0x23766b0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23766c0: push   rbx
    0x23766c1: mov    rbx,rdi
    0x23766c4: call   1fac720 <GameEffects::Requirements::CityHasNationalPark::~CityHasNationalPark()@plt>
    0x23766c9: mov    rdi,rbx
    0x23766cc: pop    rbx
    0x23766cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2376660);
}

} // namespace xp2::GameEffects::Requirements

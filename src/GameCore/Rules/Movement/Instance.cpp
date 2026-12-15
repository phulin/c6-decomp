#include "GameCore/Rules/Movement/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Movement {

// XP2 pending 0x2bece70
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bece70: mov    al,0x1
    0x2bece72: cmp    esi,0xcd11f644
    0x2bece78: je     2bece7e
    0x2bece7a: test   esi,esi
    0x2bece7c: jne    2bece7f
    0x2bece7e: ret
    0x2bece7f: xor    eax,eax
    0x2bece81: ret
    */
    ::xp2::unimplemented(0x2bece70);
}

// XP2 pending 0x2bece90
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bece90: cmp    esi,0xcd11f644
    0x2bece96: sete   al
    0x2bece99: ret
    */
    ::xp2::unimplemented(0x2bece90);
}

// XP2 pending 0x2becea0
void Instance::Construct() {
    /* XP2 assembly
    0x2becea0: push   rbx
    0x2becea1: mov    rbx,rdi
    0x2becea4: call   1e04170 <GameCore::Rules::Movement::Shared::Instance::Instance()@plt>
    0x2becea9: mov    rdi,rbx
    0x2beceac: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2beceb1: mov    rax,QWORD PTR [rip+0xf30488]        # 3b1d340 <vtable for GameCore::Rules::Movement::Instance+0x39ab0>
    0x2beceb8: add    rax,0x10
    0x2becebc: mov    QWORD PTR [rbx],rax
    0x2becebf: mov    DWORD PTR [rbx+0x8],0x0
    0x2becec6: pop    rbx
    0x2becec7: ret
    */
    ::xp2::unimplemented(0x2becea0);
}

// XP2 pending 0x2beced0
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2beced0: lea    rax,[rdi+0x8]
    0x2beced4: mov    rdi,rsi
    0x2beced7: mov    rsi,rax
    0x2beceda: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2beced0);
}

// XP2 pending 0x2becee0
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2becee0: ret
    */
    ::xp2::unimplemented(0x2becee0);
}

// XP2 pending 0x2beefe0
void Instance::Destruct() {
    /* XP2 assembly
    0x2beefe0: push   rbx
    0x2beefe1: mov    rbx,rdi
    0x2beefe4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2beefe9: mov    rdi,rbx
    0x2beefec: pop    rbx
    0x2beefed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2beefe0);
}

} // namespace GameCore::Rules::Movement

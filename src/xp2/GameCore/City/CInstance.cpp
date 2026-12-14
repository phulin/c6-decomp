#include "xp2/GameCore/City/CInstance.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x286d140
// XP2 pending 0x286d170
CInstance::~CInstance() {
    /* XP2 assembly
    0x286d140: push   rbx
    0x286d141: mov    rbx,rdi
    0x286d144: mov    rax,QWORD PTR [rip+0x12a336d]        # 3b104b8 <vtable for GameCore::City::CInstance+0x521d8>
    0x286d14b: add    rax,0x10
    0x286d14f: mov    QWORD PTR [rbx],rax
    0x286d152: lea    rdi,[rbx+0x200]
    0x286d159: call   1f10050 <FAutoVariable<bool, GameCore::City::CInstance>::~FAutoVariable()@plt>
    0x286d15e: mov    rdi,rbx
    0x286d161: pop    rbx
    0x286d162: jmp    1e5ac00 <GameCore::City::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x286d170: ud2
    */
    xp2::unimplemented(0x286d140);
}

} // namespace xp2::GameCore::City

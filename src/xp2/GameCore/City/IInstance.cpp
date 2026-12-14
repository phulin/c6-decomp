#include "xp2/GameCore/City/IInstance.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x288cdc0
// XP2 pending 0x288ce30
IInstance::~IInstance() {
    /* XP2 assembly
    0x288cdc0: push   rbx
    0x288cdc1: mov    rbx,rdi
    0x288cdc4: mov    rax,QWORD PTR [rip+0x1285e0d]        # 3b12bd8 <vtable for GameCore::City::IInstance+0x53ca8>
    0x288cdcb: add    rax,0x10
    0x288cdcf: mov    QWORD PTR [rbx],rax
    0x288cdd2: lea    rdi,[rbx+0x198]
    0x288cdd9: call   1fa6c30 <FAutoVariable<Data::TypedVariantMap, GameCore::City::IInstance>::~FAutoVariable()@plt>
    0x288cdde: lea    rdi,[rbx+0x100]
    0x288cde5: call   1f46be0 <FAutoVariable<Data::VariantMap, GameCore::City::IInstance>::~FAutoVariable()@plt>
    0x288cdea: lea    rdi,[rbx+0xe8]
    0x288cdf1: call   1f55f60 <FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance>::~FAutoVariable()@plt>
    0x288cdf6: lea    rdi,[rbx+0xd0]
    0x288cdfd: call   1f55f60 <FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance>::~FAutoVariable()@plt>
    0x288ce02: lea    rdi,[rbx+0xb8]
    0x288ce09: call   1edb160 <FAutoVariable<GameCore::PlotCoord, GameCore::City::IInstance>::~FAutoVariable()@plt>
    0x288ce0e: lea    rdi,[rbx+0xa0]
    0x288ce15: call   1e9b720 <FAutoVariable<unsigned int, GameCore::City::IInstance>::~FAutoVariable()@plt>
    0x288ce1a: lea    rdi,[rbx+0x8]
    0x288ce1e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x288ce23: mov    rdi,rbx
    0x288ce26: pop    rbx
    0x288ce27: jmp    1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    */
    /* XP2 assembly
    0x288ce30: ud2
    */
    xp2::unimplemented(0x288cdc0);
}

// XP2 pending 0x288cf10
void IInstance::InitializePostLoad() {
    /* XP2 assembly
    0x288cf10: ret
    */
    xp2::unimplemented(0x288cf10);
}

} // namespace xp2::GameCore::City

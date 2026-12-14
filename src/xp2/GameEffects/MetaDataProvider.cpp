#include "xp2/GameEffects/MetaDataProvider.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x232eac0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, GameCore::FixedPoint & value) {
    /* XP2 assembly
    0x232eac0: push   rbx
    0x232eac1: sub    rsp,0x10
    0x232eac5: mov    rdi,QWORD PTR [rsi]
    0x232eac8: mov    rax,QWORD PTR [rdi]
    0x232eacb: mov    rbx,QWORD PTR [rax+0x98]
    0x232ead2: xorps  xmm0,xmm0
    0x232ead5: movaps XMMWORD PTR [rsp],xmm0
    0x232ead9: mov    rax,rsp
    0x232eadc: mov    rsi,rdx
    0x232eadf: mov    rdx,rax
    0x232eae2: call   rbx
    0x232eae4: mov    ebx,eax
    0x232eae6: mov    rdi,rsp
    0x232eae9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eaee: mov    eax,ebx
    0x232eaf0: add    rsp,0x10
    0x232eaf4: pop    rbx
    0x232eaf5: ret
    0x232eaf6: mov    rbx,rax
    0x232eaf9: mov    rdi,rsp
    0x232eafc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb01: mov    rdi,rbx
    0x232eb04: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x232eac0);
}

// XP2 pending 0x232eb10
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, xp2::Type<"std::__1::string"> & value) {
    /* XP2 assembly
    0x232eb10: push   rbx
    0x232eb11: sub    rsp,0x10
    0x232eb15: mov    rdi,QWORD PTR [rsi]
    0x232eb18: mov    rax,QWORD PTR [rdi]
    0x232eb1b: mov    rbx,QWORD PTR [rax+0xa0]
    0x232eb22: xorps  xmm0,xmm0
    0x232eb25: movaps XMMWORD PTR [rsp],xmm0
    0x232eb29: mov    rax,rsp
    0x232eb2c: mov    rsi,rdx
    0x232eb2f: mov    rdx,rax
    0x232eb32: call   rbx
    0x232eb34: mov    ebx,eax
    0x232eb36: mov    rdi,rsp
    0x232eb39: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb3e: mov    eax,ebx
    0x232eb40: add    rsp,0x10
    0x232eb44: pop    rbx
    0x232eb45: ret
    0x232eb46: mov    rbx,rax
    0x232eb49: mov    rdi,rsp
    0x232eb4c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb51: mov    rdi,rbx
    0x232eb54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x232eb10);
}

// XP2 pending 0x232eb60
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value) {
    /* XP2 assembly
    0x232eb60: push   rbx
    0x232eb61: sub    rsp,0x10
    0x232eb65: mov    rdi,QWORD PTR [rsi]
    0x232eb68: mov    rax,QWORD PTR [rdi]
    0x232eb6b: mov    rbx,QWORD PTR [rax+0x98]
    0x232eb72: mov    rax,QWORD PTR [rcx]
    0x232eb75: mov    QWORD PTR [rsp],rax
    0x232eb79: mov    rax,QWORD PTR [rcx+0x8]
    0x232eb7d: mov    QWORD PTR [rsp+0x8],rax
    0x232eb82: test   rax,rax
    0x232eb85: je     232eb90
    0x232eb87: lock add QWORD PTR [rax+0x8],0x1
    0x232eb90: mov    rax,rsp
    0x232eb93: mov    rsi,rdx
    0x232eb96: mov    rdx,rax
    0x232eb99: mov    rcx,r8
    0x232eb9c: call   rbx
    0x232eb9e: mov    ebx,eax
    0x232eba0: mov    rdi,rsp
    0x232eba3: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eba8: mov    eax,ebx
    0x232ebaa: add    rsp,0x10
    0x232ebae: pop    rbx
    0x232ebaf: ret
    0x232ebb0: mov    rbx,rax
    0x232ebb3: mov    rdi,rsp
    0x232ebb6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ebbb: mov    rdi,rbx
    0x232ebbe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x232eb60);
}

// XP2 pending 0x232ebd0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, xp2::Type<"std::__1::string"> & value) {
    /* XP2 assembly
    0x232ebd0: push   rbx
    0x232ebd1: sub    rsp,0x10
    0x232ebd5: mov    rdi,QWORD PTR [rsi]
    0x232ebd8: mov    rax,QWORD PTR [rdi]
    0x232ebdb: mov    rbx,QWORD PTR [rax+0xa0]
    0x232ebe2: mov    rax,QWORD PTR [rcx]
    0x232ebe5: mov    QWORD PTR [rsp],rax
    0x232ebe9: mov    rax,QWORD PTR [rcx+0x8]
    0x232ebed: mov    QWORD PTR [rsp+0x8],rax
    0x232ebf2: test   rax,rax
    0x232ebf5: je     232ec00
    0x232ebf7: lock add QWORD PTR [rax+0x8],0x1
    0x232ec00: mov    rax,rsp
    0x232ec03: mov    rsi,rdx
    0x232ec06: mov    rdx,rax
    0x232ec09: mov    rcx,r8
    0x232ec0c: call   rbx
    0x232ec0e: mov    ebx,eax
    0x232ec10: mov    rdi,rsp
    0x232ec13: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ec18: mov    eax,ebx
    0x232ec1a: add    rsp,0x10
    0x232ec1e: pop    rbx
    0x232ec1f: ret
    0x232ec20: mov    rbx,rax
    0x232ec23: mov    rdi,rsp
    0x232ec26: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ec2b: mov    rdi,rbx
    0x232ec2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x232ebd0);
}

} // namespace xp2::GameEffects

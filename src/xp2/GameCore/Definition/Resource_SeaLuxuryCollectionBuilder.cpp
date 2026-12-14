#include "xp2/GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215fa0
GameCore::Definition::Resource_SeaLuxury * Resource_SeaLuxuryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215fa0: push   r15
    0x2215fa2: push   r14
    0x2215fa4: push   rbx
    0x2215fa5: sub    rsp,0x10
    0x2215fa9: mov    rbx,rdi
    0x2215fac: mov    edi,0x48
    0x2215fb1: call   1e72570 <operator new(unsigned long)@plt>
    0x2215fb6: mov    r14,rax
    0x2215fb9: xorps  xmm0,xmm0
    0x2215fbc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2215fc1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2215fc6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2215fcb: movaps XMMWORD PTR [r14],xmm0
    0x2215fcf: mov    QWORD PTR [r14+0x40],0x0
    0x2215fd7: mov    rdi,r14
    0x2215fda: call   1e27df0 <GameCore::Definition::Resource_SeaLuxury::Resource_SeaLuxury()@plt>
    0x2215fdf: mov    rax,QWORD PTR [rbx]
    0x2215fe2: xor    esi,esi
    0x2215fe4: mov    rdi,rbx
    0x2215fe7: call   QWORD PTR [rax+0xf8]
    0x2215fed: mov    rdi,r14
    0x2215ff0: mov    esi,eax
    0x2215ff2: call   1f937c0 <GameCore::Definition::Resource_SeaLuxury::SetDatabaseRowId(int)@plt>
    0x2215ff7: mov    rax,QWORD PTR [rbx]
    0x2215ffa: mov    esi,0x1
    0x2215fff: mov    rdi,rbx
    0x2216002: call   QWORD PTR [rax+0xf8]
    0x2216008: mov    rdi,r14
    0x221600b: mov    esi,eax
    0x221600d: call   1e8b650 <GameCore::Definition::Resource_SeaLuxury::SetDuel(int)@plt>
    0x2216012: mov    rax,QWORD PTR [rbx]
    0x2216015: mov    esi,0x2
    0x221601a: mov    rdi,rbx
    0x221601d: call   QWORD PTR [rax+0xd0]
    0x2216023: cmp    eax,0x5
    0x2216026: jne    2216042
    0x2216028: mov    QWORD PTR [rsp],0x0
    0x2216030: lea    r15,[rsp+0x8]
    0x2216035: mov    rsi,rsp
    0x2216038: mov    rdi,r15
    0x221603b: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2216040: jmp    2216066
    0x2216042: mov    rax,QWORD PTR [rbx]
    0x2216045: mov    esi,0x2
    0x221604a: mov    rdi,rbx
    0x221604d: call   QWORD PTR [rax+0xf8]
    0x2216053: mov    DWORD PTR [rsp],eax
    0x2216056: lea    r15,[rsp+0x8]
    0x221605b: mov    rsi,rsp
    0x221605e: mov    rdi,r15
    0x2216061: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2216066: mov    rdi,r14
    0x2216069: mov    rsi,r15
    0x221606c: call   1e8dc10 <GameCore::Definition::Resource_SeaLuxury::SetHuge(GameCore::Optional<int> const&)@plt>
    0x2216071: mov    rax,QWORD PTR [rbx]
    0x2216074: mov    esi,0x3
    0x2216079: mov    rdi,rbx
    0x221607c: call   QWORD PTR [rax+0xd0]
    0x2216082: cmp    eax,0x5
    0x2216085: jne    22160a1
    0x2216087: mov    QWORD PTR [rsp],0x0
    0x221608f: lea    r15,[rsp+0x8]
    0x2216094: mov    rsi,rsp
    0x2216097: mov    rdi,r15
    0x221609a: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221609f: jmp    22160c5
    0x22160a1: mov    rax,QWORD PTR [rbx]
    0x22160a4: mov    esi,0x3
    0x22160a9: mov    rdi,rbx
    0x22160ac: call   QWORD PTR [rax+0xf8]
    0x22160b2: mov    DWORD PTR [rsp],eax
    0x22160b5: lea    r15,[rsp+0x8]
    0x22160ba: mov    rsi,rsp
    0x22160bd: mov    rdi,r15
    0x22160c0: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22160c5: mov    rdi,r14
    0x22160c8: mov    rsi,r15
    0x22160cb: call   1ee8bf0 <GameCore::Definition::Resource_SeaLuxury::SetLarge(GameCore::Optional<int> const&)@plt>
    0x22160d0: mov    rax,QWORD PTR [rbx]
    0x22160d3: mov    esi,0x4
    0x22160d8: mov    rdi,rbx
    0x22160db: call   QWORD PTR [rax+0xf8]
    0x22160e1: mov    rdi,r14
    0x22160e4: mov    esi,eax
    0x22160e6: call   1f56050 <GameCore::Definition::Resource_SeaLuxury::SetMapArgument(int)@plt>
    0x22160eb: mov    rax,QWORD PTR [rbx]
    0x22160ee: mov    esi,0x5
    0x22160f3: mov    rdi,rbx
    0x22160f6: call   QWORD PTR [rax+0xd0]
    0x22160fc: cmp    eax,0x5
    0x22160ff: jne    221611b
    0x2216101: mov    QWORD PTR [rsp],0x0
    0x2216109: lea    r15,[rsp+0x8]
    0x221610e: mov    rsi,rsp
    0x2216111: mov    rdi,r15
    0x2216114: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2216119: jmp    221613f
    0x221611b: mov    rax,QWORD PTR [rbx]
    0x221611e: mov    esi,0x5
    0x2216123: mov    rdi,rbx
    0x2216126: call   QWORD PTR [rax+0xf8]
    0x221612c: mov    DWORD PTR [rsp],eax
    0x221612f: lea    r15,[rsp+0x8]
    0x2216134: mov    rsi,rsp
    0x2216137: mov    rdi,r15
    0x221613a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221613f: mov    rdi,r14
    0x2216142: mov    rsi,r15
    0x2216145: call   1eaabb0 <GameCore::Definition::Resource_SeaLuxury::SetSmall(GameCore::Optional<int> const&)@plt>
    0x221614a: mov    rax,QWORD PTR [rbx]
    0x221614d: mov    esi,0x6
    0x2216152: mov    rdi,rbx
    0x2216155: call   QWORD PTR [rax+0xd0]
    0x221615b: cmp    eax,0x5
    0x221615e: jne    221617a
    0x2216160: mov    QWORD PTR [rsp],0x0
    0x2216168: lea    r15,[rsp+0x8]
    0x221616d: mov    rsi,rsp
    0x2216170: mov    rdi,r15
    0x2216173: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2216178: jmp    221619e
    0x221617a: mov    rax,QWORD PTR [rbx]
    0x221617d: mov    esi,0x6
    0x2216182: mov    rdi,rbx
    0x2216185: call   QWORD PTR [rax+0xf8]
    0x221618b: mov    DWORD PTR [rsp],eax
    0x221618e: lea    r15,[rsp+0x8]
    0x2216193: mov    rsi,rsp
    0x2216196: mov    rdi,r15
    0x2216199: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221619e: mov    rdi,r14
    0x22161a1: mov    rsi,r15
    0x22161a4: call   1f4a050 <GameCore::Definition::Resource_SeaLuxury::SetStandard(GameCore::Optional<int> const&)@plt>
    0x22161a9: mov    rax,QWORD PTR [rbx]
    0x22161ac: mov    esi,0x7
    0x22161b1: mov    rdi,rbx
    0x22161b4: call   QWORD PTR [rax+0xd0]
    0x22161ba: cmp    eax,0x5
    0x22161bd: jne    22161d9
    0x22161bf: mov    QWORD PTR [rsp],0x0
    0x22161c7: lea    rbx,[rsp+0x8]
    0x22161cc: mov    rsi,rsp
    0x22161cf: mov    rdi,rbx
    0x22161d2: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22161d7: jmp    22161fd
    0x22161d9: mov    rax,QWORD PTR [rbx]
    0x22161dc: mov    esi,0x7
    0x22161e1: mov    rdi,rbx
    0x22161e4: call   QWORD PTR [rax+0xf8]
    0x22161ea: mov    DWORD PTR [rsp],eax
    0x22161ed: lea    rbx,[rsp+0x8]
    0x22161f2: mov    rsi,rsp
    0x22161f5: mov    rdi,rbx
    0x22161f8: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22161fd: mov    rdi,r14
    0x2216200: mov    rsi,rbx
    0x2216203: call   1ee51a0 <GameCore::Definition::Resource_SeaLuxury::SetTiny(GameCore::Optional<int> const&)@plt>
    0x2216208: mov    rax,r14
    0x221620b: add    rsp,0x10
    0x221620f: pop    rbx
    0x2216210: pop    r14
    0x2216212: pop    r15
    0x2216214: ret
    0x2216215: mov    rbx,rax
    0x2216218: mov    rdi,r14
    0x221621b: call   1e79f60 <operator delete(void*)@plt>
    0x2216220: mov    rdi,rbx
    0x2216223: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2215fa0);
}

// XP2 pending 0x2216230
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216230: lea    rax,[rip+0xc2aa58]        # 2e40c8f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb06f>
    0x2216237: ret
    */
    xp2::unimplemented(0x2216230);
}

// XP2 pending 0x2216240
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216240: lea    rax,[rip+0xc2aa72]        # 2e40cb9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb099>
    0x2216247: ret
    */
    xp2::unimplemented(0x2216240);
}

} // namespace xp2::GameCore::Definition

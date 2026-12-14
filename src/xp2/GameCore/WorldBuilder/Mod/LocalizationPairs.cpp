#include "xp2/GameCore/WorldBuilder/Mod/LocalizationPairs.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d465e0
const xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationPairs::List"> & LocalizationPairs::GetList() const {
    /* XP2 assembly
    0x2d465e0: mov    rax,rdi
    0x2d465e3: ret
    */
    xp2::unimplemented(0x2d465e0);
}

// XP2 pending 0x2d676a0
bool LocalizationPairs::Add(const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d676a0: push   r15
    0x2d676a2: push   r14
    0x2d676a4: push   r12
    0x2d676a6: push   rbx
    0x2d676a7: sub    rsp,0x18
    0x2d676ab: mov    r14,rdx
    0x2d676ae: mov    r15,rsi
    0x2d676b1: mov    rbx,rdi
    0x2d676b4: call   1e5deb0 <GameCore::WorldBuilder::Mod::LocalizationPairs::Find(char const*)@plt>
    0x2d676b9: cmp    rax,rbx
    0x2d676bc: je     2d676d8
    0x2d676be: add    rax,0x10
    0x2d676c2: mov    rdi,rax
    0x2d676c5: mov    rsi,r14
    0x2d676c8: add    rsp,0x18
    0x2d676cc: pop    rbx
    0x2d676cd: pop    r12
    0x2d676cf: pop    r14
    0x2d676d1: pop    r15
    0x2d676d3: jmp    1e6fbe0 <GameCore::WorldBuilder::Mod::LocalizationPair::SetString(char const*)@plt>
    0x2d676d8: test   r15,r15
    0x2d676db: je     2d67727
    0x2d676dd: cmp    BYTE PTR [r15],0x0
    0x2d676e1: je     2d67727
    0x2d676e3: lea    r12,[rsp+0x8]
    0x2d676e8: mov    rdi,r12
    0x2d676eb: call   1e07ee0 <GameCore::WorldBuilder::Mod::LocalizationPair::LocalizationPair()@plt>
    0x2d676f0: mov    rdi,rbx
    0x2d676f3: mov    rsi,r12
    0x2d676f6: call   1ee5750 <std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::push_back(GameCore::WorldBuilder::Mod::LocalizationPair&&)@plt>
    0x2d676fb: lea    rdi,[rsp+0x8]
    0x2d67700: call   1f02630 <GameCore::WorldBuilder::Mod::LocalizationPair::~LocalizationPair()@plt>
    0x2d67705: mov    rdi,QWORD PTR [rbx]
    0x2d67708: add    rdi,0x10
    0x2d6770c: mov    rsi,r15
    0x2d6770f: call   1e02e10 <GameCore::WorldBuilder::Mod::LocalizationPair::SetID(char const*)@plt>
    0x2d67714: mov    rdi,QWORD PTR [rbx]
    0x2d67717: add    rdi,0x10
    0x2d6771b: mov    rsi,r14
    0x2d6771e: call   1e6fbe0 <GameCore::WorldBuilder::Mod::LocalizationPair::SetString(char const*)@plt>
    0x2d67723: mov    cl,0x1
    0x2d67725: jmp    2d67729
    0x2d67727: xor    ecx,ecx
    0x2d67729: mov    eax,ecx
    0x2d6772b: add    rsp,0x18
    0x2d6772f: pop    rbx
    0x2d67730: pop    r12
    0x2d67732: pop    r14
    0x2d67734: pop    r15
    0x2d67736: ret
    0x2d67737: mov    rbx,rax
    0x2d6773a: lea    rdi,[rsp+0x8]
    0x2d6773f: call   1f02630 <GameCore::WorldBuilder::Mod::LocalizationPair::~LocalizationPair()@plt>
    0x2d67744: mov    rdi,rbx
    0x2d67747: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d676a0);
}

// XP2 pending 0x2d67750
xp2::Type<"std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator"> LocalizationPairs::Find(const char * pszID) {
    /* XP2 assembly
    0x2d67750: push   r15
    0x2d67752: push   r14
    0x2d67754: push   rbx
    0x2d67755: mov    r15,rsi
    0x2d67758: mov    r14,rdi
    0x2d6775b: test   r15,r15
    0x2d6775e: je     2d677ab
    0x2d67760: cmp    BYTE PTR [r15],0x0
    0x2d67764: je     2d677ab
    0x2d67766: mov    rbx,QWORD PTR [r14+0x8]
    0x2d6776a: cmp    r14,rbx
    0x2d6776d: jne    2d67789
    0x2d6776f: jmp    2d677ab
    0x2d67771: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d67780: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d67784: cmp    r14,rbx
    0x2d67787: je     2d677ab
    0x2d67789: lea    rdi,[rbx+0x10]
    0x2d6778d: call   1e4af20 <GameCore::WorldBuilder::Mod::LocalizationPair::GetID() const@plt>
    0x2d67792: mov    rdi,rax
    0x2d67795: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d6779a: mov    rdi,rax
    0x2d6779d: mov    rsi,r15
    0x2d677a0: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d677a5: test   eax,eax
    0x2d677a7: jne    2d67780
    0x2d677a9: jmp    2d677ae
    0x2d677ab: mov    rbx,r14
    0x2d677ae: mov    rax,rbx
    0x2d677b1: pop    rbx
    0x2d677b2: pop    r14
    0x2d677b4: pop    r15
    0x2d677b6: ret
    */
    xp2::unimplemented(0x2d67750);
}

// XP2 pending 0x2d677c0
bool LocalizationPairs::SetByIndex(int iIndex, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d677c0: push   rbp
    0x2d677c1: push   r15
    0x2d677c3: push   r14
    0x2d677c5: push   r12
    0x2d677c7: push   rbx
    0x2d677c8: mov    r14,rcx
    0x2d677cb: mov    r15,rdx
    0x2d677ce: mov    ebp,esi
    0x2d677d0: mov    r12,rdi
    0x2d677d3: mov    rsi,r15
    0x2d677d6: call   1e5deb0 <GameCore::WorldBuilder::Mod::LocalizationPairs::Find(char const*)@plt>
    0x2d677db: mov    rbx,QWORD PTR [r12+0x8]
    0x2d677e0: cmp    r12,rbx
    0x2d677e3: jne    2d677fc
    0x2d677e5: jmp    2d6782e
    0x2d677e7: nop    WORD PTR [rax+rax*1+0x0]
    0x2d677f0: add    ebp,0xffffffff
    0x2d677f3: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d677f7: cmp    r12,rbx
    0x2d677fa: je     2d6782e
    0x2d677fc: cmp    rax,r12
    0x2d677ff: sete   cl
    0x2d67802: cmp    rax,rbx
    0x2d67805: sete   dl
    0x2d67808: test   ebp,ebp
    0x2d6780a: jne    2d677f0
    0x2d6780c: or     cl,dl
    0x2d6780e: je     2d677f0
    0x2d67810: add    rbx,0x10
    0x2d67814: mov    rdi,rbx
    0x2d67817: mov    rsi,r15
    0x2d6781a: call   1e02e10 <GameCore::WorldBuilder::Mod::LocalizationPair::SetID(char const*)@plt>
    0x2d6781f: mov    rdi,rbx
    0x2d67822: mov    rsi,r14
    0x2d67825: call   1e6fbe0 <GameCore::WorldBuilder::Mod::LocalizationPair::SetString(char const*)@plt>
    0x2d6782a: mov    al,0x1
    0x2d6782c: jmp    2d67830
    0x2d6782e: xor    eax,eax
    0x2d67830: pop    rbx
    0x2d67831: pop    r12
    0x2d67833: pop    r14
    0x2d67835: pop    r15
    0x2d67837: pop    rbp
    0x2d67838: ret
    */
    xp2::unimplemented(0x2d677c0);
}

// XP2 pending 0x2d67840
bool LocalizationPairs::Remove(const char * pszID) {
    /* XP2 assembly
    0x2d67840: push   rbx
    0x2d67841: mov    rbx,rdi
    0x2d67844: call   1e5deb0 <GameCore::WorldBuilder::Mod::LocalizationPairs::Find(char const*)@plt>
    0x2d67849: cmp    rax,rbx
    0x2d6784c: je     2d6785d
    0x2d6784e: mov    rdi,rbx
    0x2d67851: mov    rsi,rax
    0x2d67854: call   1f3c3e0 <std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::erase(std::__1::__list_const_iterator<GameCore::WorldBuilder::Mod::LocalizationPair, void*>)@plt>
    0x2d67859: mov    al,0x1
    0x2d6785b: jmp    2d6785f
    0x2d6785d: xor    eax,eax
    0x2d6785f: pop    rbx
    0x2d67860: ret
    */
    xp2::unimplemented(0x2d67840);
}

// XP2 pending 0x2d67870
void LocalizationPairs::Clear() {
    /* XP2 assembly
    0x2d67870: jmp    1ecee30 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::clear()@plt>
    */
    xp2::unimplemented(0x2d67870);
}

// XP2 pending 0x2d67880
const char * LocalizationPairs::Find(const char * pszID) const {
    /* XP2 assembly
    0x2d67880: push   r15
    0x2d67882: push   r14
    0x2d67884: push   r12
    0x2d67886: push   rbx
    0x2d67887: push   rax
    0x2d67888: mov    r15,rsi
    0x2d6788b: mov    r14,rdi
    0x2d6788e: test   r15,r15
    0x2d67891: je     2d678e0
    0x2d67893: cmp    BYTE PTR [r15],0x0
    0x2d67897: je     2d678e0
    0x2d67899: mov    rbx,QWORD PTR [r14+0x8]
    0x2d6789d: cmp    r14,rbx
    0x2d678a0: je     2d678e0
    0x2d678a2: mov    r12,rbx
    0x2d678a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d678b0: add    rbx,0x10
    0x2d678b4: mov    rdi,rbx
    0x2d678b7: call   1e4af20 <GameCore::WorldBuilder::Mod::LocalizationPair::GetID() const@plt>
    0x2d678bc: mov    rdi,rax
    0x2d678bf: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d678c4: mov    rdi,rax
    0x2d678c7: mov    rsi,r15
    0x2d678ca: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d678cf: test   eax,eax
    0x2d678d1: je     2d678ee
    0x2d678d3: mov    r12,QWORD PTR [r12+0x8]
    0x2d678d8: mov    rbx,r12
    0x2d678db: cmp    r14,r12
    0x2d678de: jne    2d678b0
    0x2d678e0: xor    eax,eax
    0x2d678e2: add    rsp,0x8
    0x2d678e6: pop    rbx
    0x2d678e7: pop    r12
    0x2d678e9: pop    r14
    0x2d678eb: pop    r15
    0x2d678ed: ret
    0x2d678ee: mov    rdi,rbx
    0x2d678f1: call   1e89b30 <GameCore::WorldBuilder::Mod::LocalizationPair::GetString() const@plt>
    0x2d678f6: mov    rdi,rax
    0x2d678f9: add    rsp,0x8
    0x2d678fd: pop    rbx
    0x2d678fe: pop    r12
    0x2d67900: pop    r14
    0x2d67902: pop    r15
    0x2d67904: jmp    1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    */
    xp2::unimplemented(0x2d67880);
}

// XP2 pending 0x2d68290
LocalizationPairs::LocalizationPairs() {
    /* XP2 assembly
    0x2d68290: mov    QWORD PTR [rdi],rdi
    0x2d68293: mov    QWORD PTR [rdi+0x8],rdi
    0x2d68297: mov    QWORD PTR [rdi+0x10],0x0
    0x2d6829f: ret
    */
    xp2::unimplemented(0x2d68290);
}

// XP2 pending 0x2d68400
LocalizationPairs::~LocalizationPairs() {
    /* XP2 assembly
    0x2d68400: jmp    1edee40 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::~__list_imp()@plt>
    */
    xp2::unimplemented(0x2d68400);
}

// XP2 pending 0x2d68580
LocalizationPairs::LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs &&) {
    /* XP2 assembly
    0x2d68580: push   r14
    0x2d68582: push   rbx
    0x2d68583: push   rax
    0x2d68584: mov    rbx,rdi
    0x2d68587: mov    QWORD PTR [rbx],rbx
    0x2d6858a: mov    rax,rsi
    0x2d6858d: mov    QWORD PTR [rbx+0x8],rbx
    0x2d68591: mov    QWORD PTR [rbx+0x10],0x0
    0x2d68599: mov    rsi,rbx
    0x2d6859c: mov    rdx,rax
    0x2d6859f: call   1eac4b0 <std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::splice(std::__1::__list_const_iterator<GameCore::WorldBuilder::Mod::LocalizationPair, void*>, std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >&)@plt>
    0x2d685a4: add    rsp,0x8
    0x2d685a8: pop    rbx
    0x2d685a9: pop    r14
    0x2d685ab: ret
    0x2d685ac: mov    r14,rax
    0x2d685af: mov    rdi,rbx
    0x2d685b2: call   1edee40 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::~__list_imp()@plt>
    0x2d685b7: mov    rdi,r14
    0x2d685ba: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d68580);
}

} // namespace xp2::GameCore::WorldBuilder::Mod

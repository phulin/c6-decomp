#include "xp2/GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::WorldBuilder {

// XP2 pending 0x2d5adc0
ChangedObjectEntry::~ChangedObjectEntry() {
    /* XP2 assembly
    0x2d5adc0: add    rdi,0x8
    0x2d5adc4: jmp    1ec3bc0 <std::__1::__list_imp<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::~__list_imp()@plt>
    */
    xp2::unimplemented(0x2d5adc0);
}

// XP2 pending 0x2d66f70
const GameCore::WorldBuilder::ValueChangedList & ChangedObjectEntry::GetEntries() const {
    /* XP2 assembly
    0x2d66f70: lea    rax,[rdi+0x8]
    0x2d66f74: ret
    */
    xp2::unimplemented(0x2d66f70);
}

// XP2 pending 0x2d74df0
GameCore::WorldBuilder::ValueChangedEntry * ChangedObjectEntry::Add(unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74df0: push   rbp
    0x2d74df1: push   r15
    0x2d74df3: push   r14
    0x2d74df5: push   rbx
    0x2d74df6: sub    rsp,0x58
    0x2d74dfa: mov    r14,rdx
    0x2d74dfd: mov    ebp,esi
    0x2d74dff: mov    r15,rdi
    0x2d74e02: test   r14,r14
    0x2d74e05: je     2d74e7b
    0x2d74e07: mov    rdi,r15
    0x2d74e0a: mov    esi,ebp
    0x2d74e0c: mov    rdx,r14
    0x2d74e0f: call   1ee2060 <GameCore::WorldBuilder::ChangedObjectEntry::Edit(unsigned int, char const*)@plt>
    0x2d74e14: mov    rbx,rax
    0x2d74e17: test   rbx,rbx
    0x2d74e1a: jne    2d74e6d
    0x2d74e1c: add    r15,0x8
    0x2d74e20: mov    rbx,rsp
    0x2d74e23: mov    rdi,rbx
    0x2d74e26: mov    esi,ebp
    0x2d74e28: call   1f546f0 <GameCore::WorldBuilder::ValueChangedEntry::ValueChangedEntry(unsigned int)@plt>
    0x2d74e2d: mov    rdi,r15
    0x2d74e30: mov    rsi,rbx
    0x2d74e33: call   1fafba0 <std::__1::list<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::push_back(GameCore::WorldBuilder::ValueChangedEntry&&)@plt>
    0x2d74e38: mov    rdi,rsp
    0x2d74e3b: call   1e1b8e0 <GameCore::WorldBuilder::ValueChangedEntry::~ValueChangedEntry()@plt>
    0x2d74e40: mov    rbx,QWORD PTR [r15]
    0x2d74e43: add    rbx,0x10
    0x2d74e47: mov    rdi,rbx
    0x2d74e4a: call   1e947e0 <GameCore::WorldBuilder::ValueChangedEntry::EditOriginal()@plt>
    0x2d74e4f: mov    rdi,rax
    0x2d74e52: mov    rsi,r14
    0x2d74e55: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d74e5a: mov    rdi,rbx
    0x2d74e5d: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d74e62: mov    rdi,rax
    0x2d74e65: mov    rsi,r14
    0x2d74e68: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d74e6d: mov    rax,rbx
    0x2d74e70: add    rsp,0x58
    0x2d74e74: pop    rbx
    0x2d74e75: pop    r14
    0x2d74e77: pop    r15
    0x2d74e79: pop    rbp
    0x2d74e7a: ret
    0x2d74e7b: mov    rdi,r15
    0x2d74e7e: mov    esi,ebp
    0x2d74e80: add    rsp,0x58
    0x2d74e84: pop    rbx
    0x2d74e85: pop    r14
    0x2d74e87: pop    r15
    0x2d74e89: pop    rbp
    0x2d74e8a: jmp    1f49c40 <GameCore::WorldBuilder::ChangedObjectEntry::Add(unsigned int)@plt>
    0x2d74e8f: mov    rbx,rax
    0x2d74e92: mov    rdi,rsp
    0x2d74e95: call   1e1b8e0 <GameCore::WorldBuilder::ValueChangedEntry::~ValueChangedEntry()@plt>
    0x2d74e9a: mov    rdi,rbx
    0x2d74e9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74df0);
}

// XP2 pending 0x2d752a0
ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d752a0: push   rbx
    0x2d752a1: mov    rbx,rdi
    0x2d752a4: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d752a9: lea    rax,[rbx+0x8]
    0x2d752ad: mov    QWORD PTR [rbx+0x8],rax
    0x2d752b1: mov    QWORD PTR [rbx+0x10],rax
    0x2d752b5: mov    QWORD PTR [rbx+0x18],0x0
    0x2d752bd: pop    rbx
    0x2d752be: ret
    */
    xp2::unimplemented(0x2d752a0);
}

// XP2 pending 0x2d752c0
ChangedObjectEntry::ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry && rhs) {
    /* XP2 assembly
    0x2d752c0: push   r15
    0x2d752c2: push   r14
    0x2d752c4: push   rbx
    0x2d752c5: mov    r14,rsi
    0x2d752c8: mov    rbx,rdi
    0x2d752cb: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d752d0: lea    r15,[rbx+0x8]
    0x2d752d4: mov    QWORD PTR [rbx+0x8],r15
    0x2d752d8: lea    rdx,[r14+0x8]
    0x2d752dc: mov    QWORD PTR [rbx+0x10],r15
    0x2d752e0: mov    QWORD PTR [rbx+0x18],0x0
    0x2d752e8: mov    rdi,r15
    0x2d752eb: mov    rsi,r15
    0x2d752ee: call   1ec0340 <std::__1::list<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::splice(std::__1::__list_const_iterator<GameCore::WorldBuilder::ValueChangedEntry, void*>, std::__1::list<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >&)@plt>
    0x2d752f3: pop    rbx
    0x2d752f4: pop    r14
    0x2d752f6: pop    r15
    0x2d752f8: ret
    0x2d752f9: mov    rbx,rax
    0x2d752fc: mov    rdi,r15
    0x2d752ff: call   1ec3bc0 <std::__1::__list_imp<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::~__list_imp()@plt>
    0x2d75304: mov    rdi,rbx
    0x2d75307: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d752c0);
}

// XP2 pending 0x2d75310
GameCore::WorldBuilder::ChangedObjectEntry & ChangedObjectEntry::operator=(GameCore::WorldBuilder::ChangedObjectEntry && rhs) {
    /* XP2 assembly
    0x2d75310: push   r14
    0x2d75312: push   rbx
    0x2d75313: push   rax
    0x2d75314: mov    rbx,rsi
    0x2d75317: mov    r14,rdi
    0x2d7531a: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d7531f: add    rbx,0x8
    0x2d75323: lea    rdi,[r14+0x8]
    0x2d75327: mov    rsi,rbx
    0x2d7532a: call   1ed39e0 <std::__1::list<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::__move_assign(std::__1::list<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2d7532f: mov    rax,r14
    0x2d75332: add    rsp,0x8
    0x2d75336: pop    rbx
    0x2d75337: pop    r14
    0x2d75339: ret
    */
    xp2::unimplemented(0x2d75310);
}

// XP2 pending 0x2d75340
const GameCore::WorldBuilder::ValueChangedEntry * ChangedObjectEntry::Find(unsigned int uiType) const {
    /* XP2 assembly
    0x2d75340: push   rbp
    0x2d75341: push   r15
    0x2d75343: push   r14
    0x2d75345: push   rbx
    0x2d75346: push   rax
    0x2d75347: mov    r14d,esi
    0x2d7534a: mov    r15,rdi
    0x2d7534d: mov    rbx,QWORD PTR [r15+0x10]
    0x2d75351: add    r15,0x8
    0x2d75355: cmp    r15,rbx
    0x2d75358: je     2d7537d
    0x2d7535a: mov    rbp,rbx
    0x2d7535d: nop    DWORD PTR [rax]
    0x2d75360: add    rbx,0x10
    0x2d75364: mov    rdi,rbx
    0x2d75367: call   1e21a00 <GameCore::WorldBuilder::ValueChangedEntry::GetType() const@plt>
    0x2d7536c: cmp    eax,r14d
    0x2d7536f: je     2d7537f
    0x2d75371: mov    rbp,QWORD PTR [rbp+0x8]
    0x2d75375: mov    rbx,rbp
    0x2d75378: cmp    r15,rbp
    0x2d7537b: jne    2d75360
    0x2d7537d: xor    ebx,ebx
    0x2d7537f: mov    rax,rbx
    0x2d75382: add    rsp,0x8
    0x2d75386: pop    rbx
    0x2d75387: pop    r14
    0x2d75389: pop    r15
    0x2d7538b: pop    rbp
    0x2d7538c: ret
    */
    xp2::unimplemented(0x2d75340);
}

// XP2 pending 0x2d75390
const GameCore::WorldBuilder::ValueChangedEntry * ChangedObjectEntry::Find(unsigned int uiType, const char * pszName) const {
    /* XP2 assembly
    0x2d75390: push   rbp
    0x2d75391: push   r15
    0x2d75393: push   r14
    0x2d75395: push   r12
    0x2d75397: push   rbx
    0x2d75398: mov    r14,rdx
    0x2d7539b: mov    r15d,esi
    0x2d7539e: mov    r12,rdi
    0x2d753a1: test   r14,r14
    0x2d753a4: je     2d753fc
    0x2d753a6: mov    rbp,QWORD PTR [r12+0x10]
    0x2d753ab: add    r12,0x8
    0x2d753af: cmp    r12,rbp
    0x2d753b2: je     2d753fc
    0x2d753b4: mov    rbx,rbp
    0x2d753b7: nop    WORD PTR [rax+rax*1+0x0]
    0x2d753c0: add    rbp,0x10
    0x2d753c4: mov    rdi,rbp
    0x2d753c7: call   1e21a00 <GameCore::WorldBuilder::ValueChangedEntry::GetType() const@plt>
    0x2d753cc: cmp    eax,r15d
    0x2d753cf: jne    2d753f0
    0x2d753d1: mov    rdi,rbp
    0x2d753d4: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d753d9: mov    rdi,rax
    0x2d753dc: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d753e1: mov    rdi,rax
    0x2d753e4: mov    rsi,r14
    0x2d753e7: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d753ec: test   eax,eax
    0x2d753ee: je     2d753fe
    0x2d753f0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d753f4: mov    rbp,rbx
    0x2d753f7: cmp    r12,rbx
    0x2d753fa: jne    2d753c0
    0x2d753fc: xor    ebp,ebp
    0x2d753fe: mov    rax,rbp
    0x2d75401: pop    rbx
    0x2d75402: pop    r12
    0x2d75404: pop    r14
    0x2d75406: pop    r15
    0x2d75408: pop    rbp
    0x2d75409: ret
    */
    xp2::unimplemented(0x2d75390);
}

// XP2 pending 0x2d75410
GameCore::WorldBuilder::ValueChangedEntry * ChangedObjectEntry::Edit(unsigned int uiType) {
    /* XP2 assembly
    0x2d75410: push   rbp
    0x2d75411: push   r15
    0x2d75413: push   r14
    0x2d75415: push   rbx
    0x2d75416: push   rax
    0x2d75417: mov    r14d,esi
    0x2d7541a: mov    r15,rdi
    0x2d7541d: mov    rbx,QWORD PTR [r15+0x10]
    0x2d75421: add    r15,0x8
    0x2d75425: cmp    r15,rbx
    0x2d75428: je     2d7544d
    0x2d7542a: mov    rbp,rbx
    0x2d7542d: nop    DWORD PTR [rax]
    0x2d75430: add    rbx,0x10
    0x2d75434: mov    rdi,rbx
    0x2d75437: call   1e21a00 <GameCore::WorldBuilder::ValueChangedEntry::GetType() const@plt>
    0x2d7543c: cmp    eax,r14d
    0x2d7543f: je     2d7544f
    0x2d75441: mov    rbp,QWORD PTR [rbp+0x8]
    0x2d75445: mov    rbx,rbp
    0x2d75448: cmp    r15,rbp
    0x2d7544b: jne    2d75430
    0x2d7544d: xor    ebx,ebx
    0x2d7544f: mov    rax,rbx
    0x2d75452: add    rsp,0x8
    0x2d75456: pop    rbx
    0x2d75457: pop    r14
    0x2d75459: pop    r15
    0x2d7545b: pop    rbp
    0x2d7545c: ret
    */
    xp2::unimplemented(0x2d75410);
}

// XP2 pending 0x2d75460
GameCore::WorldBuilder::ValueChangedEntry * ChangedObjectEntry::Edit(unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d75460: push   rbp
    0x2d75461: push   r15
    0x2d75463: push   r14
    0x2d75465: push   r12
    0x2d75467: push   rbx
    0x2d75468: mov    r14,rdx
    0x2d7546b: mov    r15d,esi
    0x2d7546e: mov    r12,rdi
    0x2d75471: test   r14,r14
    0x2d75474: je     2d754cc
    0x2d75476: mov    rbp,QWORD PTR [r12+0x10]
    0x2d7547b: add    r12,0x8
    0x2d7547f: cmp    r12,rbp
    0x2d75482: je     2d754cc
    0x2d75484: mov    rbx,rbp
    0x2d75487: nop    WORD PTR [rax+rax*1+0x0]
    0x2d75490: add    rbp,0x10
    0x2d75494: mov    rdi,rbp
    0x2d75497: call   1e21a00 <GameCore::WorldBuilder::ValueChangedEntry::GetType() const@plt>
    0x2d7549c: cmp    eax,r15d
    0x2d7549f: jne    2d754c0
    0x2d754a1: mov    rdi,rbp
    0x2d754a4: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d754a9: mov    rdi,rax
    0x2d754ac: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d754b1: mov    rdi,rax
    0x2d754b4: mov    rsi,r14
    0x2d754b7: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d754bc: test   eax,eax
    0x2d754be: je     2d754ce
    0x2d754c0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d754c4: mov    rbp,rbx
    0x2d754c7: cmp    r12,rbx
    0x2d754ca: jne    2d75490
    0x2d754cc: xor    ebp,ebp
    0x2d754ce: mov    rax,rbp
    0x2d754d1: pop    rbx
    0x2d754d2: pop    r12
    0x2d754d4: pop    r14
    0x2d754d6: pop    r15
    0x2d754d8: pop    rbp
    0x2d754d9: ret
    */
    xp2::unimplemented(0x2d75460);
}

// XP2 pending 0x2d754e0
GameCore::WorldBuilder::ValueChangedEntry * ChangedObjectEntry::Add(unsigned int uiType) {
    /* XP2 assembly
    0x2d754e0: push   rbp
    0x2d754e1: push   r14
    0x2d754e3: push   rbx
    0x2d754e4: sub    rsp,0x60
    0x2d754e8: mov    ebp,esi
    0x2d754ea: mov    rbx,rdi
    0x2d754ed: call   1f900f0 <GameCore::WorldBuilder::ChangedObjectEntry::Edit(unsigned int)@plt>
    0x2d754f2: mov    rcx,rax
    0x2d754f5: test   rcx,rcx
    0x2d754f8: jne    2d75529
    0x2d754fa: add    rbx,0x8
    0x2d754fe: lea    r14,[rsp+0x8]
    0x2d75503: mov    rdi,r14
    0x2d75506: mov    esi,ebp
    0x2d75508: call   1f546f0 <GameCore::WorldBuilder::ValueChangedEntry::ValueChangedEntry(unsigned int)@plt>
    0x2d7550d: mov    rdi,rbx
    0x2d75510: mov    rsi,r14
    0x2d75513: call   1fafba0 <std::__1::list<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::push_back(GameCore::WorldBuilder::ValueChangedEntry&&)@plt>
    0x2d75518: lea    rdi,[rsp+0x8]
    0x2d7551d: call   1e1b8e0 <GameCore::WorldBuilder::ValueChangedEntry::~ValueChangedEntry()@plt>
    0x2d75522: mov    rcx,QWORD PTR [rbx]
    0x2d75525: add    rcx,0x10
    0x2d75529: mov    rax,rcx
    0x2d7552c: add    rsp,0x60
    0x2d75530: pop    rbx
    0x2d75531: pop    r14
    0x2d75533: pop    rbp
    0x2d75534: ret
    0x2d75535: mov    rbx,rax
    0x2d75538: lea    rdi,[rsp+0x8]
    0x2d7553d: call   1e1b8e0 <GameCore::WorldBuilder::ValueChangedEntry::~ValueChangedEntry()@plt>
    0x2d75542: mov    rdi,rbx
    0x2d75545: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d754e0);
}

} // namespace xp2::GameCore::WorldBuilder

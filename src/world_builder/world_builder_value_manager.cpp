
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ChangedObjectEntry
// XP2 pending 0x2d5adc0
GameCore::WorldBuilder::ChangedObjectEntry::~ChangedObjectEntry() {
    /* XP2 assembly
    0x2d5adc0: add    rdi,0x8
    0x2d5adc4: jmp    1ec3bc0 <std::__1::__list_imp<GameCore::WorldBuilder::ValueChangedEntry, std::__1::allocator<GameCore::WorldBuilder::ValueChangedEntry> >::~__list_imp()@plt>
    */
    throw "TODO: reconstruct 0x2d5adc0";
}
// XP2 pending 0x2d752a0
GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID kID) {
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
    throw "TODO: reconstruct 0x2d752a0";
}
// XP2 pending 0x2d752c0
GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry && rhs) {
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
    throw "TODO: reconstruct 0x2d752c0";
}
// XP2 pending 0x2d75340
const GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Find(uint uiType) const {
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
    throw "TODO: reconstruct 0x2d75340";
}
// XP2 pending 0x2d75390
const GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Find(uint uiType, const char * pszName) const {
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
    throw "TODO: reconstruct 0x2d75390";
}
// XP2 pending 0x2d75410
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Edit(uint uiType) {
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
    throw "TODO: reconstruct 0x2d75410";
}
// XP2 pending 0x2d75460
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Edit(uint uiType, const char * pszName) {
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
    throw "TODO: reconstruct 0x2d75460";
}
// XP2 pending 0x2d754e0
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Add(uint uiType) {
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
    throw "TODO: reconstruct 0x2d754e0";
}
// XP2 pending 0x2d74df0
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Add(uint uiType, const char * pszName) {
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
    throw "TODO: reconstruct 0x2d74df0";
}
// XP2 pending 0x2d75310
GameCore::WorldBuilder::ChangedObjectEntry & GameCore::WorldBuilder::ChangedObjectEntry::operator=(GameCore::WorldBuilder::ChangedObjectEntry && rhs) {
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
    throw "TODO: reconstruct 0x2d75310";
}
// XP2 pending 0x2d66f70
const GameCore::WorldBuilder::ValueChangedList & GameCore::WorldBuilder::ChangedObjectEntry::GetEntries() const {
    /* XP2 assembly
    0x2d66f70: lea    rax,[rdi+0x8]
    0x2d66f74: ret
    */
    throw "TODO: reconstruct 0x2d66f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ChangedObjects
// XP2 pending 0x2d5a5e0
GameCore::WorldBuilder::ChangedObjects::ChangedObjects() {
    /* XP2 assembly
    0x2d5a5e0: jmp    1ebbea0 <std::MSVC2012::unordered_map<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long>, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> > >::unordered_map()@plt>
    */
    throw "TODO: reconstruct 0x2d5a5e0";
}
// XP2 pending 0x2d5a610
GameCore::WorldBuilder::ChangedObjects::~ChangedObjects() {
    /* XP2 assembly
    0x2d5a610: jmp    1f3a060 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::~_Hash()@plt>
    */
    throw "TODO: reconstruct 0x2d5a610";
}
// XP2 pending 0x2d75550
const GameCore::WorldBuilder::ChangedObjectEntry * GameCore::WorldBuilder::ChangedObjects::Find(GameCore::Player::ComponentID kID) const {
    /* XP2 assembly
    0x2d75550: push   r14
    0x2d75552: push   rbx
    0x2d75553: push   rax
    0x2d75554: mov    r14,rdi
    0x2d75557: mov    rdi,rsi
    0x2d7555a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d7555f: mov    QWORD PTR [rsp],rax
    0x2d75563: mov    rsi,rsp
    0x2d75566: mov    rdi,r14
    0x2d75569: call   1f794d0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::find(unsigned long const&) const@plt>
    0x2d7556e: mov    rbx,rax
    0x2d75571: mov    rdi,r14
    0x2d75574: call   1eb4e40 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::end() const@plt>
    0x2d75579: xor    ecx,ecx
    0x2d7557b: cmp    rbx,rax
    0x2d7557e: lea    rax,[rbx+0x18]
    0x2d75582: cmove  rax,rcx
    0x2d75586: add    rsp,0x8
    0x2d7558a: pop    rbx
    0x2d7558b: pop    r14
    0x2d7558d: ret
    */
    throw "TODO: reconstruct 0x2d75550";
}
// XP2 pending 0x2d75590
GameCore::WorldBuilder::ChangedObjectEntry * GameCore::WorldBuilder::ChangedObjects::Edit(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d75590: push   r14
    0x2d75592: push   rbx
    0x2d75593: push   rax
    0x2d75594: mov    r14,rdi
    0x2d75597: mov    rdi,rsi
    0x2d7559a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d7559f: mov    QWORD PTR [rsp],rax
    0x2d755a3: mov    rsi,rsp
    0x2d755a6: mov    rdi,r14
    0x2d755a9: call   1eb6a00 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::find(unsigned long const&)@plt>
    0x2d755ae: mov    rbx,rax
    0x2d755b1: mov    rdi,r14
    0x2d755b4: call   1e062b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::end()@plt>
    0x2d755b9: xor    ecx,ecx
    0x2d755bb: cmp    rbx,rax
    0x2d755be: lea    rax,[rbx+0x18]
    0x2d755c2: cmove  rax,rcx
    0x2d755c6: add    rsp,0x8
    0x2d755ca: pop    rbx
    0x2d755cb: pop    r14
    0x2d755cd: ret
    */
    throw "TODO: reconstruct 0x2d75590";
}
// XP2 pending 0x2d74d20
GameCore::WorldBuilder::ChangedObjectEntry * GameCore::WorldBuilder::ChangedObjects::Add(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d74d20: push   rbp
    0x2d74d21: push   r15
    0x2d74d23: push   r14
    0x2d74d25: push   rbx
    0x2d74d26: sub    rsp,0x58
    0x2d74d2a: mov    r15,rsi
    0x2d74d2d: mov    r14,rdi
    0x2d74d30: lea    rbx,[rsp+0x30]
    0x2d74d35: mov    rdi,rbx
    0x2d74d38: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d74d3d: mov    rdi,r14
    0x2d74d40: mov    rsi,rbx
    0x2d74d43: call   1e4aeb0 <GameCore::WorldBuilder::ChangedObjects::Edit(GameCore::Player::ComponentID)@plt>
    0x2d74d48: mov    rbx,rax
    0x2d74d4b: test   rbx,rbx
    0x2d74d4e: jne    2d74dbe
    0x2d74d50: mov    rdi,r15
    0x2d74d53: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d74d58: mov    rbx,rax
    0x2d74d5b: mov    rbp,rsp
    0x2d74d5e: mov    rdi,rbp
    0x2d74d61: mov    rsi,r15
    0x2d74d64: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d74d69: lea    r15,[rsp+0x38]
    0x2d74d6e: mov    rdi,r15
    0x2d74d71: mov    rsi,rbp
    0x2d74d74: call   1e9c6e0 <GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID)@plt>
    0x2d74d79: mov    QWORD PTR [rsp+0x8],rbx
    0x2d74d7e: lea    rdi,[rsp+0x10]
    0x2d74d83: mov    rsi,r15
    0x2d74d86: call   1e59a50 <GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry&&)@plt>
    0x2d74d8b: lea    rsi,[rsp+0x8]
    0x2d74d90: mov    rdi,r14
    0x2d74d93: call   1e376a0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::insert(std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>&&)@plt>
    0x2d74d98: mov    rbx,rax
    0x2d74d9b: mov    ebp,edx
    0x2d74d9d: lea    rdi,[rsp+0x8]
    0x2d74da2: call   1eae7f0 <std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>::~pair()@plt>
    0x2d74da7: lea    rdi,[rsp+0x38]
    0x2d74dac: call   1e40cc0 <GameCore::WorldBuilder::ChangedObjectEntry::~ChangedObjectEntry()@plt>
    0x2d74db1: test   bpl,bpl
    0x2d74db4: je     2d74dbc
    0x2d74db6: add    rbx,0x18
    0x2d74dba: jmp    2d74dbe
    0x2d74dbc: xor    ebx,ebx
    0x2d74dbe: mov    rax,rbx
    0x2d74dc1: add    rsp,0x58
    0x2d74dc5: pop    rbx
    0x2d74dc6: pop    r14
    0x2d74dc8: pop    r15
    0x2d74dca: pop    rbp
    0x2d74dcb: ret
    0x2d74dcc: mov    rbx,rax
    0x2d74dcf: lea    rdi,[rsp+0x8]
    0x2d74dd4: call   1eae7f0 <std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>::~pair()@plt>
    0x2d74dd9: lea    rdi,[rsp+0x38]
    0x2d74dde: call   1e40cc0 <GameCore::WorldBuilder::ChangedObjectEntry::~ChangedObjectEntry()@plt>
    0x2d74de3: mov    rdi,rbx
    0x2d74de6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d74d20";
}
// XP2 pending 0x2d755d0
void GameCore::WorldBuilder::ChangedObjects::Remove(GameCore::Player::ComponentID kID) {
    /* XP2 assembly
    0x2d755d0: push   r14
    0x2d755d2: push   rbx
    0x2d755d3: push   rax
    0x2d755d4: mov    rbx,rdi
    0x2d755d7: mov    rdi,rsi
    0x2d755da: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2d755df: mov    QWORD PTR [rsp],rax
    0x2d755e3: mov    rsi,rsp
    0x2d755e6: mov    rdi,rbx
    0x2d755e9: call   1eb6a00 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::find(unsigned long const&)@plt>
    0x2d755ee: mov    r14,rax
    0x2d755f1: mov    rdi,rbx
    0x2d755f4: call   1e062b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::end()@plt>
    0x2d755f9: cmp    r14,rax
    0x2d755fc: je     2d75609
    0x2d755fe: mov    rdi,rbx
    0x2d75601: mov    rsi,r14
    0x2d75604: call   1e83ae0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry>, void*>)@plt>
    0x2d75609: add    rsp,0x8
    0x2d7560d: pop    rbx
    0x2d7560e: pop    r14
    0x2d75610: ret
    */
    throw "TODO: reconstruct 0x2d755d0";
}
// XP2 pending 0x2d75620
void GameCore::WorldBuilder::ChangedObjects::Clear() {
    /* XP2 assembly
    0x2d75620: jmp    1f8a710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::Detail::_Uhash_compare<unsigned long, std::MSVC2012::hash<unsigned long>, std::__1::equal_to<unsigned long> >, std::__1::allocator<std::__1::pair<unsigned long const, GameCore::WorldBuilder::ChangedObjectEntry> >, false> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d75620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueChangeHandler
// XP2 pending 0x2d5ccd0
bool GameCore::WorldBuilder::ValueChangeHandler::Validate(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d5ccd0: mov    al,0x1
    0x2d5ccd2: ret
    */
    throw "TODO: reconstruct 0x2d5ccd0";
}
// XP2 pending 0x2d5de60
bool GameCore::WorldBuilder::ValueChangeHandler::Validate(const GameCore::Player::ComponentID & kID, uint uiType) {
    /* XP2 assembly
    0x2d5de60: mov    al,0x1
    0x2d5de62: ret
    */
    throw "TODO: reconstruct 0x2d5de60";
}
// XP2 pending 0x2d757a0
bool GameCore::WorldBuilder::ValueChangeHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d757a0: mov    al,0x1
    0x2d757a2: ret
    */
    throw "TODO: reconstruct 0x2d757a0";
}
// XP2 pending 0x2d757b0
bool GameCore::WorldBuilder::ValueChangeHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d757b0: mov    al,0x1
    0x2d757b2: ret
    */
    throw "TODO: reconstruct 0x2d757b0";
}
// XP2 pending 0x2d5af20
GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d5af20: mov    rax,QWORD PTR [rip+0xdb7dc9]        # 3b12cf0 <vtable for GameCore::WorldBuilder::ValueChangeHandler+0x19d38>
    0x2d5af27: add    rax,0x10
    0x2d5af2b: mov    QWORD PTR [rdi],rax
    0x2d5af2e: mov    QWORD PTR [rdi+0x8],rsi
    0x2d5af32: ret
    */
    throw "TODO: reconstruct 0x2d5af20";
}
// XP2 pending 0x2d5cce0
GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler() {
    /* XP2 assembly
    0x2d5cce0: ret
    */
    throw "TODO: reconstruct 0x2d5cce0";
}
// XP2 pending 0x2d757c0
GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler() {
    /* XP2 assembly
    0x2d757c0: push   rbx
    0x2d757c1: mov    rbx,rdi
    0x2d757c4: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d757c9: mov    rdi,rbx
    0x2d757cc: pop    rbx
    0x2d757cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d757c0";
}
// XP2 pending 0x2d74c70
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ValueChangeHandler::Add(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74c70: push   rbp
    0x2d74c71: push   r15
    0x2d74c73: push   r14
    0x2d74c75: push   r13
    0x2d74c77: push   r12
    0x2d74c79: push   rbx
    0x2d74c7a: push   rax
    0x2d74c7b: mov    r15,rcx
    0x2d74c7e: mov    ebp,edx
    0x2d74c80: mov    r14,rsi
    0x2d74c83: mov    rbx,rdi
    0x2d74c86: cmp    QWORD PTR [rbx+0x8],0x0
    0x2d74c8b: je     2d74d06
    0x2d74c8d: mov    rax,QWORD PTR [rbx]
    0x2d74c90: mov    rdi,rbx
    0x2d74c93: mov    rsi,r14
    0x2d74c96: mov    edx,ebp
    0x2d74c98: call   QWORD PTR [rax+0x8]
    0x2d74c9b: test   al,al
    0x2d74c9d: je     2d74d06
    0x2d74c9f: mov    r12,QWORD PTR [rbx+0x8]
    0x2d74ca3: mov    r13,rsp
    0x2d74ca6: mov    rdi,r13
    0x2d74ca9: mov    rsi,r14
    0x2d74cac: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d74cb1: mov    rdi,r12
    0x2d74cb4: mov    rsi,r13
    0x2d74cb7: call   1f13ac0 <GameCore::WorldBuilder::ChangedObjects::Add(GameCore::Player::ComponentID)@plt>
    0x2d74cbc: test   rax,rax
    0x2d74cbf: je     2d74d06
    0x2d74cc1: mov    rdi,rax
    0x2d74cc4: mov    esi,ebp
    0x2d74cc6: mov    rdx,r15
    0x2d74cc9: call   1f3b540 <GameCore::WorldBuilder::ChangedObjectEntry::Add(unsigned int, char const*)@plt>
    0x2d74cce: mov    r15,rax
    0x2d74cd1: test   r15,r15
    0x2d74cd4: je     2d74d06
    0x2d74cd6: mov    rdi,r15
    0x2d74cd9: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d74cde: mov    rdi,rax
    0x2d74ce1: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74ce6: test   al,al
    0x2d74ce8: jne    2d74d09
    0x2d74cea: mov    rax,QWORD PTR [rbx]
    0x2d74ced: mov    rbp,QWORD PTR [rax+0x10]
    0x2d74cf1: mov    rdi,r15
    0x2d74cf4: call   1e947e0 <GameCore::WorldBuilder::ValueChangedEntry::EditOriginal()@plt>
    0x2d74cf9: mov    rdi,rbx
    0x2d74cfc: mov    rsi,r14
    0x2d74cff: mov    rdx,rax
    0x2d74d02: call   rbp
    0x2d74d04: jmp    2d74d09
    0x2d74d06: xor    r15d,r15d
    0x2d74d09: mov    rax,r15
    0x2d74d0c: add    rsp,0x8
    0x2d74d10: pop    rbx
    0x2d74d11: pop    r12
    0x2d74d13: pop    r13
    0x2d74d15: pop    r14
    0x2d74d17: pop    r15
    0x2d74d19: pop    rbp
    0x2d74d1a: ret
    */
    throw "TODO: reconstruct 0x2d74c70";
}
// XP2 pending 0x2d74fc0
void GameCore::WorldBuilder::ValueChangeHandler::Set(const GameCore::Player::ComponentID & kID, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d74fc0: push   rbp
    0x2d74fc1: push   r15
    0x2d74fc3: push   r14
    0x2d74fc5: push   r12
    0x2d74fc7: push   rbx
    0x2d74fc8: mov    r14,rcx
    0x2d74fcb: mov    ebp,edx
    0x2d74fcd: mov    r15,rsi
    0x2d74fd0: mov    rbx,rdi
    0x2d74fd3: mov    rax,QWORD PTR [rbx]
    0x2d74fd6: call   QWORD PTR [rax+0x8]
    0x2d74fd9: test   al,al
    0x2d74fdb: je     2d75039
    0x2d74fdd: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74fe2: mov    rdi,rax
    0x2d74fe5: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d74fea: test   al,al
    0x2d74fec: je     2d75010
    0x2d74fee: mov    rax,QWORD PTR [rbx]
    0x2d74ff1: mov    r12,QWORD PTR [rax+0x30]
    0x2d74ff5: mov    rdi,r14
    0x2d74ff8: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d74ffd: mov    rdi,rbx
    0x2d75000: mov    rsi,r15
    0x2d75003: mov    edx,ebp
    0x2d75005: mov    rcx,rax
    0x2d75008: call   r12
    0x2d7500b: mov    rbp,rax
    0x2d7500e: jmp    2d75012
    0x2d75010: xor    ebp,ebp
    0x2d75012: mov    rax,QWORD PTR [rbx]
    0x2d75015: mov    rdi,rbx
    0x2d75018: mov    rsi,r15
    0x2d7501b: mov    rdx,r14
    0x2d7501e: call   QWORD PTR [rax+0x18]
    0x2d75021: test   rbp,rbp
    0x2d75024: je     2d75039
    0x2d75026: mov    rdi,rbp
    0x2d75029: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d7502e: mov    rdi,rax
    0x2d75031: mov    rsi,r14
    0x2d75034: call   1e3e2f0 <GameCore::WorldBuilder::ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d75039: pop    rbx
    0x2d7503a: pop    r12
    0x2d7503c: pop    r14
    0x2d7503e: pop    r15
    0x2d75040: pop    rbp
    0x2d75041: ret
    */
    throw "TODO: reconstruct 0x2d74fc0";
}
// XP2 pending 0x2d74eb0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangeHandler::Get(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74eb0: push   rax
    0x2d74eb1: mov    rax,QWORD PTR [rdi]
    0x2d74eb4: call   QWORD PTR [rax+0x30]
    0x2d74eb7: test   rax,rax
    0x2d74eba: je     2d74ec6
    0x2d74ebc: mov    rdi,rax
    0x2d74ebf: call   1f2ef40 <GameCore::WorldBuilder::ValueChangedEntry::GetCurrent() const@plt>
    0x2d74ec4: pop    rcx
    0x2d74ec5: ret
    0x2d74ec6: lea    rax,[rip+0xe92e1b]        # 3c07ce8 <GameCore::WorldBuilder::ms_kEmptyValueEntry>
    0x2d74ecd: pop    rcx
    0x2d74ece: ret
    */
    throw "TODO: reconstruct 0x2d74eb0";
}
// XP2 pending 0x2d74ed0
void GameCore::WorldBuilder::ValueChangeHandler::Remove(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74ed0: push   rbp
    0x2d74ed1: push   r15
    0x2d74ed3: push   r14
    0x2d74ed5: push   r12
    0x2d74ed7: push   rbx
    0x2d74ed8: sub    rsp,0x30
    0x2d74edc: mov    rbx,rcx
    0x2d74edf: mov    r14d,edx
    0x2d74ee2: mov    r15,rsi
    0x2d74ee5: mov    rbp,rdi
    0x2d74ee8: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74eed: mov    rdi,rax
    0x2d74ef0: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d74ef5: test   al,al
    0x2d74ef7: je     2d74f8f
    0x2d74efd: mov    rax,QWORD PTR [rbp+0x0]
    0x2d74f01: mov    rdi,rbp
    0x2d74f04: mov    rsi,r15
    0x2d74f07: mov    edx,r14d
    0x2d74f0a: mov    rcx,rbx
    0x2d74f0d: call   QWORD PTR [rax+0x30]
    0x2d74f10: mov    rbx,rax
    0x2d74f13: test   rbx,rbx
    0x2d74f16: je     2d74f8f
    0x2d74f18: mov    rdi,rbx
    0x2d74f1b: call   1f1da40 <GameCore::WorldBuilder::ValueChangedEntry::GetChanged() const@plt>
    0x2d74f20: mov    rdi,rax
    0x2d74f23: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74f28: test   al,al
    0x2d74f2a: je     2d74f8f
    0x2d74f2c: mov    rdi,rbx
    0x2d74f2f: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d74f34: mov    rdi,rax
    0x2d74f37: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74f3c: test   al,al
    0x2d74f3e: je     2d74f8f
    0x2d74f40: lea    r12,[rsp+0x8]
    0x2d74f45: mov    rdi,r12
    0x2d74f48: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d74f4d: mov    rdi,rbx
    0x2d74f50: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d74f55: mov    rdi,r12
    0x2d74f58: mov    rsi,rax
    0x2d74f5b: call   1f5cef0 <GameCore::WorldBuilder::ValueEntry::Copy(GameCore::WorldBuilder::ValueEntry const&)@plt>
    0x2d74f60: mov    rax,QWORD PTR [rbp+0x0]
    0x2d74f64: lea    rcx,[rsp+0x8]
    0x2d74f69: mov    rdi,rbp
    0x2d74f6c: mov    rsi,r15
    0x2d74f6f: mov    edx,r14d
    0x2d74f72: call   QWORD PTR [rax+0x38]
    0x2d74f75: mov    rdi,rbx
    0x2d74f78: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d74f7d: mov    rdi,rax
    0x2d74f80: call   1f79ca0 <GameCore::WorldBuilder::ValueEntry::Clear()@plt>
    0x2d74f85: lea    rdi,[rsp+0x8]
    0x2d74f8a: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74f8f: add    rsp,0x30
    0x2d74f93: pop    rbx
    0x2d74f94: pop    r12
    0x2d74f96: pop    r14
    0x2d74f98: pop    r15
    0x2d74f9a: pop    rbp
    0x2d74f9b: ret
    0x2d74f9c: mov    rbx,rax
    0x2d74f9f: lea    rdi,[rsp+0x8]
    0x2d74fa4: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74fa9: mov    rdi,rbx
    0x2d74fac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d74ed0";
}
// XP2 pending 0x2d75050
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ValueChangeHandler::Add(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d75050: push   r15
    0x2d75052: push   r14
    0x2d75054: push   r13
    0x2d75056: push   r12
    0x2d75058: push   rbx
    0x2d75059: sub    rsp,0x10
    0x2d7505d: mov    r15,rdx
    0x2d75060: mov    r14,rsi
    0x2d75063: mov    rbx,rdi
    0x2d75066: cmp    QWORD PTR [rbx+0x8],0x0
    0x2d7506b: je     2d750f8
    0x2d75071: mov    rax,QWORD PTR [rbx]
    0x2d75074: mov    rdi,rbx
    0x2d75077: mov    rsi,r14
    0x2d7507a: mov    rdx,r15
    0x2d7507d: call   QWORD PTR [rax]
    0x2d7507f: test   al,al
    0x2d75081: je     2d750f8
    0x2d75083: mov    r12,QWORD PTR [rbx+0x8]
    0x2d75087: lea    r13,[rsp+0x8]
    0x2d7508c: mov    rdi,r13
    0x2d7508f: mov    rsi,r14
    0x2d75092: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d75097: mov    rdi,r12
    0x2d7509a: mov    rsi,r13
    0x2d7509d: call   1f13ac0 <GameCore::WorldBuilder::ChangedObjects::Add(GameCore::Player::ComponentID)@plt>
    0x2d750a2: mov    r12,rax
    0x2d750a5: test   r12,r12
    0x2d750a8: je     2d750f8
    0x2d750aa: mov    rdi,r14
    0x2d750ad: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d750b2: mov    rdi,r12
    0x2d750b5: mov    esi,eax
    0x2d750b7: mov    rdx,r15
    0x2d750ba: call   1f3b540 <GameCore::WorldBuilder::ChangedObjectEntry::Add(unsigned int, char const*)@plt>
    0x2d750bf: mov    r15,rax
    0x2d750c2: test   r15,r15
    0x2d750c5: je     2d750f8
    0x2d750c7: mov    rdi,r15
    0x2d750ca: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d750cf: mov    rdi,rax
    0x2d750d2: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d750d7: test   al,al
    0x2d750d9: jne    2d750fb
    0x2d750db: mov    rax,QWORD PTR [rbx]
    0x2d750de: mov    r12,QWORD PTR [rax+0x10]
    0x2d750e2: mov    rdi,r15
    0x2d750e5: call   1e947e0 <GameCore::WorldBuilder::ValueChangedEntry::EditOriginal()@plt>
    0x2d750ea: mov    rdi,rbx
    0x2d750ed: mov    rsi,r14
    0x2d750f0: mov    rdx,rax
    0x2d750f3: call   r12
    0x2d750f6: jmp    2d750fb
    0x2d750f8: xor    r15d,r15d
    0x2d750fb: mov    rax,r15
    0x2d750fe: add    rsp,0x10
    0x2d75102: pop    rbx
    0x2d75103: pop    r12
    0x2d75105: pop    r13
    0x2d75107: pop    r14
    0x2d75109: pop    r15
    0x2d7510b: ret
    */
    throw "TODO: reconstruct 0x2d75050";
}
// XP2 pending 0x2d75210
void GameCore::WorldBuilder::ValueChangeHandler::Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d75210: push   r15
    0x2d75212: push   r14
    0x2d75214: push   r12
    0x2d75216: push   rbx
    0x2d75217: push   rax
    0x2d75218: mov    r14,rdx
    0x2d7521b: mov    r15,rsi
    0x2d7521e: mov    rbx,rdi
    0x2d75221: mov    rax,QWORD PTR [rbx]
    0x2d75224: xor    edx,edx
    0x2d75226: call   QWORD PTR [rax]
    0x2d75228: test   al,al
    0x2d7522a: je     2d75287
    0x2d7522c: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d75231: mov    rdi,rax
    0x2d75234: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d75239: test   al,al
    0x2d7523b: je     2d7525d
    0x2d7523d: mov    rax,QWORD PTR [rbx]
    0x2d75240: mov    r12,QWORD PTR [rax+0x50]
    0x2d75244: mov    rdi,r14
    0x2d75247: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d7524c: mov    rdi,rbx
    0x2d7524f: mov    rsi,r15
    0x2d75252: mov    rdx,rax
    0x2d75255: call   r12
    0x2d75258: mov    r12,rax
    0x2d7525b: jmp    2d75260
    0x2d7525d: xor    r12d,r12d
    0x2d75260: mov    rax,QWORD PTR [rbx]
    0x2d75263: mov    rdi,rbx
    0x2d75266: mov    rsi,r15
    0x2d75269: mov    rdx,r14
    0x2d7526c: call   QWORD PTR [rax+0x18]
    0x2d7526f: test   r12,r12
    0x2d75272: je     2d75287
    0x2d75274: mov    rdi,r12
    0x2d75277: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d7527c: mov    rdi,rax
    0x2d7527f: mov    rsi,r14
    0x2d75282: call   1e3e2f0 <GameCore::WorldBuilder::ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d75287: add    rsp,0x8
    0x2d7528b: pop    rbx
    0x2d7528c: pop    r12
    0x2d7528e: pop    r14
    0x2d75290: pop    r15
    0x2d75292: ret
    */
    throw "TODO: reconstruct 0x2d75210";
}
// XP2 pending 0x2d75110
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangeHandler::Get(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d75110: push   rax
    0x2d75111: mov    rax,QWORD PTR [rdi]
    0x2d75114: xor    edx,edx
    0x2d75116: call   QWORD PTR [rax+0x50]
    0x2d75119: test   rax,rax
    0x2d7511c: je     2d75128
    0x2d7511e: mov    rdi,rax
    0x2d75121: call   1f2ef40 <GameCore::WorldBuilder::ValueChangedEntry::GetCurrent() const@plt>
    0x2d75126: pop    rcx
    0x2d75127: ret
    0x2d75128: lea    rax,[rip+0xe92bb9]        # 3c07ce8 <GameCore::WorldBuilder::ms_kEmptyValueEntry>
    0x2d7512f: pop    rcx
    0x2d75130: ret
    */
    throw "TODO: reconstruct 0x2d75110";
}
// XP2 pending 0x2d75140
void GameCore::WorldBuilder::ValueChangeHandler::Remove(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d75140: push   r15
    0x2d75142: push   r14
    0x2d75144: push   r12
    0x2d75146: push   rbx
    0x2d75147: sub    rsp,0x28
    0x2d7514b: mov    rbx,rdx
    0x2d7514e: mov    r14,rsi
    0x2d75151: mov    r12,rdi
    0x2d75154: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d75159: mov    rdi,rax
    0x2d7515c: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d75161: test   al,al
    0x2d75163: je     2d751ef
    0x2d75169: mov    rax,QWORD PTR [r12]
    0x2d7516d: mov    rdi,r12
    0x2d75170: mov    rsi,r14
    0x2d75173: mov    rdx,rbx
    0x2d75176: call   QWORD PTR [rax+0x50]
    0x2d75179: mov    r15,rax
    0x2d7517c: test   r15,r15
    0x2d7517f: je     2d751ef
    0x2d75181: mov    rdi,r15
    0x2d75184: call   1f1da40 <GameCore::WorldBuilder::ValueChangedEntry::GetChanged() const@plt>
    0x2d75189: mov    rdi,rax
    0x2d7518c: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d75191: test   al,al
    0x2d75193: je     2d751ef
    0x2d75195: mov    rdi,r15
    0x2d75198: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d7519d: mov    rdi,rax
    0x2d751a0: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d751a5: test   al,al
    0x2d751a7: je     2d751ef
    0x2d751a9: mov    rbx,rsp
    0x2d751ac: mov    rdi,rbx
    0x2d751af: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d751b4: mov    rdi,r15
    0x2d751b7: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d751bc: mov    rdi,rbx
    0x2d751bf: mov    rsi,rax
    0x2d751c2: call   1f5cef0 <GameCore::WorldBuilder::ValueEntry::Copy(GameCore::WorldBuilder::ValueEntry const&)@plt>
    0x2d751c7: mov    rax,QWORD PTR [r12]
    0x2d751cb: mov    rdx,rsp
    0x2d751ce: mov    rdi,r12
    0x2d751d1: mov    rsi,r14
    0x2d751d4: call   QWORD PTR [rax+0x58]
    0x2d751d7: mov    rdi,r15
    0x2d751da: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d751df: mov    rdi,rax
    0x2d751e2: call   1f79ca0 <GameCore::WorldBuilder::ValueEntry::Clear()@plt>
    0x2d751e7: mov    rdi,rsp
    0x2d751ea: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d751ef: add    rsp,0x28
    0x2d751f3: pop    rbx
    0x2d751f4: pop    r12
    0x2d751f6: pop    r14
    0x2d751f8: pop    r15
    0x2d751fa: ret
    0x2d751fb: mov    rbx,rax
    0x2d751fe: mov    rdi,rsp
    0x2d75201: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d75206: mov    rdi,rbx
    0x2d75209: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d75140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueChangedEntry
// XP2 pending 0x2d5ae50
GameCore::WorldBuilder::ValueChangedEntry::~ValueChangedEntry() {
    /* XP2 assembly
    0x2d5ae50: push   rbx
    0x2d5ae51: mov    rbx,rdi
    0x2d5ae54: lea    rdi,[rbx+0x30]
    0x2d5ae58: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d5ae5d: add    rbx,0x8
    0x2d5ae61: mov    rdi,rbx
    0x2d5ae64: pop    rbx
    0x2d5ae65: jmp    1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    */
    throw "TODO: reconstruct 0x2d5ae50";
}
// XP2 pending 0x2d74be0
GameCore::WorldBuilder::ValueChangedEntry::ValueChangedEntry(uint uiType) {
    /* XP2 assembly
    0x2d74be0: push   r14
    0x2d74be2: push   rbx
    0x2d74be3: push   rax
    0x2d74be4: mov    rbx,rdi
    0x2d74be7: mov    DWORD PTR [rbx],esi
    0x2d74be9: lea    r14,[rbx+0x8]
    0x2d74bed: mov    rdi,r14
    0x2d74bf0: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d74bf5: add    rbx,0x30
    0x2d74bf9: mov    rdi,rbx
    0x2d74bfc: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d74c01: add    rsp,0x8
    0x2d74c05: pop    rbx
    0x2d74c06: pop    r14
    0x2d74c08: ret
    0x2d74c09: mov    rbx,rax
    0x2d74c0c: mov    rdi,r14
    0x2d74c0f: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74c14: mov    rdi,rbx
    0x2d74c17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d74be0";
}
// XP2 pending 0x2d74c20
GameCore::WorldBuilder::ValueChangedEntry::ValueChangedEntry(GameCore::WorldBuilder::ValueChangedEntry && rhs) {
    /* XP2 assembly
    0x2d74c20: push   r15
    0x2d74c22: push   r14
    0x2d74c24: push   rbx
    0x2d74c25: mov    r15,rsi
    0x2d74c28: mov    rbx,rdi
    0x2d74c2b: mov    eax,DWORD PTR [r15]
    0x2d74c2e: mov    DWORD PTR [rbx],eax
    0x2d74c30: lea    r14,[rbx+0x8]
    0x2d74c34: lea    rsi,[r15+0x8]
    0x2d74c38: mov    rdi,r14
    0x2d74c3b: call   1f8aa60 <GameCore::WorldBuilder::ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d74c40: add    rbx,0x30
    0x2d74c44: add    r15,0x30
    0x2d74c48: mov    rdi,rbx
    0x2d74c4b: mov    rsi,r15
    0x2d74c4e: call   1f8aa60 <GameCore::WorldBuilder::ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d74c53: pop    rbx
    0x2d74c54: pop    r14
    0x2d74c56: pop    r15
    0x2d74c58: ret
    0x2d74c59: mov    rbx,rax
    0x2d74c5c: mov    rdi,r14
    0x2d74c5f: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74c64: mov    rdi,rbx
    0x2d74c67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d74c20";
}
// XP2 pending 0x2d66f80
uint GameCore::WorldBuilder::ValueChangedEntry::GetType() const {
    /* XP2 assembly
    0x2d66f80: mov    eax,DWORD PTR [rdi]
    0x2d66f82: ret
    */
    throw "TODO: reconstruct 0x2d66f80";
}
// XP2 pending 0x2d66f90
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const {
    /* XP2 assembly
    0x2d66f90: lea    rax,[rdi+0x8]
    0x2d66f94: ret
    */
    throw "TODO: reconstruct 0x2d66f90";
}
// XP2 pending 0x2d75630
GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::EditOriginal() {
    /* XP2 assembly
    0x2d75630: lea    rax,[rdi+0x8]
    0x2d75634: ret
    */
    throw "TODO: reconstruct 0x2d75630";
}
// XP2 pending 0x2d5cbf0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::GetChanged() const {
    /* XP2 assembly
    0x2d5cbf0: lea    rax,[rdi+0x30]
    0x2d5cbf4: ret
    */
    throw "TODO: reconstruct 0x2d5cbf0";
}
// XP2 pending 0x2d75670
GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::EditChanged() {
    /* XP2 assembly
    0x2d75670: lea    rax,[rdi+0x30]
    0x2d75674: ret
    */
    throw "TODO: reconstruct 0x2d75670";
}
// XP2 pending 0x2d75640
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::GetCurrent() const {
    /* XP2 assembly
    0x2d75640: push   r14
    0x2d75642: push   rbx
    0x2d75643: push   rax
    0x2d75644: mov    rbx,rdi
    0x2d75647: lea    r14,[rbx+0x30]
    0x2d7564b: mov    rdi,r14
    0x2d7564e: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d75653: lea    rcx,[rbx+0x8]
    0x2d75657: test   al,al
    0x2d75659: cmovne rcx,r14
    0x2d7565d: mov    rax,rcx
    0x2d75660: add    rsp,0x8
    0x2d75664: pop    rbx
    0x2d75665: pop    r14
    0x2d75667: ret
    */
    throw "TODO: reconstruct 0x2d75640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueEntry
// XP2 pending 0x2d749b0
GameCore::WorldBuilder::ValueEntry::ValueEntry() {
    /* XP2 assembly
    0x2d749b0: push   r14
    0x2d749b2: push   rbx
    0x2d749b3: push   rax
    0x2d749b4: mov    rbx,rdi
    0x2d749b7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d749bc: lea    rdi,[rbx+0x8]
    0x2d749c0: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d749c5: mov    BYTE PTR [rbx+0x20],0x0
    0x2d749c9: add    rsp,0x8
    0x2d749cd: pop    rbx
    0x2d749ce: pop    r14
    0x2d749d0: ret
    0x2d749d1: mov    r14,rax
    0x2d749d4: mov    rdi,rbx
    0x2d749d7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d749dc: mov    rdi,r14
    0x2d749df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d749b0";
}
// XP2 pending 0x2d749f0
GameCore::WorldBuilder::ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry && rhs) {
    /* XP2 assembly
    0x2d749f0: push   r15
    0x2d749f2: push   r14
    0x2d749f4: push   rbx
    0x2d749f5: mov    rbx,rsi
    0x2d749f8: mov    r14,rdi
    0x2d749fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d74a00: lea    r15,[r14+0x8]
    0x2d74a04: mov    rdi,r15
    0x2d74a07: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d74a0c: mov    al,BYTE PTR [rbx+0x20]
    0x2d74a0f: mov    BYTE PTR [r14+0x20],al
    0x2d74a13: mov    rdi,r14
    0x2d74a16: mov    rsi,rbx
    0x2d74a19: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2d74a1e: lea    rsi,[rbx+0x8]
    0x2d74a22: mov    rdi,r15
    0x2d74a25: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d74a2a: mov    BYTE PTR [rbx+0x20],0x0
    0x2d74a2e: pop    rbx
    0x2d74a2f: pop    r14
    0x2d74a31: pop    r15
    0x2d74a33: ret
    0x2d74a34: mov    rbx,rax
    0x2d74a37: jmp    2d74a44
    0x2d74a39: mov    rbx,rax
    0x2d74a3c: mov    rdi,r15
    0x2d74a3f: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d74a44: mov    rdi,r14
    0x2d74a47: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d74a4c: mov    rdi,rbx
    0x2d74a4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d749f0";
}
// XP2 pending 0x2d74aa0
GameCore::WorldBuilder::ValueEntry::~ValueEntry() {
    /* XP2 assembly
    0x2d74aa0: push   r14
    0x2d74aa2: push   rbx
    0x2d74aa3: push   rax
    0x2d74aa4: mov    r14,rdi
    0x2d74aa7: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74aac: lea    rbx,[r14+0x8]
    0x2d74ab0: mov    rdi,rax
    0x2d74ab3: mov    rsi,rbx
    0x2d74ab6: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d74abb: mov    rdi,rbx
    0x2d74abe: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d74ac3: mov    rdi,r14
    0x2d74ac6: add    rsp,0x8
    0x2d74aca: pop    rbx
    0x2d74acb: pop    r14
    0x2d74acd: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d74ad2: mov    rbx,rax
    0x2d74ad5: lea    rdi,[r14+0x8]
    0x2d74ad9: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d74ade: mov    rdi,r14
    0x2d74ae1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d74ae6: mov    rdi,rbx
    0x2d74ae9: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d74aa0";
}
// XP2 pending 0x2d66fa0
const char * GameCore::WorldBuilder::ValueEntry::GetName() const {
    /* XP2 assembly
    0x2d66fa0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2d66fa0";
}
// XP2 pending 0x2d74af0
void GameCore::WorldBuilder::ValueEntry::SetName(const char * pszName) {
    /* XP2 assembly
    0x2d74af0: test   rsi,rsi
    0x2d74af3: je     2d74afa
    0x2d74af5: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d74afa: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2d74af0";
}
// XP2 pending 0x2d40330
const Data::TypedVariant & GameCore::WorldBuilder::ValueEntry::GetValue() const {
    /* XP2 assembly
    0x2d40330: lea    rax,[rdi+0x8]
    0x2d40334: ret
    */
    throw "TODO: reconstruct 0x2d40330";
}
// XP2 pending 0x2d74b00
void GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant && kValue) {
    /* XP2 assembly
    0x2d74b00: push   rbx
    0x2d74b01: mov    rbx,rdi
    0x2d74b04: lea    rdi,[rbx+0x8]
    0x2d74b08: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d74b0d: mov    BYTE PTR [rbx+0x20],0x1
    0x2d74b11: pop    rbx
    0x2d74b12: ret
    */
    throw "TODO: reconstruct 0x2d74b00";
}
// XP2 pending 0x2d74b20
void GameCore::WorldBuilder::ValueEntry::SetValue(const char * pszString) {
    /* XP2 assembly
    0x2d74b20: push   r15
    0x2d74b22: push   r14
    0x2d74b24: push   rbx
    0x2d74b25: mov    r14,rsi
    0x2d74b28: mov    r15,rdi
    0x2d74b2b: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74b30: lea    rbx,[r15+0x8]
    0x2d74b34: mov    rdi,rax
    0x2d74b37: mov    rsi,rbx
    0x2d74b3a: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d74b3f: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74b44: mov    rdi,rax
    0x2d74b47: mov    rsi,rbx
    0x2d74b4a: mov    rdx,r14
    0x2d74b4d: call   1f8d860 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, char const*)@plt>
    0x2d74b52: mov    BYTE PTR [r15+0x20],0x1
    0x2d74b57: pop    rbx
    0x2d74b58: pop    r14
    0x2d74b5a: pop    r15
    0x2d74b5c: ret
    */
    throw "TODO: reconstruct 0x2d74b20";
}
// XP2 pending 0x2d5cc00
bool GameCore::WorldBuilder::ValueEntry::IsValid() const {
    /* XP2 assembly
    0x2d5cc00: mov    al,BYTE PTR [rdi+0x20]
    0x2d5cc03: ret
    */
    throw "TODO: reconstruct 0x2d5cc00";
}
// XP2 pending 0x2d74b60
void GameCore::WorldBuilder::ValueEntry::Clear() {
    /* XP2 assembly
    0x2d74b60: push   rbx
    0x2d74b61: mov    rbx,rdi
    0x2d74b64: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74b69: lea    rsi,[rbx+0x8]
    0x2d74b6d: mov    rdi,rax
    0x2d74b70: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d74b75: mov    rdi,rbx
    0x2d74b78: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2d74b7d: mov    BYTE PTR [rbx+0x20],0x0
    0x2d74b81: pop    rbx
    0x2d74b82: ret
    */
    throw "TODO: reconstruct 0x2d74b60";
}
// XP2 pending 0x2d74b90
void GameCore::WorldBuilder::ValueEntry::Copy(const GameCore::WorldBuilder::ValueEntry & kSrc) {
    /* XP2 assembly
    0x2d74b90: push   r14
    0x2d74b92: push   rbx
    0x2d74b93: push   rax
    0x2d74b94: mov    r14,rsi
    0x2d74b97: mov    rbx,rdi
    0x2d74b9a: call   1f79ca0 <GameCore::WorldBuilder::ValueEntry::Clear()@plt>
    0x2d74b9f: mov    rdi,r14
    0x2d74ba2: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74ba7: test   al,al
    0x2d74ba9: je     2d74bd7
    0x2d74bab: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d74bb0: lea    rsi,[rbx+0x8]
    0x2d74bb4: lea    rdx,[r14+0x8]
    0x2d74bb8: mov    rdi,rax
    0x2d74bbb: call   1f0c0a0 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, Data::TypedVariant const&)@plt>
    0x2d74bc0: mov    rdi,r14
    0x2d74bc3: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d74bc8: mov    rdi,rbx
    0x2d74bcb: mov    rsi,rax
    0x2d74bce: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d74bd3: mov    BYTE PTR [rbx+0x20],0x1
    0x2d74bd7: add    rsp,0x8
    0x2d74bdb: pop    rbx
    0x2d74bdc: pop    r14
    0x2d74bde: ret
    */
    throw "TODO: reconstruct 0x2d74b90";
}
// XP2 pending 0x2d74a60
GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry && rhs) {
    /* XP2 assembly
    0x2d74a60: push   r14
    0x2d74a62: push   rbx
    0x2d74a63: push   rax
    0x2d74a64: mov    rbx,rsi
    0x2d74a67: mov    r14,rdi
    0x2d74a6a: mov    al,BYTE PTR [rbx+0x20]
    0x2d74a6d: mov    BYTE PTR [r14+0x20],al
    0x2d74a71: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2d74a76: lea    rsi,[rbx+0x8]
    0x2d74a7a: lea    rdi,[r14+0x8]
    0x2d74a7e: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d74a83: mov    BYTE PTR [rbx+0x20],0x0
    0x2d74a87: mov    rax,r14
    0x2d74a8a: add    rsp,0x8
    0x2d74a8e: pop    rbx
    0x2d74a8f: pop    r14
    0x2d74a91: ret
    */
    throw "TODO: reconstruct 0x2d74a60";
}
#endif // XP2 scaffold

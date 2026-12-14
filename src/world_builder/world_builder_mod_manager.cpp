
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::CommonData
// XP2 pending 0x2d67310
void GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicU8 & kDest, const char * pszSource) {
    /* XP2 assembly
    0x2d67310: push   rbx
    0x2d67311: mov    rbx,rdi
    0x2d67314: mov    rdi,rsi
    0x2d67317: mov    rsi,rdx
    0x2d6731a: call   2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    0x2d6731f: test   al,al
    0x2d67321: je     2d67331
    0x2d67323: mov    esi,0x1
    0x2d67328: mov    rdi,rbx
    0x2d6732b: pop    rbx
    0x2d6732c: jmp    1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67331: pop    rbx
    0x2d67332: ret
    */
    throw "TODO: reconstruct 0x2d67310";
}
// XP2 pending 0x2d681c0
GameCore::WorldBuilder::Mod::CommonData::CommonData() {
    /* XP2 assembly
    0x2d681c0: mov    BYTE PTR [rdi],0x0
    0x2d681c3: ret
    */
    throw "TODO: reconstruct 0x2d681c0";
}
// XP2 pending 0x2d681b0
void GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool bState) {
    /* XP2 assembly
    0x2d681b0: mov    BYTE PTR [rdi],sil
    0x2d681b3: ret
    */
    throw "TODO: reconstruct 0x2d681b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationLanguageTable
// XP2 pending 0x2d68300
GameCore::WorldBuilder::Mod::LocalizationLanguageTable::~LocalizationLanguageTable() {
    /* XP2 assembly
    0x2d68300: push   rbx
    0x2d68301: mov    rbx,rdi
    0x2d68304: lea    rdi,[rbx+0x8]
    0x2d68308: call   1ea6ae0 <GameCore::WorldBuilder::Mod::LocalizationPairs::~LocalizationPairs()@plt>
    0x2d6830d: mov    rdi,rbx
    0x2d68310: pop    rbx
    0x2d68311: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d68300";
}
// XP2 pending 0x2d68550
GameCore::WorldBuilder::Mod::LocalizationLanguageTable::LocalizationLanguageTable(GameCore::WorldBuilder::Mod::LocalizationLanguageTable &&) {
    /* XP2 assembly
    0x2d68550: push   r14
    0x2d68552: push   rbx
    0x2d68553: push   rax
    0x2d68554: mov    r14,rsi
    0x2d68557: mov    rbx,rdi
    0x2d6855a: call   1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2d6855f: add    rbx,0x8
    0x2d68563: add    r14,0x8
    0x2d68567: mov    rdi,rbx
    0x2d6856a: mov    rsi,r14
    0x2d6856d: add    rsp,0x8
    0x2d68571: pop    rbx
    0x2d68572: pop    r14
    0x2d68574: jmp    1dff840 <GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs&&)@plt>
    */
    throw "TODO: reconstruct 0x2d68550";
}
// XP2 pending 0x2d67910
GameCore::WorldBuilder::Mod::LocalizationLanguageTable::LocalizationLanguageTable() {
    /* XP2 assembly
    0x2d67910: push   rbx
    0x2d67911: mov    rbx,rdi
    0x2d67914: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d67919: add    rbx,0x8
    0x2d6791d: mov    rdi,rbx
    0x2d67920: pop    rbx
    0x2d67921: jmp    1fa5f40 <GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs()@plt>
    */
    throw "TODO: reconstruct 0x2d67910";
}
// XP2 pending 0x2d465c0
const String::BasicU8 & GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const {
    /* XP2 assembly
    0x2d465c0: mov    rax,rdi
    0x2d465c3: ret
    */
    throw "TODO: reconstruct 0x2d465c0";
}
// XP2 pending 0x2d67930
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetLocale(const char * szLocale) {
    /* XP2 assembly
    0x2d67930: jmp    2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    */
    throw "TODO: reconstruct 0x2d67930";
}
// XP2 pending 0x2d465d0
const GameCore::WorldBuilder::Mod::LocalizationPairs & GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetStrings() const {
    /* XP2 assembly
    0x2d465d0: lea    rax,[rdi+0x8]
    0x2d465d4: ret
    */
    throw "TODO: reconstruct 0x2d465d0";
}
// XP2 pending 0x2d67940
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Add(const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d67940: add    rdi,0x8
    0x2d67944: jmp    1ec3380 <GameCore::WorldBuilder::Mod::LocalizationPairs::Add(char const*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67940";
}
// XP2 pending 0x2d67950
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetByIndex(int iIndex, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d67950: add    rdi,0x8
    0x2d67954: jmp    1f106f0 <GameCore::WorldBuilder::Mod::LocalizationPairs::SetByIndex(int, char const*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67950";
}
// XP2 pending 0x2d67960
bool GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Remove(const char * pszID) {
    /* XP2 assembly
    0x2d67960: add    rdi,0x8
    0x2d67964: jmp    1f921c0 <GameCore::WorldBuilder::Mod::LocalizationPairs::Remove(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67960";
}
// XP2 pending 0x2d67970
const char * GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Find(const char * pszID) const {
    /* XP2 assembly
    0x2d67970: add    rdi,0x8
    0x2d67974: jmp    1f0c160 <GameCore::WorldBuilder::Mod::LocalizationPairs::Find(char const*) const@plt>
    */
    throw "TODO: reconstruct 0x2d67970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationPair
// XP2 pending 0x2d68230
GameCore::WorldBuilder::Mod::LocalizationPair::~LocalizationPair() {
    /* XP2 assembly
    0x2d68230: push   rbx
    0x2d68231: mov    rbx,rdi
    0x2d68234: lea    rdi,[rbx+0x8]
    0x2d68238: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6823d: mov    rdi,rbx
    0x2d68240: pop    rbx
    0x2d68241: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d68230";
}
// XP2 pending 0x2d68510
GameCore::WorldBuilder::Mod::LocalizationPair::LocalizationPair(GameCore::WorldBuilder::Mod::LocalizationPair &&) {
    /* XP2 assembly
    0x2d68510: push   r14
    0x2d68512: push   rbx
    0x2d68513: push   rax
    0x2d68514: mov    rbx,rsi
    0x2d68517: mov    r14,rdi
    0x2d6851a: call   1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2d6851f: lea    rdi,[r14+0x8]
    0x2d68523: add    rbx,0x8
    0x2d68527: mov    rsi,rbx
    0x2d6852a: call   1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2d6852f: add    rsp,0x8
    0x2d68533: pop    rbx
    0x2d68534: pop    r14
    0x2d68536: ret
    0x2d68537: mov    rbx,rax
    0x2d6853a: mov    rdi,r14
    0x2d6853d: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68542: mov    rdi,rbx
    0x2d68545: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d68510";
}
// XP2 pending 0x2d67650
GameCore::WorldBuilder::Mod::LocalizationPair::LocalizationPair() {
    /* XP2 assembly
    0x2d67650: push   r14
    0x2d67652: push   rbx
    0x2d67653: push   rax
    0x2d67654: mov    rbx,rdi
    0x2d67657: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d6765c: lea    rdi,[rbx+0x8]
    0x2d67660: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d67665: add    rsp,0x8
    0x2d67669: pop    rbx
    0x2d6766a: pop    r14
    0x2d6766c: ret
    0x2d6766d: mov    r14,rax
    0x2d67670: mov    rdi,rbx
    0x2d67673: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67678: mov    rdi,r14
    0x2d6767b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d67650";
}
// XP2 pending 0x2d465f0
const String::BasicU8 & GameCore::WorldBuilder::Mod::LocalizationPair::GetID() const {
    /* XP2 assembly
    0x2d465f0: mov    rax,rdi
    0x2d465f3: ret
    */
    throw "TODO: reconstruct 0x2d465f0";
}
// XP2 pending 0x2d67680
bool GameCore::WorldBuilder::Mod::LocalizationPair::SetID(const char * pszID) {
    /* XP2 assembly
    0x2d67680: jmp    2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    */
    throw "TODO: reconstruct 0x2d67680";
}
// XP2 pending 0x2d46600
const String::BasicU8 & GameCore::WorldBuilder::Mod::LocalizationPair::GetString() const {
    /* XP2 assembly
    0x2d46600: lea    rax,[rdi+0x8]
    0x2d46604: ret
    */
    throw "TODO: reconstruct 0x2d46600";
}
// XP2 pending 0x2d67690
bool GameCore::WorldBuilder::Mod::LocalizationPair::SetString(const char * pszString) {
    /* XP2 assembly
    0x2d67690: add    rdi,0x8
    0x2d67694: jmp    2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    */
    throw "TODO: reconstruct 0x2d67690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationPairs
// XP2 pending 0x2d68290
GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs() {
    /* XP2 assembly
    0x2d68290: mov    QWORD PTR [rdi],rdi
    0x2d68293: mov    QWORD PTR [rdi+0x8],rdi
    0x2d68297: mov    QWORD PTR [rdi+0x10],0x0
    0x2d6829f: ret
    */
    throw "TODO: reconstruct 0x2d68290";
}
// XP2 pending 0x2d68400
GameCore::WorldBuilder::Mod::LocalizationPairs::~LocalizationPairs() {
    /* XP2 assembly
    0x2d68400: jmp    1edee40 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::~__list_imp()@plt>
    */
    throw "TODO: reconstruct 0x2d68400";
}
// XP2 pending 0x2d68580
GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs &&) {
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
    throw "TODO: reconstruct 0x2d68580";
}
// XP2 pending 0x2d676a0
bool GameCore::WorldBuilder::Mod::LocalizationPairs::Add(const char * pszID, const char * pszString) {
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
    throw "TODO: reconstruct 0x2d676a0";
}
// XP2 pending 0x2d67840
bool GameCore::WorldBuilder::Mod::LocalizationPairs::Remove(const char * pszID) {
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
    throw "TODO: reconstruct 0x2d67840";
}
// XP2 pending 0x2d677c0
bool GameCore::WorldBuilder::Mod::LocalizationPairs::SetByIndex(int iIndex, const char * pszID, const char * pszString) {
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
    throw "TODO: reconstruct 0x2d677c0";
}
// XP2 pending 0x2d465e0
const GameCore::WorldBuilder::Mod::LocalizationPairs::List & GameCore::WorldBuilder::Mod::LocalizationPairs::GetList() const {
    /* XP2 assembly
    0x2d465e0: mov    rax,rdi
    0x2d465e3: ret
    */
    throw "TODO: reconstruct 0x2d465e0";
}
// XP2 pending 0x2d67870
void GameCore::WorldBuilder::Mod::LocalizationPairs::Clear() {
    /* XP2 assembly
    0x2d67870: jmp    1ecee30 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d67870";
}
// XP2 pending 0x2d67880
const char * GameCore::WorldBuilder::Mod::LocalizationPairs::Find(const char * pszID) const {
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
    throw "TODO: reconstruct 0x2d67880";
}
// XP2 pending 0x2d67750
std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator GameCore::WorldBuilder::Mod::LocalizationPairs::Find(const char * pszID) {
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
    throw "TODO: reconstruct 0x2d67750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationStringTable
// XP2 pending 0x2d683a0
GameCore::WorldBuilder::Mod::LocalizationStringTable::~LocalizationStringTable() {
    /* XP2 assembly
    0x2d683a0: add    rdi,0x8
    0x2d683a4: jmp    1e53500 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::~__list_imp()@plt>
    */
    throw "TODO: reconstruct 0x2d683a0";
}
// XP2 pending 0x2d67980
GameCore::WorldBuilder::Mod::LocalizationStringTable::LocalizationStringTable() {
    /* XP2 assembly
    0x2d67980: push   rbx
    0x2d67981: mov    rbx,rdi
    0x2d67984: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d67989: lea    rax,[rbx+0x8]
    0x2d6798d: mov    QWORD PTR [rbx+0x8],rax
    0x2d67991: mov    QWORD PTR [rbx+0x10],rax
    0x2d67995: mov    QWORD PTR [rbx+0x18],0x0
    0x2d6799d: pop    rbx
    0x2d6799e: ret
    */
    throw "TODO: reconstruct 0x2d67980";
}
// XP2 pending 0x2d679a0
bool GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(const char * pszLocale, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d679a0: push   r15
    0x2d679a2: push   r14
    0x2d679a4: push   r13
    0x2d679a6: push   r12
    0x2d679a8: push   rbx
    0x2d679a9: sub    rsp,0x20
    0x2d679ad: mov    r14,rcx
    0x2d679b0: mov    r15,rdx
    0x2d679b3: mov    r13,rsi
    0x2d679b6: mov    rbx,rdi
    0x2d679b9: call   1e3fee0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*)@plt>
    0x2d679be: lea    r12,[rbx+0x8]
    0x2d679c2: cmp    rax,r12
    0x2d679c5: je     2d679ee
    0x2d679c7: add    rax,0x10
    0x2d679cb: mov    rdi,rax
    0x2d679ce: mov    rsi,r15
    0x2d679d1: mov    rdx,r14
    0x2d679d4: call   1e91790 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Add(char const*, char const*)@plt>
    0x2d679d9: test   al,al
    0x2d679db: je     2d67a4c
    0x2d679dd: mov    esi,0x1
    0x2d679e2: mov    rdi,rbx
    0x2d679e5: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d679ea: mov    cl,0x1
    0x2d679ec: jmp    2d67a4e
    0x2d679ee: test   r13,r13
    0x2d679f1: je     2d67a4c
    0x2d679f3: cmp    BYTE PTR [r13+0x0],0x0
    0x2d679f8: je     2d67a4c
    0x2d679fa: mov    esi,0x1
    0x2d679ff: mov    rdi,rbx
    0x2d67a02: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67a07: mov    rbx,rsp
    0x2d67a0a: mov    rdi,rbx
    0x2d67a0d: call   1e4ab90 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::LocalizationLanguageTable()@plt>
    0x2d67a12: mov    rdi,r12
    0x2d67a15: mov    rsi,rbx
    0x2d67a18: call   1e6b9f0 <std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::push_back(GameCore::WorldBuilder::Mod::LocalizationLanguageTable&&)@plt>
    0x2d67a1d: mov    rdi,rsp
    0x2d67a20: call   1e26b50 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::~LocalizationLanguageTable()@plt>
    0x2d67a25: mov    rdi,QWORD PTR [r12]
    0x2d67a29: add    rdi,0x10
    0x2d67a2d: mov    rsi,r13
    0x2d67a30: call   1e35910 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetLocale(char const*)@plt>
    0x2d67a35: mov    rdi,QWORD PTR [r12]
    0x2d67a39: add    rdi,0x10
    0x2d67a3d: mov    rsi,r15
    0x2d67a40: mov    rdx,r14
    0x2d67a43: call   1e91790 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Add(char const*, char const*)@plt>
    0x2d67a48: mov    ecx,eax
    0x2d67a4a: jmp    2d67a4e
    0x2d67a4c: xor    ecx,ecx
    0x2d67a4e: mov    eax,ecx
    0x2d67a50: add    rsp,0x20
    0x2d67a54: pop    rbx
    0x2d67a55: pop    r12
    0x2d67a57: pop    r13
    0x2d67a59: pop    r14
    0x2d67a5b: pop    r15
    0x2d67a5d: ret
    0x2d67a5e: mov    rbx,rax
    0x2d67a61: mov    rdi,rsp
    0x2d67a64: call   1e26b50 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::~LocalizationLanguageTable()@plt>
    0x2d67a69: mov    rdi,rbx
    0x2d67a6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d679a0";
}
// XP2 pending 0x2d67b00
bool GameCore::WorldBuilder::Mod::LocalizationStringTable::Remove(const char * pszLocale, const char * pszID) {
    /* XP2 assembly
    0x2d67b00: push   r14
    0x2d67b02: push   rbx
    0x2d67b03: push   rax
    0x2d67b04: mov    r14,rdx
    0x2d67b07: mov    rbx,rdi
    0x2d67b0a: call   1e3fee0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*)@plt>
    0x2d67b0f: lea    rcx,[rbx+0x8]
    0x2d67b13: cmp    rax,rcx
    0x2d67b16: je     2d67b3c
    0x2d67b18: add    rax,0x10
    0x2d67b1c: mov    rdi,rax
    0x2d67b1f: mov    rsi,r14
    0x2d67b22: call   1f32350 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Remove(char const*)@plt>
    0x2d67b27: test   al,al
    0x2d67b29: je     2d67b3c
    0x2d67b2b: mov    esi,0x1
    0x2d67b30: mov    rdi,rbx
    0x2d67b33: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67b38: mov    al,0x1
    0x2d67b3a: jmp    2d67b3e
    0x2d67b3c: xor    eax,eax
    0x2d67b3e: add    rsp,0x8
    0x2d67b42: pop    rbx
    0x2d67b43: pop    r14
    0x2d67b45: ret
    */
    throw "TODO: reconstruct 0x2d67b00";
}
// XP2 pending 0x2d67b50
void GameCore::WorldBuilder::Mod::LocalizationStringTable::Clear() {
    /* XP2 assembly
    0x2d67b50: add    rdi,0x8
    0x2d67b54: jmp    1ee8280 <std::__1::__list_imp<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d67b50";
}
// XP2 pending 0x2d67b60
const char * GameCore::WorldBuilder::Mod::LocalizationStringTable::Find(const char * pszLocale, const char * pszID) const {
    /* XP2 assembly
    0x2d67b60: push   r14
    0x2d67b62: push   rbx
    0x2d67b63: push   rax
    0x2d67b64: mov    r14,rdx
    0x2d67b67: mov    rbx,rdi
    0x2d67b6a: call   1f50af0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*) const@plt>
    0x2d67b6f: add    rbx,0x8
    0x2d67b73: cmp    rax,rbx
    0x2d67b76: je     2d67b8e
    0x2d67b78: add    rax,0x10
    0x2d67b7c: mov    rdi,rax
    0x2d67b7f: mov    rsi,r14
    0x2d67b82: add    rsp,0x8
    0x2d67b86: pop    rbx
    0x2d67b87: pop    r14
    0x2d67b89: jmp    1e9d810 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::Find(char const*) const@plt>
    0x2d67b8e: xor    eax,eax
    0x2d67b90: add    rsp,0x8
    0x2d67b94: pop    rbx
    0x2d67b95: pop    r14
    0x2d67b97: ret
    */
    throw "TODO: reconstruct 0x2d67b60";
}
// XP2 pending 0x2d67ba0
std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(const char * pszLocale) const {
    /* XP2 assembly
    0x2d67ba0: push   r15
    0x2d67ba2: push   r14
    0x2d67ba4: push   r12
    0x2d67ba6: push   rbx
    0x2d67ba7: push   rax
    0x2d67ba8: mov    r15,rsi
    0x2d67bab: mov    r14,rdi
    0x2d67bae: test   r15,r15
    0x2d67bb1: je     2d67bfb
    0x2d67bb3: cmp    BYTE PTR [r15],0x0
    0x2d67bb7: je     2d67bfb
    0x2d67bb9: lea    r12,[r14+0x8]
    0x2d67bbd: mov    rbx,QWORD PTR [r14+0x10]
    0x2d67bc1: cmp    r12,rbx
    0x2d67bc4: jne    2d67bd9
    0x2d67bc6: jmp    2d67bfb
    0x2d67bc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d67bd0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d67bd4: cmp    r12,rbx
    0x2d67bd7: je     2d67bfb
    0x2d67bd9: lea    rdi,[rbx+0x10]
    0x2d67bdd: call   1e71ad0 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const@plt>
    0x2d67be2: mov    rdi,rax
    0x2d67be5: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d67bea: mov    rdi,rax
    0x2d67bed: mov    rsi,r15
    0x2d67bf0: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d67bf5: test   eax,eax
    0x2d67bf7: jne    2d67bd0
    0x2d67bf9: jmp    2d67c02
    0x2d67bfb: add    r14,0x8
    0x2d67bff: mov    rbx,r14
    0x2d67c02: mov    rax,rbx
    0x2d67c05: add    rsp,0x8
    0x2d67c09: pop    rbx
    0x2d67c0a: pop    r12
    0x2d67c0c: pop    r14
    0x2d67c0e: pop    r15
    0x2d67c10: ret
    */
    throw "TODO: reconstruct 0x2d67ba0";
}
// XP2 pending 0x2d67c20
bool GameCore::WorldBuilder::Mod::LocalizationStringTable::SetByIndex(int iIndex, const char * pszLocale, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d67c20: push   rbp
    0x2d67c21: push   r15
    0x2d67c23: push   r14
    0x2d67c25: push   rbx
    0x2d67c26: push   rax
    0x2d67c27: mov    r14,r8
    0x2d67c2a: mov    r15,rcx
    0x2d67c2d: mov    ebp,esi
    0x2d67c2f: mov    rbx,rdi
    0x2d67c32: mov    rsi,rdx
    0x2d67c35: call   1e3fee0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*)@plt>
    0x2d67c3a: add    rbx,0x8
    0x2d67c3e: cmp    rax,rbx
    0x2d67c41: je     2d67c61
    0x2d67c43: add    rax,0x10
    0x2d67c47: mov    rdi,rax
    0x2d67c4a: mov    esi,ebp
    0x2d67c4c: mov    rdx,r15
    0x2d67c4f: mov    rcx,r14
    0x2d67c52: add    rsp,0x8
    0x2d67c56: pop    rbx
    0x2d67c57: pop    r14
    0x2d67c59: pop    r15
    0x2d67c5b: pop    rbp
    0x2d67c5c: jmp    1ec5d10 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::SetByIndex(int, char const*, char const*)@plt>
    0x2d67c61: xor    eax,eax
    0x2d67c63: add    rsp,0x8
    0x2d67c67: pop    rbx
    0x2d67c68: pop    r14
    0x2d67c6a: pop    r15
    0x2d67c6c: pop    rbp
    0x2d67c6d: ret
    */
    throw "TODO: reconstruct 0x2d67c20";
}
// XP2 pending 0x2d465b0
const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & GameCore::WorldBuilder::Mod::LocalizationStringTable::GetLanguages() const {
    /* XP2 assembly
    0x2d465b0: lea    rax,[rdi+0x8]
    0x2d465b4: ret
    */
    throw "TODO: reconstruct 0x2d465b0";
}
// XP2 pending 0x2d67a80
std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(const char * pszLocale) {
    /* XP2 assembly
    0x2d67a80: push   r15
    0x2d67a82: push   r14
    0x2d67a84: push   r12
    0x2d67a86: push   rbx
    0x2d67a87: push   rax
    0x2d67a88: mov    r15,rsi
    0x2d67a8b: mov    r14,rdi
    0x2d67a8e: test   r15,r15
    0x2d67a91: je     2d67adb
    0x2d67a93: cmp    BYTE PTR [r15],0x0
    0x2d67a97: je     2d67adb
    0x2d67a99: lea    r12,[r14+0x8]
    0x2d67a9d: mov    rbx,QWORD PTR [r14+0x10]
    0x2d67aa1: cmp    r12,rbx
    0x2d67aa4: jne    2d67ab9
    0x2d67aa6: jmp    2d67adb
    0x2d67aa8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d67ab0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d67ab4: cmp    r12,rbx
    0x2d67ab7: je     2d67adb
    0x2d67ab9: lea    rdi,[rbx+0x10]
    0x2d67abd: call   1e71ad0 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const@plt>
    0x2d67ac2: mov    rdi,rax
    0x2d67ac5: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d67aca: mov    rdi,rax
    0x2d67acd: mov    rsi,r15
    0x2d67ad0: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d67ad5: test   eax,eax
    0x2d67ad7: jne    2d67ab0
    0x2d67ad9: jmp    2d67ae2
    0x2d67adb: add    r14,0x8
    0x2d67adf: mov    rbx,r14
    0x2d67ae2: mov    rax,rbx
    0x2d67ae5: add    rsp,0x8
    0x2d67ae9: pop    rbx
    0x2d67aea: pop    r12
    0x2d67aec: pop    r14
    0x2d67aee: pop    r15
    0x2d67af0: ret
    */
    throw "TODO: reconstruct 0x2d67a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::Manager
// XP2 pending 0x2d67ca0
GameCore::WorldBuilder::Mod::Manager::Manager() {
    /* XP2 assembly
    0x2d67ca0: push   r15
    0x2d67ca2: push   r14
    0x2d67ca4: push   rbx
    0x2d67ca5: mov    rbx,rdi
    0x2d67ca8: call   1f63720 <GameCore::WorldBuilder::Mod::MetaData::MetaData()@plt>
    0x2d67cad: lea    r14,[rbx+0x48]
    0x2d67cb1: mov    rdi,r14
    0x2d67cb4: call   1fa3d10 <GameCore::WorldBuilder::Mod::MapSettings::MapSettings()@plt>
    0x2d67cb9: lea    rdi,[rbx+0x68]
    0x2d67cbd: call   1e44130 <GameCore::WorldBuilder::Mod::WorldBuilderSettings::WorldBuilderSettings()@plt>
    0x2d67cc2: add    rbx,0x78
    0x2d67cc6: mov    rdi,rbx
    0x2d67cc9: pop    rbx
    0x2d67cca: pop    r14
    0x2d67ccc: pop    r15
    0x2d67cce: jmp    1ef00c0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::LocalizationStringTable()@plt>
    0x2d67cd3: mov    r15,rax
    0x2d67cd6: mov    rdi,r14
    0x2d67cd9: call   1e35e30 <GameCore::WorldBuilder::Mod::MapSettings::~MapSettings()@plt>
    0x2d67cde: jmp    2d67ce3
    0x2d67ce0: mov    r15,rax
    0x2d67ce3: mov    rdi,rbx
    0x2d67ce6: call   1e12a30 <GameCore::WorldBuilder::Mod::MetaData::~MetaData()@plt>
    0x2d67ceb: mov    rdi,r15
    0x2d67cee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d67ca0";
}
// XP2 pending 0x2d67d00
GameCore::WorldBuilder::Mod::Manager::~Manager() {
    /* XP2 assembly
    0x2d67d00: push   rbx
    0x2d67d01: mov    rbx,rdi
    0x2d67d04: lea    rdi,[rbx+0x78]
    0x2d67d08: call   1e15360 <GameCore::WorldBuilder::Mod::LocalizationStringTable::~LocalizationStringTable()@plt>
    0x2d67d0d: lea    rdi,[rbx+0x68]
    0x2d67d11: call   1dff9a0 <GameCore::WorldBuilder::Mod::WorldBuilderSettings::~WorldBuilderSettings()@plt>
    0x2d67d16: lea    rdi,[rbx+0x48]
    0x2d67d1a: call   1e35e30 <GameCore::WorldBuilder::Mod::MapSettings::~MapSettings()@plt>
    0x2d67d1f: mov    rdi,rbx
    0x2d67d22: pop    rbx
    0x2d67d23: jmp    1e12a30 <GameCore::WorldBuilder::Mod::MetaData::~MetaData()@plt>
    */
    throw "TODO: reconstruct 0x2d67d00";
}
// XP2 pending 0x2d67d30
void GameCore::WorldBuilder::Mod::Manager::Initialize() {
    /* XP2 assembly
    0x2d67d30: push   r15
    0x2d67d32: push   r14
    0x2d67d34: push   r12
    0x2d67d36: push   rbx
    0x2d67d37: sub    rsp,0x308
    0x2d67d3e: mov    r15,rdi
    0x2d67d41: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d67d46: mov    rdi,rax
    0x2d67d49: call   1e4b280 <GameCore::WorldBuilder::Manager::GetID() const@plt>
    0x2d67d4e: movups xmm0,XMMWORD PTR [rax]
    0x2d67d51: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d67d56: lea    rdi,[rsp+0x10]
    0x2d67d5b: call   1f0b8a0 <Platform::IsEmptyGUID(Types::guid_t const&)@plt>
    0x2d67d60: test   al,al
    0x2d67d62: je     2d67d6e
    0x2d67d64: lea    rdi,[rsp+0x10]
    0x2d67d69: call   1e07600 <Platform::CreateGUID(Types::guid_t&)@plt>
    0x2d67d6e: lea    rsi,[rsp+0x10]
    0x2d67d73: mov    rdi,r15
    0x2d67d76: call   1e189e0 <GameCore::WorldBuilder::Mod::MetaData::SetID(Types::guid_t const&)@plt>
    0x2d67d7b: mov    esi,0x1
    0x2d67d80: mov    rdi,r15
    0x2d67d83: call   1e14e00 <GameCore::WorldBuilder::Mod::MetaData::SetVersion(unsigned int)@plt>
    0x2d67d88: lea    r14,[r15+0x48]
    0x2d67d8c: lea    rsi,[rip+0x1ad4b9]        # 2f1524c <typeinfo name for GameCore::Cache::PlayerImprovements::EventStream::Manager+0xac>
    0x2d67d93: mov    rdi,r14
    0x2d67d96: call   1f017c0 <GameCore::WorldBuilder::Mod::MapSettings::SetID(char const*)@plt>
    0x2d67d9b: xor    esi,esi
    0x2d67d9d: mov    rdi,r14
    0x2d67da0: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67da5: lea    rdi,[r15+0x68]
    0x2d67da9: lea    rsi,[rip+0x2237e2]        # 2f8b592 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x42>
    0x2d67db0: call   1f32410 <GameCore::WorldBuilder::Mod::WorldBuilderSettings::SetID(char const*)@plt>
    0x2d67db5: lea    rbx,[rsp+0xa8]
    0x2d67dbd: mov    rdi,rbx
    0x2d67dc0: call   1f4eed0 <String::Buffer<64u, (String::Encoding)0>::Buffer()@plt>
    0x2d67dc5: lea    rdi,[rsp+0x8]
    0x2d67dca: mov    rsi,rbx
    0x2d67dcd: call   1e726f0 <String::Buffer<64u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d67dd2: lea    rdi,[rsp+0x8]
    0x2d67dd7: call   1f252f0 <String::Buffer<64u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d67ddc: mov    rbx,rax
    0x2d67ddf: lea    rdi,[rsp+0xa8]
    0x2d67de7: call   1ec2ee0 <String::Buffer<64u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d67dec: lea    rdx,[rsp+0x10]
    0x2d67df1: xor    ecx,ecx
    0x2d67df3: mov    rdi,rbx
    0x2d67df6: mov    esi,eax
    0x2d67df8: call   1f0b080 <Platform::GUIDToString(char*, unsigned int, Types::guid_t const&, bool)@plt>
    0x2d67dfd: lea    rdi,[rsp+0x8]
    0x2d67e02: call   1f09f30 <String::Buffer<64u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d67e07: lea    rdi,[rsp+0xf8]
    0x2d67e0f: call   1f31aa0 <String::Buffer<512u, (String::Encoding)0>::Buffer()@plt>
    0x2d67e14: lea    rdi,[rsp+0xa8]
    0x2d67e1c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67e21: mov    rcx,rax
    0x2d67e24: lea    rsi,[rip+0x223774]        # 2f8b59f <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x4f>
    0x2d67e2b: lea    rdi,[rsp+0xf8]
    0x2d67e33: xor    eax,eax
    0x2d67e35: mov    rdx,rcx
    0x2d67e38: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d67e3d: lea    rdi,[rsp+0xf8]
    0x2d67e45: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67e4a: mov    rdi,r15
    0x2d67e4d: mov    rsi,rax
    0x2d67e50: call   1e2b390 <GameCore::WorldBuilder::Mod::MetaData::SetTitle(char const*)@plt>
    0x2d67e55: lea    rsi,[rip+0x223754]        # 2f8b5b0 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x60>
    0x2d67e5c: lea    rdi,[rsp+0x28]
    0x2d67e61: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d67e66: lea    rdi,[rsp+0x28]
    0x2d67e6b: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d67e70: test   al,al
    0x2d67e72: jne    2d67eb0
    0x2d67e74: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d67e79: mov    rdi,rax
    0x2d67e7c: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d67e81: mov    r12,rax
    0x2d67e84: lea    rdi,[rsp+0xf8]
    0x2d67e8c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67e91: mov    rbx,rax
    0x2d67e94: lea    rdi,[rsp+0x28]
    0x2d67e99: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d67e9e: lea    rdi,[r15+0x78]
    0x2d67ea2: mov    rsi,r12
    0x2d67ea5: mov    rdx,rbx
    0x2d67ea8: mov    rcx,rax
    0x2d67eab: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d67eb0: lea    rdi,[rsp+0x28]
    0x2d67eb5: call   1e2f960 <Localization::String::~String()@plt>
    0x2d67eba: lea    rdi,[rsp+0xa8]
    0x2d67ec2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67ec7: mov    rcx,rax
    0x2d67eca: lea    rsi,[rip+0x223702]        # 2f8b5d3 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x83>
    0x2d67ed1: lea    rdi,[rsp+0xf8]
    0x2d67ed9: xor    eax,eax
    0x2d67edb: mov    rdx,rcx
    0x2d67ede: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d67ee3: lea    rdi,[rsp+0xf8]
    0x2d67eeb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67ef0: mov    rdi,r15
    0x2d67ef3: mov    rsi,rax
    0x2d67ef6: call   1f81170 <GameCore::WorldBuilder::Mod::MetaData::SetDescription(char const*)@plt>
    0x2d67efb: lea    rsi,[rip+0x2236e8]        # 2f8b5ea <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x9a>
    0x2d67f02: lea    rdi,[rsp+0x28]
    0x2d67f07: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d67f0c: lea    rdi,[rsp+0x28]
    0x2d67f11: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d67f16: test   al,al
    0x2d67f18: jne    2d67f56
    0x2d67f1a: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d67f1f: mov    rdi,rax
    0x2d67f22: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d67f27: mov    r12,rax
    0x2d67f2a: lea    rdi,[rsp+0xf8]
    0x2d67f32: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67f37: mov    rbx,rax
    0x2d67f3a: lea    rdi,[rsp+0x28]
    0x2d67f3f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d67f44: lea    rdi,[r15+0x78]
    0x2d67f48: mov    rsi,r12
    0x2d67f4b: mov    rdx,rbx
    0x2d67f4e: mov    rcx,rax
    0x2d67f51: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d67f56: lea    rdi,[rsp+0x28]
    0x2d67f5b: call   1e2f960 <Localization::String::~String()@plt>
    0x2d67f60: lea    rdi,[rsp+0xa8]
    0x2d67f68: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67f6d: mov    rcx,rax
    0x2d67f70: lea    rsi,[rip+0x22369c]        # 2f8b613 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0xc3>
    0x2d67f77: lea    rdi,[rsp+0xf8]
    0x2d67f7f: xor    eax,eax
    0x2d67f81: mov    rdx,rcx
    0x2d67f84: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d67f89: lea    rdi,[rsp+0xf8]
    0x2d67f91: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67f96: mov    rdi,r14
    0x2d67f99: mov    rsi,rax
    0x2d67f9c: call   1f976c0 <GameCore::WorldBuilder::Mod::MapSettings::SetName(char const*)@plt>
    0x2d67fa1: lea    rsi,[rip+0x22367b]        # 2f8b623 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0xd3>
    0x2d67fa8: lea    rdi,[rsp+0x28]
    0x2d67fad: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d67fb2: lea    rdi,[rsp+0x28]
    0x2d67fb7: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d67fbc: test   al,al
    0x2d67fbe: jne    2d67ffc
    0x2d67fc0: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d67fc5: mov    rdi,rax
    0x2d67fc8: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d67fcd: mov    r12,rax
    0x2d67fd0: lea    rdi,[rsp+0xf8]
    0x2d67fd8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67fdd: mov    rbx,rax
    0x2d67fe0: lea    rdi,[rsp+0x28]
    0x2d67fe5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d67fea: lea    rdi,[r15+0x78]
    0x2d67fee: mov    rsi,r12
    0x2d67ff1: mov    rdx,rbx
    0x2d67ff4: mov    rcx,rax
    0x2d67ff7: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d67ffc: lea    rdi,[rsp+0x28]
    0x2d68001: call   1e2f960 <Localization::String::~String()@plt>
    0x2d68006: lea    rdi,[rsp+0xa8]
    0x2d6800e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d68013: mov    rcx,rax
    0x2d68016: lea    rsi,[rip+0x223628]        # 2f8b645 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0xf5>
    0x2d6801d: lea    rdi,[rsp+0xf8]
    0x2d68025: xor    eax,eax
    0x2d68027: mov    rdx,rcx
    0x2d6802a: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d6802f: lea    rdi,[rsp+0xf8]
    0x2d68037: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d6803c: mov    rdi,r14
    0x2d6803f: mov    rsi,rax
    0x2d68042: call   1e87f70 <GameCore::WorldBuilder::Mod::MapSettings::SetDescription(char const*)@plt>
    0x2d68047: lea    rsi,[rip+0x22360e]        # 2f8b65c <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x10c>
    0x2d6804e: lea    rdi,[rsp+0x28]
    0x2d68053: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d68058: lea    rdi,[rsp+0x28]
    0x2d6805d: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d68062: test   al,al
    0x2d68064: jne    2d680a5
    0x2d68066: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d6806b: mov    rdi,rax
    0x2d6806e: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d68073: mov    r14,rax
    0x2d68076: lea    rdi,[rsp+0xf8]
    0x2d6807e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d68083: mov    rbx,rax
    0x2d68086: lea    rdi,[rsp+0x28]
    0x2d6808b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d68090: add    r15,0x78
    0x2d68094: mov    rdi,r15
    0x2d68097: mov    rsi,r14
    0x2d6809a: mov    rdx,rbx
    0x2d6809d: mov    rcx,rax
    0x2d680a0: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d680a5: lea    rdi,[rsp+0x28]
    0x2d680aa: call   1e2f960 <Localization::String::~String()@plt>
    0x2d680af: lea    rdi,[rsp+0xf8]
    0x2d680b7: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d680bc: lea    rdi,[rsp+0xa8]
    0x2d680c4: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d680c9: add    rsp,0x308
    0x2d680d0: pop    rbx
    0x2d680d1: pop    r12
    0x2d680d3: pop    r14
    0x2d680d5: pop    r15
    0x2d680d7: ret
    0x2d680d8: jmp    2d6810e
    0x2d680da: jmp    2d6810e
    0x2d680dc: jmp    2d6810e
    0x2d680de: jmp    2d6810e
    0x2d680e0: mov    rbx,rax
    0x2d680e3: jmp    2d6811e
    0x2d680e5: mov    rbx,rax
    0x2d680e8: lea    rdi,[rsp+0x8]
    0x2d680ed: call   1f09f30 <String::Buffer<64u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d680f2: jmp    2d6811e
    0x2d680f4: mov    rbx,rax
    0x2d680f7: jmp    2d6811e
    0x2d680f9: jmp    2d680ff
    0x2d680fb: jmp    2d680ff
    0x2d680fd: jmp    2d680ff
    0x2d680ff: mov    rbx,rax
    0x2d68102: lea    rdi,[rsp+0x28]
    0x2d68107: call   1e2f960 <Localization::String::~String()@plt>
    0x2d6810c: jmp    2d68111
    0x2d6810e: mov    rbx,rax
    0x2d68111: lea    rdi,[rsp+0xf8]
    0x2d68119: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d6811e: lea    rdi,[rsp+0xa8]
    0x2d68126: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d6812b: mov    rdi,rbx
    0x2d6812e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d67d30";
}
// XP2 pending 0x2d68140
void GameCore::WorldBuilder::Mod::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d68140: ret
    */
    throw "TODO: reconstruct 0x2d68140";
}
// XP2 pending 0x2d69ff0
const GameCore::WorldBuilder::Mod::MetaData & GameCore::WorldBuilder::Mod::Manager::GetMetaData() const {
    /* XP2 assembly
    0x2d69ff0: mov    rax,rdi
    0x2d69ff3: ret
    */
    throw "TODO: reconstruct 0x2d69ff0";
}
// XP2 pending 0x2d68150
GameCore::WorldBuilder::Mod::MetaData & GameCore::WorldBuilder::Mod::Manager::EditMetaData() {
    /* XP2 assembly
    0x2d68150: mov    rax,rdi
    0x2d68153: ret
    */
    throw "TODO: reconstruct 0x2d68150";
}
// XP2 pending 0x2d6a000
const GameCore::WorldBuilder::Mod::MapSettings & GameCore::WorldBuilder::Mod::Manager::GetMapSettings() const {
    /* XP2 assembly
    0x2d6a000: lea    rax,[rdi+0x48]
    0x2d6a004: ret
    */
    throw "TODO: reconstruct 0x2d6a000";
}
// XP2 pending 0x2d68160
GameCore::WorldBuilder::Mod::MapSettings & GameCore::WorldBuilder::Mod::Manager::EditMapSettings() {
    /* XP2 assembly
    0x2d68160: lea    rax,[rdi+0x48]
    0x2d68164: ret
    */
    throw "TODO: reconstruct 0x2d68160";
}
// XP2 pending 0x2d6a010
const GameCore::WorldBuilder::Mod::WorldBuilderSettings & GameCore::WorldBuilder::Mod::Manager::GetWorldBuilderSettings() const {
    /* XP2 assembly
    0x2d6a010: lea    rax,[rdi+0x68]
    0x2d6a014: ret
    */
    throw "TODO: reconstruct 0x2d6a010";
}
// XP2 pending 0x2d68170
GameCore::WorldBuilder::Mod::WorldBuilderSettings & GameCore::WorldBuilder::Mod::Manager::EditWorldBuilderSettings() {
    /* XP2 assembly
    0x2d68170: lea    rax,[rdi+0x68]
    0x2d68174: ret
    */
    throw "TODO: reconstruct 0x2d68170";
}
// XP2 pending 0x2d465a0
const GameCore::WorldBuilder::Mod::LocalizationStringTable & GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const {
    /* XP2 assembly
    0x2d465a0: lea    rax,[rdi+0x78]
    0x2d465a4: ret
    */
    throw "TODO: reconstruct 0x2d465a0";
}
// XP2 pending 0x2d68180
GameCore::WorldBuilder::Mod::LocalizationStringTable & GameCore::WorldBuilder::Mod::Manager::EditLocalizationStrings() {
    /* XP2 assembly
    0x2d68180: lea    rax,[rdi+0x78]
    0x2d68184: ret
    */
    throw "TODO: reconstruct 0x2d68180";
}
// XP2 pending 0x2d68190
GameCore::WorldBuilder::Mod::Manager & GameCore::WorldBuilder::Mod::Manager::GetInstance() {
    /* XP2 assembly
    0x2d68190: push   rax
    0x2d68191: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d68196: mov    rdi,rax
    0x2d68199: call   1f545e0 <GameCore::WorldBuilder::Manager::GetModManager()@plt>
    0x2d6819e: pop    rcx
    0x2d6819f: ret
    */
    throw "TODO: reconstruct 0x2d68190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::MapSettings
// XP2 pending 0x2d68330
GameCore::WorldBuilder::Mod::MapSettings::~MapSettings() {
    /* XP2 assembly
    0x2d68330: push   rbx
    0x2d68331: mov    rbx,rdi
    0x2d68334: lea    rdi,[rbx+0x18]
    0x2d68338: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6833d: lea    rdi,[rbx+0x10]
    0x2d68341: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68346: add    rbx,0x8
    0x2d6834a: mov    rdi,rbx
    0x2d6834d: pop    rbx
    0x2d6834e: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d68330";
}
// XP2 pending 0x2d67590
GameCore::WorldBuilder::Mod::MapSettings::MapSettings() {
    /* XP2 assembly
    0x2d67590: push   r15
    0x2d67592: push   r14
    0x2d67594: push   rbx
    0x2d67595: mov    rbx,rdi
    0x2d67598: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d6759d: lea    r14,[rbx+0x8]
    0x2d675a1: mov    rdi,r14
    0x2d675a4: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d675a9: lea    r15,[rbx+0x10]
    0x2d675ad: mov    rdi,r15
    0x2d675b0: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d675b5: add    rbx,0x18
    0x2d675b9: mov    rdi,rbx
    0x2d675bc: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d675c1: pop    rbx
    0x2d675c2: pop    r14
    0x2d675c4: pop    r15
    0x2d675c6: ret
    0x2d675c7: mov    rbx,rax
    0x2d675ca: mov    rdi,r15
    0x2d675cd: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d675d2: jmp    2d675d7
    0x2d675d4: mov    rbx,rax
    0x2d675d7: mov    rdi,r14
    0x2d675da: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d675df: mov    rdi,rbx
    0x2d675e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d67590";
}
// XP2 pending 0x2d69b60
const String::BasicU8 & GameCore::WorldBuilder::Mod::MapSettings::GetID() const {
    /* XP2 assembly
    0x2d69b60: lea    rax,[rdi+0x8]
    0x2d69b64: ret
    */
    throw "TODO: reconstruct 0x2d69b60";
}
// XP2 pending 0x2d675f0
void GameCore::WorldBuilder::Mod::MapSettings::SetID(const char * pszID) {
    /* XP2 assembly
    0x2d675f0: mov    rax,rsi
    0x2d675f3: lea    rsi,[rdi+0x8]
    0x2d675f7: mov    rdx,rax
    0x2d675fa: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d675f0";
}
// XP2 pending 0x2d69b40
const String::BasicU8 & GameCore::WorldBuilder::Mod::MapSettings::GetName() const {
    /* XP2 assembly
    0x2d69b40: lea    rax,[rdi+0x10]
    0x2d69b44: ret
    */
    throw "TODO: reconstruct 0x2d69b40";
}
// XP2 pending 0x2d67600
void GameCore::WorldBuilder::Mod::MapSettings::SetName(const char * pszName) {
    /* XP2 assembly
    0x2d67600: mov    rax,rsi
    0x2d67603: lea    rsi,[rdi+0x10]
    0x2d67607: mov    rdx,rax
    0x2d6760a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67600";
}
// XP2 pending 0x2d69b50
const String::BasicU8 & GameCore::WorldBuilder::Mod::MapSettings::GetDescription() const {
    /* XP2 assembly
    0x2d69b50: lea    rax,[rdi+0x18]
    0x2d69b54: ret
    */
    throw "TODO: reconstruct 0x2d69b50";
}
// XP2 pending 0x2d67610
void GameCore::WorldBuilder::Mod::MapSettings::SetDescription(const char * pszDescription) {
    /* XP2 assembly
    0x2d67610: mov    rax,rsi
    0x2d67613: lea    rsi,[rdi+0x18]
    0x2d67617: mov    rdx,rax
    0x2d6761a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67610";
}
// XP2 pending 0x2d67620
void GameCore::WorldBuilder::Mod::MapSettings::Clear() {
    /* XP2 assembly
    0x2d67620: push   rbx
    0x2d67621: mov    rbx,rdi
    0x2d67624: lea    rdi,[rbx+0x8]
    0x2d67628: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d6762d: lea    rdi,[rbx+0x10]
    0x2d67631: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d67636: add    rbx,0x18
    0x2d6763a: mov    rdi,rbx
    0x2d6763d: pop    rbx
    0x2d6763e: jmp    1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2d67620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::MetaData
// XP2 pending 0x2d68360
GameCore::WorldBuilder::Mod::MetaData::~MetaData() {
    /* XP2 assembly
    0x2d68360: push   rbx
    0x2d68361: mov    rbx,rdi
    0x2d68364: lea    rdi,[rbx+0x40]
    0x2d68368: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6836d: lea    rdi,[rbx+0x38]
    0x2d68371: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68376: lea    rdi,[rbx+0x30]
    0x2d6837a: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6837f: lea    rdi,[rbx+0x28]
    0x2d68383: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68388: lea    rdi,[rbx+0x20]
    0x2d6838c: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68391: add    rbx,0x18
    0x2d68395: mov    rdi,rbx
    0x2d68398: pop    rbx
    0x2d68399: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d68360";
}
// XP2 pending 0x2d67390
GameCore::WorldBuilder::Mod::MetaData::MetaData() {
    /* XP2 assembly
    0x2d67390: push   rbp
    0x2d67391: push   r15
    0x2d67393: push   r14
    0x2d67395: push   r13
    0x2d67397: push   r12
    0x2d67399: push   rbx
    0x2d6739a: push   rax
    0x2d6739b: mov    rbx,rdi
    0x2d6739e: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d673a3: mov    DWORD PTR [rbx+0x14],0x1
    0x2d673aa: lea    rdi,[rbx+0x18]
    0x2d673ae: mov    QWORD PTR [rsp],rdi
    0x2d673b2: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673b7: lea    r15,[rbx+0x20]
    0x2d673bb: mov    rdi,r15
    0x2d673be: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673c3: lea    r12,[rbx+0x28]
    0x2d673c7: mov    rdi,r12
    0x2d673ca: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673cf: lea    rbp,[rbx+0x30]
    0x2d673d3: mov    rdi,rbp
    0x2d673d6: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673db: lea    r13,[rbx+0x38]
    0x2d673df: mov    rdi,r13
    0x2d673e2: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673e7: lea    r14,[rbx+0x40]
    0x2d673eb: mov    rdi,r14
    0x2d673ee: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673f3: mov    rdi,rbx
    0x2d673f6: call   1f38810 <GameCore::WorldBuilder::Mod::MetaData::Clear()@plt>
    0x2d673fb: add    rsp,0x8
    0x2d673ff: pop    rbx
    0x2d67400: pop    r12
    0x2d67402: pop    r13
    0x2d67404: pop    r14
    0x2d67406: pop    r15
    0x2d67408: pop    rbp
    0x2d67409: ret
    0x2d6740a: mov    rbx,rax
    0x2d6740d: mov    rdi,r14
    0x2d67410: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67415: jmp    2d6741a
    0x2d67417: mov    rbx,rax
    0x2d6741a: mov    rdi,r13
    0x2d6741d: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67422: jmp    2d67427
    0x2d67424: mov    rbx,rax
    0x2d67427: mov    rdi,rbp
    0x2d6742a: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6742f: jmp    2d67434
    0x2d67431: mov    rbx,rax
    0x2d67434: mov    rdi,r12
    0x2d67437: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6743c: jmp    2d67441
    0x2d6743e: mov    rbx,rax
    0x2d67441: mov    rdi,r15
    0x2d67444: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67449: mov    rdi,QWORD PTR [rsp]
    0x2d6744d: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67452: mov    rdi,rbx
    0x2d67455: call   1f76d40 <_Unwind_Resume@plt>
    0x2d6745a: mov    rbx,rax
    0x2d6745d: jmp    2d67449
    */
    throw "TODO: reconstruct 0x2d67390";
}
// XP2 pending 0x2d69ab0
Types::GUID GameCore::WorldBuilder::Mod::MetaData::GetID() const {
    /* XP2 assembly
    0x2d69ab0: mov    rax,QWORD PTR [rdi+0x4]
    0x2d69ab4: mov    rdx,QWORD PTR [rdi+0xc]
    0x2d69ab8: ret
    */
    throw "TODO: reconstruct 0x2d69ab0";
}
// XP2 pending 0x2d674c0
void GameCore::WorldBuilder::Mod::MetaData::SetID(const Types::GUID & kGUID) {
    /* XP2 assembly
    0x2d674c0: push   r14
    0x2d674c2: push   rbx
    0x2d674c3: push   rax
    0x2d674c4: mov    r14,rsi
    0x2d674c7: mov    rbx,rdi
    0x2d674ca: mov    rdi,QWORD PTR [rbx+0x4]
    0x2d674ce: mov    rsi,QWORD PTR [rbx+0xc]
    0x2d674d2: mov    rdx,QWORD PTR [r14]
    0x2d674d5: mov    rcx,QWORD PTR [r14+0x8]
    0x2d674d9: call   1e2b610 <Types::operator!=(Types::guid_t, Types::guid_t)@plt>
    0x2d674de: test   al,al
    0x2d674e0: je     2d67501
    0x2d674e2: lea    rax,[rbx+0x4]
    0x2d674e6: movups xmm0,XMMWORD PTR [r14]
    0x2d674ea: movups XMMWORD PTR [rax],xmm0
    0x2d674ed: mov    esi,0x1
    0x2d674f2: mov    rdi,rbx
    0x2d674f5: add    rsp,0x8
    0x2d674f9: pop    rbx
    0x2d674fa: pop    r14
    0x2d674fc: jmp    1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67501: add    rsp,0x8
    0x2d67505: pop    rbx
    0x2d67506: pop    r14
    0x2d67508: ret
    */
    throw "TODO: reconstruct 0x2d674c0";
}
// XP2 pending 0x2d69ac0
uint GameCore::WorldBuilder::Mod::MetaData::GetVersion() const {
    /* XP2 assembly
    0x2d69ac0: mov    eax,DWORD PTR [rdi+0x14]
    0x2d69ac3: ret
    */
    throw "TODO: reconstruct 0x2d69ac0";
}
// XP2 pending 0x2d67510
void GameCore::WorldBuilder::Mod::MetaData::SetVersion(uint uiVersion) {
    /* XP2 assembly
    0x2d67510: cmp    DWORD PTR [rdi+0x14],esi
    0x2d67513: jne    2d67516
    0x2d67515: ret
    0x2d67516: mov    DWORD PTR [rdi+0x14],esi
    0x2d67519: mov    esi,0x1
    0x2d6751e: jmp    1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    */
    throw "TODO: reconstruct 0x2d67510";
}
// XP2 pending 0x2d69ae0
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetType() const {
    /* XP2 assembly
    0x2d69ae0: lea    rax,[rdi+0x18]
    0x2d69ae4: ret
    */
    throw "TODO: reconstruct 0x2d69ae0";
}
// XP2 pending 0x2d67530
void GameCore::WorldBuilder::Mod::MetaData::SetType(const char * pszType) {
    /* XP2 assembly
    0x2d67530: mov    rax,rsi
    0x2d67533: lea    rsi,[rdi+0x18]
    0x2d67537: mov    rdx,rax
    0x2d6753a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67530";
}
// XP2 pending 0x2d69ad0
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetTitle() const {
    /* XP2 assembly
    0x2d69ad0: lea    rax,[rdi+0x20]
    0x2d69ad4: ret
    */
    throw "TODO: reconstruct 0x2d69ad0";
}
// XP2 pending 0x2d67540
void GameCore::WorldBuilder::Mod::MetaData::SetTitle(const char * pszTitle) {
    /* XP2 assembly
    0x2d67540: mov    rax,rsi
    0x2d67543: lea    rsi,[rdi+0x20]
    0x2d67547: mov    rdx,rax
    0x2d6754a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67540";
}
// XP2 pending 0x2d69af0
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetTeaser() const {
    /* XP2 assembly
    0x2d69af0: lea    rax,[rdi+0x28]
    0x2d69af4: ret
    */
    throw "TODO: reconstruct 0x2d69af0";
}
// XP2 pending 0x2d67550
void GameCore::WorldBuilder::Mod::MetaData::SetTeaser(const char * pszTeaser) {
    /* XP2 assembly
    0x2d67550: mov    rax,rsi
    0x2d67553: lea    rsi,[rdi+0x28]
    0x2d67557: mov    rdx,rax
    0x2d6755a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67550";
}
// XP2 pending 0x2d69b00
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetDescription() const {
    /* XP2 assembly
    0x2d69b00: lea    rax,[rdi+0x30]
    0x2d69b04: ret
    */
    throw "TODO: reconstruct 0x2d69b00";
}
// XP2 pending 0x2d67560
void GameCore::WorldBuilder::Mod::MetaData::SetDescription(const char * pszDescription) {
    /* XP2 assembly
    0x2d67560: mov    rax,rsi
    0x2d67563: lea    rsi,[rdi+0x30]
    0x2d67567: mov    rdx,rax
    0x2d6756a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67560";
}
// XP2 pending 0x2d69b10
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetAuthors() const {
    /* XP2 assembly
    0x2d69b10: lea    rax,[rdi+0x38]
    0x2d69b14: ret
    */
    throw "TODO: reconstruct 0x2d69b10";
}
// XP2 pending 0x2d67570
void GameCore::WorldBuilder::Mod::MetaData::SetAuthors(const char * pszAuthors) {
    /* XP2 assembly
    0x2d67570: mov    rax,rsi
    0x2d67573: lea    rsi,[rdi+0x38]
    0x2d67577: mov    rdx,rax
    0x2d6757a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67570";
}
// XP2 pending 0x2d69b20
const String::BasicU8 & GameCore::WorldBuilder::Mod::MetaData::GetSpecialThanks() const {
    /* XP2 assembly
    0x2d69b20: lea    rax,[rdi+0x40]
    0x2d69b24: ret
    */
    throw "TODO: reconstruct 0x2d69b20";
}
// XP2 pending 0x2d67580
void GameCore::WorldBuilder::Mod::MetaData::SetSpecialThanks(const char * pszSpecialThanks) {
    /* XP2 assembly
    0x2d67580: mov    rax,rsi
    0x2d67583: lea    rsi,[rdi+0x40]
    0x2d67587: mov    rdx,rax
    0x2d6758a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67580";
}
// XP2 pending 0x2d67460
void GameCore::WorldBuilder::Mod::MetaData::Clear() {
    /* XP2 assembly
    0x2d67460: push   rbx
    0x2d67461: mov    rbx,rdi
    0x2d67464: mov    DWORD PTR [rbx+0x14],0x1
    0x2d6746b: lea    rdi,[rbx+0x4]
    0x2d6746f: call   1e43730 <Platform::ClearGUID(Types::guid_t&)@plt>
    0x2d67474: lea    rdi,[rbx+0x18]
    0x2d67478: lea    rsi,[rip+0x224103]        # 2f8b582 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x32>
    0x2d6747f: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d67484: lea    rdi,[rbx+0x20]
    0x2d67488: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d6748d: lea    rdi,[rbx+0x28]
    0x2d67491: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d67496: lea    rdi,[rbx+0x30]
    0x2d6749a: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d6749f: lea    rdi,[rbx+0x38]
    0x2d674a3: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d674a8: add    rbx,0x40
    0x2d674ac: mov    rdi,rbx
    0x2d674af: pop    rbx
    0x2d674b0: jmp    1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2d67460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::WorldBuilderSettings
// XP2 pending 0x2d68320
GameCore::WorldBuilder::Mod::WorldBuilderSettings::~WorldBuilderSettings() {
    /* XP2 assembly
    0x2d68320: add    rdi,0x8
    0x2d68324: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d68320";
}
// XP2 pending 0x2d67c70
GameCore::WorldBuilder::Mod::WorldBuilderSettings::WorldBuilderSettings() {
    /* XP2 assembly
    0x2d67c70: push   rbx
    0x2d67c71: mov    rbx,rdi
    0x2d67c74: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d67c79: add    rbx,0x8
    0x2d67c7d: mov    rdi,rbx
    0x2d67c80: pop    rbx
    0x2d67c81: jmp    1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d67c70";
}
// XP2 pending 0x2d69b30
const String::BasicU8 & GameCore::WorldBuilder::Mod::WorldBuilderSettings::GetID() const {
    /* XP2 assembly
    0x2d69b30: lea    rax,[rdi+0x8]
    0x2d69b34: ret
    */
    throw "TODO: reconstruct 0x2d69b30";
}
// XP2 pending 0x2d67c90
void GameCore::WorldBuilder::Mod::WorldBuilderSettings::SetID(const char * pszID) {
    /* XP2 assembly
    0x2d67c90: mov    rax,rsi
    0x2d67c93: lea    rsi,[rdi+0x8]
    0x2d67c97: mov    rdx,rax
    0x2d67c9a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d67c90";
}
#endif // XP2 scaffold


#if 0 // XP2 scaffold
// GameCore::Unit::GreatPerson
// XP2 pending 0x242a2c0
GameCore::Unit::GreatPerson::GreatPerson(const GameCore::Unit::GreatPerson &) {
    /* XP2 assembly
    0x242a2c0: push   r14
    0x242a2c2: push   rbx
    0x242a2c3: push   rax
    0x242a2c4: mov    rbx,rsi
    0x242a2c7: mov    r14,rdi
    0x242a2ca: call   1e63020 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x242a2cf: mov    eax,DWORD PTR [rbx+0x10]
    0x242a2d2: mov    DWORD PTR [r14+0x10],eax
    0x242a2d6: mov    rax,QWORD PTR [rbx+0x8]
    0x242a2da: mov    QWORD PTR [r14+0x8],rax
    0x242a2de: add    rsp,0x8
    0x242a2e2: pop    rbx
    0x242a2e3: pop    r14
    0x242a2e5: ret
    */
    throw "TODO: reconstruct 0x242a2c0";
}
// XP2 pending 0x242a300
GameCore::Unit::GreatPerson::~GreatPerson() {
    /* XP2 assembly
    0x242a300: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x242a300";
}
// XP2 pending 0x2c3bf40
GameCore::Unit::GreatPerson & GameCore::Unit::GreatPerson::operator=(GameCore::Unit::GreatPerson &&) {
    /* XP2 assembly
    0x2c3bf40: push   r14
    0x2c3bf42: push   rbx
    0x2c3bf43: push   rax
    0x2c3bf44: mov    r14,rsi
    0x2c3bf47: mov    rbx,rdi
    0x2c3bf4a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c3bf4f: mov    rax,QWORD PTR [r14+0x8]
    0x2c3bf53: mov    QWORD PTR [rbx+0x8],rax
    0x2c3bf57: mov    eax,DWORD PTR [r14+0x10]
    0x2c3bf5b: mov    DWORD PTR [rbx+0x10],eax
    0x2c3bf5e: mov    rax,rbx
    0x2c3bf61: add    rsp,0x8
    0x2c3bf65: pop    rbx
    0x2c3bf66: pop    r14
    0x2c3bf68: ret
    */
    throw "TODO: reconstruct 0x2c3bf40";
}
// XP2 pending 0x2c19550
GameCore::Unit::GreatPerson::GreatPerson() {
    /* XP2 assembly
    0x2c19550: push   rbx
    0x2c19551: mov    rbx,rdi
    0x2c19554: xor    esi,esi
    0x2c19556: call   1f65840 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::Unit::Instance*)@plt>
    0x2c1955b: mov    rdi,rbx
    0x2c1955e: pop    rbx
    0x2c1955f: jmp    1e8a060 <GameCore::Unit::GreatPerson::Reset()@plt>
    */
    throw "TODO: reconstruct 0x2c19550";
}
// XP2 pending 0x2c196f0
void GameCore::Unit::GreatPerson::GetPassiveNameText(String::Basic & sText) const {
    /* XP2 assembly
    0x2c196f0: push   r15
    0x2c196f2: push   r14
    0x2c196f4: push   rbx
    0x2c196f5: mov    rbx,rsi
    0x2c196f8: mov    r14,rdi
    0x2c196fb: lea    rsi,[rip+0x1e3650]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c19702: mov    rdi,rbx
    0x2c19705: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c1970a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c1970f: test   rax,rax
    0x2c19712: je     2c19736
    0x2c19714: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2c19719: mov    r15,rax
    0x2c1971c: mov    rdi,r14
    0x2c1971f: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2c19724: mov    rdi,r15
    0x2c19727: mov    esi,eax
    0x2c19729: mov    rdx,rbx
    0x2c1972c: pop    rbx
    0x2c1972d: pop    r14
    0x2c1972f: pop    r15
    0x2c19731: jmp    1f17910 <GameCore::Game::GreatPeople::GetPassiveNameText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2c19736: pop    rbx
    0x2c19737: pop    r14
    0x2c19739: pop    r15
    0x2c1973b: ret
    */
    throw "TODO: reconstruct 0x2c196f0";
}
// XP2 pending 0x2c19740
void GameCore::Unit::GreatPerson::GetPassiveEffectText(String::Basic & sText) const {
    /* XP2 assembly
    0x2c19740: push   r15
    0x2c19742: push   r14
    0x2c19744: push   rbx
    0x2c19745: mov    rbx,rsi
    0x2c19748: mov    r14,rdi
    0x2c1974b: lea    rsi,[rip+0x1e3600]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c19752: mov    rdi,rbx
    0x2c19755: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c1975a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c1975f: test   rax,rax
    0x2c19762: je     2c19786
    0x2c19764: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2c19769: mov    r15,rax
    0x2c1976c: mov    rdi,r14
    0x2c1976f: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2c19774: mov    rdi,r15
    0x2c19777: mov    esi,eax
    0x2c19779: mov    rdx,rbx
    0x2c1977c: pop    rbx
    0x2c1977d: pop    r14
    0x2c1977f: pop    r15
    0x2c19781: jmp    1f47c70 <GameCore::Game::GreatPeople::GetPassiveEffectText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2c19786: pop    rbx
    0x2c19787: pop    r14
    0x2c19789: pop    r15
    0x2c1978b: ret
    */
    throw "TODO: reconstruct 0x2c19740";
}
// XP2 pending 0x2c1abf0
void GameCore::Unit::GreatPerson::GetActivationPlots(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & plotIndices, int range) const {
    /* XP2 assembly
    0x2c1abf0: push   rbp
    0x2c1abf1: push   r15
    0x2c1abf3: push   r14
    0x2c1abf5: push   r12
    0x2c1abf7: push   rbx
    0x2c1abf8: sub    rsp,0x430
    0x2c1abff: mov    ebp,edx
    0x2c1ac01: mov    r14,rsi
    0x2c1ac04: mov    rbx,rdi
    0x2c1ac07: lea    r15,[rsp+0x8]
    0x2c1ac0c: mov    rdi,r15
    0x2c1ac0f: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x2c1ac14: mov    rdi,rbx
    0x2c1ac17: mov    rsi,r15
    0x2c1ac1a: mov    edx,ebp
    0x2c1ac1c: call   1f2c4b0 <GameCore::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x2c1ac21: mov    rdi,r14
    0x2c1ac24: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c1ac29: lea    rdi,[rsp+0x8]
    0x2c1ac2e: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x2c1ac33: test   eax,eax
    0x2c1ac35: jle    2c1ac7f
    0x2c1ac37: xor    ebx,ebx
    0x2c1ac39: lea    r15,[rsp+0x8]
    0x2c1ac3e: lea    r12,[rsp+0x4]
    0x2c1ac43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c1ac50: mov    rdi,r15
    0x2c1ac53: mov    rsi,rbx
    0x2c1ac56: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2c1ac5b: mov    eax,DWORD PTR [rax]
    0x2c1ac5d: mov    DWORD PTR [rsp+0x4],eax
    0x2c1ac61: mov    rdi,r14
    0x2c1ac64: mov    rsi,r12
    0x2c1ac67: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2c1ac6c: add    rbx,0x1
    0x2c1ac70: mov    rdi,r15
    0x2c1ac73: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x2c1ac78: cdqe
    0x2c1ac7a: cmp    rbx,rax
    0x2c1ac7d: jl     2c1ac50
    0x2c1ac7f: lea    rdi,[rsp+0x8]
    0x2c1ac84: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x2c1ac89: add    rsp,0x430
    0x2c1ac90: pop    rbx
    0x2c1ac91: pop    r12
    0x2c1ac93: pop    r14
    0x2c1ac95: pop    r15
    0x2c1ac97: pop    rbp
    0x2c1ac98: ret
    0x2c1ac99: jmp    2c1ac9b
    0x2c1ac9b: mov    rbx,rax
    0x2c1ac9e: lea    rdi,[rsp+0x8]
    0x2c1aca3: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x2c1aca8: mov    rdi,rbx
    0x2c1acab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c1abf0";
}
// XP2 pending 0x2c1acb0
void GameCore::Unit::GreatPerson::GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const {
    /* XP2 assembly
    0x2c1acb0: push   rbp
    0x2c1acb1: push   r15
    0x2c1acb3: push   r14
    0x2c1acb5: push   rbx
    0x2c1acb6: sub    rsp,0x68
    0x2c1acba: mov    r14d,edx
    0x2c1acbd: mov    r15,rsi
    0x2c1acc0: mov    rbp,rdi
    0x2c1acc3: mov    rdi,r15
    0x2c1acc6: call   1e27bb0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::clear()@plt>
    0x2c1accb: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2c1acd0: mov    rbx,rax
    0x2c1acd3: mov    rdi,rbp
    0x2c1acd6: call   1e25ba0 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator->() const@plt>
    0x2c1acdb: mov    rdi,rax
    0x2c1acde: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c1ace3: mov    edi,eax
    0x2c1ace5: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2c1acea: mov    QWORD PTR [rsp+0x18],rbp
    0x2c1acef: mov    QWORD PTR [rsp+0x20],rax
    0x2c1acf4: mov    QWORD PTR [rsp+0x28],r15
    0x2c1acf9: cmp    r14d,0xffffffff
    0x2c1acfd: je     2c1ad4f
    0x2c1acff: mov    rdi,rbp
    0x2c1ad02: call   1e25ba0 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator->() const@plt>
    0x2c1ad07: mov    rdi,rax
    0x2c1ad0a: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2c1ad0f: mov    rbp,rax
    0x2c1ad12: mov    rax,QWORD PTR [rsp+0x28]
    0x2c1ad17: mov    QWORD PTR [rsp+0x10],rax
    0x2c1ad1c: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c1ad21: movups XMMWORD PTR [rsp],xmm0
    0x2c1ad25: lea    r15,[rsp+0x30]
    0x2c1ad2a: mov    rdi,r15
    0x2c1ad2d: call   2c1ae60 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0, void>(GameCore::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0)>
    0x2c1ad32: mov    rdi,rbx
    0x2c1ad35: mov    rsi,rbp
    0x2c1ad38: mov    edx,r14d
    0x2c1ad3b: mov    rcx,r15
    0x2c1ad3e: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2c1ad43: lea    rdi,[rsp+0x30]
    0x2c1ad48: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2c1ad4d: jmp    2c1ad8e
    0x2c1ad4f: mov    rdi,rbx
    0x2c1ad52: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2c1ad57: mov    r14d,eax
    0x2c1ad5a: test   r14d,r14d
    0x2c1ad5d: jle    2c1ad8e
    0x2c1ad5f: xor    ebp,ebp
    0x2c1ad61: lea    r15,[rsp+0x18]
    0x2c1ad66: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c1ad70: mov    rax,QWORD PTR [rbx]
    0x2c1ad73: mov    rdi,rbx
    0x2c1ad76: mov    esi,ebp
    0x2c1ad78: call   QWORD PTR [rax+0x48]
    0x2c1ad7b: mov    rdi,r15
    0x2c1ad7e: mov    rsi,rax
    0x2c1ad81: call   2c1adb0 <GameCore::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0::operator()(GameCore::Map::Plot::Instance const*) const>
    0x2c1ad86: add    ebp,0x1
    0x2c1ad89: cmp    r14d,ebp
    0x2c1ad8c: jne    2c1ad70
    0x2c1ad8e: add    rsp,0x68
    0x2c1ad92: pop    rbx
    0x2c1ad93: pop    r14
    0x2c1ad95: pop    r15
    0x2c1ad97: pop    rbp
    0x2c1ad98: ret
    0x2c1ad99: mov    rbx,rax
    0x2c1ad9c: lea    rdi,[rsp+0x30]
    0x2c1ada1: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2c1ada6: mov    rdi,rbx
    0x2c1ada9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c1acb0";
}
// XP2 pending 0x2c1b150
AutoVariableString GameCore::Unit::GreatPerson::toString() const {
    /* XP2 assembly
    0x2c1b150: push   r14
    0x2c1b152: push   rbx
    0x2c1b153: push   rax
    0x2c1b154: mov    rbx,rsi
    0x2c1b157: mov    r14,rdi
    0x2c1b15a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c1b15f: mov    esi,0x200
    0x2c1b164: mov    rdi,r14
    0x2c1b167: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c1b16c: mov    edx,DWORD PTR [rbx+0x8]
    0x2c1b16f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2c1b172: mov    r8d,DWORD PTR [rbx+0x10]
    0x2c1b176: lea    rsi,[rip+0x356889]        # 2f71a06 <typeinfo name for GameCore::Unit::GreatPerson::CanActivate(GameCore::Definition::GreatPersonIndividual const* const&, GameCore::PlayerTypes, bool, GameCore::PlotCoord, GameCore::Requirements::Results&)::$_6+0xa6>
    0x2c1b17d: xor    eax,eax
    0x2c1b17f: mov    rdi,r14
    0x2c1b182: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c1b187: mov    rax,r14
    0x2c1b18a: add    rsp,0x8
    0x2c1b18e: pop    rbx
    0x2c1b18f: pop    r14
    0x2c1b191: ret
    0x2c1b192: mov    rbx,rax
    0x2c1b195: mov    rdi,r14
    0x2c1b198: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c1b19d: mov    rdi,rbx
    0x2c1b1a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c1b150";
}
#endif // XP2 scaffold

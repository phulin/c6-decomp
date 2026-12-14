
#if 0 // XP2 scaffold
// GameCore::AI::AssignUnitPropertyEffect
// XP2 pending 0x20d1350
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AssignUnitPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d1350: push   rbp
    0x20d1351: push   r14
    0x20d1353: push   rbx
    0x20d1354: sub    rsp,0xa0
    0x20d135b: xorps  xmm0,xmm0
    0x20d135e: movaps XMMWORD PTR [rsp],xmm0
    0x20d1362: lea    rdi,[rsp+0x80]
    0x20d136a: mov    rdx,rsp
    0x20d136d: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d1372: mov    rdi,rsp
    0x20d1375: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d137a: lea    rsi,[rip+0xd5a154]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x20d1381: lea    rdi,[rsp+0x70]
    0x20d1386: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d138b: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d1390: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d1395: mov    rdi,rsp
    0x20d1398: lea    rsi,[rsp+0x80]
    0x20d13a0: xor    r8d,r8d
    0x20d13a3: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d13a8: lea    rsi,[rip+0xdc9700]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20d13af: lea    rdi,[rsp+0x60]
    0x20d13b4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d13b9: mov    rdx,QWORD PTR [rsp+0x60]
    0x20d13be: mov    rcx,QWORD PTR [rsp+0x68]
    0x20d13c3: lea    rdi,[rsp+0x20]
    0x20d13c8: lea    rsi,[rsp+0x80]
    0x20d13d0: xor    r8d,r8d
    0x20d13d3: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d13d8: mov    al,BYTE PTR [rsp]
    0x20d13db: test   al,0x1
    0x20d13dd: je     20d13eb
    0x20d13df: mov    rax,QWORD PTR [rsp+0x8]
    0x20d13e4: test   rax,rax
    0x20d13e7: jne    20d13f5
    0x20d13e9: jmp    20d1452
    0x20d13eb: shr    al,1
    0x20d13ed: movzx  eax,al
    0x20d13f0: test   rax,rax
    0x20d13f3: je     20d1452
    0x20d13f5: mov    al,BYTE PTR [rsp+0x20]
    0x20d13f9: test   al,0x1
    0x20d13fb: je     20d1448
    0x20d13fd: mov    rax,QWORD PTR [rsp+0x28]
    0x20d1402: test   rax,rax
    0x20d1405: je     20d1452
    0x20d1407: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d140c: mov    ebp,eax
    0x20d140e: lea    rdx,[rip+0xd399d3]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d1415: mov    edi,0x20
    0x20d141a: mov    ecx,0x169f
    0x20d141f: mov    r8d,0x33
    0x20d1425: xor    r9d,r9d
    0x20d1428: mov    esi,ebp
    0x20d142a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d142f: mov    rbx,rax
    0x20d1432: mov    rdi,rbx
    0x20d1435: call   1f50230 <GameCore::AI::AssignUnitPropertyEffect::PropertyData::PropertyData()@plt>
    0x20d143a: test   BYTE PTR [rsp+0x20],0x1
    0x20d143f: je     20d1456
    0x20d1441: mov    rdi,QWORD PTR [rsp+0x30]
    0x20d1446: jmp    20d145b
    0x20d1448: shr    al,1
    0x20d144a: movzx  eax,al
    0x20d144d: test   rax,rax
    0x20d1450: jne    20d1407
    0x20d1452: xor    ebx,ebx
    0x20d1454: jmp    20d14d4
    0x20d1456: lea    rdi,[rsp+0x21]
    0x20d145b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d1460: mov    DWORD PTR [rbx+0x8],eax
    0x20d1463: test   BYTE PTR [rsp],0x1
    0x20d1467: lea    rsi,[rsp+0x1]
    0x20d146c: cmovne rsi,QWORD PTR [rsp+0x10]
    0x20d1472: lea    rdi,[rbx+0x10]
    0x20d1476: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d147b: lea    rsi,[rip+0xd39aba]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x20d1482: lea    rdi,[rsp+0x50]
    0x20d1487: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d148c: mov    rdx,QWORD PTR [rsp+0x50]
    0x20d1491: mov    rcx,QWORD PTR [rsp+0x58]
    0x20d1496: lea    rdi,[rsp+0x38]
    0x20d149b: lea    rsi,[rsp+0x80]
    0x20d14a3: xor    r8d,r8d
    0x20d14a6: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d14ab: test   BYTE PTR [rsp+0x38],0x1
    0x20d14b0: je     20d14b9
    0x20d14b2: mov    rsi,QWORD PTR [rsp+0x48]
    0x20d14b7: jmp    20d14be
    0x20d14b9: lea    rsi,[rsp+0x39]
    0x20d14be: mov    rdi,rbx
    0x20d14c1: add    rdi,0x18
    0x20d14c5: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d14ca: lea    rdi,[rsp+0x38]
    0x20d14cf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d14d4: lea    rdi,[rsp+0x20]
    0x20d14d9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d14de: mov    rdi,rsp
    0x20d14e1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d14e6: lea    rdi,[rsp+0x80]
    0x20d14ee: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d14f3: mov    rax,rbx
    0x20d14f6: add    rsp,0xa0
    0x20d14fd: pop    rbx
    0x20d14fe: pop    r14
    0x20d1500: pop    rbp
    0x20d1501: ret
    0x20d1502: mov    r14,rax
    0x20d1505: lea    rdi,[rsp+0x38]
    0x20d150a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d150f: jmp    20d154d
    0x20d1511: mov    r14,rax
    0x20d1514: lea    rdx,[rip+0xd398cd]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d151b: mov    ecx,0x169f
    0x20d1520: mov    r8d,0x33
    0x20d1526: xor    r9d,r9d
    0x20d1529: mov    rdi,rbx
    0x20d152c: mov    esi,ebp
    0x20d152e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d1533: jmp    20d154d
    0x20d1535: jmp    20d154a
    0x20d1537: mov    r14,rax
    0x20d153a: mov    rdi,rsp
    0x20d153d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1542: mov    rdi,r14
    0x20d1545: call   1f76d40 <_Unwind_Resume@plt>
    0x20d154a: mov    r14,rax
    0x20d154d: lea    rdi,[rsp+0x20]
    0x20d1552: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1557: jmp    20d155c
    0x20d1559: mov    r14,rax
    0x20d155c: mov    rdi,rsp
    0x20d155f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1564: jmp    20d1569
    0x20d1566: mov    r14,rax
    0x20d1569: lea    rdi,[rsp+0x80]
    0x20d1571: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1576: mov    rdi,r14
    0x20d1579: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d1350";
}
// XP2 pending 0x20d1580
bool GameCore::AI::AssignUnitPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d1580: test   rdx,rdx
    0x20d1583: setne  al
    0x20d1586: ret
    */
    throw "TODO: reconstruct 0x20d1580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignUnitPropertyEffect::PropertyData
// XP2 pending 0x20df800
GameCore::AI::AssignUnitPropertyEffect::PropertyData::PropertyData() {
    /* XP2 assembly
    0x20df800: push   r15
    0x20df802: push   r14
    0x20df804: push   rbx
    0x20df805: mov    rbx,rdi
    0x20df808: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df80d: mov    rax,QWORD PTR [rip+0x1a2e3c4]        # 3b0dbd8 <vtable for GameCore::AI::AssignUnitPropertyEffect::PropertyData+0xfad10>
    0x20df814: add    rax,0x10
    0x20df818: mov    QWORD PTR [rbx],rax
    0x20df81b: lea    r14,[rbx+0x10]
    0x20df81f: mov    rdi,r14
    0x20df822: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df827: lea    rdi,[rbx+0x18]
    0x20df82b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df830: pop    rbx
    0x20df831: pop    r14
    0x20df833: pop    r15
    0x20df835: ret
    0x20df836: mov    r15,rax
    0x20df839: mov    rdi,r14
    0x20df83c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20df841: jmp    20df846
    0x20df843: mov    r15,rax
    0x20df846: mov    rdi,rbx
    0x20df849: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20df84e: mov    rdi,r15
    0x20df851: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20df800";
}
// XP2 pending 0x20e1db0
GameCore::AI::AssignUnitPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1db0: push   rbx
    0x20e1db1: mov    rbx,rdi
    0x20e1db4: mov    rax,QWORD PTR [rip+0x1a2be1d]        # 3b0dbd8 <vtable for GameCore::AI::AssignUnitPropertyEffect::PropertyData+0xfad10>
    0x20e1dbb: add    rax,0x10
    0x20e1dbf: mov    QWORD PTR [rbx],rax
    0x20e1dc2: lea    rdi,[rbx+0x18]
    0x20e1dc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1dcb: lea    rdi,[rbx+0x10]
    0x20e1dcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1dd4: mov    rdi,rbx
    0x20e1dd7: pop    rbx
    0x20e1dd8: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1db0";
}
// XP2 pending 0x20e1de0
GameCore::AI::AssignUnitPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1de0: push   rbx
    0x20e1de1: mov    rbx,rdi
    0x20e1de4: call   1e5d8a0 <GameCore::AI::AssignUnitPropertyEffect::PropertyData::~PropertyData()@plt>
    0x20e1de9: mov    rdi,rbx
    0x20e1dec: pop    rbx
    0x20e1ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1de0";
}
#endif // XP2 scaffold


#if 0 // XP2 scaffold
// GameCore::AI::AssignPlayerPropertyEffect
// XP2 pending 0x20d1110
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AssignPlayerPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d1110: push   rbp
    0x20d1111: push   r14
    0x20d1113: push   rbx
    0x20d1114: sub    rsp,0xa0
    0x20d111b: xorps  xmm0,xmm0
    0x20d111e: movaps XMMWORD PTR [rsp],xmm0
    0x20d1122: lea    rdi,[rsp+0x80]
    0x20d112a: mov    rdx,rsp
    0x20d112d: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d1132: mov    rdi,rsp
    0x20d1135: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d113a: lea    rsi,[rip+0xd5a394]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x20d1141: lea    rdi,[rsp+0x70]
    0x20d1146: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d114b: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d1150: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d1155: mov    rdi,rsp
    0x20d1158: lea    rsi,[rsp+0x80]
    0x20d1160: xor    r8d,r8d
    0x20d1163: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d1168: lea    rsi,[rip+0xdc9940]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20d116f: lea    rdi,[rsp+0x60]
    0x20d1174: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1179: mov    rdx,QWORD PTR [rsp+0x60]
    0x20d117e: mov    rcx,QWORD PTR [rsp+0x68]
    0x20d1183: lea    rdi,[rsp+0x20]
    0x20d1188: lea    rsi,[rsp+0x80]
    0x20d1190: xor    r8d,r8d
    0x20d1193: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d1198: mov    al,BYTE PTR [rsp]
    0x20d119b: test   al,0x1
    0x20d119d: je     20d11ab
    0x20d119f: mov    rax,QWORD PTR [rsp+0x8]
    0x20d11a4: test   rax,rax
    0x20d11a7: jne    20d11b5
    0x20d11a9: jmp    20d1212
    0x20d11ab: shr    al,1
    0x20d11ad: movzx  eax,al
    0x20d11b0: test   rax,rax
    0x20d11b3: je     20d1212
    0x20d11b5: mov    al,BYTE PTR [rsp+0x20]
    0x20d11b9: test   al,0x1
    0x20d11bb: je     20d1208
    0x20d11bd: mov    rax,QWORD PTR [rsp+0x28]
    0x20d11c2: test   rax,rax
    0x20d11c5: je     20d1212
    0x20d11c7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d11cc: mov    ebp,eax
    0x20d11ce: lea    rdx,[rip+0xd39c13]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d11d5: mov    edi,0x20
    0x20d11da: mov    ecx,0x1681
    0x20d11df: mov    r8d,0x33
    0x20d11e5: xor    r9d,r9d
    0x20d11e8: mov    esi,ebp
    0x20d11ea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d11ef: mov    rbx,rax
    0x20d11f2: mov    rdi,rbx
    0x20d11f5: call   1f013d0 <GameCore::AI::AssignPlayerPropertyEffect::PropertyData::PropertyData()@plt>
    0x20d11fa: test   BYTE PTR [rsp+0x20],0x1
    0x20d11ff: je     20d1216
    0x20d1201: mov    rdi,QWORD PTR [rsp+0x30]
    0x20d1206: jmp    20d121b
    0x20d1208: shr    al,1
    0x20d120a: movzx  eax,al
    0x20d120d: test   rax,rax
    0x20d1210: jne    20d11c7
    0x20d1212: xor    ebx,ebx
    0x20d1214: jmp    20d1294
    0x20d1216: lea    rdi,[rsp+0x21]
    0x20d121b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d1220: mov    DWORD PTR [rbx+0x8],eax
    0x20d1223: test   BYTE PTR [rsp],0x1
    0x20d1227: lea    rsi,[rsp+0x1]
    0x20d122c: cmovne rsi,QWORD PTR [rsp+0x10]
    0x20d1232: lea    rdi,[rbx+0x10]
    0x20d1236: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d123b: lea    rsi,[rip+0xd39cfa]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x20d1242: lea    rdi,[rsp+0x50]
    0x20d1247: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d124c: mov    rdx,QWORD PTR [rsp+0x50]
    0x20d1251: mov    rcx,QWORD PTR [rsp+0x58]
    0x20d1256: lea    rdi,[rsp+0x38]
    0x20d125b: lea    rsi,[rsp+0x80]
    0x20d1263: xor    r8d,r8d
    0x20d1266: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d126b: test   BYTE PTR [rsp+0x38],0x1
    0x20d1270: je     20d1279
    0x20d1272: mov    rsi,QWORD PTR [rsp+0x48]
    0x20d1277: jmp    20d127e
    0x20d1279: lea    rsi,[rsp+0x39]
    0x20d127e: mov    rdi,rbx
    0x20d1281: add    rdi,0x18
    0x20d1285: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d128a: lea    rdi,[rsp+0x38]
    0x20d128f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1294: lea    rdi,[rsp+0x20]
    0x20d1299: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d129e: mov    rdi,rsp
    0x20d12a1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d12a6: lea    rdi,[rsp+0x80]
    0x20d12ae: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d12b3: mov    rax,rbx
    0x20d12b6: add    rsp,0xa0
    0x20d12bd: pop    rbx
    0x20d12be: pop    r14
    0x20d12c0: pop    rbp
    0x20d12c1: ret
    0x20d12c2: mov    r14,rax
    0x20d12c5: lea    rdi,[rsp+0x38]
    0x20d12ca: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d12cf: jmp    20d130d
    0x20d12d1: mov    r14,rax
    0x20d12d4: lea    rdx,[rip+0xd39b0d]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d12db: mov    ecx,0x1681
    0x20d12e0: mov    r8d,0x33
    0x20d12e6: xor    r9d,r9d
    0x20d12e9: mov    rdi,rbx
    0x20d12ec: mov    esi,ebp
    0x20d12ee: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d12f3: jmp    20d130d
    0x20d12f5: jmp    20d130a
    0x20d12f7: mov    r14,rax
    0x20d12fa: mov    rdi,rsp
    0x20d12fd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1302: mov    rdi,r14
    0x20d1305: call   1f76d40 <_Unwind_Resume@plt>
    0x20d130a: mov    r14,rax
    0x20d130d: lea    rdi,[rsp+0x20]
    0x20d1312: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1317: jmp    20d131c
    0x20d1319: mov    r14,rax
    0x20d131c: mov    rdi,rsp
    0x20d131f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1324: jmp    20d1329
    0x20d1326: mov    r14,rax
    0x20d1329: lea    rdi,[rsp+0x80]
    0x20d1331: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1336: mov    rdi,r14
    0x20d1339: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d1110";
}
// XP2 pending 0x20d1340
bool GameCore::AI::AssignPlayerPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d1340: test   rdx,rdx
    0x20d1343: setne  al
    0x20d1346: ret
    */
    throw "TODO: reconstruct 0x20d1340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignPlayerPropertyEffect::PropertyData
// XP2 pending 0x20df7a0
GameCore::AI::AssignPlayerPropertyEffect::PropertyData::PropertyData() {
    /* XP2 assembly
    0x20df7a0: push   r15
    0x20df7a2: push   r14
    0x20df7a4: push   rbx
    0x20df7a5: mov    rbx,rdi
    0x20df7a8: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df7ad: mov    rax,QWORD PTR [rip+0x1a3f9b4]        # 3b1f168 <vtable for GameCore::AI::AssignPlayerPropertyEffect::PropertyData+0x10c2e0>
    0x20df7b4: add    rax,0x10
    0x20df7b8: mov    QWORD PTR [rbx],rax
    0x20df7bb: lea    r14,[rbx+0x10]
    0x20df7bf: mov    rdi,r14
    0x20df7c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df7c7: lea    rdi,[rbx+0x18]
    0x20df7cb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df7d0: pop    rbx
    0x20df7d1: pop    r14
    0x20df7d3: pop    r15
    0x20df7d5: ret
    0x20df7d6: mov    r15,rax
    0x20df7d9: mov    rdi,r14
    0x20df7dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20df7e1: jmp    20df7e6
    0x20df7e3: mov    r15,rax
    0x20df7e6: mov    rdi,rbx
    0x20df7e9: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20df7ee: mov    rdi,r15
    0x20df7f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20df7a0";
}
// XP2 pending 0x20e1d60
GameCore::AI::AssignPlayerPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1d60: push   rbx
    0x20e1d61: mov    rbx,rdi
    0x20e1d64: mov    rax,QWORD PTR [rip+0x1a3d3fd]        # 3b1f168 <vtable for GameCore::AI::AssignPlayerPropertyEffect::PropertyData+0x10c2e0>
    0x20e1d6b: add    rax,0x10
    0x20e1d6f: mov    QWORD PTR [rbx],rax
    0x20e1d72: lea    rdi,[rbx+0x18]
    0x20e1d76: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1d7b: lea    rdi,[rbx+0x10]
    0x20e1d7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1d84: mov    rdi,rbx
    0x20e1d87: pop    rbx
    0x20e1d88: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1d60";
}
// XP2 pending 0x20e1d90
GameCore::AI::AssignPlayerPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1d90: push   rbx
    0x20e1d91: mov    rbx,rdi
    0x20e1d94: call   1e47fe0 <GameCore::AI::AssignPlayerPropertyEffect::PropertyData::~PropertyData()@plt>
    0x20e1d99: mov    rdi,rbx
    0x20e1d9c: pop    rbx
    0x20e1d9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1d90";
}
#endif // XP2 scaffold

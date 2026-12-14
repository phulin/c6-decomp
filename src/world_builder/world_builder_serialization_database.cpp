
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::SerializationDatabase
// XP2 pending 0x2d72c70
GameCore::WorldBuilder::SerializationDatabase::SerializationDatabase() {
    /* XP2 assembly
    0x2d72c70: mov    rax,QWORD PTR [rip+0xd9af29]        # 3b0dba0 <vtable for GameCore::WorldBuilder::SerializationDatabase+0x14e08>
    0x2d72c77: add    rax,0x10
    0x2d72c7b: mov    QWORD PTR [rdi],rax
    0x2d72c7e: xorps  xmm0,xmm0
    0x2d72c81: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2d72c85: ret
    */
    throw "TODO: reconstruct 0x2d72c70";
}
// XP2 pending 0x2d72c90
GameCore::WorldBuilder::SerializationDatabase::~SerializationDatabase() {
    /* XP2 assembly
    0x2d72c90: push   r14
    0x2d72c92: push   rbx
    0x2d72c93: push   rax
    0x2d72c94: mov    rbx,rdi
    0x2d72c97: mov    rax,QWORD PTR [rip+0xd9af02]        # 3b0dba0 <vtable for GameCore::WorldBuilder::SerializationDatabase+0x14e08>
    0x2d72c9e: add    rax,0x10
    0x2d72ca2: mov    QWORD PTR [rbx],rax
    0x2d72ca5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d72ca9: test   rdi,rdi
    0x2d72cac: je     2d72cec
    0x2d72cae: mov    rax,QWORD PTR [rdi]
    0x2d72cb1: call   QWORD PTR [rax+0x50]
    0x2d72cb4: test   eax,eax
    0x2d72cb6: jle    2d72ccc
    0x2d72cb8: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d72cbc: mov    rax,QWORD PTR [rdi]
    0x2d72cbf: lea    rsi,[rip+0x21a93a]        # 2f8d600 <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x90>
    0x2d72cc6: call   QWORD PTR [rax+0xd8]
    0x2d72ccc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d72cd0: mov    rax,QWORD PTR [rdi]
    0x2d72cd3: call   QWORD PTR [rax+0x10]
    0x2d72cd6: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d72cda: mov    QWORD PTR [rbx+0x10],0x0
    0x2d72ce2: test   rdi,rdi
    0x2d72ce5: je     2d72cec
    0x2d72ce7: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d72cec: mov    rdi,rbx
    0x2d72cef: call   1f056a0 <GameCore::WorldBuilder::SerializationDatabase::Uninitialize()@plt>
    0x2d72cf4: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d72cf8: mov    QWORD PTR [rbx+0x10],0x0
    0x2d72d00: test   rdi,rdi
    0x2d72d03: je     2d72d0a
    0x2d72d05: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d72d0a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d72d0e: mov    QWORD PTR [rbx+0x8],0x0
    0x2d72d16: add    rsp,0x8
    0x2d72d1a: test   rdi,rdi
    0x2d72d1d: je     2d72d27
    0x2d72d1f: pop    rbx
    0x2d72d20: pop    r14
    0x2d72d22: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d72d27: pop    rbx
    0x2d72d28: pop    r14
    0x2d72d2a: ret
    0x2d72d2b: mov    r14,rax
    0x2d72d2e: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d72d32: mov    QWORD PTR [rbx+0x10],0x0
    0x2d72d3a: test   rdi,rdi
    0x2d72d3d: je     2d72d44
    0x2d72d3f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d72d44: mov    rdi,QWORD PTR [rbx+0x8]
    0x2d72d48: mov    QWORD PTR [rbx+0x8],0x0
    0x2d72d50: test   rdi,rdi
    0x2d72d53: je     2d72d5a
    0x2d72d55: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d72d5a: mov    rdi,r14
    0x2d72d5d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d72c90";
}
// XP2 pending 0x2d72e60
GameCore::WorldBuilder::SerializationDatabase::~SerializationDatabase() {
    /* XP2 assembly
    0x2d72e60: push   rbx
    0x2d72e61: mov    rbx,rdi
    0x2d72e64: call   1fab2c0 <GameCore::WorldBuilder::SerializationDatabase::~SerializationDatabase()@plt>
    0x2d72e69: mov    rdi,rbx
    0x2d72e6c: pop    rbx
    0x2d72e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d72e60";
}
// XP2 pending 0x2d72d70
bool GameCore::WorldBuilder::SerializationDatabase::Uninitialize() {
    /* XP2 assembly
    0x2d72d70: push   rbp
    0x2d72d71: push   r15
    0x2d72d73: push   r14
    0x2d72d75: push   r13
    0x2d72d77: push   r12
    0x2d72d79: push   rbx
    0x2d72d7a: push   rax
    0x2d72d7b: mov    r13,rdi
    0x2d72d7e: mov    rdi,QWORD PTR [r13+0x8]
    0x2d72d82: test   rdi,rdi
    0x2d72d85: je     2d72e32
    0x2d72d8b: mov    rax,QWORD PTR [rdi]
    0x2d72d8e: call   QWORD PTR [rax+0x50]
    0x2d72d91: mov    r15d,eax
    0x2d72d94: test   r15d,r15d
    0x2d72d97: jle    2d72e12
    0x2d72d99: mov    rdi,QWORD PTR [r13+0x8]
    0x2d72d9d: mov    rax,QWORD PTR [rdi]
    0x2d72da0: lea    rsi,[rip+0x21a859]        # 2f8d600 <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x90>
    0x2d72da7: call   QWORD PTR [rax+0xd8]
    0x2d72dad: mov    r12,rsp
    0x2d72db0: xor    ebp,ebp
    0x2d72db2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d72dc0: mov    rdi,QWORD PTR [r13+0x8]
    0x2d72dc4: mov    rax,QWORD PTR [rdi]
    0x2d72dc7: mov    esi,ebp
    0x2d72dc9: call   QWORD PTR [rax+0x58]
    0x2d72dcc: mov    rcx,rax
    0x2d72dcf: mov    rbx,QWORD PTR [r13+0x8]
    0x2d72dd3: mov    rax,QWORD PTR [rbx]
    0x2d72dd6: mov    r14,QWORD PTR [rax+0xd0]
    0x2d72ddd: xor    eax,eax
    0x2d72ddf: mov    rdi,r12
    0x2d72de2: lea    rsi,[rip+0x21a851]        # 2f8d63a <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0xca>
    0x2d72de9: mov    rdx,rcx
    0x2d72dec: call   1ede750 <String::Format(char const*, ...)@plt>
    0x2d72df1: mov    rdi,r12
    0x2d72df4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d72df9: mov    rdi,rbx
    0x2d72dfc: mov    rsi,rax
    0x2d72dff: call   r14
    0x2d72e02: mov    rdi,r12
    0x2d72e05: call   1eecb00 <String::BasicT<Platform::StaticTempAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d72e0a: add    ebp,0x1
    0x2d72e0d: cmp    ebp,r15d
    0x2d72e10: jl     2d72dc0
    0x2d72e12: mov    rdi,QWORD PTR [r13+0x8]
    0x2d72e16: mov    rax,QWORD PTR [rdi]
    0x2d72e19: call   QWORD PTR [rax+0x10]
    0x2d72e1c: mov    rdi,QWORD PTR [r13+0x8]
    0x2d72e20: mov    QWORD PTR [r13+0x8],0x0
    0x2d72e28: test   rdi,rdi
    0x2d72e2b: je     2d72e32
    0x2d72e2d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d72e32: mov    al,0x1
    0x2d72e34: add    rsp,0x8
    0x2d72e38: pop    rbx
    0x2d72e39: pop    r12
    0x2d72e3b: pop    r13
    0x2d72e3d: pop    r14
    0x2d72e3f: pop    r15
    0x2d72e41: pop    rbp
    0x2d72e42: ret
    0x2d72e43: mov    rbx,rax
    0x2d72e46: mov    rdi,rsp
    0x2d72e49: call   1eecb00 <String::BasicT<Platform::StaticTempAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d72e4e: mov    rdi,rbx
    0x2d72e51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d72d70";
}
// XP2 pending 0x2d72fb0
bool GameCore::WorldBuilder::SerializationDatabase::IsIntialized() const {
    /* XP2 assembly
    0x2d72fb0: cmp    QWORD PTR [rdi+0x8],0x0
    0x2d72fb5: setne  al
    0x2d72fb8: ret
    */
    throw "TODO: reconstruct 0x2d72fb0";
}
// XP2 pending 0x2d72e80
bool GameCore::WorldBuilder::SerializationDatabase::Validate() {
    /* XP2 assembly
    0x2d72e80: mov    rdi,QWORD PTR [rdi+0x8]
    0x2d72e84: test   rdi,rdi
    0x2d72e87: je     2d72e92
    0x2d72e89: mov    rax,QWORD PTR [rdi]
    0x2d72e8c: jmp    QWORD PTR [rax+0x108]
    0x2d72e92: xor    eax,eax
    0x2d72e94: ret
    */
    throw "TODO: reconstruct 0x2d72e80";
}
// XP2 pending 0x2d731a0
GameCore::WorldBuilder::IDatabasePtr GameCore::WorldBuilder::SerializationDatabase::Create(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    /* XP2 assembly
    0x2d731a0: push   rbp
    0x2d731a1: push   r15
    0x2d731a3: push   r14
    0x2d731a5: push   r12
    0x2d731a7: push   rbx
    0x2d731a8: sub    rsp,0x10
    0x2d731ac: mov    r14,rdx
    0x2d731af: mov    rbx,rsi
    0x2d731b2: mov    r15,rdi
    0x2d731b5: test   rbx,rbx
    0x2d731b8: je     2d7328e
    0x2d731be: mov    rdi,r15
    0x2d731c1: call   1f056a0 <GameCore::WorldBuilder::SerializationDatabase::Uninitialize()@plt>
    0x2d731c6: mov    rdi,r15
    0x2d731c9: call   1f74b00 <GameCore::WorldBuilder::SerializationDatabase::InitializeBootstrap()@plt>
    0x2d731ce: lea    r12,[rsp+0x8]
    0x2d731d3: mov    rdi,r12
    0x2d731d6: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d731db: mov    rdi,r12
    0x2d731de: mov    rsi,rbx
    0x2d731e1: call   1e3e300 <Platform::ConvertStringResult String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::TranslateFrom<(String::Encoding)4>(String::EncodingTraits<(String::Encoding)4>::CharacterType const*)@plt>
    0x2d731e6: lea    rdi,[rsp+0x8]
    0x2d731eb: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d731f0: mov    r12,rax
    0x2d731f3: mov    edi,0x10
    0x2d731f8: call   1e72570 <operator new(unsigned long)@plt>
    0x2d731fd: mov    rbx,rax
    0x2d73200: lea    rsi,[rip+0x20fdee]        # 2f82ff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6f5>
    0x2d73207: mov    rdi,rbx
    0x2d7320a: call   1ed2910 <GameCore::DatabaseLogger::DatabaseLogger(char const*)@plt>
    0x2d7320f: mov    esi,0x46
    0x2d73214: mov    rdi,r12
    0x2d73217: mov    rdx,rbx
    0x2d7321a: call   1fb6330 <Database::CreateConnection(char const*, int, Database::IDatabaseLogger*)@plt>
    0x2d7321f: mov    rbx,rax
    0x2d73222: test   rbx,rbx
    0x2d73225: je     2d7329a
    0x2d73227: mov    rax,QWORD PTR [rbx]
    0x2d7322a: mov    rbp,QWORD PTR [rax+0xe8]
    0x2d73231: mov    edi,0x8
    0x2d73236: call   1e72570 <operator new(unsigned long)@plt>
    0x2d7323b: mov    r12,rax
    0x2d7323e: mov    rdi,r12
    0x2d73241: call   1f76390 <GameCore::Serializer::DatabaseHashFunction::DatabaseHashFunction()@plt>
    0x2d73246: lea    rsi,[rip+0x21a42d]        # 2f8d67a <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x10a>
    0x2d7324d: mov    edx,0x1
    0x2d73252: mov    ecx,0x1
    0x2d73257: mov    rdi,rbx
    0x2d7325a: mov    r8,r12
    0x2d7325d: call   rbp
    0x2d7325f: mov    rsi,QWORD PTR [r15+0x10]
    0x2d73263: test   rsi,rsi
    0x2d73266: je     2d732a6
    0x2d73268: mov    rax,QWORD PTR [rbx]
    0x2d7326b: mov    rdi,rbx
    0x2d7326e: call   QWORD PTR [rax+0xb8]
    0x2d73274: mov    ebp,0x4
    0x2d73279: test   al,al
    0x2d7327b: je     2d7329f
    0x2d7327d: mov    rdi,QWORD PTR [r15+0x8]
    0x2d73281: mov    QWORD PTR [r15+0x8],rbx
    0x2d73285: xor    ebp,ebp
    0x2d73287: test   rdi,rdi
    0x2d7328a: jne    2d732b0
    0x2d7328c: jmp    2d732b5
    0x2d7328e: mov    ebp,0x2
    0x2d73293: test   r14,r14
    0x2d73296: jne    2d732c4
    0x2d73298: jmp    2d732c7
    0x2d7329a: mov    ebp,0x2
    0x2d7329f: test   rbx,rbx
    0x2d732a2: jne    2d732ad
    0x2d732a4: jmp    2d732b5
    0x2d732a6: xor    ebp,ebp
    0x2d732a8: test   rbx,rbx
    0x2d732ab: je     2d732b5
    0x2d732ad: mov    rdi,rbx
    0x2d732b0: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d732b5: lea    rdi,[rsp+0x8]
    0x2d732ba: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d732bf: test   r14,r14
    0x2d732c2: je     2d732c7
    0x2d732c4: mov    DWORD PTR [r14],ebp
    0x2d732c7: mov    rax,QWORD PTR [r15+0x8]
    0x2d732cb: add    rsp,0x10
    0x2d732cf: pop    rbx
    0x2d732d0: pop    r12
    0x2d732d2: pop    r14
    0x2d732d4: pop    r15
    0x2d732d6: pop    rbp
    0x2d732d7: ret
    0x2d732d8: mov    r14,rax
    0x2d732db: mov    rdi,r12
    0x2d732de: call   1e79f60 <operator delete(void*)@plt>
    0x2d732e3: jmp    2d732f7
    0x2d732e5: mov    r14,rax
    0x2d732e8: mov    rdi,rbx
    0x2d732eb: call   1e79f60 <operator delete(void*)@plt>
    0x2d732f0: jmp    2d73304
    0x2d732f2: jmp    2d73301
    0x2d732f4: mov    r14,rax
    0x2d732f7: mov    rdi,rbx
    0x2d732fa: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d732ff: jmp    2d73304
    0x2d73301: mov    r14,rax
    0x2d73304: lea    rdi,[rsp+0x8]
    0x2d73309: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d7330e: mov    rdi,r14
    0x2d73311: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d731a0";
}
// XP2 pending 0x2d73320
GameCore::WorldBuilder::IDatabasePtr GameCore::WorldBuilder::SerializationDatabase::Open(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    /* XP2 assembly
    0x2d73320: push   r15
    0x2d73322: push   r14
    0x2d73324: push   r12
    0x2d73326: push   rbx
    0x2d73327: push   rax
    0x2d73328: mov    r14,rdx
    0x2d7332b: mov    rbx,rsi
    0x2d7332e: mov    r12,rdi
    0x2d73331: test   rbx,rbx
    0x2d73334: je     2d733e5
    0x2d7333a: mov    rdi,r12
    0x2d7333d: call   1f056a0 <GameCore::WorldBuilder::SerializationDatabase::Uninitialize()@plt>
    0x2d73342: mov    rdi,r12
    0x2d73345: call   1f74b00 <GameCore::WorldBuilder::SerializationDatabase::InitializeBootstrap()@plt>
    0x2d7334a: mov    r15,rsp
    0x2d7334d: mov    rdi,r15
    0x2d73350: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d73355: mov    rdi,r15
    0x2d73358: mov    rsi,rbx
    0x2d7335b: call   1e3e300 <Platform::ConvertStringResult String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::TranslateFrom<(String::Encoding)4>(String::EncodingTraits<(String::Encoding)4>::CharacterType const*)@plt>
    0x2d73360: mov    rdi,rsp
    0x2d73363: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d73368: mov    r15,rax
    0x2d7336b: mov    edi,0x10
    0x2d73370: call   1e72570 <operator new(unsigned long)@plt>
    0x2d73375: mov    rbx,rax
    0x2d73378: lea    rsi,[rip+0x20fc76]        # 2f82ff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6f5>
    0x2d7337f: mov    rdi,rbx
    0x2d73382: call   1ed2910 <GameCore::DatabaseLogger::DatabaseLogger(char const*)@plt>
    0x2d73387: mov    esi,0x41
    0x2d7338c: mov    rdi,r15
    0x2d7338f: mov    rdx,rbx
    0x2d73392: call   1fb6330 <Database::CreateConnection(char const*, int, Database::IDatabaseLogger*)@plt>
    0x2d73397: mov    r15,rax
    0x2d7339a: test   r15,r15
    0x2d7339d: je     2d733f1
    0x2d7339f: mov    rdi,r12
    0x2d733a2: call   1f1f250 <GameCore::WorldBuilder::SerializationDatabase::Initialize()@plt>
    0x2d733a7: mov    rdi,QWORD PTR [r12+0x8]
    0x2d733ac: mov    rax,QWORD PTR [rdi]
    0x2d733af: mov    rsi,r15
    0x2d733b2: call   QWORD PTR [rax+0xb8]
    0x2d733b8: xor    ebx,ebx
    0x2d733ba: test   al,al
    0x2d733bc: jne    2d733db
    0x2d733be: mov    rsi,QWORD PTR [r12+0x10]
    0x2d733c3: mov    ebx,0x3
    0x2d733c8: test   rsi,rsi
    0x2d733cb: je     2d733db
    0x2d733cd: mov    rdi,QWORD PTR [r12+0x8]
    0x2d733d2: mov    rax,QWORD PTR [rdi]
    0x2d733d5: call   QWORD PTR [rax+0xb8]
    0x2d733db: mov    rdi,r15
    0x2d733de: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d733e3: jmp    2d733f6
    0x2d733e5: mov    ebx,0x1
    0x2d733ea: test   r14,r14
    0x2d733ed: jne    2d73403
    0x2d733ef: jmp    2d73406
    0x2d733f1: mov    ebx,0x1
    0x2d733f6: mov    rdi,rsp
    0x2d733f9: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d733fe: test   r14,r14
    0x2d73401: je     2d73406
    0x2d73403: mov    DWORD PTR [r14],ebx
    0x2d73406: mov    rax,QWORD PTR [r12+0x8]
    0x2d7340b: add    rsp,0x8
    0x2d7340f: pop    rbx
    0x2d73410: pop    r12
    0x2d73412: pop    r14
    0x2d73414: pop    r15
    0x2d73416: ret
    0x2d73417: mov    r14,rax
    0x2d7341a: mov    rdi,rbx
    0x2d7341d: call   1e79f60 <operator delete(void*)@plt>
    0x2d73422: jmp    2d73436
    0x2d73424: jmp    2d73433
    0x2d73426: mov    r14,rax
    0x2d73429: mov    rdi,r15
    0x2d7342c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d73431: jmp    2d73436
    0x2d73433: mov    r14,rax
    0x2d73436: mov    rdi,rsp
    0x2d73439: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d7343e: mov    rdi,r14
    0x2d73441: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d73320";
}
// XP2 pending 0x2d72ea0
GameCore::WorldBuilder::IDatabasePtr GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection() {
    /* XP2 assembly
    0x2d72ea0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d72ea4: ret
    */
    throw "TODO: reconstruct 0x2d72ea0";
}
// XP2 pending 0x2d73450
bool GameCore::WorldBuilder::SerializationDatabase::ColumnExists(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const char * pszTableName, const char * pszColumnName) {
    /* XP2 assembly
    0x2d73450: push   rbp
    0x2d73451: push   r15
    0x2d73453: push   r14
    0x2d73455: push   rbx
    0x2d73456: sub    rsp,0x118
    0x2d7345d: mov    r14,rdx
    0x2d73460: mov    rbp,rsi
    0x2d73463: mov    rbx,rdi
    0x2d73466: lea    r15,[rsp+0x8]
    0x2d7346b: mov    rdi,r15
    0x2d7346e: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2d73473: lea    rsi,[rip+0x21a20a]        # 2f8d684 <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x114>
    0x2d7347a: xor    eax,eax
    0x2d7347c: mov    rdi,r15
    0x2d7347f: mov    rdx,rbp
    0x2d73482: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d73487: mov    rax,QWORD PTR [rbx]
    0x2d7348a: mov    rbp,QWORD PTR [rax+0x18]
    0x2d7348e: lea    rdi,[rsp+0x8]
    0x2d73493: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d73498: mov    edx,0xffffffff
    0x2d7349d: mov    rdi,rbx
    0x2d734a0: mov    rsi,rax
    0x2d734a3: call   rbp
    0x2d734a5: mov    rbx,rax
    0x2d734a8: test   rbx,rbx
    0x2d734ab: je     2d734e7
    0x2d734ad: nop    DWORD PTR [rax]
    0x2d734b0: mov    rax,QWORD PTR [rbx]
    0x2d734b3: mov    rdi,rbx
    0x2d734b6: call   QWORD PTR [rax+0x20]
    0x2d734b9: test   al,al
    0x2d734bb: je     2d734eb
    0x2d734bd: mov    rax,QWORD PTR [rbx]
    0x2d734c0: mov    esi,0x1
    0x2d734c5: mov    rdi,rbx
    0x2d734c8: call   QWORD PTR [rax+0xe8]
    0x2d734ce: test   rax,rax
    0x2d734d1: je     2d734b0
    0x2d734d3: mov    rdi,rax
    0x2d734d6: mov    rsi,r14
    0x2d734d9: call   1fb52f0 <strcmp@plt>
    0x2d734de: test   eax,eax
    0x2d734e0: jne    2d734b0
    0x2d734e2: mov    bpl,0x1
    0x2d734e5: jmp    2d734ed
    0x2d734e7: xor    ebp,ebp
    0x2d734e9: jmp    2d734f5
    0x2d734eb: xor    ebp,ebp
    0x2d734ed: mov    rdi,rbx
    0x2d734f0: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d734f5: lea    rdi,[rsp+0x8]
    0x2d734fa: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d734ff: mov    eax,ebp
    0x2d73501: add    rsp,0x118
    0x2d73508: pop    rbx
    0x2d73509: pop    r14
    0x2d7350b: pop    r15
    0x2d7350d: pop    rbp
    0x2d7350e: ret
    0x2d7350f: mov    r14,rax
    0x2d73512: jmp    2d73526
    0x2d73514: mov    r14,rax
    0x2d73517: jmp    2d73526
    0x2d73519: jmp    2d7351b
    0x2d7351b: mov    r14,rax
    0x2d7351e: mov    rdi,rbx
    0x2d73521: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d73526: lea    rdi,[rsp+0x8]
    0x2d7352b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d73530: mov    rdi,r14
    0x2d73533: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d73450";
}
// XP2 pending 0x2d73540
bool GameCore::WorldBuilder::SerializationDatabase::TableExists(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const char * szTableName) {
    /* XP2 assembly
    0x2d73540: push   rbp
    0x2d73541: push   r14
    0x2d73543: push   rbx
    0x2d73544: sub    rsp,0x110
    0x2d7354b: mov    rbp,rsi
    0x2d7354e: mov    rbx,rdi
    0x2d73551: mov    r14,rsp
    0x2d73554: mov    rdi,r14
    0x2d73557: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2d7355c: lea    rsi,[rip+0x21a139]        # 2f8d69c <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x12c>
    0x2d73563: xor    eax,eax
    0x2d73565: mov    rdi,r14
    0x2d73568: mov    rdx,rbp
    0x2d7356b: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d73570: mov    rax,QWORD PTR [rbx]
    0x2d73573: mov    rbp,QWORD PTR [rax+0x18]
    0x2d73577: mov    rdi,rsp
    0x2d7357a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d7357f: mov    edx,0xffffffff
    0x2d73584: mov    rdi,rbx
    0x2d73587: mov    rsi,rax
    0x2d7358a: call   rbp
    0x2d7358c: mov    rbx,rax
    0x2d7358f: test   rbx,rbx
    0x2d73592: je     2d735a9
    0x2d73594: mov    rax,QWORD PTR [rbx]
    0x2d73597: mov    rdi,rbx
    0x2d7359a: call   QWORD PTR [rax+0x20]
    0x2d7359d: mov    ebp,eax
    0x2d7359f: mov    rdi,rbx
    0x2d735a2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d735a7: jmp    2d735ab
    0x2d735a9: xor    ebp,ebp
    0x2d735ab: mov    rdi,rsp
    0x2d735ae: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d735b3: mov    eax,ebp
    0x2d735b5: add    rsp,0x110
    0x2d735bc: pop    rbx
    0x2d735bd: pop    r14
    0x2d735bf: pop    rbp
    0x2d735c0: ret
    0x2d735c1: mov    r14,rax
    0x2d735c4: mov    rdi,rbx
    0x2d735c7: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d735cc: jmp    2d735d3
    0x2d735ce: jmp    2d735d0
    0x2d735d0: mov    r14,rax
    0x2d735d3: mov    rdi,rsp
    0x2d735d6: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d735db: mov    rdi,r14
    0x2d735de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d73540";
}
// XP2 pending 0x2d72eb0
bool GameCore::WorldBuilder::SerializationDatabase::Bootstrap(Database::IDatabaseConnection1 * db) {
    /* XP2 assembly
    0x2d72eb0: push   r15
    0x2d72eb2: push   r14
    0x2d72eb4: push   rbx
    0x2d72eb5: sub    rsp,0x350
    0x2d72ebc: mov    rbx,rsi
    0x2d72ebf: test   rbx,rbx
    0x2d72ec2: je     2d72f77
    0x2d72ec8: lea    r14,[rsp+0x20]
    0x2d72ecd: mov    rdi,r14
    0x2d72ed0: call   1f2f310 <Platform::TempHeapFallbackAllocator<54, 0>::TempHeapFallbackAllocator()@plt>
    0x2d72ed5: lea    rdi,[rsp+0x28]
    0x2d72eda: mov    rsi,rbx
    0x2d72edd: mov    rdx,r14
    0x2d72ee0: call   1f6bc70 <GameCore::Serializer::DatabaseLoader::DatabaseLoader(Database::IDatabaseConnection1&, Platform::Allocator&)@plt>
    0x2d72ee5: lea    rdi,[rsp+0x8]
    0x2d72eea: call   1e80780 <Types::Vector<String::BufferIOPath<260u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2d72eef: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2d72ef4: mov    rcx,QWORD PTR [rax]
    0x2d72ef7: lea    rsi,[rip+0x21a752]        # 2f8d650 <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0xe0>
    0x2d72efe: lea    rdx,[rsp+0x8]
    0x2d72f03: mov    rdi,rax
    0x2d72f06: call   QWORD PTR [rcx+0xd8]
    0x2d72f0c: lea    r14,[rsp+0x8]
    0x2d72f11: mov    rdi,r14
    0x2d72f14: call   1f22aa0 <Types::Vector<String::BufferIOPath<260u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2d72f19: mov    rbx,rax
    0x2d72f1c: mov    rdi,r14
    0x2d72f1f: call   1f6f660 <Types::Vector<String::BufferIOPath<260u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2d72f24: mov    r14,rax
    0x2d72f27: cmp    rbx,r14
    0x2d72f2a: je     2d72f5f
    0x2d72f2c: lea    r15,[rsp+0x28]
    0x2d72f31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d72f40: mov    rdi,rbx
    0x2d72f43: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2d72f48: mov    rdi,r15
    0x2d72f4b: mov    rsi,rax
    0x2d72f4e: call   1ec4cf0 <GameCore::Serializer::DatabaseLoader::LoadDatabaseFile(wchar_t const*)@plt>
    0x2d72f53: add    rbx,0x420
    0x2d72f5a: cmp    r14,rbx
    0x2d72f5d: jne    2d72f40
    0x2d72f5f: lea    rdi,[rsp+0x8]
    0x2d72f64: call   1e5ef40 <Types::Vector<String::BufferIOPath<260u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d72f69: lea    rdi,[rsp+0x28]
    0x2d72f6e: call   1f75ae0 <GameCore::Serializer::DatabaseLoader::~DatabaseLoader()@plt>
    0x2d72f73: mov    al,0x1
    0x2d72f75: jmp    2d72f79
    0x2d72f77: xor    eax,eax
    0x2d72f79: add    rsp,0x350
    0x2d72f80: pop    rbx
    0x2d72f81: pop    r14
    0x2d72f83: pop    r15
    0x2d72f85: ret
    0x2d72f86: jmp    2d72f8d
    0x2d72f88: mov    rbx,rax
    0x2d72f8b: jmp    2d72f9a
    0x2d72f8d: mov    rbx,rax
    0x2d72f90: lea    rdi,[rsp+0x8]
    0x2d72f95: call   1e5ef40 <Types::Vector<String::BufferIOPath<260u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d72f9a: lea    rdi,[rsp+0x28]
    0x2d72f9f: call   1f75ae0 <GameCore::Serializer::DatabaseLoader::~DatabaseLoader()@plt>
    0x2d72fa4: mov    rdi,rbx
    0x2d72fa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d72eb0";
}
// XP2 pending 0x2d730c0
bool GameCore::WorldBuilder::SerializationDatabase::Initialize() {
    /* XP2 assembly
    0x2d730c0: push   r15
    0x2d730c2: push   r14
    0x2d730c4: push   r12
    0x2d730c6: push   rbx
    0x2d730c7: push   rax
    0x2d730c8: mov    r14,rdi
    0x2d730cb: call   1f74b00 <GameCore::WorldBuilder::SerializationDatabase::InitializeBootstrap()@plt>
    0x2d730d0: mov    edi,0x10
    0x2d730d5: call   1e72570 <operator new(unsigned long)@plt>
    0x2d730da: mov    rbx,rax
    0x2d730dd: lea    rsi,[rip+0x20ff11]        # 2f82ff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6f5>
    0x2d730e4: mov    rdi,rbx
    0x2d730e7: call   1ed2910 <GameCore::DatabaseLogger::DatabaseLogger(char const*)@plt>
    0x2d730ec: lea    rdi,[rip+0x21a57e]        # 2f8d671 <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x101>
    0x2d730f3: mov    esi,0x46
    0x2d730f8: mov    rdx,rbx
    0x2d730fb: call   1fb6330 <Database::CreateConnection(char const*, int, Database::IDatabaseLogger*)@plt>
    0x2d73100: mov    rbx,rax
    0x2d73103: test   rbx,rbx
    0x2d73106: je     2d73153
    0x2d73108: mov    rax,QWORD PTR [rbx]
    0x2d7310b: mov    r12,QWORD PTR [rax+0xe8]
    0x2d73112: mov    edi,0x8
    0x2d73117: call   1e72570 <operator new(unsigned long)@plt>
    0x2d7311c: mov    r15,rax
    0x2d7311f: mov    rdi,r15
    0x2d73122: call   1f76390 <GameCore::Serializer::DatabaseHashFunction::DatabaseHashFunction()@plt>
    0x2d73127: lea    rsi,[rip+0x21a54c]        # 2f8d67a <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x10a>
    0x2d7312e: mov    edx,0x1
    0x2d73133: mov    ecx,0x1
    0x2d73138: mov    rdi,rbx
    0x2d7313b: mov    r8,r15
    0x2d7313e: call   r12
    0x2d73141: mov    rdi,QWORD PTR [r14+0x8]
    0x2d73145: mov    QWORD PTR [r14+0x8],rbx
    0x2d73149: test   rdi,rdi
    0x2d7314c: je     2d73153
    0x2d7314e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d73153: cmp    QWORD PTR [r14+0x8],0x0
    0x2d73158: setne  al
    0x2d7315b: add    rsp,0x8
    0x2d7315f: pop    rbx
    0x2d73160: pop    r12
    0x2d73162: pop    r14
    0x2d73164: pop    r15
    0x2d73166: ret
    0x2d73167: mov    r14,rax
    0x2d7316a: mov    rdi,r15
    0x2d7316d: call   1e79f60 <operator delete(void*)@plt>
    0x2d73172: jmp    2d7318a
    0x2d73174: mov    r14,rax
    0x2d73177: mov    rdi,rbx
    0x2d7317a: call   1e79f60 <operator delete(void*)@plt>
    0x2d7317f: mov    rdi,r14
    0x2d73182: call   1f76d40 <_Unwind_Resume@plt>
    0x2d73187: mov    r14,rax
    0x2d7318a: mov    rdi,rbx
    0x2d7318d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d73192: mov    rdi,r14
    0x2d73195: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d730c0";
}
// XP2 pending 0x2d72fc0
void GameCore::WorldBuilder::SerializationDatabase::InitializeBootstrap() {
    /* XP2 assembly
    0x2d72fc0: push   r15
    0x2d72fc2: push   r14
    0x2d72fc4: push   r12
    0x2d72fc6: push   rbx
    0x2d72fc7: push   rax
    0x2d72fc8: mov    rbx,rdi
    0x2d72fcb: cmp    QWORD PTR [rbx+0x10],0x0
    0x2d72fd0: je     2d72fde
    0x2d72fd2: add    rsp,0x8
    0x2d72fd6: pop    rbx
    0x2d72fd7: pop    r12
    0x2d72fd9: pop    r14
    0x2d72fdb: pop    r15
    0x2d72fdd: ret
    0x2d72fde: mov    edi,0x10
    0x2d72fe3: call   1e72570 <operator new(unsigned long)@plt>
    0x2d72fe8: mov    r14,rax
    0x2d72feb: lea    rsi,[rip+0x210003]        # 2f82ff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6f5>
    0x2d72ff2: mov    rdi,r14
    0x2d72ff5: call   1ed2910 <GameCore::DatabaseLogger::DatabaseLogger(char const*)@plt>
    0x2d72ffa: lea    rdi,[rip+0x21a670]        # 2f8d671 <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x101>
    0x2d73001: mov    esi,0x46
    0x2d73006: mov    rdx,r14
    0x2d73009: call   1fb6330 <Database::CreateConnection(char const*, int, Database::IDatabaseLogger*)@plt>
    0x2d7300e: mov    r14,rax
    0x2d73011: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d73015: mov    QWORD PTR [rbx+0x10],r14
    0x2d73019: test   rdi,rdi
    0x2d7301c: je     2d73027
    0x2d7301e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d73023: mov    r14,QWORD PTR [rbx+0x10]
    0x2d73027: test   r14,r14
    0x2d7302a: je     2d72fd2
    0x2d7302c: mov    rax,QWORD PTR [r14]
    0x2d7302f: mov    r12,QWORD PTR [rax+0xe8]
    0x2d73036: mov    edi,0x8
    0x2d7303b: call   1e72570 <operator new(unsigned long)@plt>
    0x2d73040: mov    r15,rax
    0x2d73043: mov    rdi,r15
    0x2d73046: call   1f76390 <GameCore::Serializer::DatabaseHashFunction::DatabaseHashFunction()@plt>
    0x2d7304b: lea    rsi,[rip+0x21a628]        # 2f8d67a <typeinfo name for GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)::$_5+0x10a>
    0x2d73052: mov    edx,0x1
    0x2d73057: mov    ecx,0x1
    0x2d7305c: mov    rdi,r14
    0x2d7305f: mov    r8,r15
    0x2d73062: call   r12
    0x2d73065: mov    rsi,QWORD PTR [rbx+0x10]
    0x2d73069: call   1e168c0 <GameCore::WorldBuilder::SerializationDatabase::Bootstrap(Database::IDatabaseConnection1*)@plt>
    0x2d7306e: test   al,al
    0x2d73070: jne    2d72fd2
    0x2d73076: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d7307a: mov    rax,QWORD PTR [rdi]
    0x2d7307d: call   QWORD PTR [rax+0x10]
    0x2d73080: mov    rdi,QWORD PTR [rbx+0x10]
    0x2d73084: mov    QWORD PTR [rbx+0x10],0x0
    0x2d7308c: test   rdi,rdi
    0x2d7308f: je     2d72fd2
    0x2d73095: add    rsp,0x8
    0x2d73099: pop    rbx
    0x2d7309a: pop    r12
    0x2d7309c: pop    r14
    0x2d7309e: pop    r15
    0x2d730a0: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d730a5: mov    rbx,rax
    0x2d730a8: mov    rdi,r15
    0x2d730ab: jmp    2d730b3
    0x2d730ad: mov    rbx,rax
    0x2d730b0: mov    rdi,r14
    0x2d730b3: call   1e79f60 <operator delete(void*)@plt>
    0x2d730b8: mov    rdi,rbx
    0x2d730bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d72fc0";
}
#endif // XP2 scaffold

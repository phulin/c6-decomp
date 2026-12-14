
#if 0 // XP2 scaffold
// GameCore::Player::Operations::ExecuteScript
// XP2 pending 0x2b560a0
GameCore::Player::Operations::ExecuteScript::ExecuteScript() {
    /* XP2 assembly
    0x2b560a0: push   rbx
    0x2b560a1: mov    rbx,rdi
    0x2b560a4: call   1f46530 <GameCore::Player::Operations::BaseHandler::BaseHandler()@plt>
    0x2b560a9: mov    rax,QWORD PTR [rip+0xfb44d8]        # 3b0a588 <vtable for GameCore::Player::Operations::ExecuteScript+0x2b5f8>
    0x2b560b0: add    rax,0x10
    0x2b560b4: mov    QWORD PTR [rbx],rax
    0x2b560b7: mov    DWORD PTR [rbx+0x8],0xc665ad08
    0x2b560be: pop    rbx
    0x2b560bf: ret
    */
    throw "TODO: reconstruct 0x2b560a0";
}
// XP2 pending 0x2b562d0
GameCore::Player::Operations::ExecuteScript::~ExecuteScript() {
    /* XP2 assembly
    0x2b562d0: push   rbx
    0x2b562d1: mov    rbx,rdi
    0x2b562d4: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x2b562d9: mov    rdi,rbx
    0x2b562dc: pop    rbx
    0x2b562dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2b562d0";
}
// XP2 pending 0x2b561d0
bool GameCore::Player::Operations::ExecuteScript::CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2b561d0: mov    al,0x1
    0x2b561d2: ret
    */
    throw "TODO: reconstruct 0x2b561d0";
}
// XP2 pending 0x2b561e0
void GameCore::Player::Operations::ExecuteScript::Start() {
    /* XP2 assembly
    0x2b561e0: lea    rsi,[rip+0x40fd95]        # 2f65f7c <typeinfo name for GameCore::Player::Operations::BaseHandler+0x2c>
    0x2b561e7: jmp    1ee7150 <GameCore::Player::Operations::ExecuteScript::TryScriptCallback(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2b561e0";
}
// XP2 pending 0x2b561f0
bool GameCore::Player::Operations::ExecuteScript::MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const {
    /* XP2 assembly
    0x2b561f0: push   r14
    0x2b561f2: push   rbx
    0x2b561f3: push   rax
    0x2b561f4: mov    rbx,rcx
    0x2b561f7: mov    r14,rdx
    0x2b561fa: test   rbx,rbx
    0x2b561fd: je     2b56229
    0x2b561ff: mov    rdx,r14
    0x2b56202: mov    rcx,rbx
    0x2b56205: call   1e1f500 <GameCore::Player::Operations::BaseHandler::MakeRequest(GameCore::PlayerTypes, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*) const@plt>
    0x2b5620a: test   al,al
    0x2b5620c: je     2b56229
    0x2b5620e: mov    rdi,rbx
    0x2b56211: call   1e28fc0 <GameCore::Player::Operations::Request::EditParameters()@plt>
    0x2b56216: mov    rcx,QWORD PTR [rax]
    0x2b56219: mov    rdi,rax
    0x2b5621c: mov    rsi,r14
    0x2b5621f: call   QWORD PTR [rcx+0x1c0]
    0x2b56225: mov    al,0x1
    0x2b56227: jmp    2b5622b
    0x2b56229: xor    eax,eax
    0x2b5622b: add    rsp,0x8
    0x2b5622f: pop    rbx
    0x2b56230: pop    r14
    0x2b56232: ret
    */
    throw "TODO: reconstruct 0x2b561f0";
}
// XP2 pending 0x2b56240
bool GameCore::Player::Operations::ExecuteScript::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2b56240: mov    al,0x1
    0x2b56242: ret
    */
    throw "TODO: reconstruct 0x2b56240";
}
// XP2 pending 0x2b56250
bool GameCore::Player::Operations::ExecuteScript::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2b56250: mov    al,0x1
    0x2b56252: ret
    */
    throw "TODO: reconstruct 0x2b56250";
}
// XP2 pending 0x2b56260
GameCore::Player::Operations::BaseHandler * GameCore::Player::Operations::ExecuteScript::Create() {
    /* XP2 assembly
    0x2b56260: push   rbp
    0x2b56261: push   r14
    0x2b56263: push   rbx
    0x2b56264: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2b56269: mov    ebp,eax
    0x2b5626b: lea    rdx,[rip+0x40fd12]        # 2f65f84 <typeinfo name for GameCore::Player::Operations::BaseHandler+0x34>
    0x2b56272: mov    edi,0x58
    0x2b56277: mov    ecx,0x64
    0x2b5627c: mov    r8d,0x33
    0x2b56282: xor    r9d,r9d
    0x2b56285: mov    esi,ebp
    0x2b56287: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2b5628c: mov    rbx,rax
    0x2b5628f: mov    rdi,rbx
    0x2b56292: call   1f96740 <GameCore::Player::Operations::ExecuteScript::ExecuteScript()@plt>
    0x2b56297: mov    rax,rbx
    0x2b5629a: pop    rbx
    0x2b5629b: pop    r14
    0x2b5629d: pop    rbp
    0x2b5629e: ret
    0x2b5629f: mov    r14,rax
    0x2b562a2: lea    rdx,[rip+0x40fcdb]        # 2f65f84 <typeinfo name for GameCore::Player::Operations::BaseHandler+0x34>
    0x2b562a9: mov    ecx,0x64
    0x2b562ae: mov    r8d,0x33
    0x2b562b4: xor    r9d,r9d
    0x2b562b7: mov    rdi,rbx
    0x2b562ba: mov    esi,ebp
    0x2b562bc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2b562c1: mov    rdi,r14
    0x2b562c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2b56260";
}
// XP2 pending 0x2b560c0
bool GameCore::Player::Operations::ExecuteScript::TryScriptCallback(const char * sCallbackFunctionTypeName) {
    /* XP2 assembly
    0x2b560c0: push   r15
    0x2b560c2: push   r14
    0x2b560c4: push   r13
    0x2b560c6: push   r12
    0x2b560c8: push   rbx
    0x2b560c9: sub    rsp,0x10
    0x2b560cd: mov    rbx,rsi
    0x2b560d0: mov    r15,rdi
    0x2b560d3: lea    r13,[r15+0x10]
    0x2b560d7: mov    rdi,r13
    0x2b560da: call   1f093b0 <Data::TypedVariantKeyedContainer::GetManager()@plt>
    0x2b560df: mov    rcx,QWORD PTR [rax]
    0x2b560e2: mov    rdi,rax
    0x2b560e5: mov    rsi,rbx
    0x2b560e8: call   QWORD PTR [rcx+0x10]
    0x2b560eb: mov    rdi,r13
    0x2b560ee: mov    esi,eax
    0x2b560f0: call   1eea420 <Data::TypedVariantVectorMap::FindVariant(unsigned int)@plt>
    0x2b560f5: test   rax,rax
    0x2b560f8: je     2b5612a
    0x2b560fa: mov    rdi,rax
    0x2b560fd: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x2b56102: mov    rdi,rax
    0x2b56105: call   1f89400 <Data::ArrayVariant::operator char const*() const@plt>
    0x2b5610a: lea    rbx,[rsp+0x8]
    0x2b5610f: mov    rdi,rbx
    0x2b56112: mov    rsi,rax
    0x2b56115: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x2b5611a: mov    rdi,rbx
    0x2b5611d: call   1f45e10 <String::Base<(String::Encoding)1>::IsEmpty() const@plt>
    0x2b56122: test   al,al
    0x2b56124: je     2b5612e
    0x2b56126: xor    ebx,ebx
    0x2b56128: jmp    2b5619c
    0x2b5612a: xor    ebx,ebx
    0x2b5612c: jmp    2b561a6
    0x2b5612e: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2b56133: mov    r14,rax
    0x2b56136: mov    rax,QWORD PTR [r14]
    0x2b56139: mov    rdi,r14
    0x2b5613c: call   QWORD PTR [rax+0x38]
    0x2b5613f: mov    r12,rax
    0x2b56142: mov    rax,QWORD PTR [r12]
    0x2b56146: mov    esi,DWORD PTR [r15+0xc]
    0x2b5614a: mov    rdi,r12
    0x2b5614d: call   QWORD PTR [rax+0x20]
    0x2b56150: mov    rax,QWORD PTR [r12]
    0x2b56154: mov    rdi,r12
    0x2b56157: mov    rsi,r13
    0x2b5615a: call   QWORD PTR [rax+0x40]
    0x2b5615d: mov    BYTE PTR [rsp+0x7],0x0
    0x2b56162: lea    rdi,[rsp+0x8]
    0x2b56167: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2b5616c: lea    rcx,[rsp+0x7]
    0x2b56171: mov    rdi,r14
    0x2b56174: mov    rsi,rax
    0x2b56177: mov    rdx,r12
    0x2b5617a: call   1e970e0 <GameCore::Lua::Utility::CallHook(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, bool&)@plt>
    0x2b5617f: test   al,al
    0x2b56181: je     2b56188
    0x2b56183: mov    BYTE PTR [rsp+0x7],0x1
    0x2b56188: mov    rax,QWORD PTR [r14]
    0x2b5618b: mov    rdi,r14
    0x2b5618e: mov    rsi,r12
    0x2b56191: call   QWORD PTR [rax+0x48]
    0x2b56194: cmp    BYTE PTR [rsp+0x7],0x0
    0x2b56199: setne  bl
    0x2b5619c: lea    rdi,[rsp+0x8]
    0x2b561a1: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2b561a6: mov    eax,ebx
    0x2b561a8: add    rsp,0x10
    0x2b561ac: pop    rbx
    0x2b561ad: pop    r12
    0x2b561af: pop    r13
    0x2b561b1: pop    r14
    0x2b561b3: pop    r15
    0x2b561b5: ret
    0x2b561b6: jmp    2b561ba
    0x2b561b8: jmp    2b561ba
    0x2b561ba: mov    rbx,rax
    0x2b561bd: lea    rdi,[rsp+0x8]
    0x2b561c2: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2b561c7: mov    rdi,rbx
    0x2b561ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2b560c0";
}
#endif // XP2 scaffold

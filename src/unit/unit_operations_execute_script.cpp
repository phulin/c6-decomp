
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExecuteScript
// XP2 pending 0x2d9d740
GameCore::Unit::Operations::ExecuteScript::~ExecuteScript() {
    /* XP2 assembly
    0x2d9d740: push   rbx
    0x2d9d741: mov    rbx,rdi
    0x2d9d744: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9d749: mov    rdi,rbx
    0x2d9d74c: pop    rbx
    0x2d9d74d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9d740";
}
// XP2 pending 0x2d9d0c0
void GameCore::Unit::Operations::ExecuteScript::Register() {
    /* XP2 assembly
    0x2d9d0c0: push   r14
    0x2d9d0c2: push   rbx
    0x2d9d0c3: push   rax
    0x2d9d0c4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d9d0c9: mov    rbx,rax
    0x2d9d0cc: mov    rax,QWORD PTR [rbx]
    0x2d9d0cf: mov    r14,QWORD PTR [rax+0xb8]
    0x2d9d0d6: call   1e8be30 <GameCore::Unit::Operations::ExecuteScript::Create()@plt>
    0x2d9d0db: mov    rdi,rbx
    0x2d9d0de: mov    rsi,rax
    0x2d9d0e1: mov    rax,r14
    0x2d9d0e4: add    rsp,0x8
    0x2d9d0e8: pop    rbx
    0x2d9d0e9: pop    r14
    0x2d9d0eb: jmp    rax
    */
    throw "TODO: reconstruct 0x2d9d0c0";
}
// XP2 pending 0x2d9d0f0
GameCore::Unit::Operations::ExecuteScript * GameCore::Unit::Operations::ExecuteScript::Create() {
    /* XP2 assembly
    0x2d9d0f0: push   rbx
    0x2d9d0f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d9d0f6: lea    rdx,[rip+0x1f8ba2]        # 2f95c9f <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0x2f>
    0x2d9d0fd: mov    edi,0x18
    0x2d9d102: mov    ecx,0x1e
    0x2d9d107: mov    r8d,0x33
    0x2d9d10d: xor    r9d,r9d
    0x2d9d110: mov    esi,eax
    0x2d9d112: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d9d117: mov    rbx,rax
    0x2d9d11a: mov    rdi,rbx
    0x2d9d11d: call   1e59e70 <GameCore::Unit::Operations::ExecuteScript::ExecuteScript()@plt>
    0x2d9d122: mov    rax,rbx
    0x2d9d125: pop    rbx
    0x2d9d126: ret
    */
    throw "TODO: reconstruct 0x2d9d0f0";
}
// XP2 pending 0x2d9d630
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::ExecuteScript::GetOperationHash() {
    /* XP2 assembly
    0x2d9d630: mov    eax,0xa590ba46
    0x2d9d635: ret
    */
    throw "TODO: reconstruct 0x2d9d630";
}
// XP2 pending 0x2d9d130
GameCore::UnitOperationTypes GameCore::Unit::Operations::ExecuteScript::GetOperationType() {
    /* XP2 assembly
    0x2d9d130: push   r14
    0x2d9d132: push   rbx
    0x2d9d133: push   rax
    0x2d9d134: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9d139: mov    rbx,rax
    0x2d9d13c: mov    rax,QWORD PTR [rbx]
    0x2d9d13f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9d146: call   1f690c0 <GameCore::Unit::Operations::ExecuteScript::GetOperationHash()@plt>
    0x2d9d14b: mov    rdi,rbx
    0x2d9d14e: mov    esi,eax
    0x2d9d150: mov    rax,r14
    0x2d9d153: add    rsp,0x8
    0x2d9d157: pop    rbx
    0x2d9d158: pop    r14
    0x2d9d15a: jmp    rax
    */
    throw "TODO: reconstruct 0x2d9d130";
}
// XP2 pending 0x2d9d210
GameCore::Unit::Operations::ExecuteScript::ExecuteScript() {
    /* XP2 assembly
    0x2d9d210: push   rbx
    0x2d9d211: mov    rbx,rdi
    0x2d9d214: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2d9d219: mov    rax,QWORD PTR [rip+0xd69290]        # 3b064b0 <vtable for GameCore::Unit::Operations::ExecuteScript+0x76d0>
    0x2d9d220: add    rax,0x10
    0x2d9d224: mov    QWORD PTR [rbx],rax
    0x2d9d227: call   1f690c0 <GameCore::Unit::Operations::ExecuteScript::GetOperationHash()@plt>
    0x2d9d22c: mov    DWORD PTR [rbx+0xc],eax
    0x2d9d22f: pop    rbx
    0x2d9d230: ret
    */
    throw "TODO: reconstruct 0x2d9d210";
}
// XP2 pending 0x2d9d240
bool GameCore::Unit::Operations::ExecuteScript::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d9d240: push   rbx
    0x2d9d241: mov    rbx,rsi
    0x2d9d244: test   rbx,rbx
    0x2d9d247: je     2d9d27a
    0x2d9d249: mov    rdi,rbx
    0x2d9d24c: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2d9d251: test   rax,rax
    0x2d9d254: je     2d9d27a
    0x2d9d256: mov    rdi,rbx
    0x2d9d259: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2d9d25e: test   al,al
    0x2d9d260: je     2d9d271
    0x2d9d262: mov    rdi,rbx
    0x2d9d265: call   1ea3730 <GameCore::Unit::CInstance::GetActivityType() const@plt>
    0x2d9d26a: cmp    eax,0x6b25012e
    0x2d9d26f: jne    2d9d27a
    0x2d9d271: mov    rdi,rbx
    0x2d9d274: pop    rbx
    0x2d9d275: jmp    1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2d9d27a: xor    eax,eax
    0x2d9d27c: pop    rbx
    0x2d9d27d: ret
    */
    throw "TODO: reconstruct 0x2d9d240";
}
// XP2 pending 0x2d9d280
void GameCore::Unit::Operations::ExecuteScript::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2d9d280: push   r15
    0x2d9d282: push   r14
    0x2d9d284: push   r13
    0x2d9d286: push   r12
    0x2d9d288: push   rbx
    0x2d9d289: sub    rsp,0x60
    0x2d9d28d: mov    r14,rcx
    0x2d9d290: mov    r12,rdx
    0x2d9d293: mov    r15,rsi
    0x2d9d296: mov    rbx,rdi
    0x2d9d299: mov    QWORD PTR [rbx+0x10],0xffffffffffffffff
    0x2d9d2a1: mov    rax,QWORD PTR [rbx]
    0x2d9d2a4: mov    rsi,QWORD PTR [r12+0x8]
    0x2d9d2a9: call   QWORD PTR [rax+0x90]
    0x2d9d2af: lea    rsi,[rax+0x10]
    0x2d9d2b3: lea    r13,[rsp+0x8]
    0x2d9d2b8: mov    rdi,r13
    0x2d9d2bb: call   1f01330 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap const&)@plt>
    0x2d9d2c0: mov    rdi,r13
    0x2d9d2c3: call   1f093b0 <Data::TypedVariantKeyedContainer::GetManager()@plt>
    0x2d9d2c8: mov    rcx,QWORD PTR [rax]
    0x2d9d2cb: lea    rsi,[rip+0x1f8a36]        # 2f95d08 <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0x98>
    0x2d9d2d2: mov    rdi,rax
    0x2d9d2d5: call   QWORD PTR [rcx+0x10]
    0x2d9d2d8: lea    rdi,[rsp+0x8]
    0x2d9d2dd: mov    esi,eax
    0x2d9d2df: call   1ee7910 <Data::TypedVariantMap::FindVariant(unsigned int)@plt>
    0x2d9d2e4: test   rax,rax
    0x2d9d2e7: je     2d9d303
    0x2d9d2e9: mov    rdi,rax
    0x2d9d2ec: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x2d9d2f1: mov    rdi,rax
    0x2d9d2f4: call   1f3ae00 <Data::ArrayVariant::operator int() const@plt>
    0x2d9d2f9: mov    DWORD PTR [rbx+0x10],eax
    0x2d9d2fc: mov    DWORD PTR [rbx+0x14],0x0
    0x2d9d303: lea    rcx,[rip+0x1c8c72]        # 2f65f7c <typeinfo name for GameCore::Player::Operations::BaseHandler+0x2c>
    0x2d9d30a: mov    rdi,rbx
    0x2d9d30d: mov    rsi,r15
    0x2d9d310: mov    rdx,r12
    0x2d9d313: call   1f2c080 <GameCore::Unit::Operations::ExecuteScript::TryScriptCallback(GameCore::Unit::Instance*, GameCore::Unit::Operations::Node const&, char const*)@plt>
    0x2d9d318: mov    rdi,rbx
    0x2d9d31b: mov    rsi,r15
    0x2d9d31e: mov    rdx,r12
    0x2d9d321: mov    rcx,r14
    0x2d9d324: call   1f33880 <GameCore::Unit::Operations::BaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Operations::Node const&, GameCore::Unit::Operations::StartData&)@plt>
    0x2d9d329: lea    rdi,[rsp+0x8]
    0x2d9d32e: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d9d333: add    rsp,0x60
    0x2d9d337: pop    rbx
    0x2d9d338: pop    r12
    0x2d9d33a: pop    r13
    0x2d9d33c: pop    r14
    0x2d9d33e: pop    r15
    0x2d9d340: ret
    0x2d9d341: jmp    2d9d343
    0x2d9d343: mov    rbx,rax
    0x2d9d346: lea    rdi,[rsp+0x8]
    0x2d9d34b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d9d350: mov    rdi,rbx
    0x2d9d353: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d9d280";
}
// XP2 pending 0x2d9d4f0
bool GameCore::Unit::Operations::ExecuteScript::Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData) {
    /* XP2 assembly
    0x2d9d4f0: push   r15
    0x2d9d4f2: push   r14
    0x2d9d4f4: push   r12
    0x2d9d4f6: push   rbx
    0x2d9d4f7: push   rax
    0x2d9d4f8: mov    r14,rcx
    0x2d9d4fb: mov    r15,rdx
    0x2d9d4fe: mov    r12,rsi
    0x2d9d501: mov    rbx,rdi
    0x2d9d504: lea    rcx,[rip+0x1f880a]        # 2f95d15 <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0xa5>
    0x2d9d50b: call   1f2c080 <GameCore::Unit::Operations::ExecuteScript::TryScriptCallback(GameCore::Unit::Instance*, GameCore::Unit::Operations::Node const&, char const*)@plt>
    0x2d9d510: mov    rdi,rbx
    0x2d9d513: mov    rsi,r12
    0x2d9d516: mov    rdx,r15
    0x2d9d519: mov    rcx,r14
    0x2d9d51c: add    rsp,0x8
    0x2d9d520: pop    rbx
    0x2d9d521: pop    r12
    0x2d9d523: pop    r14
    0x2d9d525: pop    r15
    0x2d9d527: jmp    1e909c0 <GameCore::Unit::Operations::BaseHandler::Update(GameCore::Unit::Instance*, GameCore::Unit::Operations::Node const&, GameCore::Unit::Operations::ProcessingData&)@plt>
    */
    throw "TODO: reconstruct 0x2d9d4f0";
}
// XP2 pending 0x2d9d530
bool GameCore::Unit::Operations::ExecuteScript::CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData) {
    /* XP2 assembly
    0x2d9d530: push   rbx
    0x2d9d531: mov    rbx,rsi
    0x2d9d534: mov    eax,DWORD PTR [rdi+0x10]
    0x2d9d537: test   eax,eax
    0x2d9d539: jle    2d9d540
    0x2d9d53b: cmp    DWORD PTR [rdi+0x14],eax
    0x2d9d53e: jge    2d9d548
    0x2d9d540: mov    WORD PTR [rcx+0x10],0x100
    0x2d9d546: jmp    2d9d574
    0x2d9d548: mov    BYTE PTR [rcx+0x10],0x1
    0x2d9d54c: lea    rcx,[rip+0x1f87cb]        # 2f95d1e <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0xae>
    0x2d9d553: mov    rsi,rbx
    0x2d9d556: call   1f2c080 <GameCore::Unit::Operations::ExecuteScript::TryScriptCallback(GameCore::Unit::Instance*, GameCore::Unit::Operations::Node const&, char const*)@plt>
    0x2d9d55b: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d9d560: mov    rcx,QWORD PTR [rax]
    0x2d9d563: mov    edx,0x6b25012e
    0x2d9d568: mov    rdi,rax
    0x2d9d56b: mov    rsi,rbx
    0x2d9d56e: call   QWORD PTR [rcx+0xc8]
    0x2d9d574: xor    eax,eax
    0x2d9d576: pop    rbx
    0x2d9d577: ret
    */
    throw "TODO: reconstruct 0x2d9d530";
}
// XP2 pending 0x2d9d580
bool GameCore::Unit::Operations::ExecuteScript::TurnStartCheck(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2d9d580: cmp    DWORD PTR [rdi+0x10],0x0
    0x2d9d584: jle    2d9d58a
    0x2d9d586: add    DWORD PTR [rdi+0x14],0x1
    0x2d9d58a: xor    eax,eax
    0x2d9d58c: ret
    */
    throw "TODO: reconstruct 0x2d9d580";
}
// XP2 pending 0x2d9d590
GameCore::SharedParameters::InstanceRef GameCore::Unit::Operations::ExecuteScript::MakeParameters() const {
    /* XP2 assembly
    0x2d9d590: push   rbp
    0x2d9d591: push   r14
    0x2d9d593: push   rbx
    0x2d9d594: mov    rbx,rdi
    0x2d9d597: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d9d59c: mov    r14d,eax
    0x2d9d59f: lea    rdx,[rip+0x1f86f9]        # 2f95c9f <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0x2f>
    0x2d9d5a6: mov    edi,0x68
    0x2d9d5ab: mov    ecx,0x9c
    0x2d9d5b0: mov    r8d,0x33
    0x2d9d5b6: xor    r9d,r9d
    0x2d9d5b9: mov    esi,r14d
    0x2d9d5bc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d9d5c1: mov    rbp,rax
    0x2d9d5c4: xorps  xmm0,xmm0
    0x2d9d5c7: movups XMMWORD PTR [rbp+0x50],xmm0
    0x2d9d5cb: movups XMMWORD PTR [rbp+0x40],xmm0
    0x2d9d5cf: movups XMMWORD PTR [rbp+0x30],xmm0
    0x2d9d5d3: movups XMMWORD PTR [rbp+0x20],xmm0
    0x2d9d5d7: movups XMMWORD PTR [rbp+0x10],xmm0
    0x2d9d5db: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d9d5df: mov    QWORD PTR [rbp+0x60],0x0
    0x2d9d5e7: mov    rdi,rbp
    0x2d9d5ea: call   1f8c610 <GameCore::Unit::Operations::ExecuteScript::ClassParameters::ClassParameters()@plt>
    0x2d9d5ef: xor    edx,edx
    0x2d9d5f1: mov    rdi,rbx
    0x2d9d5f4: mov    rsi,rbp
    0x2d9d5f7: call   1f47fa0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::Unit::Operations::ExecuteScript::ClassParameters>(GameCore::Unit::Operations::ExecuteScript::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::Unit::Operations::ExecuteScript::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d9d5fc: mov    rax,rbx
    0x2d9d5ff: pop    rbx
    0x2d9d600: pop    r14
    0x2d9d602: pop    rbp
    0x2d9d603: ret
    0x2d9d604: mov    rbx,rax
    0x2d9d607: lea    rdx,[rip+0x1f8691]        # 2f95c9f <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0x2f>
    0x2d9d60e: mov    ecx,0x9c
    0x2d9d613: mov    r8d,0x33
    0x2d9d619: xor    r9d,r9d
    0x2d9d61c: mov    rdi,rbp
    0x2d9d61f: mov    esi,r14d
    0x2d9d622: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d9d627: mov    rdi,rbx
    0x2d9d62a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d9d590";
}
// XP2 pending 0x2d9d760
GameCore::Unit::Operations::ExecuteScript::ClassParameters * GameCore::Unit::Operations::ExecuteScript::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2d9d760: mov    rax,rsi
    0x2d9d763: ret
    */
    throw "TODO: reconstruct 0x2d9d760";
}
// XP2 pending 0x2d9d770
const GameCore::Unit::Operations::ExecuteScript::ClassParameters * GameCore::Unit::Operations::ExecuteScript::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2d9d770: mov    rax,rsi
    0x2d9d773: ret
    */
    throw "TODO: reconstruct 0x2d9d770";
}
// XP2 pending 0x2d9d360
bool GameCore::Unit::Operations::ExecuteScript::TryScriptCallback(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, const char * sCallbackFunctionName) {
    /* XP2 assembly
    0x2d9d360: push   r15
    0x2d9d362: push   r14
    0x2d9d364: push   r13
    0x2d9d366: push   r12
    0x2d9d368: push   rbx
    0x2d9d369: sub    rsp,0x20
    0x2d9d36d: mov    r15,rcx
    0x2d9d370: mov    r14,rsi
    0x2d9d373: mov    rax,QWORD PTR [rdi]
    0x2d9d376: mov    rsi,QWORD PTR [rdx+0x8]
    0x2d9d37a: call   QWORD PTR [rax+0x90]
    0x2d9d380: mov    rbx,rax
    0x2d9d383: lea    r13,[rbx+0x10]
    0x2d9d387: mov    rax,QWORD PTR [rbx+0x10]
    0x2d9d38b: mov    rdi,r13
    0x2d9d38e: call   QWORD PTR [rax+0x28]
    0x2d9d391: mov    rcx,QWORD PTR [rax]
    0x2d9d394: mov    rdi,rax
    0x2d9d397: mov    rsi,r15
    0x2d9d39a: call   QWORD PTR [rcx+0x10]
    0x2d9d39d: mov    rcx,QWORD PTR [rbx+0x10]
    0x2d9d3a1: mov    rdi,r13
    0x2d9d3a4: mov    esi,eax
    0x2d9d3a6: call   QWORD PTR [rcx+0x60]
    0x2d9d3a9: test   rax,rax
    0x2d9d3ac: je     2d9d3e1
    0x2d9d3ae: mov    rdi,rax
    0x2d9d3b1: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x2d9d3b6: mov    rdi,rax
    0x2d9d3b9: call   1f89400 <Data::ArrayVariant::operator char const*() const@plt>
    0x2d9d3be: lea    rbx,[rsp+0x10]
    0x2d9d3c3: mov    rdi,rbx
    0x2d9d3c6: mov    rsi,rax
    0x2d9d3c9: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x2d9d3ce: mov    rdi,rbx
    0x2d9d3d1: call   1f45e10 <String::Base<(String::Encoding)1>::IsEmpty() const@plt>
    0x2d9d3d6: test   al,al
    0x2d9d3d8: je     2d9d3e8
    0x2d9d3da: xor    ebx,ebx
    0x2d9d3dc: jmp    2d9d4b7
    0x2d9d3e1: xor    ebx,ebx
    0x2d9d3e3: jmp    2d9d4c1
    0x2d9d3e8: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d9d3ed: mov    r15,rax
    0x2d9d3f0: mov    rax,QWORD PTR [r15]
    0x2d9d3f3: mov    rdi,r15
    0x2d9d3f6: call   QWORD PTR [rax+0x38]
    0x2d9d3f9: mov    r12,rax
    0x2d9d3fc: mov    rax,QWORD PTR [r12]
    0x2d9d400: mov    rbx,QWORD PTR [rax+0x20]
    0x2d9d404: mov    rdi,r14
    0x2d9d407: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9d40c: mov    rdi,r12
    0x2d9d40f: mov    esi,eax
    0x2d9d411: call   rbx
    0x2d9d413: mov    rax,QWORD PTR [r12]
    0x2d9d417: mov    rbx,QWORD PTR [rax+0x20]
    0x2d9d41b: mov    rdi,r14
    0x2d9d41e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2d9d423: mov    rdi,r12
    0x2d9d426: mov    esi,eax
    0x2d9d428: call   rbx
    0x2d9d42a: mov    rax,QWORD PTR [r12]
    0x2d9d42e: mov    rdi,r12
    0x2d9d431: mov    rsi,r13
    0x2d9d434: call   QWORD PTR [rax+0x40]
    0x2d9d437: mov    BYTE PTR [rsp+0xf],0x0
    0x2d9d43c: mov    rax,QWORD PTR [r15]
    0x2d9d43f: mov    rbx,QWORD PTR [rax+0x60]
    0x2d9d443: lea    rdi,[rsp+0x10]
    0x2d9d448: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d9d44d: lea    rcx,[rsp+0xf]
    0x2d9d452: mov    rdi,r15
    0x2d9d455: mov    rsi,rax
    0x2d9d458: mov    rdx,r12
    0x2d9d45b: call   rbx
    0x2d9d45d: test   al,al
    0x2d9d45f: je     2d9d4a3
    0x2d9d461: mov    rdi,r14
    0x2d9d464: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9d469: mov    edi,eax
    0x2d9d46b: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2d9d470: test   al,al
    0x2d9d472: je     2d9d4a3
    0x2d9d474: lea    rdi,[rsp+0x18]
    0x2d9d479: mov    esi,0xb6b48d9c
    0x2d9d47e: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d9d483: mov    rdi,r14
    0x2d9d486: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d9d48b: mov    ebx,eax
    0x2d9d48d: mov    rdi,r14
    0x2d9d490: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d9d495: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d9d49a: mov    esi,ebx
    0x2d9d49c: mov    edx,eax
    0x2d9d49e: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2d9d4a3: mov    rax,QWORD PTR [r15]
    0x2d9d4a6: mov    rdi,r15
    0x2d9d4a9: mov    rsi,r12
    0x2d9d4ac: call   QWORD PTR [rax+0x48]
    0x2d9d4af: cmp    BYTE PTR [rsp+0xf],0x0
    0x2d9d4b4: setne  bl
    0x2d9d4b7: lea    rdi,[rsp+0x10]
    0x2d9d4bc: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d9d4c1: mov    eax,ebx
    0x2d9d4c3: add    rsp,0x20
    0x2d9d4c7: pop    rbx
    0x2d9d4c8: pop    r12
    0x2d9d4ca: pop    r13
    0x2d9d4cc: pop    r14
    0x2d9d4ce: pop    r15
    0x2d9d4d0: ret
    0x2d9d4d1: jmp    2d9d4d5
    0x2d9d4d3: jmp    2d9d4d5
    0x2d9d4d5: mov    rbx,rax
    0x2d9d4d8: lea    rdi,[rsp+0x10]
    0x2d9d4dd: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d9d4e2: mov    rdi,rbx
    0x2d9d4e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d9d360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExecuteScript::ClassParameters
// XP2 pending 0x2d9d640
GameCore::Unit::Operations::ExecuteScript::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2d9d640: push   r14
    0x2d9d642: push   rbx
    0x2d9d643: push   rax
    0x2d9d644: mov    rbx,rdi
    0x2d9d647: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d9d64c: mov    rax,QWORD PTR [rip+0xd812a5]        # 3b1e8f8 <vtable for GameCore::Unit::Operations::ExecuteScript::ClassParameters+0x1fa40>
    0x2d9d653: add    rax,0x10
    0x2d9d657: mov    QWORD PTR [rbx],rax
    0x2d9d65a: lea    rdi,[rbx+0x10]
    0x2d9d65e: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d9d663: add    rsp,0x8
    0x2d9d667: pop    rbx
    0x2d9d668: pop    r14
    0x2d9d66a: ret
    0x2d9d66b: mov    r14,rax
    0x2d9d66e: mov    rdi,rbx
    0x2d9d671: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d9d676: mov    rdi,r14
    0x2d9d679: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d9d640";
}
// XP2 pending 0x2d9d6f0
GameCore::Unit::Operations::ExecuteScript::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d9d6f0: push   rbx
    0x2d9d6f1: mov    rbx,rdi
    0x2d9d6f4: mov    rax,QWORD PTR [rip+0xd811fd]        # 3b1e8f8 <vtable for GameCore::Unit::Operations::ExecuteScript::ClassParameters+0x1fa40>
    0x2d9d6fb: add    rax,0x10
    0x2d9d6ff: mov    QWORD PTR [rbx],rax
    0x2d9d702: lea    rdi,[rbx+0x10]
    0x2d9d706: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d9d70b: mov    rdi,rbx
    0x2d9d70e: pop    rbx
    0x2d9d70f: jmp    1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d9d6f0";
}
// XP2 pending 0x2d9d720
GameCore::Unit::Operations::ExecuteScript::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d9d720: push   rbx
    0x2d9d721: mov    rbx,rdi
    0x2d9d724: call   1f40960 <GameCore::Unit::Operations::ExecuteScript::ClassParameters::~ClassParameters()@plt>
    0x2d9d729: mov    rdi,rbx
    0x2d9d72c: pop    rbx
    0x2d9d72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9d720";
}
// XP2 pending 0x2d9d1b0
bool GameCore::Unit::Operations::ExecuteScript::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d9d1b0: push   r14
    0x2d9d1b2: push   rbx
    0x2d9d1b3: push   rax
    0x2d9d1b4: mov    r14,rsi
    0x2d9d1b7: mov    rbx,rdi
    0x2d9d1ba: lea    rsi,[rsp+0x4]
    0x2d9d1bf: mov    rdi,r14
    0x2d9d1c2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d9d1c7: lea    rsi,[rbx+0x8]
    0x2d9d1cb: mov    rdi,r14
    0x2d9d1ce: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d9d1d3: add    rbx,0x10
    0x2d9d1d7: xor    edx,edx
    0x2d9d1d9: mov    rdi,rbx
    0x2d9d1dc: mov    rsi,r14
    0x2d9d1df: call   1f927b0 <Data::TypedVariantKeyedContainer::Unserialize(Serialization::IStream&, Data::TypedVariantManager*)@plt>
    0x2d9d1e4: mov    al,0x1
    0x2d9d1e6: add    rsp,0x8
    0x2d9d1ea: pop    rbx
    0x2d9d1eb: pop    r14
    0x2d9d1ed: ret
    */
    throw "TODO: reconstruct 0x2d9d1b0";
}
// XP2 pending 0x2d9d160
bool GameCore::Unit::Operations::ExecuteScript::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d9d160: push   r14
    0x2d9d162: push   rbx
    0x2d9d163: push   rax
    0x2d9d164: mov    r14,rsi
    0x2d9d167: mov    rbx,rdi
    0x2d9d16a: lea    rsi,[rip+0x1f8bbf]        # 2f95d30 <GameCore::Unit::Operations::CurrentVersion>
    0x2d9d171: mov    rdi,r14
    0x2d9d174: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d9d179: lea    rsi,[rbx+0x8]
    0x2d9d17d: mov    rdi,r14
    0x2d9d180: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d9d185: add    rbx,0x10
    0x2d9d189: mov    edx,0x1
    0x2d9d18e: mov    rdi,rbx
    0x2d9d191: mov    rsi,r14
    0x2d9d194: call   1eeaae0 <Data::TypedVariantMap::Serialize(Serialization::OStream&, Data::VariantSerializationOptions) const@plt>
    0x2d9d199: mov    al,0x1
    0x2d9d19b: add    rsp,0x8
    0x2d9d19f: pop    rbx
    0x2d9d1a0: pop    r14
    0x2d9d1a2: ret
    */
    throw "TODO: reconstruct 0x2d9d160";
}
// XP2 pending 0x2d9d1f0
bool GameCore::Unit::Operations::ExecuteScript::ClassParameters::Read(const Data::TypedVariantMap & kInParameters) {
    /* XP2 assembly
    0x2d9d1f0: push   rax
    0x2d9d1f1: add    rdi,0x10
    0x2d9d1f5: xor    edx,edx
    0x2d9d1f7: xor    ecx,ecx
    0x2d9d1f9: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x2d9d1fe: mov    al,0x1
    0x2d9d200: pop    rcx
    0x2d9d201: ret
    */
    throw "TODO: reconstruct 0x2d9d1f0";
}
#endif // XP2 scaffold

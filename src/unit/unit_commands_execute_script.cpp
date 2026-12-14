
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ExecuteScript
// XP2 pending 0x2d80c20
GameCore::Unit::Commands::ExecuteScript::~ExecuteScript() {
    /* XP2 assembly
    0x2d80c20: push   rbx
    0x2d80c21: mov    rbx,rdi
    0x2d80c24: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d80c29: mov    rdi,rbx
    0x2d80c2c: pop    rbx
    0x2d80c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d80c20";
}
// XP2 pending 0x2d80610
void GameCore::Unit::Commands::ExecuteScript::Register() {
    /* XP2 assembly
    0x2d80610: push   r14
    0x2d80612: push   rbx
    0x2d80613: sub    rsp,0x68
    0x2d80617: xorps  xmm0,xmm0
    0x2d8061a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8061f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d80624: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d80629: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8062e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d80633: movaps XMMWORD PTR [rsp],xmm0
    0x2d80637: mov    QWORD PTR [rsp+0x60],0x0
    0x2d80640: mov    rdi,rsp
    0x2d80643: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d80648: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8064d: mov    rbx,rax
    0x2d80650: mov    rax,QWORD PTR [rbx]
    0x2d80653: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8065a: call   1f1bd90 <GameCore::Unit::Commands::ExecuteScript::Create()@plt>
    0x2d8065f: mov    rdi,rbx
    0x2d80662: mov    rsi,rax
    0x2d80665: call   r14
    0x2d80668: mov    rdi,rsp
    0x2d8066b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d80670: add    rsp,0x68
    0x2d80674: pop    rbx
    0x2d80675: pop    r14
    0x2d80677: ret
    0x2d80678: mov    rbx,rax
    0x2d8067b: mov    rdi,rsp
    0x2d8067e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d80683: mov    rdi,rbx
    0x2d80686: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d80610";
}
// XP2 pending 0x2d80690
GameCore::Unit::Commands::ExecuteScript * GameCore::Unit::Commands::ExecuteScript::Create() {
    /* XP2 assembly
    0x2d80690: push   rbx
    0x2d80691: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d80696: lea    rdx,[rip+0x211501]        # 2f91b9e <typeinfo name for GameCore::Unit::Commands::DistrictProduction+0x2e>
    0x2d8069d: mov    edi,0x10
    0x2d806a2: mov    ecx,0x16
    0x2d806a7: mov    r8d,0x33
    0x2d806ad: xor    r9d,r9d
    0x2d806b0: mov    esi,eax
    0x2d806b2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d806b7: mov    rbx,rax
    0x2d806ba: mov    rdi,rbx
    0x2d806bd: call   1f9ddc0 <GameCore::Unit::Commands::ExecuteScript::ExecuteScript()@plt>
    0x2d806c2: mov    rax,rbx
    0x2d806c5: pop    rbx
    0x2d806c6: ret
    */
    throw "TODO: reconstruct 0x2d80690";
}
// XP2 pending 0x2d80810
GameCore::Unit::Commands::ExecuteScript::ExecuteScript() {
    /* XP2 assembly
    0x2d80810: push   rbx
    0x2d80811: mov    rbx,rdi
    0x2d80814: call   1f4b4a0 <GameCore::Unit::Commands::BaseHandler::BaseHandler()@plt>
    0x2d80819: mov    rax,QWORD PTR [rip+0xd92248]        # 3b12a68 <vtable for GameCore::Unit::Commands::ExecuteScript+0x16b78>
    0x2d80820: add    rax,0x10
    0x2d80824: mov    QWORD PTR [rbx],rax
    0x2d80827: mov    DWORD PTR [rbx+0xc],0x4d75cf01
    0x2d8082e: pop    rbx
    0x2d8082f: ret
    */
    throw "TODO: reconstruct 0x2d80810";
}
// XP2 pending 0x2d80830
bool GameCore::Unit::Commands::ExecuteScript::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d80830: test   rsi,rsi
    0x2d80833: je     2d80846
    0x2d80835: push   rax
    0x2d80836: mov    rdi,rsi
    0x2d80839: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2d8083e: test   rax,rax
    0x2d80841: setne  al
    0x2d80844: pop    rcx
    0x2d80845: ret
    0x2d80846: xor    eax,eax
    0x2d80848: ret
    */
    throw "TODO: reconstruct 0x2d80830";
}
// XP2 pending 0x2d80850
void GameCore::Unit::Commands::ExecuteScript::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d80850: push   rbp
    0x2d80851: push   r15
    0x2d80853: push   r14
    0x2d80855: push   r13
    0x2d80857: push   r12
    0x2d80859: push   rbx
    0x2d8085a: sub    rsp,0x28
    0x2d8085e: mov    r13,rdx
    0x2d80861: mov    r15,rsi
    0x2d80864: mov    r12,rdi
    0x2d80867: test   r15,r15
    0x2d8086a: je     2d80987
    0x2d80870: mov    rsi,QWORD PTR [r13+0x8]
    0x2d80874: add    rsi,0x10
    0x2d80878: lea    rbx,[rsp+0x10]
    0x2d8087d: mov    rdi,rbx
    0x2d80880: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2d80885: mov    rdi,rbx
    0x2d80888: call   1f45e10 <String::Base<(String::Encoding)1>::IsEmpty() const@plt>
    0x2d8088d: test   al,al
    0x2d8088f: jne    2d8097d
    0x2d80895: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d8089a: mov    r14,rax
    0x2d8089d: mov    rax,QWORD PTR [r14]
    0x2d808a0: mov    rdi,r14
    0x2d808a3: call   QWORD PTR [rax+0x38]
    0x2d808a6: mov    rbx,rax
    0x2d808a9: mov    rax,QWORD PTR [rbx]
    0x2d808ac: mov    rbp,QWORD PTR [rax+0x20]
    0x2d808b0: mov    rdi,r15
    0x2d808b3: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d808b8: mov    rdi,rbx
    0x2d808bb: mov    esi,eax
    0x2d808bd: call   rbp
    0x2d808bf: mov    rax,QWORD PTR [rbx]
    0x2d808c2: mov    rbp,QWORD PTR [rax+0x20]
    0x2d808c6: mov    rdi,r15
    0x2d808c9: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2d808ce: mov    rdi,rbx
    0x2d808d1: mov    esi,eax
    0x2d808d3: call   rbp
    0x2d808d5: mov    rax,QWORD PTR [rbx]
    0x2d808d8: mov    rsi,QWORD PTR [r13+0x8]
    0x2d808dc: add    rsi,0x18
    0x2d808e0: mov    rdi,rbx
    0x2d808e3: call   QWORD PTR [rax+0x40]
    0x2d808e6: mov    BYTE PTR [rsp+0xf],0x0
    0x2d808eb: lea    rdi,[rsp+0x10]
    0x2d808f0: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d808f5: lea    rcx,[rsp+0xf]
    0x2d808fa: mov    rdi,r14
    0x2d808fd: mov    rsi,rax
    0x2d80900: mov    rdx,rbx
    0x2d80903: call   1e970e0 <GameCore::Lua::Utility::CallHook(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, bool&)@plt>
    0x2d80908: test   al,al
    0x2d8090a: je     2d80971
    0x2d8090c: mov    rdi,QWORD PTR [r13+0x8]
    0x2d80910: mov    rax,QWORD PTR [rdi+0x18]
    0x2d80914: add    rdi,0x18
    0x2d80918: mov    esi,0x4e0f1ae7
    0x2d8091d: call   QWORD PTR [rax+0x60]
    0x2d80920: test   rax,rax
    0x2d80923: je     2d80931
    0x2d80925: mov    rdi,rax
    0x2d80928: call   1eca460 <GameCore::Utilities::GetNumberOrHash(Data::TypedVariant const*)@plt>
    0x2d8092d: mov    ebp,eax
    0x2d8092f: jmp    2d80933
    0x2d80931: xor    ebp,ebp
    0x2d80933: mov    rax,QWORD PTR [r12]
    0x2d80937: mov    rdi,r12
    0x2d8093a: call   QWORD PTR [rax+0x10]
    0x2d8093d: lea    rdi,[rsp+0x20]
    0x2d80942: mov    esi,0xfc7db95e
    0x2d80947: mov    edx,eax
    0x2d80949: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d8094e: lea    rdi,[rsp+0x18]
    0x2d80953: mov    rsi,r15
    0x2d80956: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8095b: movzx  edx,BYTE PTR [rsp+0xf]
    0x2d80960: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d80965: lea    rsi,[rsp+0x18]
    0x2d8096a: mov    ecx,ebp
    0x2d8096c: call   1eea180 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int, int)@plt>
    0x2d80971: mov    rax,QWORD PTR [r14]
    0x2d80974: mov    rdi,r14
    0x2d80977: mov    rsi,rbx
    0x2d8097a: call   QWORD PTR [rax+0x48]
    0x2d8097d: lea    rdi,[rsp+0x10]
    0x2d80982: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d80987: add    rsp,0x28
    0x2d8098b: pop    rbx
    0x2d8098c: pop    r12
    0x2d8098e: pop    r13
    0x2d80990: pop    r14
    0x2d80992: pop    r15
    0x2d80994: pop    rbp
    0x2d80995: ret
    0x2d80996: jmp    2d8099e
    0x2d80998: jmp    2d8099e
    0x2d8099a: jmp    2d8099e
    0x2d8099c: jmp    2d8099e
    0x2d8099e: mov    rbx,rax
    0x2d809a1: lea    rdi,[rsp+0x10]
    0x2d809a6: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d809ab: mov    rdi,rbx
    0x2d809ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d80850";
}
// XP2 pending 0x2d80a40
GameCore::SharedParameters::InstanceRef GameCore::Unit::Commands::ExecuteScript::MakeParameters() const {
    /* XP2 assembly
    0x2d80a40: push   rbp
    0x2d80a41: push   r14
    0x2d80a43: push   rbx
    0x2d80a44: mov    rbx,rdi
    0x2d80a47: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d80a4c: mov    r14d,eax
    0x2d80a4f: lea    rdx,[rip+0x211148]        # 2f91b9e <typeinfo name for GameCore::Unit::Commands::DistrictProduction+0x2e>
    0x2d80a56: mov    edi,0x70
    0x2d80a5b: mov    ecx,0xa6
    0x2d80a60: mov    r8d,0x33
    0x2d80a66: xor    r9d,r9d
    0x2d80a69: mov    esi,r14d
    0x2d80a6c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d80a71: mov    rbp,rax
    0x2d80a74: xorps  xmm0,xmm0
    0x2d80a77: movups XMMWORD PTR [rbp+0x60],xmm0
    0x2d80a7b: movups XMMWORD PTR [rbp+0x50],xmm0
    0x2d80a7f: movups XMMWORD PTR [rbp+0x40],xmm0
    0x2d80a83: movups XMMWORD PTR [rbp+0x30],xmm0
    0x2d80a87: movups XMMWORD PTR [rbp+0x20],xmm0
    0x2d80a8b: movups XMMWORD PTR [rbp+0x10],xmm0
    0x2d80a8f: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d80a93: mov    rdi,rbp
    0x2d80a96: call   1f158c0 <GameCore::Unit::Commands::ExecuteScript::ClassParameters::ClassParameters()@plt>
    0x2d80a9b: xor    edx,edx
    0x2d80a9d: mov    rdi,rbx
    0x2d80aa0: mov    rsi,rbp
    0x2d80aa3: call   1e218c0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::Unit::Commands::ExecuteScript::ClassParameters>(GameCore::Unit::Commands::ExecuteScript::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::Unit::Commands::ExecuteScript::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d80aa8: mov    rax,rbx
    0x2d80aab: pop    rbx
    0x2d80aac: pop    r14
    0x2d80aae: pop    rbp
    0x2d80aaf: ret
    0x2d80ab0: mov    rbx,rax
    0x2d80ab3: lea    rdx,[rip+0x2110e4]        # 2f91b9e <typeinfo name for GameCore::Unit::Commands::DistrictProduction+0x2e>
    0x2d80aba: mov    ecx,0xa6
    0x2d80abf: mov    r8d,0x33
    0x2d80ac5: xor    r9d,r9d
    0x2d80ac8: mov    rdi,rbp
    0x2d80acb: mov    esi,r14d
    0x2d80ace: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d80ad3: mov    rdi,rbx
    0x2d80ad6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d80a40";
}
// XP2 pending 0x2d80ae0
GameCore::UnitCommandTypes GameCore::Unit::Commands::ExecuteScript::GetCommandType() {
    /* XP2 assembly
    0x2d80ae0: push   rax
    0x2d80ae1: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d80ae6: mov    rcx,QWORD PTR [rax]
    0x2d80ae9: mov    rcx,QWORD PTR [rcx+0x90]
    0x2d80af0: mov    esi,0x4d75cf01
    0x2d80af5: mov    rdi,rax
    0x2d80af8: pop    rax
    0x2d80af9: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d80ae0";
}
// XP2 pending 0x2d809c0
bool GameCore::Unit::Commands::ExecuteScript::MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d809c0: push   rbx
    0x2d809c1: mov    rbx,rsi
    0x2d809c4: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d809c9: mov    rcx,QWORD PTR [rax]
    0x2d809cc: mov    esi,0x4d75cf01
    0x2d809d1: mov    rdi,rax
    0x2d809d4: call   QWORD PTR [rcx+0x90]
    0x2d809da: mov    DWORD PTR [rbx],eax
    0x2d809dc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d809e1: mov    rcx,QWORD PTR [rax]
    0x2d809e4: mov    rdi,rax
    0x2d809e7: mov    rsi,rbx
    0x2d809ea: call   QWORD PTR [rcx+0xa0]
    0x2d809f0: mov    al,0x1
    0x2d809f2: pop    rbx
    0x2d809f3: ret
    */
    throw "TODO: reconstruct 0x2d809c0";
}
// XP2 pending 0x2d80a00
bool GameCore::Unit::Commands::ExecuteScript::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d80a00: push   rbx
    0x2d80a01: mov    rbx,rdx
    0x2d80a04: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d80a09: mov    rcx,QWORD PTR [rax]
    0x2d80a0c: mov    esi,0x4d75cf01
    0x2d80a11: mov    rdi,rax
    0x2d80a14: call   QWORD PTR [rcx+0x90]
    0x2d80a1a: mov    DWORD PTR [rbx],eax
    0x2d80a1c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d80a21: mov    rcx,QWORD PTR [rax]
    0x2d80a24: mov    rdi,rax
    0x2d80a27: mov    rsi,rbx
    0x2d80a2a: call   QWORD PTR [rcx+0xa0]
    0x2d80a30: mov    al,0x1
    0x2d80a32: pop    rbx
    0x2d80a33: ret
    */
    throw "TODO: reconstruct 0x2d80a00";
}
// XP2 pending 0x2702e90
GameCore::Unit::Commands::ExecuteScript::ClassParameters * GameCore::Unit::Commands::ExecuteScript::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2702e90: mov    rax,QWORD PTR [rdi]
    0x2702e93: ret
    */
    throw "TODO: reconstruct 0x2702e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ExecuteScript::ClassParameters
// XP2 pending 0x2d80b00
GameCore::Unit::Commands::ExecuteScript::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2d80b00: push   r15
    0x2d80b02: push   r14
    0x2d80b04: push   rbx
    0x2d80b05: mov    rbx,rdi
    0x2d80b08: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d80b0d: mov    rax,QWORD PTR [rip+0xd9ae44]        # 3b1b958 <vtable for GameCore::Unit::Commands::ExecuteScript::ClassParameters+0x1fa08>
    0x2d80b14: add    rax,0x10
    0x2d80b18: mov    QWORD PTR [rbx],rax
    0x2d80b1b: lea    r14,[rbx+0x10]
    0x2d80b1f: mov    rdi,r14
    0x2d80b22: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d80b27: lea    rdi,[rbx+0x18]
    0x2d80b2b: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d80b30: pop    rbx
    0x2d80b31: pop    r14
    0x2d80b33: pop    r15
    0x2d80b35: ret
    0x2d80b36: mov    r15,rax
    0x2d80b39: mov    rdi,r14
    0x2d80b3c: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d80b41: jmp    2d80b46
    0x2d80b43: mov    r15,rax
    0x2d80b46: mov    rdi,rbx
    0x2d80b49: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d80b4e: mov    rdi,r15
    0x2d80b51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d80b00";
}
// XP2 pending 0x2d80bd0
GameCore::Unit::Commands::ExecuteScript::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d80bd0: push   rbx
    0x2d80bd1: mov    rbx,rdi
    0x2d80bd4: mov    rax,QWORD PTR [rip+0xd9ad7d]        # 3b1b958 <vtable for GameCore::Unit::Commands::ExecuteScript::ClassParameters+0x1fa08>
    0x2d80bdb: add    rax,0x10
    0x2d80bdf: mov    QWORD PTR [rbx],rax
    0x2d80be2: lea    rdi,[rbx+0x18]
    0x2d80be6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d80beb: lea    rdi,[rbx+0x10]
    0x2d80bef: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d80bf4: mov    rdi,rbx
    0x2d80bf7: pop    rbx
    0x2d80bf8: jmp    1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d80bd0";
}
// XP2 pending 0x2d80c00
GameCore::Unit::Commands::ExecuteScript::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d80c00: push   rbx
    0x2d80c01: mov    rbx,rdi
    0x2d80c04: call   1e1cb40 <GameCore::Unit::Commands::ExecuteScript::ClassParameters::~ClassParameters()@plt>
    0x2d80c09: mov    rdi,rbx
    0x2d80c0c: pop    rbx
    0x2d80c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d80c00";
}
// XP2 pending 0x2d80720
bool GameCore::Unit::Commands::ExecuteScript::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d80720: push   r14
    0x2d80722: push   rbx
    0x2d80723: push   rax
    0x2d80724: mov    r14,rsi
    0x2d80727: mov    rbx,rdi
    0x2d8072a: lea    rsi,[rsp+0x4]
    0x2d8072f: mov    rdi,r14
    0x2d80732: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d80737: lea    rsi,[rbx+0x8]
    0x2d8073b: mov    rdi,r14
    0x2d8073e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d80743: lea    rsi,[rbx+0x10]
    0x2d80747: mov    rdi,r14
    0x2d8074a: call   1f79eb0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&)@plt>
    0x2d8074f: cmp    DWORD PTR [rsp+0x4],0x2
    0x2d80754: jl     2d80767
    0x2d80756: add    rbx,0x18
    0x2d8075a: xor    edx,edx
    0x2d8075c: mov    rdi,rbx
    0x2d8075f: mov    rsi,r14
    0x2d80762: call   1f927b0 <Data::TypedVariantKeyedContainer::Unserialize(Serialization::IStream&, Data::TypedVariantManager*)@plt>
    0x2d80767: mov    al,0x1
    0x2d80769: add    rsp,0x8
    0x2d8076d: pop    rbx
    0x2d8076e: pop    r14
    0x2d80770: ret
    */
    throw "TODO: reconstruct 0x2d80720";
}
// XP2 pending 0x2d806d0
bool GameCore::Unit::Commands::ExecuteScript::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d806d0: push   r14
    0x2d806d2: push   rbx
    0x2d806d3: push   rax
    0x2d806d4: mov    r14,rsi
    0x2d806d7: mov    rbx,rdi
    0x2d806da: lea    rsi,[rip+0x21152f]        # 2f91c10 <GameCore::Unit::Commands::CurrentVersion>
    0x2d806e1: mov    rdi,r14
    0x2d806e4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d806e9: lea    rsi,[rbx+0x8]
    0x2d806ed: mov    rdi,r14
    0x2d806f0: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d806f5: lea    rsi,[rbx+0x10]
    0x2d806f9: mov    rdi,r14
    0x2d806fc: call   1ed3100 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2d80701: add    rbx,0x18
    0x2d80705: mov    edx,0x1
    0x2d8070a: mov    rdi,rbx
    0x2d8070d: mov    rsi,r14
    0x2d80710: call   1eeaae0 <Data::TypedVariantMap::Serialize(Serialization::OStream&, Data::VariantSerializationOptions) const@plt>
    0x2d80715: mov    al,0x1
    0x2d80717: add    rsp,0x8
    0x2d8071b: pop    rbx
    0x2d8071c: pop    r14
    0x2d8071e: ret
    */
    throw "TODO: reconstruct 0x2d806d0";
}
// XP2 pending 0x2d80780
bool GameCore::Unit::Commands::ExecuteScript::ClassParameters::Read(const Data::TypedVariantMap & kInParameters) {
    /* XP2 assembly
    0x2d80780: push   r15
    0x2d80782: push   r14
    0x2d80784: push   rbx
    0x2d80785: mov    r14,rsi
    0x2d80788: mov    rbx,rdi
    0x2d8078b: lea    r15,[rbx+0x10]
    0x2d8078f: mov    rdi,r15
    0x2d80792: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d80797: mov    rax,QWORD PTR [r14]
    0x2d8079a: mov    esi,0xd98081f5
    0x2d8079f: mov    rdi,r14
    0x2d807a2: call   QWORD PTR [rax+0x60]
    0x2d807a5: test   rax,rax
    0x2d807a8: je     2d807bd
    0x2d807aa: mov    rdi,rax
    0x2d807ad: call   1e75de0 <char const* Data::TypedVariant::GetAs<char const>() const@plt>
    0x2d807b2: mov    rdi,r15
    0x2d807b5: mov    rsi,rax
    0x2d807b8: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d807bd: mov    rdi,r15
    0x2d807c0: call   1f45e10 <String::Base<(String::Encoding)1>::IsEmpty() const@plt>
    0x2d807c5: test   al,al
    0x2d807c7: je     2d807ef
    0x2d807c9: mov    rax,QWORD PTR [r14]
    0x2d807cc: mov    esi,0x7ab4c6ad
    0x2d807d1: mov    rdi,r14
    0x2d807d4: call   QWORD PTR [rax+0x60]
    0x2d807d7: test   rax,rax
    0x2d807da: je     2d807ef
    0x2d807dc: mov    rdi,rax
    0x2d807df: call   1e75de0 <char const* Data::TypedVariant::GetAs<char const>() const@plt>
    0x2d807e4: mov    rdi,r15
    0x2d807e7: mov    rsi,rax
    0x2d807ea: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d807ef: add    rbx,0x18
    0x2d807f3: xor    edx,edx
    0x2d807f5: xor    ecx,ecx
    0x2d807f7: mov    rdi,rbx
    0x2d807fa: mov    rsi,r14
    0x2d807fd: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x2d80802: mov    al,0x1
    0x2d80804: pop    rbx
    0x2d80805: pop    r14
    0x2d80807: pop    r15
    0x2d80809: ret
    */
    throw "TODO: reconstruct 0x2d80780";
}
#endif // XP2 scaffold

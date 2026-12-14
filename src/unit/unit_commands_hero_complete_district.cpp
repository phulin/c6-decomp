
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroCompleteDistrict
// XP2 pending 0x2d84b40
GameCore::Unit::Commands::HeroCompleteDistrict::~HeroCompleteDistrict() {
    /* XP2 assembly
    0x2d84b40: push   rbx
    0x2d84b41: mov    rbx,rdi
    0x2d84b44: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d84b49: mov    rdi,rbx
    0x2d84b4c: pop    rbx
    0x2d84b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d84b40";
}
// XP2 pending 0x2d84650
void GameCore::Unit::Commands::HeroCompleteDistrict::Register() {
    /* XP2 assembly
    0x2d84650: push   r14
    0x2d84652: push   rbx
    0x2d84653: sub    rsp,0x68
    0x2d84657: xorps  xmm0,xmm0
    0x2d8465a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8465f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d84664: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d84669: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8466e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d84673: movaps XMMWORD PTR [rsp],xmm0
    0x2d84677: mov    QWORD PTR [rsp+0x60],0x0
    0x2d84680: mov    rdi,rsp
    0x2d84683: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d84688: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8468d: mov    rbx,rax
    0x2d84690: mov    rax,QWORD PTR [rbx]
    0x2d84693: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8469a: call   1eda860 <GameCore::Unit::Commands::HeroCompleteDistrict::Create()@plt>
    0x2d8469f: mov    rdi,rbx
    0x2d846a2: mov    rsi,rax
    0x2d846a5: call   r14
    0x2d846a8: mov    rdi,rsp
    0x2d846ab: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d846b0: add    rsp,0x68
    0x2d846b4: pop    rbx
    0x2d846b5: pop    r14
    0x2d846b7: ret
    0x2d846b8: mov    rbx,rax
    0x2d846bb: mov    rdi,rsp
    0x2d846be: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d846c3: mov    rdi,rbx
    0x2d846c6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84650";
}
// XP2 pending 0x2d846d0
GameCore::Unit::Commands::HeroCompleteDistrict * GameCore::Unit::Commands::HeroCompleteDistrict::Create() {
    /* XP2 assembly
    0x2d846d0: push   rbp
    0x2d846d1: push   r14
    0x2d846d3: push   rbx
    0x2d846d4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d846d9: mov    ebp,eax
    0x2d846db: lea    rdx,[rip+0x20db89]        # 2f9226b <typeinfo name for GameCore::Unit::Commands::HeroBaseHandler+0x2b>
    0x2d846e2: mov    edi,0x28
    0x2d846e7: mov    ecx,0x22
    0x2d846ec: mov    r8d,0x33
    0x2d846f2: xor    r9d,r9d
    0x2d846f5: mov    esi,ebp
    0x2d846f7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d846fc: mov    rbx,rax
    0x2d846ff: mov    rdi,rbx
    0x2d84702: call   1e8f030 <GameCore::Unit::Commands::HeroCompleteDistrict::HeroCompleteDistrict()@plt>
    0x2d84707: mov    rax,rbx
    0x2d8470a: pop    rbx
    0x2d8470b: pop    r14
    0x2d8470d: pop    rbp
    0x2d8470e: ret
    0x2d8470f: mov    r14,rax
    0x2d84712: lea    rdx,[rip+0x20db52]        # 2f9226b <typeinfo name for GameCore::Unit::Commands::HeroBaseHandler+0x2b>
    0x2d84719: mov    ecx,0x22
    0x2d8471e: mov    r8d,0x33
    0x2d84724: xor    r9d,r9d
    0x2d84727: mov    rdi,rbx
    0x2d8472a: mov    esi,ebp
    0x2d8472c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d84731: mov    rdi,r14
    0x2d84734: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d846d0";
}
// XP2 pending 0x2d84740
GameCore::Unit::Commands::HeroCompleteDistrict::HeroCompleteDistrict() {
    /* XP2 assembly
    0x2d84740: push   r14
    0x2d84742: push   rbx
    0x2d84743: push   rax
    0x2d84744: mov    rbx,rdi
    0x2d84747: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d8474c: mov    rax,QWORD PTR [rip+0xd90385]        # 3b14ad8 <vtable for GameCore::Unit::Commands::HeroCompleteDistrict+0x186b8>
    0x2d84753: add    rax,0x10
    0x2d84757: mov    QWORD PTR [rbx],rax
    0x2d8475a: mov    DWORD PTR [rbx+0xc],0xcc3352ac
    0x2d84761: mov    DWORD PTR [rbx+0x14],0x2
    0x2d84768: mov    rdi,rbx
    0x2d8476b: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d84770: add    rsp,0x8
    0x2d84774: pop    rbx
    0x2d84775: pop    r14
    0x2d84777: ret
    0x2d84778: mov    r14,rax
    0x2d8477b: mov    rdi,rbx
    0x2d8477e: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d84783: mov    rdi,r14
    0x2d84786: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84740";
}
// XP2 pending 0x2d84790
bool GameCore::Unit::Commands::HeroCompleteDistrict::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d84790: push   rbp
    0x2d84791: push   r15
    0x2d84793: push   r14
    0x2d84795: push   r12
    0x2d84797: push   rbx
    0x2d84798: sub    rsp,0xb0
    0x2d8479f: mov    r14,r8
    0x2d847a2: mov    ebp,ecx
    0x2d847a4: mov    rbx,rsi
    0x2d847a7: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d847ac: test   al,al
    0x2d847ae: je     2d84853
    0x2d847b4: lea    rdi,[rsp+0x10]
    0x2d847b9: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d847be: mov    rdi,rbx
    0x2d847c1: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d847c6: lea    rdi,[rsp+0x8]
    0x2d847cb: mov    rsi,rax
    0x2d847ce: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d847d3: lea    rdi,[rsp+0x8]
    0x2d847d8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d847dd: test   al,al
    0x2d847df: je     2d84857
    0x2d847e1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d847e6: test   rax,rax
    0x2d847e9: je     2d84857
    0x2d847eb: mov    rcx,QWORD PTR [rax]
    0x2d847ee: lea    rsi,[rsp+0x8]
    0x2d847f3: mov    rdi,rax
    0x2d847f6: call   QWORD PTR [rcx+0x78]
    0x2d847f9: mov    r15,rax
    0x2d847fc: test   r15,r15
    0x2d847ff: je     2d84857
    0x2d84801: mov    rdi,rbx
    0x2d84804: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d84809: mov    edi,eax
    0x2d8480b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d84810: mov    rdi,rax
    0x2d84813: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d84818: mov    rbx,rax
    0x2d8481b: mov    rdi,r15
    0x2d8481e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d84823: mov    rdi,rbx
    0x2d84826: mov    esi,eax
    0x2d84828: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d8482d: test   al,al
    0x2d8482f: je     2d84875
    0x2d84831: lea    rsi,[rip+0x20daa0]        # 2f922d8 <typeinfo name for GameCore::Unit::Commands::HeroBaseHandler+0x98>
    0x2d84838: lea    rdi,[rsp+0x30]
    0x2d8483d: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d84842: lea    rdi,[rsp+0x10]
    0x2d84847: lea    rsi,[rsp+0x30]
    0x2d8484c: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d84851: jmp    2d848c3
    0x2d84853: xor    ebp,ebp
    0x2d84855: jmp    2d84863
    0x2d84857: xor    ebp,ebp
    0x2d84859: lea    rdi,[rsp+0x10]
    0x2d8485e: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d84863: mov    eax,ebp
    0x2d84865: add    rsp,0xb0
    0x2d8486c: pop    rbx
    0x2d8486d: pop    r12
    0x2d8486f: pop    r14
    0x2d84871: pop    r15
    0x2d84873: pop    rbp
    0x2d84874: ret
    0x2d84875: lea    rdi,[rsp+0x30]
    0x2d8487a: mov    rsi,r15
    0x2d8487d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d84882: lea    rdi,[rsp+0x30]
    0x2d84887: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d8488c: test   rax,rax
    0x2d8488f: je     2d848a3
    0x2d84891: mov    rdi,rax
    0x2d84894: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2d84899: mov    cl,0x1
    0x2d8489b: test   al,al
    0x2d8489d: je     2d8493e
    0x2d848a3: lea    rsi,[rip+0x20da5b]        # 2f92305 <typeinfo name for GameCore::Unit::Commands::HeroBaseHandler+0xc5>
    0x2d848aa: lea    rdi,[rsp+0x30]
    0x2d848af: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d848b4: lea    rdi,[rsp+0x10]
    0x2d848b9: lea    rsi,[rsp+0x30]
    0x2d848be: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d848c3: lea    rdi,[rsp+0x30]
    0x2d848c8: call   1e2f960 <Localization::String::~String()@plt>
    0x2d848cd: test   r14,r14
    0x2d848d0: je     2d8493c
    0x2d848d2: lea    rdi,[rsp+0x10]
    0x2d848d7: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d848dc: test   eax,eax
    0x2d848de: je     2d8493c
    0x2d848e0: lea    r15,[rsp+0x10]
    0x2d848e5: mov    rdi,r15
    0x2d848e8: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d848ed: mov    rbx,rax
    0x2d848f0: mov    rdi,r15
    0x2d848f3: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d848f8: mov    r15,rax
    0x2d848fb: cmp    rbx,r15
    0x2d848fe: je     2d8493c
    0x2d84900: lea    r12,[rsp+0x30]
    0x2d84905: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d84910: mov    rdi,r12
    0x2d84913: mov    rsi,rbx
    0x2d84916: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d8491b: mov    esi,0x87150719
    0x2d84920: mov    rdi,r14
    0x2d84923: mov    rdx,r12
    0x2d84926: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8492b: mov    rdi,r12
    0x2d8492e: call   1e2f960 <Localization::String::~String()@plt>
    0x2d84933: sub    rbx,0xffffffffffffff80
    0x2d84937: cmp    r15,rbx
    0x2d8493a: jne    2d84910
    0x2d8493c: xor    ecx,ecx
    0x2d8493e: or     bpl,cl
    0x2d84941: jmp    2d84859
    0x2d84946: jmp    2d8495a
    0x2d84948: jmp    2d84969
    0x2d8494a: jmp    2d84969
    0x2d8494c: jmp    2d8495a
    0x2d8494e: jmp    2d84969
    0x2d84950: jmp    2d84969
    0x2d84952: jmp    2d84969
    0x2d84954: jmp    2d84969
    0x2d84956: jmp    2d84969
    0x2d84958: jmp    2d84969
    0x2d8495a: mov    rbx,rax
    0x2d8495d: lea    rdi,[rsp+0x30]
    0x2d84962: call   1e2f960 <Localization::String::~String()@plt>
    0x2d84967: jmp    2d8496c
    0x2d84969: mov    rbx,rax
    0x2d8496c: lea    rdi,[rsp+0x10]
    0x2d84971: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d84976: mov    rdi,rbx
    0x2d84979: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84790";
}
// XP2 pending 0x2d84980
void GameCore::Unit::Commands::HeroCompleteDistrict::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d84980: push   rbp
    0x2d84981: push   r15
    0x2d84983: push   r14
    0x2d84985: push   r13
    0x2d84987: push   r12
    0x2d84989: push   rbx
    0x2d8498a: sub    rsp,0x18
    0x2d8498e: mov    r14,rdx
    0x2d84991: mov    rbp,rsi
    0x2d84994: mov    r15,rdi
    0x2d84997: test   rbp,rbp
    0x2d8499a: je     2d84ad3
    0x2d849a0: mov    rdi,rbp
    0x2d849a3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d849a8: lea    rbx,[rsp+0x8]
    0x2d849ad: mov    rdi,rbx
    0x2d849b0: mov    rsi,rax
    0x2d849b3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d849b8: mov    rdi,rbx
    0x2d849bb: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d849c0: test   al,al
    0x2d849c2: je     2d84ad3
    0x2d849c8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d849cd: test   rax,rax
    0x2d849d0: je     2d84ad3
    0x2d849d6: mov    rcx,QWORD PTR [rax]
    0x2d849d9: lea    rsi,[rsp+0x8]
    0x2d849de: mov    rdi,rax
    0x2d849e1: call   QWORD PTR [rcx+0x78]
    0x2d849e4: mov    r13,rax
    0x2d849e7: test   r13,r13
    0x2d849ea: je     2d84ad3
    0x2d849f0: mov    rax,QWORD PTR [r13+0x0]
    0x2d849f4: mov    rdi,r13
    0x2d849f7: call   QWORD PTR [rax+0x38]
    0x2d849fa: mov    rbx,rsp
    0x2d849fd: mov    rdi,rbx
    0x2d84a00: mov    rsi,rax
    0x2d84a03: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d84a08: mov    rdi,rbx
    0x2d84a0b: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d84a10: mov    r12,rax
    0x2d84a13: test   r12,r12
    0x2d84a16: je     2d84ad3
    0x2d84a1c: mov    rbx,rsp
    0x2d84a1f: mov    rdi,rbx
    0x2d84a22: mov    rsi,r13
    0x2d84a25: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d84a2a: mov    rdi,rbx
    0x2d84a2d: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d84a32: mov    r13,rax
    0x2d84a35: test   r13,r13
    0x2d84a38: je     2d84ad3
    0x2d84a3e: mov    rdi,r13
    0x2d84a41: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2d84a46: cmp    eax,0xffffffff
    0x2d84a49: je     2d84ad3
    0x2d84a4f: mov    rdi,r12
    0x2d84a52: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d84a57: mov    rbx,rax
    0x2d84a5a: mov    rdi,r13
    0x2d84a5d: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2d84a62: lea    rdx,[rsp+0x8]
    0x2d84a67: mov    ecx,0x64
    0x2d84a6c: mov    rdi,rbx
    0x2d84a6f: mov    esi,eax
    0x2d84a71: call   1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2d84a76: lea    rdi,[rsp+0x10]
    0x2d84a7b: mov    esi,0x81748a58
    0x2d84a80: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d84a85: mov    r12,rsp
    0x2d84a88: mov    rdi,r12
    0x2d84a8b: mov    rsi,rbp
    0x2d84a8e: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d84a93: mov    rdi,rbp
    0x2d84a96: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d84a9b: mov    r13,rax
    0x2d84a9e: mov    rdi,rbp
    0x2d84aa1: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d84aa6: mov    ebx,eax
    0x2d84aa8: mov    rdi,rbp
    0x2d84aab: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d84ab0: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d84ab5: mov    rsi,r12
    0x2d84ab8: mov    rdx,r13
    0x2d84abb: mov    ecx,ebx
    0x2d84abd: mov    r8d,eax
    0x2d84ac0: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d84ac5: mov    rdi,r15
    0x2d84ac8: mov    rsi,rbp
    0x2d84acb: mov    rdx,r14
    0x2d84ace: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d84ad3: add    rsp,0x18
    0x2d84ad7: pop    rbx
    0x2d84ad8: pop    r12
    0x2d84ada: pop    r13
    0x2d84adc: pop    r14
    0x2d84ade: pop    r15
    0x2d84ae0: pop    rbp
    0x2d84ae1: ret
    */
    throw "TODO: reconstruct 0x2d84980";
}
// XP2 pending 0x2d84af0
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroCompleteDistrict::MakeRequest() {
    /* XP2 assembly
    0x2d84af0: push   r14
    0x2d84af2: push   rbx
    0x2d84af3: push   rax
    0x2d84af4: mov    rbx,rdi
    0x2d84af7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d84afc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d84b01: mov    rcx,QWORD PTR [rax]
    0x2d84b04: mov    esi,0xcc3352ac
    0x2d84b09: mov    rdi,rax
    0x2d84b0c: call   QWORD PTR [rcx+0x90]
    0x2d84b12: mov    DWORD PTR [rbx],eax
    0x2d84b14: mov    rax,rbx
    0x2d84b17: add    rsp,0x8
    0x2d84b1b: pop    rbx
    0x2d84b1c: pop    r14
    0x2d84b1e: ret
    0x2d84b1f: mov    r14,rax
    0x2d84b22: mov    rdi,rbx
    0x2d84b25: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d84b2a: mov    rdi,r14
    0x2d84b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84af0";
}
#endif // XP2 scaffold

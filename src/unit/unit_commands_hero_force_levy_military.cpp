
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroForceLevyMilitary
// XP2 pending 0x2d86540
GameCore::Unit::Commands::HeroForceLevyMilitary::~HeroForceLevyMilitary() {
    /* XP2 assembly
    0x2d86540: push   rbx
    0x2d86541: mov    rbx,rdi
    0x2d86544: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d86549: mov    rdi,rbx
    0x2d8654c: pop    rbx
    0x2d8654d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d86540";
}
// XP2 pending 0x2d85e90
void GameCore::Unit::Commands::HeroForceLevyMilitary::Register() {
    /* XP2 assembly
    0x2d85e90: push   r14
    0x2d85e92: push   rbx
    0x2d85e93: sub    rsp,0x68
    0x2d85e97: xorps  xmm0,xmm0
    0x2d85e9a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d85e9f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d85ea4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d85ea9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d85eae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d85eb3: movaps XMMWORD PTR [rsp],xmm0
    0x2d85eb7: mov    QWORD PTR [rsp+0x60],0x0
    0x2d85ec0: mov    rdi,rsp
    0x2d85ec3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d85ec8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d85ecd: mov    rbx,rax
    0x2d85ed0: mov    rax,QWORD PTR [rbx]
    0x2d85ed3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d85eda: call   1f198c0 <GameCore::Unit::Commands::HeroForceLevyMilitary::Create()@plt>
    0x2d85edf: mov    rdi,rbx
    0x2d85ee2: mov    rsi,rax
    0x2d85ee5: call   r14
    0x2d85ee8: mov    rdi,rsp
    0x2d85eeb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d85ef0: add    rsp,0x68
    0x2d85ef4: pop    rbx
    0x2d85ef5: pop    r14
    0x2d85ef7: ret
    0x2d85ef8: mov    rbx,rax
    0x2d85efb: mov    rdi,rsp
    0x2d85efe: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d85f03: mov    rdi,rbx
    0x2d85f06: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85e90";
}
// XP2 pending 0x2d85f10
GameCore::Unit::Commands::HeroForceLevyMilitary * GameCore::Unit::Commands::HeroForceLevyMilitary::Create() {
    /* XP2 assembly
    0x2d85f10: push   rbp
    0x2d85f11: push   r14
    0x2d85f13: push   rbx
    0x2d85f14: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d85f19: mov    ebp,eax
    0x2d85f1b: lea    rdx,[rip+0x20c780]        # 2f926a2 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0x32>
    0x2d85f22: mov    edi,0x28
    0x2d85f27: mov    ecx,0x23
    0x2d85f2c: mov    r8d,0x33
    0x2d85f32: xor    r9d,r9d
    0x2d85f35: mov    esi,ebp
    0x2d85f37: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d85f3c: mov    rbx,rax
    0x2d85f3f: mov    rdi,rbx
    0x2d85f42: call   1ec4aa0 <GameCore::Unit::Commands::HeroForceLevyMilitary::HeroForceLevyMilitary()@plt>
    0x2d85f47: mov    rax,rbx
    0x2d85f4a: pop    rbx
    0x2d85f4b: pop    r14
    0x2d85f4d: pop    rbp
    0x2d85f4e: ret
    0x2d85f4f: mov    r14,rax
    0x2d85f52: lea    rdx,[rip+0x20c749]        # 2f926a2 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0x32>
    0x2d85f59: mov    ecx,0x23
    0x2d85f5e: mov    r8d,0x33
    0x2d85f64: xor    r9d,r9d
    0x2d85f67: mov    rdi,rbx
    0x2d85f6a: mov    esi,ebp
    0x2d85f6c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d85f71: mov    rdi,r14
    0x2d85f74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85f10";
}
// XP2 pending 0x2d85f80
GameCore::Unit::Commands::HeroForceLevyMilitary::HeroForceLevyMilitary() {
    /* XP2 assembly
    0x2d85f80: push   r14
    0x2d85f82: push   rbx
    0x2d85f83: push   rax
    0x2d85f84: mov    rbx,rdi
    0x2d85f87: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d85f8c: mov    rax,QWORD PTR [rip+0xd984f5]        # 3b1e488 <vtable for GameCore::Unit::Commands::HeroForceLevyMilitary+0x21eb8>
    0x2d85f93: add    rax,0x10
    0x2d85f97: mov    QWORD PTR [rbx],rax
    0x2d85f9a: mov    DWORD PTR [rbx+0xc],0xe6a84cbe
    0x2d85fa1: mov    rdi,rbx
    0x2d85fa4: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d85fa9: add    rsp,0x8
    0x2d85fad: pop    rbx
    0x2d85fae: pop    r14
    0x2d85fb0: ret
    0x2d85fb1: mov    r14,rax
    0x2d85fb4: mov    rdi,rbx
    0x2d85fb7: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d85fbc: mov    rdi,r14
    0x2d85fbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85f80";
}
// XP2 pending 0x2d85fd0
bool GameCore::Unit::Commands::HeroForceLevyMilitary::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d85fd0: push   rbp
    0x2d85fd1: push   r15
    0x2d85fd3: push   r14
    0x2d85fd5: push   r13
    0x2d85fd7: push   r12
    0x2d85fd9: push   rbx
    0x2d85fda: sub    rsp,0xa8
    0x2d85fe1: mov    r15,r8
    0x2d85fe4: mov    r14d,ecx
    0x2d85fe7: mov    rbp,rsi
    0x2d85fea: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d85fef: test   al,al
    0x2d85ff1: je     2d8608b
    0x2d85ff7: lea    rdi,[rsp+0x8]
    0x2d85ffc: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d86001: mov    rdi,rbp
    0x2d86004: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d86009: mov    rdi,rsp
    0x2d8600c: mov    rsi,rax
    0x2d8600f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d86014: mov    rdi,rsp
    0x2d86017: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8601c: test   al,al
    0x2d8601e: je     2d8608f
    0x2d86020: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d86025: test   rax,rax
    0x2d86028: je     2d8608f
    0x2d8602a: mov    rcx,QWORD PTR [rax]
    0x2d8602d: mov    rsi,rsp
    0x2d86030: mov    rdi,rax
    0x2d86033: call   QWORD PTR [rcx+0x78]
    0x2d86036: mov    rbx,rax
    0x2d86039: test   rbx,rbx
    0x2d8603c: je     2d8608f
    0x2d8603e: mov    rdi,rbx
    0x2d86041: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d86046: cmp    eax,0xffffffff
    0x2d86049: je     2d860af
    0x2d8604b: mov    rdi,rbx
    0x2d8604e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d86053: mov    edi,eax
    0x2d86055: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d8605a: mov    rbx,rax
    0x2d8605d: mov    rdi,rbx
    0x2d86060: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2d86065: test   al,al
    0x2d86067: je     2d860d1
    0x2d86069: mov    rdi,rbp
    0x2d8606c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d86071: mov    ebp,eax
    0x2d86073: mov    rdi,rbx
    0x2d86076: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d8607b: mov    esi,ebp
    0x2d8607d: mov    edx,eax
    0x2d8607f: mov    rcx,r15
    0x2d86082: call   1f69220 <GameCore::Unit::Commands::HeroForceLevyMilitary::CanLevyPlayerMilitary(GameCore::PlayerTypes, GameCore::PlayerTypes, Data::TypedVariantMap*) const@plt>
    0x2d86087: mov    ebp,eax
    0x2d86089: jmp    2d860fd
    0x2d8608b: xor    ebp,ebp
    0x2d8608d: jmp    2d8609b
    0x2d8608f: xor    ebp,ebp
    0x2d86091: lea    rdi,[rsp+0x8]
    0x2d86096: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d8609b: mov    eax,ebp
    0x2d8609d: add    rsp,0xa8
    0x2d860a4: pop    rbx
    0x2d860a5: pop    r12
    0x2d860a7: pop    r13
    0x2d860a9: pop    r14
    0x2d860ab: pop    r15
    0x2d860ad: pop    rbp
    0x2d860ae: ret
    0x2d860af: lea    rsi,[rip+0x20c65a]        # 2f92710 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0xa0>
    0x2d860b6: lea    rdi,[rsp+0x28]
    0x2d860bb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d860c0: lea    rdi,[rsp+0x8]
    0x2d860c5: lea    rsi,[rsp+0x28]
    0x2d860ca: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d860cf: jmp    2d860f1
    0x2d860d1: lea    rsi,[rip+0x20c638]        # 2f92710 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0xa0>
    0x2d860d8: lea    rdi,[rsp+0x28]
    0x2d860dd: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d860e2: lea    rdi,[rsp+0x8]
    0x2d860e7: lea    rsi,[rsp+0x28]
    0x2d860ec: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d860f1: lea    rdi,[rsp+0x28]
    0x2d860f6: call   1e2f960 <Localization::String::~String()@plt>
    0x2d860fb: xor    ebp,ebp
    0x2d860fd: test   r15,r15
    0x2d86100: je     2d8616c
    0x2d86102: test   bpl,bpl
    0x2d86105: jne    2d8616c
    0x2d86107: lea    rdi,[rsp+0x8]
    0x2d8610c: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d86111: test   eax,eax
    0x2d86113: je     2d8616c
    0x2d86115: lea    r12,[rsp+0x8]
    0x2d8611a: mov    rdi,r12
    0x2d8611d: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d86122: mov    rbx,rax
    0x2d86125: mov    rdi,r12
    0x2d86128: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d8612d: mov    r12,rax
    0x2d86130: cmp    rbx,r12
    0x2d86133: je     2d8616c
    0x2d86135: lea    r13,[rsp+0x28]
    0x2d8613a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d86140: mov    rdi,r13
    0x2d86143: mov    rsi,rbx
    0x2d86146: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d8614b: mov    esi,0x87150719
    0x2d86150: mov    rdi,r15
    0x2d86153: mov    rdx,r13
    0x2d86156: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8615b: mov    rdi,r13
    0x2d8615e: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86163: sub    rbx,0xffffffffffffff80
    0x2d86167: cmp    r12,rbx
    0x2d8616a: jne    2d86140
    0x2d8616c: or     bpl,r14b
    0x2d8616f: jmp    2d86091
    0x2d86174: jmp    2d86186
    0x2d86176: jmp    2d86195
    0x2d86178: jmp    2d86186
    0x2d8617a: jmp    2d86195
    0x2d8617c: jmp    2d86195
    0x2d8617e: jmp    2d86195
    0x2d86180: jmp    2d86195
    0x2d86182: jmp    2d86195
    0x2d86184: jmp    2d86195
    0x2d86186: mov    rbx,rax
    0x2d86189: lea    rdi,[rsp+0x28]
    0x2d8618e: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86193: jmp    2d86198
    0x2d86195: mov    rbx,rax
    0x2d86198: lea    rdi,[rsp+0x8]
    0x2d8619d: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d861a2: mov    rdi,rbx
    0x2d861a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85fd0";
}
// XP2 pending 0x2d86390
void GameCore::Unit::Commands::HeroForceLevyMilitary::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d86390: push   rbp
    0x2d86391: push   r15
    0x2d86393: push   r14
    0x2d86395: push   r13
    0x2d86397: push   r12
    0x2d86399: push   rbx
    0x2d8639a: sub    rsp,0x28
    0x2d8639e: mov    r14,rdx
    0x2d863a1: mov    rbp,rsi
    0x2d863a4: mov    r15,rdi
    0x2d863a7: test   rbp,rbp
    0x2d863aa: je     2d864da
    0x2d863b0: mov    rdi,rbp
    0x2d863b3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d863b8: lea    rbx,[rsp+0x18]
    0x2d863bd: mov    rdi,rbx
    0x2d863c0: mov    rsi,rax
    0x2d863c3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d863c8: mov    rdi,rbx
    0x2d863cb: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d863d0: test   al,al
    0x2d863d2: je     2d864da
    0x2d863d8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d863dd: test   rax,rax
    0x2d863e0: je     2d864da
    0x2d863e6: mov    rcx,QWORD PTR [rax]
    0x2d863e9: lea    rsi,[rsp+0x18]
    0x2d863ee: mov    rdi,rax
    0x2d863f1: call   QWORD PTR [rcx+0x78]
    0x2d863f4: mov    r12,rax
    0x2d863f7: test   r12,r12
    0x2d863fa: je     2d864da
    0x2d86400: mov    rdi,rbp
    0x2d86403: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d86408: mov    edi,eax
    0x2d8640a: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d8640f: mov    r13,rax
    0x2d86412: mov    rdi,r13
    0x2d86415: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2d8641a: mov    rbx,rax
    0x2d8641d: mov    rdi,r12
    0x2d86420: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d86425: mov    rdi,rbx
    0x2d86428: mov    esi,eax
    0x2d8642a: call   1f83f80 <GameCore::Player::Influence::GetLevyMilitaryCost(GameCore::PlayerTypes) const@plt>
    0x2d8642f: lea    rdi,[rsp+0x8]
    0x2d86434: mov    esi,eax
    0x2d86436: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d8643b: mov    rax,QWORD PTR [rip+0xd865be]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2d86442: mov    ebx,DWORD PTR [rax]
    0x2d86444: mov    rdi,rsp
    0x2d86447: lea    rsi,[rsp+0x8]
    0x2d8644c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d86451: mov    rdi,r13
    0x2d86454: mov    esi,ebx
    0x2d86456: mov    rdx,rsp
    0x2d86459: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x2d8645e: mov    rdi,r13
    0x2d86461: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2d86466: mov    rbx,rax
    0x2d86469: mov    rdi,r12
    0x2d8646c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d86471: mov    rdi,rbx
    0x2d86474: mov    esi,eax
    0x2d86476: call   1ed0f20 <GameCore::Player::Influence::LevyMilitary(GameCore::PlayerTypes)@plt>
    0x2d8647b: lea    rdi,[rsp+0x10]
    0x2d86480: mov    esi,0xfe5ae7d7
    0x2d86485: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d8648a: lea    r12,[rsp+0x20]
    0x2d8648f: mov    rdi,r12
    0x2d86492: mov    rsi,rbp
    0x2d86495: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8649a: mov    rdi,rbp
    0x2d8649d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d864a2: mov    r13,rax
    0x2d864a5: mov    rdi,rbp
    0x2d864a8: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d864ad: mov    ebx,eax
    0x2d864af: mov    rdi,rbp
    0x2d864b2: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d864b7: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d864bc: mov    rsi,r12
    0x2d864bf: mov    rdx,r13
    0x2d864c2: mov    ecx,ebx
    0x2d864c4: mov    r8d,eax
    0x2d864c7: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d864cc: mov    rdi,r15
    0x2d864cf: mov    rsi,rbp
    0x2d864d2: mov    rdx,r14
    0x2d864d5: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d864da: add    rsp,0x28
    0x2d864de: pop    rbx
    0x2d864df: pop    r12
    0x2d864e1: pop    r13
    0x2d864e3: pop    r14
    0x2d864e5: pop    r15
    0x2d864e7: pop    rbp
    0x2d864e8: ret
    */
    throw "TODO: reconstruct 0x2d86390";
}
// XP2 pending 0x2d864f0
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroForceLevyMilitary::MakeRequest() {
    /* XP2 assembly
    0x2d864f0: push   r14
    0x2d864f2: push   rbx
    0x2d864f3: push   rax
    0x2d864f4: mov    rbx,rdi
    0x2d864f7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d864fc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d86501: mov    rcx,QWORD PTR [rax]
    0x2d86504: mov    esi,0xe6a84cbe
    0x2d86509: mov    rdi,rax
    0x2d8650c: call   QWORD PTR [rcx+0x90]
    0x2d86512: mov    DWORD PTR [rbx],eax
    0x2d86514: mov    rax,rbx
    0x2d86517: add    rsp,0x8
    0x2d8651b: pop    rbx
    0x2d8651c: pop    r14
    0x2d8651e: ret
    0x2d8651f: mov    r14,rax
    0x2d86522: mov    rdi,rbx
    0x2d86525: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8652a: mov    rdi,r14
    0x2d8652d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d864f0";
}
// XP2 pending 0x2d861b0
bool GameCore::Unit::Commands::HeroForceLevyMilitary::CanLevyPlayerMilitary(GameCore::PlayerTypes eMyPlayer, GameCore::PlayerTypes eSubjectPlayer, GameCore::Unit::Commands::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d861b0: push   rbp
    0x2d861b1: push   r15
    0x2d861b3: push   r14
    0x2d861b5: push   r12
    0x2d861b7: push   rbx
    0x2d861b8: sub    rsp,0x90
    0x2d861bf: mov    r14,rcx
    0x2d861c2: mov    r15d,edx
    0x2d861c5: mov    ebp,esi
    0x2d861c7: xor    ecx,ecx
    0x2d861c9: cmp    ebp,0xffffffff
    0x2d861cc: je     2d8635b
    0x2d861d2: cmp    r15d,0xffffffff
    0x2d861d6: je     2d8635b
    0x2d861dc: mov    edi,ebp
    0x2d861de: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d861e3: mov    edi,r15d
    0x2d861e6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d861eb: mov    rbx,rax
    0x2d861ee: mov    rdi,rbx
    0x2d861f1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2d861f6: mov    rdi,rax
    0x2d861f9: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2d861fe: cmp    eax,ebp
    0x2d86200: jne    2d8624c
    0x2d86202: mov    rdi,rbx
    0x2d86205: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2d8620a: mov    rdi,rax
    0x2d8620d: call   1e05530 <GameCore::Player::Influence::HasLevyActive() const@plt>
    0x2d86212: test   al,al
    0x2d86214: je     2d862a6
    0x2d8621a: test   r14,r14
    0x2d8621d: je     2d86359
    0x2d86223: lea    rsi,[rip+0x20c54f]        # 2f92779 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0x109>
    0x2d8622a: lea    rbx,[rsp+0x10]
    0x2d8622f: mov    rdi,rbx
    0x2d86232: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d86237: mov    esi,0x87150719
    0x2d8623c: mov    rdi,r14
    0x2d8623f: mov    rdx,rbx
    0x2d86242: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d86247: jmp    2d8634f
    0x2d8624c: test   r14,r14
    0x2d8624f: je     2d86359
    0x2d86255: mov    rdi,rbx
    0x2d86258: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2d8625d: mov    rdi,rax
    0x2d86260: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x2d86265: mov    rbx,rax
    0x2d86268: lea    rsi,[rip+0x20c4d8]        # 2f92747 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0xd7>
    0x2d8626f: lea    rdi,[rsp+0x10]
    0x2d86274: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d86279: mov    rax,QWORD PTR [rbx]
    0x2d8627c: mov    rdi,rbx
    0x2d8627f: call   QWORD PTR [rax+0x30]
    0x2d86282: lea    rdi,[rsp+0x10]
    0x2d86287: mov    rsi,rax
    0x2d8628a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d8628f: lea    rdx,[rsp+0x10]
    0x2d86294: mov    esi,0x87150719
    0x2d86299: mov    rdi,r14
    0x2d8629c: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d862a1: jmp    2d8634f
    0x2d862a6: mov    rdi,rbx
    0x2d862a9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2d862ae: mov    rdi,rax
    0x2d862b1: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2d862b6: mov    rbx,rax
    0x2d862b9: mov    rdi,rbx
    0x2d862bc: call   1f69a40 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::begin() const@plt>
    0x2d862c1: mov    QWORD PTR [rsp+0x10],rax
    0x2d862c6: mov    rdi,rbx
    0x2d862c9: call   1f7ddd0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::end() const@plt>
    0x2d862ce: mov    QWORD PTR [rsp+0x8],rax
    0x2d862d3: lea    rdi,[rsp+0x10]
    0x2d862d8: lea    rsi,[rsp+0x8]
    0x2d862dd: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d862e2: test   al,al
    0x2d862e4: je     2d86326
    0x2d862e6: lea    rbp,[rsp+0x10]
    0x2d862eb: lea    r12,[rsp+0x8]
    0x2d862f0: mov    rdi,rbp
    0x2d862f3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d862f8: mov    rdi,rax
    0x2d862fb: mov    esi,r15d
    0x2d862fe: call   1f3c280 <GameCore::Unit::Instance::CanBeLevied(GameCore::PlayerTypes) const@plt>
    0x2d86303: mov    ebx,eax
    0x2d86305: test   bl,bl
    0x2d86307: jne    2d8636d
    0x2d86309: mov    rdi,rbp
    0x2d8630c: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2d86311: mov    rdi,rbp
    0x2d86314: mov    rsi,r12
    0x2d86317: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d8631c: test   al,al
    0x2d8631e: jne    2d862f0
    0x2d86320: mov    cl,0x1
    0x2d86322: test   bl,bl
    0x2d86324: jne    2d8635b
    0x2d86326: test   r14,r14
    0x2d86329: je     2d86359
    0x2d8632b: lea    rsi,[rip+0x20c470]        # 2f927a2 <typeinfo name for GameCore::Unit::Commands::HeroDestroyDevelopment+0x132>
    0x2d86332: lea    rbx,[rsp+0x10]
    0x2d86337: mov    rdi,rbx
    0x2d8633a: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d8633f: mov    esi,0x87150719
    0x2d86344: mov    rdi,r14
    0x2d86347: mov    rdx,rbx
    0x2d8634a: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8634f: lea    rdi,[rsp+0x10]
    0x2d86354: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86359: xor    ecx,ecx
    0x2d8635b: mov    eax,ecx
    0x2d8635d: add    rsp,0x90
    0x2d86364: pop    rbx
    0x2d86365: pop    r12
    0x2d86367: pop    r14
    0x2d86369: pop    r15
    0x2d8636b: pop    rbp
    0x2d8636c: ret
    0x2d8636d: mov    cl,0x1
    0x2d8636f: jmp    2d8635b
    0x2d86371: jmp    2d86375
    0x2d86373: jmp    2d86375
    0x2d86375: mov    rbx,rax
    0x2d86378: lea    rdi,[rsp+0x10]
    0x2d8637d: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86382: mov    rdi,rbx
    0x2d86385: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d861b0";
}
#endif // XP2 scaffold

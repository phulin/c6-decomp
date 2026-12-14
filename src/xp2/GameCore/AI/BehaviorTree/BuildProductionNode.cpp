#include "xp2/GameCore/AI/BehaviorTree/BuildProductionNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d3fc0
GameCore::AI::BehaviorTree::ACTION_STATE BuildProductionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d3fc0: push   rbp
    0x26d3fc1: push   r15
    0x26d3fc3: push   r14
    0x26d3fc5: push   r13
    0x26d3fc7: push   r12
    0x26d3fc9: push   rbx
    0x26d3fca: sub    rsp,0x18
    0x26d3fce: mov    rbp,rdx
    0x26d3fd1: mov    r14,rsi
    0x26d3fd4: mov    r15,rdi
    0x26d3fd7: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3fdc: test   rax,rax
    0x26d3fdf: je     26d402f
    0x26d3fe1: mov    DWORD PTR [r15+0x20],0xffffffff
    0x26d3fe9: mov    rdi,r15
    0x26d3fec: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3ff1: mov    r12,rax
    0x26d3ff4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d3ff9: mov    rcx,QWORD PTR [rax]
    0x26d3ffc: mov    rdi,rax
    0x26d3fff: mov    rsi,r12
    0x26d4002: call   QWORD PTR [rcx+0x78]
    0x26d4005: mov    rbx,rax
    0x26d4008: mov    rax,QWORD PTR [rbx]
    0x26d400b: mov    rdi,rbx
    0x26d400e: call   QWORD PTR [rax+0x38]
    0x26d4011: mov    rdi,rax
    0x26d4014: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x26d4019: cmp    eax,0xffffffff
    0x26d401c: je     26d4039
    0x26d401e: mov    rdi,r14
    0x26d4021: call   1f7b880 <GameCore::Player::Instance::GetUnitModifiedWonderPercent() const@plt>
    0x26d4026: test   eax,eax
    0x26d4028: jg     26d405f
    0x26d402a: jmp    26d41dc
    0x26d402f: mov    ebx,0x4
    0x26d4034: jmp    26d4205
    0x26d4039: mov    rax,QWORD PTR [rbx]
    0x26d403c: mov    rdi,rbx
    0x26d403f: call   QWORD PTR [rax+0x38]
    0x26d4042: mov    rdi,rax
    0x26d4045: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26d404a: cmp    eax,0xffffffff
    0x26d404d: je     26d405f
    0x26d404f: mov    rdi,r14
    0x26d4052: call   1f29b40 <GameCore::Player::Instance::GetUnitModifiedDistrictPercent() const@plt>
    0x26d4057: test   eax,eax
    0x26d4059: jle    26d41dc
    0x26d405f: mov    rdi,rsp
    0x26d4062: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d4067: mov    rdi,r14
    0x26d406a: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d406f: mov    rbx,rax
    0x26d4072: mov    rdi,rbp
    0x26d4075: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d407a: mov    rdx,rsp
    0x26d407d: mov    rdi,rbx
    0x26d4080: mov    esi,eax
    0x26d4082: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d4087: mov    rdi,rsp
    0x26d408a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d408f: mov    ebx,0x1
    0x26d4094: test   eax,eax
    0x26d4096: je     26d41fd
    0x26d409c: mov    DWORD PTR [r15+0x20],0xffffffff
    0x26d40a4: mov    rbx,rsp
    0x26d40a7: mov    rdi,rbx
    0x26d40aa: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d40af: mov    rbp,rax
    0x26d40b2: mov    rdi,rbx
    0x26d40b5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d40ba: xor    ebx,ebx
    0x26d40bc: cmp    rbp,rax
    0x26d40bf: je     26d419e
    0x26d40c5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d40d0: mov    rdi,r14
    0x26d40d3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d40d8: mov    esi,DWORD PTR [rbp+0x0]
    0x26d40db: mov    rdi,rax
    0x26d40de: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d40e3: mov    r13,rax
    0x26d40e6: test   r13,r13
    0x26d40e9: je     26d4189
    0x26d40ef: mov    rdi,r13
    0x26d40f2: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26d40f7: test   eax,eax
    0x26d40f9: jle    26d4189
    0x26d40ff: mov    rdi,r13
    0x26d4102: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d4107: mov    rdi,rax
    0x26d410a: mov    rsi,r12
    0x26d410d: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d4112: test   al,al
    0x26d4114: jne    26d41e3
    0x26d411a: mov    rdi,r13
    0x26d411d: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d4122: test   rax,rax
    0x26d4125: je     26d4152
    0x26d4127: mov    rdi,r13
    0x26d412a: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d412f: mov    edx,0x1
    0x26d4134: mov    ecx,0x1
    0x26d4139: xor    r8d,r8d
    0x26d413c: xor    r9d,r9d
    0x26d413f: mov    rdi,rax
    0x26d4142: mov    rsi,r12
    0x26d4145: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d414a: test   al,al
    0x26d414c: jne    26d41e3
    0x26d4152: mov    rdi,r13
    0x26d4155: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d415a: test   rax,rax
    0x26d415d: je     26d4189
    0x26d415f: mov    rdi,r13
    0x26d4162: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d4167: mov    edx,0x1
    0x26d416c: xor    ecx,ecx
    0x26d416e: xor    r8d,r8d
    0x26d4171: xor    r9d,r9d
    0x26d4174: mov    rdi,rax
    0x26d4177: mov    rsi,r12
    0x26d417a: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d417f: mov    cl,0x1
    0x26d4181: test   al,al
    0x26d4183: jne    26d4187
    0x26d4185: mov    ecx,ebx
    0x26d4187: mov    ebx,ecx
    0x26d4189: add    rbp,0x4
    0x26d418d: mov    rdi,rsp
    0x26d4190: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d4195: cmp    rbp,rax
    0x26d4198: jne    26d40d0
    0x26d419e: mov    eax,DWORD PTR [r15+0x20]
    0x26d41a2: xor    r13d,r13d
    0x26d41a5: cmp    eax,0xffffffff
    0x26d41a8: je     26d41f4
    0x26d41aa: add    r15,0x10
    0x26d41ae: mov    rdi,r15
    0x26d41b1: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d41b6: mov    ebx,0x1
    0x26d41bb: test   rax,rax
    0x26d41be: je     26d41cd
    0x26d41c0: mov    rdi,r15
    0x26d41c3: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d41c8: cmp    BYTE PTR [rax],0x0
    0x26d41cb: je     26d41fd
    0x26d41cd: mov    esi,0xffffffff
    0x26d41d2: mov    rdi,r13
    0x26d41d5: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d41da: jmp    26d41fd
    0x26d41dc: mov    ebx,0x3
    0x26d41e1: jmp    26d4205
    0x26d41e3: mov    rdi,r13
    0x26d41e6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d41eb: mov    DWORD PTR [r15+0x20],eax
    0x26d41ef: cmp    eax,0xffffffff
    0x26d41f2: jne    26d41aa
    0x26d41f4: and    bl,0x1
    0x26d41f7: xor    bl,0x3
    0x26d41fa: movzx  ebx,bl
    0x26d41fd: mov    rdi,rsp
    0x26d4200: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d4205: mov    eax,ebx
    0x26d4207: add    rsp,0x18
    0x26d420b: pop    rbx
    0x26d420c: pop    r12
    0x26d420e: pop    r13
    0x26d4210: pop    r14
    0x26d4212: pop    r15
    0x26d4214: pop    rbp
    0x26d4215: ret
    0x26d4216: jmp    26d421c
    0x26d4218: jmp    26d421c
    0x26d421a: jmp    26d421c
    0x26d421c: mov    rbx,rax
    0x26d421f: mov    rdi,rsp
    0x26d4222: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d4227: mov    rdi,rbx
    0x26d422a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d3fc0);
}

// XP2 pending 0x26d4230
const char * BuildProductionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d4230: push   rbp
    0x26d4231: push   r14
    0x26d4233: push   rbx
    0x26d4234: mov    rbx,rcx
    0x26d4237: mov    ebp,esi
    0x26d4239: mov    r14,rdi
    0x26d423c: lea    rsi,[rip+0x728b0f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d4243: mov    rdi,rbx
    0x26d4246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d424b: add    ebp,0xfffffffd
    0x26d424e: cmp    ebp,0x2
    0x26d4251: jb     26d4288
    0x26d4253: mov    rdi,r14
    0x26d4256: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d425b: test   rax,rax
    0x26d425e: je     26d4288
    0x26d4260: mov    rdi,r14
    0x26d4263: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d4268: mov    ebp,DWORD PTR [rax]
    0x26d426a: mov    rdi,r14
    0x26d426d: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d4272: mov    ecx,DWORD PTR [rax+0x4]
    0x26d4275: lea    rsi,[rip+0x830958]        # 2f04bd4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x694>
    0x26d427c: xor    eax,eax
    0x26d427e: mov    rdi,rbx
    0x26d4281: mov    edx,ebp
    0x26d4283: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d4288: mov    rdi,rbx
    0x26d428b: pop    rbx
    0x26d428c: pop    r14
    0x26d428e: pop    rbp
    0x26d428f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d4230);
}

// XP2 pending 0x26d42a0
void BuildProductionNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d42a0: push   r15
    0x26d42a2: push   r14
    0x26d42a4: push   rbx
    0x26d42a5: sub    rsp,0x20
    0x26d42a9: mov    rbx,rcx
    0x26d42ac: mov    r14,rdi
    0x26d42af: mov    rdi,rbx
    0x26d42b2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d42b7: test   al,al
    0x26d42b9: jne    26d43d7
    0x26d42bf: mov    rdi,rbx
    0x26d42c2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d42c7: mov    esi,DWORD PTR [r14+0x20]
    0x26d42cb: mov    rdi,rax
    0x26d42ce: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d42d3: mov    r15,rax
    0x26d42d6: mov    rdi,r14
    0x26d42d9: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d42de: mov    rbx,rax
    0x26d42e1: test   r15,r15
    0x26d42e4: je     26d43d7
    0x26d42ea: mov    rdi,r15
    0x26d42ed: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d42f2: test   al,al
    0x26d42f4: jne    26d43d7
    0x26d42fa: mov    rdi,r15
    0x26d42fd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d4302: mov    rdi,rax
    0x26d4305: mov    rsi,rbx
    0x26d4308: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d430d: test   al,al
    0x26d430f: je     26d43d7
    0x26d4315: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d431a: mov    rcx,QWORD PTR [rax]
    0x26d431d: mov    rdi,rax
    0x26d4320: mov    rsi,rbx
    0x26d4323: call   QWORD PTR [rcx+0x78]
    0x26d4326: mov    r14,rax
    0x26d4329: mov    rax,QWORD PTR [r14]
    0x26d432c: mov    rdi,r14
    0x26d432f: call   QWORD PTR [rax+0x38]
    0x26d4332: mov    rdi,rax
    0x26d4335: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x26d433a: cmp    eax,0xffffffff
    0x26d433d: je     26d4380
    0x26d433f: mov    rdi,rsp
    0x26d4342: call   1eb55d0 <GameCore::Unit::Commands::WonderProduction::MakeRequest()@plt>
    0x26d4347: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d434c: mov    rbx,QWORD PTR [rax]
    0x26d434f: mov    rdx,rsp
    0x26d4352: xor    ecx,ecx
    0x26d4354: xor    r8d,r8d
    0x26d4357: mov    rdi,rax
    0x26d435a: mov    rsi,r15
    0x26d435d: call   QWORD PTR [rbx+0x50]
    0x26d4360: test   al,al
    0x26d4362: je     26d4378
    0x26d4364: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d4369: mov    rcx,QWORD PTR [rax]
    0x26d436c: mov    rdx,rsp
    0x26d436f: mov    rdi,rax
    0x26d4372: mov    rsi,r15
    0x26d4375: call   QWORD PTR [rcx+0x60]
    0x26d4378: mov    rdi,rsp
    0x26d437b: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d4380: mov    rax,QWORD PTR [r14]
    0x26d4383: mov    rdi,r14
    0x26d4386: call   QWORD PTR [rax+0x38]
    0x26d4389: mov    rdi,rax
    0x26d438c: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26d4391: cmp    eax,0xffffffff
    0x26d4394: je     26d43d7
    0x26d4396: mov    rdi,rsp
    0x26d4399: call   1f046b0 <GameCore::Unit::Commands::DistrictProduction::MakeRequest()@plt>
    0x26d439e: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d43a3: mov    rbx,QWORD PTR [rax]
    0x26d43a6: mov    rdx,rsp
    0x26d43a9: xor    ecx,ecx
    0x26d43ab: xor    r8d,r8d
    0x26d43ae: mov    rdi,rax
    0x26d43b1: mov    rsi,r15
    0x26d43b4: call   QWORD PTR [rbx+0x50]
    0x26d43b7: test   al,al
    0x26d43b9: je     26d43cf
    0x26d43bb: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d43c0: mov    rcx,QWORD PTR [rax]
    0x26d43c3: mov    rdx,rsp
    0x26d43c6: mov    rdi,rax
    0x26d43c9: mov    rsi,r15
    0x26d43cc: call   QWORD PTR [rcx+0x60]
    0x26d43cf: mov    rdi,rsp
    0x26d43d2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d43d7: add    rsp,0x20
    0x26d43db: pop    rbx
    0x26d43dc: pop    r14
    0x26d43de: pop    r15
    0x26d43e0: ret
    0x26d43e1: jmp    26d43e3
    0x26d43e3: mov    rbx,rax
    0x26d43e6: mov    rdi,rsp
    0x26d43e9: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d43ee: mov    rdi,rbx
    0x26d43f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d42a0);
}

} // namespace xp2::GameCore::AI::BehaviorTree

#include "xp2/GameCore/AI/BehaviorTree/ReservePlotNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26dfd20
GameCore::AI::BehaviorTree::ACTION_STATE ReservePlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dfd20: push   rbp
    0x26dfd21: push   r15
    0x26dfd23: push   r14
    0x26dfd25: push   r13
    0x26dfd27: push   r12
    0x26dfd29: push   rbx
    0x26dfd2a: sub    rsp,0x38
    0x26dfd2e: mov    r14,r8
    0x26dfd31: mov    r12,rcx
    0x26dfd34: mov    rbx,rdi
    0x26dfd37: mov    rdi,r12
    0x26dfd3a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dfd3f: mov    r13d,0x1
    0x26dfd45: test   al,al
    0x26dfd47: jne    26dfff7
    0x26dfd4d: lea    r15,[rbx+0x30]
    0x26dfd51: mov    rdi,r15
    0x26dfd54: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26dfd59: mov    DWORD PTR [rsp+0x8],0x0
    0x26dfd61: mov    ecx,0x0
    0x26dfd66: test   rax,rax
    0x26dfd69: je     26dfd85
    0x26dfd6b: mov    rdi,r15
    0x26dfd6e: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26dfd73: mov    rdi,rax
    0x26dfd76: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dfd7b: mov    rdi,rax
    0x26dfd7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26dfd83: mov    ecx,eax
    0x26dfd85: mov    DWORD PTR [rsp+0xc],ecx
    0x26dfd89: lea    rbp,[rbx+0x20]
    0x26dfd8d: mov    rdi,rbp
    0x26dfd90: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfd95: test   rax,rax
    0x26dfd98: je     26dfda8
    0x26dfd9a: mov    rdi,rbp
    0x26dfd9d: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfda2: mov    eax,DWORD PTR [rax]
    0x26dfda4: mov    DWORD PTR [rsp+0x8],eax
    0x26dfda8: mov    eax,DWORD PTR [rbx+0x40]
    0x26dfdab: add    eax,0x1
    0x26dfdae: cmp    eax,0x2
    0x26dfdb1: jae    26dfe56
    0x26dfdb7: mov    rdi,rbx
    0x26dfdba: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfdbf: test   rax,rax
    0x26dfdc2: je     26dfff7
    0x26dfdc8: mov    rdi,rbx
    0x26dfdcb: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfdd0: mov    rdi,rax
    0x26dfdd3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26dfdd8: test   al,al
    0x26dfdda: je     26dfff7
    0x26dfde0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26dfde5: mov    rbp,rax
    0x26dfde8: mov    rax,QWORD PTR [rbp+0x0]
    0x26dfdec: mov    r15,QWORD PTR [rax+0x78]
    0x26dfdf0: mov    rdi,rbx
    0x26dfdf3: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfdf8: mov    rdi,rbp
    0x26dfdfb: mov    rsi,rax
    0x26dfdfe: call   r15
    0x26dfe01: mov    r15,rax
    0x26dfe04: test   r15,r15
    0x26dfe07: je     26dfff1
    0x26dfe0d: lea    r13,[rbx+0x10]
    0x26dfe11: mov    rdi,r13
    0x26dfe14: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfe19: test   rax,rax
    0x26dfe1c: je     26dfea5
    0x26dfe22: mov    rdi,r12
    0x26dfe25: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dfe2a: mov    rbp,rax
    0x26dfe2d: mov    rdi,r13
    0x26dfe30: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfe35: mov    esi,DWORD PTR [rax]
    0x26dfe37: mov    rdi,rbp
    0x26dfe3a: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dfe3f: test   rax,rax
    0x26dfe42: je     26dfea5
    0x26dfe44: mov    rdi,r13
    0x26dfe47: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfe4c: mov    eax,DWORD PTR [rax]
    0x26dfe4e: mov    DWORD PTR [rbx+0x40],eax
    0x26dfe51: jmp    26dff25
    0x26dfe56: cmp    DWORD PTR [rbx+0x44],0x0
    0x26dfe5a: js     26dfdb7
    0x26dfe60: mov    rdi,r12
    0x26dfe63: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dfe68: mov    esi,DWORD PTR [rbx+0x40]
    0x26dfe6b: mov    rdi,rax
    0x26dfe6e: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dfe73: test   rax,rax
    0x26dfe76: je     26dfff1
    0x26dfe7c: mov    rdi,rax
    0x26dfe7f: call   1e79070 <GameCore::City::Instance::EditCityBuildAI()@plt>
    0x26dfe84: mov    rbp,rax
    0x26dfe87: mov    r15d,DWORD PTR [rbx+0x44]
    0x26dfe8b: mov    rdi,r14
    0x26dfe8e: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dfe93: mov    rdi,rbp
    0x26dfe96: mov    esi,r15d
    0x26dfe99: mov    edx,eax
    0x26dfe9b: call   1f357d0 <GameCore::AI::CityBuild::ReleaseReservation(int, unsigned int)@plt>
    0x26dfea0: jmp    26dfdb7
    0x26dfea5: lea    rdi,[rsp+0x10]
    0x26dfeaa: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26dfeaf: mov    rdi,r12
    0x26dfeb2: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26dfeb7: mov    r13,rax
    0x26dfeba: mov    rdi,r14
    0x26dfebd: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dfec2: lea    rdx,[rsp+0x10]
    0x26dfec7: mov    rdi,r13
    0x26dfeca: mov    esi,eax
    0x26dfecc: call   1fad720 <GameCore::AI::Control::Manager::GetMyCities(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26dfed1: lea    rdi,[rsp+0x10]
    0x26dfed6: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dfedb: test   eax,eax
    0x26dfedd: je     26dfeef
    0x26dfedf: lea    rdi,[rsp+0x10]
    0x26dfee4: xor    esi,esi
    0x26dfee6: call   1f6e600 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x26dfeeb: mov    eax,DWORD PTR [rax]
    0x26dfeed: jmp    26dff18
    0x26dfeef: mov    rax,QWORD PTR [r15]
    0x26dfef2: mov    rdi,r15
    0x26dfef5: call   QWORD PTR [rax+0x38]
    0x26dfef8: lea    rdi,[rsp+0x30]
    0x26dfefd: mov    rsi,rax
    0x26dff00: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26dff05: lea    rdi,[rsp+0x30]
    0x26dff0a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26dff0f: cmp    eax,0xffffffff
    0x26dff12: je     26dffe7
    0x26dff18: mov    DWORD PTR [rbx+0x40],eax
    0x26dff1b: lea    rdi,[rsp+0x10]
    0x26dff20: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dff25: mov    rax,QWORD PTR [r15]
    0x26dff28: mov    rdi,r15
    0x26dff2b: call   QWORD PTR [rax+0x38]
    0x26dff2e: lea    rbp,[rsp+0x10]
    0x26dff33: mov    rdi,rbp
    0x26dff36: mov    rsi,rax
    0x26dff39: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26dff3e: mov    rdi,rbp
    0x26dff41: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x26dff46: mov    ebp,eax
    0x26dff48: mov    rdi,r12
    0x26dff4b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dff50: mov    r13d,0x4
    0x26dff56: cmp    ebp,eax
    0x26dff58: jne    26dfff7
    0x26dff5e: mov    rdi,r12
    0x26dff61: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dff66: test   al,al
    0x26dff68: jne    26dfff1
    0x26dff6e: mov    rdi,r12
    0x26dff71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dff76: mov    esi,DWORD PTR [rbx+0x40]
    0x26dff79: mov    rdi,rax
    0x26dff7c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dff81: test   rax,rax
    0x26dff84: je     26dfff1
    0x26dff86: mov    rdi,rax
    0x26dff89: call   1e79070 <GameCore::City::Instance::EditCityBuildAI()@plt>
    0x26dff8e: mov    r12,rax
    0x26dff91: mov    rsi,r15
    0x26dff94: lea    r15,[rsp+0x10]
    0x26dff99: mov    rdi,r15
    0x26dff9c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dffa1: mov    rdi,r14
    0x26dffa4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dffa9: mov    ebp,eax
    0x26dffab: lea    r14,[rsp+0x28]
    0x26dffb0: mov    rdi,r14
    0x26dffb3: mov    esi,DWORD PTR [rsp+0x8]
    0x26dffb7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dffbc: mov    rdi,r12
    0x26dffbf: mov    rsi,r15
    0x26dffc2: mov    edx,ebp
    0x26dffc4: mov    rcx,r14
    0x26dffc7: mov    r8d,DWORD PTR [rsp+0xc]
    0x26dffcc: call   1f70400 <GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)@plt>
    0x26dffd1: mov    r13d,eax
    0x26dffd4: mov    DWORD PTR [rbx+0x44],r13d
    0x26dffd8: test   r13d,r13d
    0x26dffdb: js     26dfff1
    0x26dffdd: shr    r13d,0x1e
    0x26dffe1: or     r13d,0x1
    0x26dffe5: jmp    26dfff7
    0x26dffe7: lea    rdi,[rsp+0x10]
    0x26dffec: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dfff1: mov    r13d,0x3
    0x26dfff7: mov    eax,r13d
    0x26dfffa: add    rsp,0x38
    0x26dfffe: pop    rbx
    0x26dffff: pop    r12
    0x26e0001: pop    r13
    0x26e0003: pop    r14
    0x26e0005: pop    r15
    0x26e0007: pop    rbp
    0x26e0008: ret
    0x26e0009: jmp    26e000b
    0x26e000b: mov    rbx,rax
    0x26e000e: lea    rdi,[rsp+0x10]
    0x26e0013: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e0018: mov    rdi,rbx
    0x26e001b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dfd20);
}

// XP2 pending 0x26e0020
const char * ReservePlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e0020: push   rbp
    0x26e0021: push   r15
    0x26e0023: push   r14
    0x26e0025: push   rbx
    0x26e0026: push   rax
    0x26e0027: mov    rbx,rcx
    0x26e002a: mov    r15d,esi
    0x26e002d: mov    rbp,rdi
    0x26e0030: lea    rsi,[rip+0x71cd1b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26e0037: mov    rdi,rbx
    0x26e003a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26e003f: mov    rdi,rbp
    0x26e0042: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e0047: test   rax,rax
    0x26e004a: je     26e0071
    0x26e004c: mov    rdi,rbp
    0x26e004f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e0054: mov    r14d,DWORD PTR [rax]
    0x26e0057: mov    rdi,rbp
    0x26e005a: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e005f: mov    ecx,DWORD PTR [rax+0x4]
    0x26e0062: cmp    r15d,0x3
    0x26e0066: jne    26e0082
    0x26e0068: lea    rsi,[rip+0x8252db]        # 2f0534a <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x11a>
    0x26e006f: jmp    26e0089
    0x26e0071: lea    rsi,[rip+0x8252a3]        # 2f0531b <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xeb>
    0x26e0078: mov    rdi,rbx
    0x26e007b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26e0080: jmp    26e0096
    0x26e0082: lea    rsi,[rip+0x8252ac]        # 2f05335 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x105>
    0x26e0089: xor    eax,eax
    0x26e008b: mov    rdi,rbx
    0x26e008e: mov    edx,r14d
    0x26e0091: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26e0096: mov    rdi,rbx
    0x26e0099: add    rsp,0x8
    0x26e009d: pop    rbx
    0x26e009e: pop    r14
    0x26e00a0: pop    r15
    0x26e00a2: pop    rbp
    0x26e00a3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e0020);
}

// XP2 pending 0x26e00b0
void ReservePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26e00b0: ret
    */
    xp2::unimplemented(0x26e00b0);
}

} // namespace xp2::GameCore::AI::BehaviorTree

#include "xp2/GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26df930
GameCore::AI::BehaviorTree::ACTION_STATE PurchasePlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26df930: push   rbp
    0x26df931: push   r15
    0x26df933: push   r14
    0x26df935: push   r13
    0x26df937: push   r12
    0x26df939: push   rbx
    0x26df93a: sub    rsp,0x18
    0x26df93e: mov    r12,rdx
    0x26df941: mov    r14,rsi
    0x26df944: mov    r15,rdi
    0x26df947: mov    BYTE PTR [r15+0x34],0x0
    0x26df94c: lea    rbx,[r15+0x10]
    0x26df950: mov    rdi,rbx
    0x26df953: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df958: test   rax,rax
    0x26df95b: je     26dfa0a
    0x26df961: mov    rdi,rbx
    0x26df964: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df969: mov    rdi,rax
    0x26df96c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26df971: mov    ecx,eax
    0x26df973: mov    eax,0x1
    0x26df978: test   cl,cl
    0x26df97a: je     26dfa0f
    0x26df980: mov    edx,DWORD PTR [r15+0x30]
    0x26df984: test   edx,edx
    0x26df986: je     26df9b6
    0x26df988: lea    r13,[rsp+0x8]
    0x26df98d: mov    rdi,r13
    0x26df990: mov    rsi,r12
    0x26df993: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26df998: xor    esi,esi
    0x26df99a: mov    rdi,r13
    0x26df99d: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26df9a2: mov    ebp,eax
    0x26df9a4: mov    rdi,r13
    0x26df9a7: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26df9ac: mov    eax,0x2
    0x26df9b1: test   bpl,bpl
    0x26df9b4: jne    26dfa0f
    0x26df9b6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26df9bb: mov    rbp,rax
    0x26df9be: mov    rax,QWORD PTR [rbp+0x0]
    0x26df9c2: mov    r12,QWORD PTR [rax+0x78]
    0x26df9c6: mov    rdi,rbx
    0x26df9c9: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df9ce: mov    rdi,rbp
    0x26df9d1: mov    rsi,rax
    0x26df9d4: call   r12
    0x26df9d7: mov    rdi,rax
    0x26df9da: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26df9df: mov    ebx,eax
    0x26df9e1: mov    rdi,r14
    0x26df9e4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df9e9: mov    ecx,eax
    0x26df9eb: mov    eax,0x1
    0x26df9f0: cmp    ebx,ecx
    0x26df9f2: je     26dfa0f
    0x26df9f4: mov    eax,0x3
    0x26df9f9: cmp    ebx,0xffffffff
    0x26df9fc: jne    26dfa0f
    0x26df9fe: mov    BYTE PTR [r15+0x34],0x1
    0x26dfa03: mov    eax,0x2
    0x26dfa08: jmp    26dfa0f
    0x26dfa0a: mov    eax,0x4
    0x26dfa0f: add    rsp,0x18
    0x26dfa13: pop    rbx
    0x26dfa14: pop    r12
    0x26dfa16: pop    r13
    0x26dfa18: pop    r14
    0x26dfa1a: pop    r15
    0x26dfa1c: pop    rbp
    0x26dfa1d: ret
    */
    xp2::unimplemented(0x26df930);
}

// XP2 pending 0x26dfa20
const char * PurchasePlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dfa20: push   r15
    0x26dfa22: push   r14
    0x26dfa24: push   rbx
    0x26dfa25: sub    rsp,0x10
    0x26dfa29: mov    r14,rcx
    0x26dfa2c: mov    rbx,rdi
    0x26dfa2f: or     esi,0x1
    0x26dfa32: cmp    esi,0x5
    0x26dfa35: jne    26dfa43
    0x26dfa37: lea    rbx,[rip+0x71d314]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dfa3e: jmp    26dfb37
    0x26dfa43: mov    eax,DWORD PTR [rbx+0x30]
    0x26dfa46: mov    r15,rsp
    0x26dfa49: mov    rdi,r15
    0x26dfa4c: mov    rsi,rdx
    0x26dfa4f: mov    edx,eax
    0x26dfa51: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26dfa56: mov    rdi,r15
    0x26dfa59: call   1f9cae0 <GameCore::AI::Control::PurchasePlotContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>() const@plt>
    0x26dfa5e: mov    r15,rax
    0x26dfa61: mov    rdi,rsp
    0x26dfa64: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfa69: test   r15,r15
    0x26dfa6c: je     26dfac1
    0x26dfa6e: mov    edi,DWORD PTR [rbx+0x38]
    0x26dfa71: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26dfa76: add    rbx,0x10
    0x26dfa7a: mov    rdi,rbx
    0x26dfa7d: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26dfa82: mov    edx,DWORD PTR [rax]
    0x26dfa84: mov    ecx,DWORD PTR [rax+0x4]
    0x26dfa87: lea    rsi,[rip+0x825874]        # 2f05302 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xd2>
    0x26dfa8e: xor    eax,eax
    0x26dfa90: mov    rdi,r14
    0x26dfa93: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dfa98: mov    rdi,r15
    0x26dfa9b: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26dfaa0: add    eax,0xfffffffe
    0x26dfaa3: cmp    eax,0x5
    0x26dfaa6: ja     26dfae5
    0x26dfaa8: lea    rcx,[rip+0x825681]        # 2f05130 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x270>
    0x26dfaaf: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26dfab3: add    rax,rcx
    0x26dfab6: jmp    rax
    0x26dfab8: lea    rsi,[rip+0x825019]        # 2f04ad8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x598>
    0x26dfabf: jmp    26dfaec
    0x26dfac1: lea    rbx,[rip+0x825826]        # 2f052ee <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xbe>
    0x26dfac8: jmp    26dfb37
    0x26dfaca: lea    rsi,[rip+0x825013]        # 2f04ae4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a4>
    0x26dfad1: jmp    26dfaec
    0x26dfad3: lea    rsi,[rip+0x825015]        # 2f04aef <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5af>
    0x26dfada: jmp    26dfaec
    0x26dfadc: lea    rsi,[rip+0x825017]        # 2f04afa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ba>
    0x26dfae3: jmp    26dfaec
    0x26dfae5: lea    rsi,[rip+0x825015]        # 2f04b01 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5c1>
    0x26dfaec: mov    rdi,r14
    0x26dfaef: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dfaf4: mov    rdi,rsp
    0x26dfaf7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dfafc: mov    rdi,r15
    0x26dfaff: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dfb04: mov    ecx,eax
    0x26dfb06: lea    rsi,[rip+0x825806]        # 2f05313 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xe3>
    0x26dfb0d: mov    rdi,rsp
    0x26dfb10: xor    eax,eax
    0x26dfb12: mov    edx,ecx
    0x26dfb14: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dfb19: mov    rsi,rsp
    0x26dfb1c: mov    rdi,r14
    0x26dfb1f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dfb24: mov    rdi,r14
    0x26dfb27: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dfb2c: mov    rbx,rax
    0x26dfb2f: mov    rdi,rsp
    0x26dfb32: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dfb37: mov    rax,rbx
    0x26dfb3a: add    rsp,0x10
    0x26dfb3e: pop    rbx
    0x26dfb3f: pop    r14
    0x26dfb41: pop    r15
    0x26dfb43: ret
    0x26dfb44: mov    rbx,rax
    0x26dfb47: mov    rdi,rsp
    0x26dfb4a: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfb4f: mov    rdi,rbx
    0x26dfb52: call   1f76d40 <_Unwind_Resume@plt>
    0x26dfb57: mov    rbx,rax
    0x26dfb5a: mov    rdi,rsp
    0x26dfb5d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dfb62: mov    rdi,rbx
    0x26dfb65: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dfa20);
}

// XP2 pending 0x26dfb70
void PurchasePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26dfb70: push   rbp
    0x26dfb71: push   r15
    0x26dfb73: push   r14
    0x26dfb75: push   r13
    0x26dfb77: push   r12
    0x26dfb79: push   rbx
    0x26dfb7a: sub    rsp,0x28
    0x26dfb7e: mov    rbx,rcx
    0x26dfb81: mov    r14,rsi
    0x26dfb84: mov    r15,rdi
    0x26dfb87: mov    rdi,rbx
    0x26dfb8a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dfb8f: test   al,al
    0x26dfb91: jne    26dfcdc
    0x26dfb97: cmp    BYTE PTR [r15+0x34],0x0
    0x26dfb9c: je     26dfcdc
    0x26dfba2: mov    edx,DWORD PTR [r15+0x30]
    0x26dfba6: mov    rbp,rsp
    0x26dfba9: mov    rdi,rbp
    0x26dfbac: mov    rsi,r14
    0x26dfbaf: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dfbb4: mov    rdi,rbp
    0x26dfbb7: call   1f9e670 <GameCore::AI::Control::PurchasePlotContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>()@plt>
    0x26dfbbc: mov    rbp,rax
    0x26dfbbf: mov    rdi,rsp
    0x26dfbc2: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfbc7: test   rbp,rbp
    0x26dfbca: jne    26dfcdc
    0x26dfbd0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26dfbd5: mov    rdi,rax
    0x26dfbd8: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26dfbdd: mov    rdi,rax
    0x26dfbe0: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26dfbe5: mov    rbp,rsp
    0x26dfbe8: mov    edx,0x3
    0x26dfbed: mov    rdi,rbp
    0x26dfbf0: mov    rsi,rax
    0x26dfbf3: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26dfbf8: mov    rdi,rbp
    0x26dfbfb: call   1f9e670 <GameCore::AI::Control::PurchasePlotContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>()@plt>
    0x26dfc00: mov    r12,rax
    0x26dfc03: test   r12,r12
    0x26dfc06: je     26dfcd4
    0x26dfc0c: mov    rdi,r14
    0x26dfc0f: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26dfc14: mov    DWORD PTR [rsp+0x14],eax
    0x26dfc18: lea    rdi,[r15+0x10]
    0x26dfc1c: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfc21: mov    rbp,rax
    0x26dfc24: mov    rdi,rbx
    0x26dfc27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dfc2c: mov    r13d,eax
    0x26dfc2f: mov    rdi,r14
    0x26dfc32: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dfc37: lea    rdi,[rsp+0x18]
    0x26dfc3c: mov    rsi,r12
    0x26dfc3f: mov    rdx,rbp
    0x26dfc42: mov    ecx,r13d
    0x26dfc45: mov    r8d,eax
    0x26dfc48: mov    r9d,DWORD PTR [rsp+0x14]
    0x26dfc4d: call   1ea5700 <GameCore::AI::Control::PurchasePlotContract::Initialize(GameCore::PlotCoord const&, GameCore::PlayerTypes, unsigned int, int)@plt>
    0x26dfc52: mov    rdi,rsp
    0x26dfc55: lea    rsi,[rsp+0x18]
    0x26dfc5a: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26dfc5f: lea    rdi,[rsp+0x18]
    0x26dfc64: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfc69: mov    rdi,rbx
    0x26dfc6c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dfc71: mov    DWORD PTR [r15+0x38],eax
    0x26dfc75: mov    rdi,rbx
    0x26dfc78: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26dfc7d: mov    rsi,rsp
    0x26dfc80: mov    rdi,rax
    0x26dfc83: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26dfc88: mov    rsi,rsp
    0x26dfc8b: mov    rdi,r14
    0x26dfc8e: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26dfc93: mov    rdi,rsp
    0x26dfc96: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dfc9b: mov    rdi,rax
    0x26dfc9e: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dfca3: mov    DWORD PTR [r15+0x30],eax
    0x26dfca7: add    r15,0x20
    0x26dfcab: mov    rdi,r15
    0x26dfcae: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dfcb3: test   rax,rax
    0x26dfcb6: je     26dfcd4
    0x26dfcb8: mov    rdi,rsp
    0x26dfcbb: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dfcc0: mov    rdi,rax
    0x26dfcc3: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dfcc8: mov    ebx,eax
    0x26dfcca: mov    rdi,r15
    0x26dfccd: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dfcd2: mov    DWORD PTR [rax],ebx
    0x26dfcd4: mov    rdi,rsp
    0x26dfcd7: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfcdc: add    rsp,0x28
    0x26dfce0: pop    rbx
    0x26dfce1: pop    r12
    0x26dfce3: pop    r13
    0x26dfce5: pop    r14
    0x26dfce7: pop    r15
    0x26dfce9: pop    rbp
    0x26dfcea: ret
    0x26dfceb: mov    rbx,rax
    0x26dfcee: lea    rdi,[rsp+0x18]
    0x26dfcf3: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfcf8: jmp    26dfd03
    0x26dfcfa: jmp    26dfd00
    0x26dfcfc: jmp    26dfd00
    0x26dfcfe: jmp    26dfd00
    0x26dfd00: mov    rbx,rax
    0x26dfd03: mov    rdi,rsp
    0x26dfd06: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfd0b: mov    rdi,rbx
    0x26dfd0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dfb70);
}

} // namespace xp2::GameCore::AI::BehaviorTree

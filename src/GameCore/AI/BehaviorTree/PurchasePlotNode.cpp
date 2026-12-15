#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df930
ACTION_STATE PurchasePlotNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    auto& state = data.get<PurchasePlotData>();
    state.MakeContract = false;
    const auto* point = state.Position.Get();
    if (!point) return BT_ERROR;
    if (!point->IsValid()) return BT_SUCCESS;
    if (state.PlotContract && currentTree.GetContract(state.PlotContract) != nullptr) return BT_RUNNING;
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map ? map->grid.GetPlot(*point) : nullptr;
    if (!plot) return BT_ERROR;
    const int player = map->GetImprovementYields().plots.at(plot->index).GetOwner();
    if (player == owner.GetID()) return BT_SUCCESS;
    if (player != -1) return BT_FAILURE;
    state.MakeContract = true;
    return BT_RUNNING;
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

// Linux XP2 RVA 0x26dfb70
void PurchasePlotNode::Execute(NodeData& data, BehaviorTree& currentTree, Manager&, Player::Instance& player) {
    if (player.game->GetConfiguration(player.GetID()).IsHuman()) return;
    auto& state = data.get<PurchasePlotData>();
    if (!state.MakeContract || currentTree.GetContract(state.PlotContract).As<Control::PurchasePlotContract>()) return;
    auto& factory = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory();
    auto handle = factory.CreateContract(Control::ContractType::PurchasePlot);
    auto* request = handle.As<Control::PurchasePlotContract>();
    handle = request->Initialize(*state.Position.Get(), PlayerTypes{player.GetID()}, currentTree.GetControlId(),
                                 int(currentTree.GetRequestPriority()));
    state.ContractOwner = PlayerTypes{player.GetID()};
    player.GetAiControlManager().SubmitContract(handle);
    currentTree.ManageContract(handle);
    state.PlotContract = handle->GetId();
    if (auto* output = state.Contract.Get()) *output = int(handle->GetId());
}

} // namespace GameCore::AI::BehaviorTree

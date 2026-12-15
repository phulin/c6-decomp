#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da980
unsigned ContractManagerDecorator::Next(unsigned, const DecisionState& decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da990
bool ContractManagerDecorator::UpdateContract(Control::Handle& contract, BehaviorTree& tree,
                                              bool pastLimit, bool blockChild, bool isCountdown,
                                              ACTION_STATE& state) {
    using enum ACTION_STATE;
    using enum Simulation::AICities::Progress;
    if (contract == nullptr) return true;
    switch (contract->GetProgress()) {
    case CP_IN_PROGRESS:
        if (blockChild && state <= BT_FAILURE) state = BT_RUNNING;
        return true;
    case CP_CLAIMED:
    case CP_ACCEPTED:
        if (pastLimit) {
            contract->FailContract();
            tree.RemoveContract(contract->GetId());
            contract.Release();
            if (state != BT_RUNNING) state = BT_FAILURE;
        }
        if (blockChild && state == BT_SUCCESS) state = BT_RUNNING;
        return false;
    case CP_COMPLETED:
        if (blockChild || isCountdown) state = std::max(state, BT_SUCCESS);
        return true;
    default:
        tree.RemoveContract(contract->GetId());
        contract.Release();
        state = std::max(state, BT_FAILURE);
        return true;
    }
}

// Linux XP2 RVA 0x26daae0
ACTION_STATE ContractManagerDecorator::Update(DecisionState& decision, NodeData& data,
                                                const Player::Instance&, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& d = data.get<ContractData>();
    if ((!d.Contract.Get() && !d.MultiContracts.Get()) || !d.TurnsUntilRun.Get()) return BT_ERROR;
    const int limit = *d.TurnsUntilRun.Get();
    const int countdown = d.TurnsRemaining.Get() ? *d.TurnsRemaining.Get() : -1;
    if (limit < 0 && countdown < 0) return BT_ERROR;
    const bool block = !d.BlockWhileRunning.Get() || *d.BlockWhileRunning.Get();
    decision.StartAt = decision.FirstChild;
    const bool pastLimit = limit >= 0 && d.TurnsRunning >= limit;
    d.TurnsRunning = int(unsigned(d.TurnsRunning) + 1);
    ACTION_STATE state = BT_READY;
    bool reset = true, live = false, near = false;
    const auto visit = [&](auto action) {
        if (auto* id = d.Contract.Get()) action(unsigned(*id));
        if (auto* ids = d.MultiContracts.Get())
            for (const auto& entry : *ids) action(entry.Item);
    };
    visit([&](unsigned id) {
        auto handle = tree.GetContract(id);
        reset &= UpdateContract(handle, tree, pastLimit, block, countdown >= 0, state);
        if (handle != nullptr) {
            live = true;
            if (countdown >= 0 && handle->TimeEstimate() >= 0 && handle->TimeEstimate() < countdown)
                near = true;
        }
    });
    if (reset) d.TurnsRunning = 0;
    if (state == BT_FAILURE) {
        visit([&](unsigned id) {
            auto handle = tree.GetContract(id);
            if (handle != nullptr) handle->FailContract();
        });
    }
    if (state == BT_SUCCESS || state == BT_FAILURE) {
        if (block || state == BT_FAILURE) decision.StartAt = decision.Jump;
    } else if (block && (live || state == BT_RUNNING)) {
        state = BT_RUNNING;
        decision.StartAt = decision.Jump;
    } else if (countdown >= 0) {
        state = near ? BT_READY : BT_RUNNING;
        if (!near) decision.StartAt = decision.Jump;
    }
    return state;
}

// Linux XP2 RVA 0x26daf90
unsigned ContractManagerDecorator::ParentUpdate(ACTION_STATE& current, ACTION_STATE child, unsigned,
                                                NodeData&, DecisionState& decision) {
    if (current == ACTION_STATE::BT_READY) current = child;
    current = std::max(current, child);
    return current == ACTION_STATE::BT_READY ? 0 : decision.Jump;
}

// XP2 pending 0x26daff0
const char * ContractManagerDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26daff0: push   rbp
    0x26daff1: push   r15
    0x26daff3: push   r14
    0x26daff5: push   r13
    0x26daff7: push   r12
    0x26daff9: push   rbx
    0x26daffa: sub    rsp,0x38
    0x26daffe: mov    r12,rcx
    0x26db001: mov    QWORD PTR [rsp+0x28],rdx
    0x26db006: mov    rbp,rdi
    0x26db009: mov    rdi,r12
    0x26db00c: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x26db011: mov    rdi,rbp
    0x26db014: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26db019: test   rax,rax
    0x26db01c: je     26db099
    0x26db01e: mov    rdi,rbp
    0x26db021: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26db026: mov    ebx,DWORD PTR [rax]
    0x26db028: lea    rdi,[rsp+0x10]
    0x26db02d: mov    rsi,QWORD PTR [rsp+0x28]
    0x26db032: mov    edx,ebx
    0x26db034: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26db039: lea    eax,[rbx+0x1]
    0x26db03c: cmp    eax,0x2
    0x26db03f: jb     26db080
    0x26db041: lea    rdi,[rsp+0x10]
    0x26db046: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26db04b: test   rax,rax
    0x26db04e: je     26db080
    0x26db050: lea    rdi,[rsp+0x10]
    0x26db055: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26db05a: mov    rdi,rax
    0x26db05d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26db062: cmp    eax,0x5
    0x26db065: jne    26db1dc
    0x26db06b: lea    rsi,[rip+0x829f17]        # 2f04f89 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xc9>
    0x26db072: xor    eax,eax
    0x26db074: mov    rdi,r12
    0x26db077: mov    edx,ebx
    0x26db079: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db07e: jmp    26db08f
    0x26db080: lea    rsi,[rip+0x829ef5]        # 2f04f7c <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xbc>
    0x26db087: mov    rdi,r12
    0x26db08a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26db08f: lea    rdi,[rsp+0x10]
    0x26db094: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db099: lea    rbx,[rbp+0x10]
    0x26db09d: mov    rdi,rbx
    0x26db0a0: call   1fb1740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26db0a5: test   rax,rax
    0x26db0a8: je     26db1c5
    0x26db0ae: mov    QWORD PTR [rsp+0x20],rbp
    0x26db0b3: lea    rdi,[rsp+0x8]
    0x26db0b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26db0bd: mov    rdi,rbx
    0x26db0c0: call   1fb1740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26db0c5: mov    rbp,rax
    0x26db0c8: mov    rdi,rbp
    0x26db0cb: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26db0d0: mov    rbx,rax
    0x26db0d3: mov    rdi,rbp
    0x26db0d6: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26db0db: mov    r13,rax
    0x26db0de: cmp    rbx,r13
    0x26db0e1: je     26db1bb
    0x26db0e7: mov    rax,QWORD PTR [rsp+0x20]
    0x26db0ec: lea    rax,[rax+0x20]
    0x26db0f0: mov    QWORD PTR [rsp+0x30],rax
    0x26db0f5: lea    rbp,[rsp+0x10]
    0x26db0fa: nop    WORD PTR [rax+rax*1+0x0]
    0x26db100: mov    edx,DWORD PTR [rbx]
    0x26db102: mov    rdi,rbp
    0x26db105: mov    rsi,QWORD PTR [rsp+0x28]
    0x26db10a: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26db10f: mov    rdi,rbp
    0x26db112: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26db117: test   rax,rax
    0x26db11a: je     26db126
    0x26db11c: mov    eax,DWORD PTR [rbx]
    0x26db11e: add    eax,0x1
    0x26db121: cmp    eax,0x1
    0x26db124: ja     26db157
    0x26db126: lea    rdi,[rsp+0x8]
    0x26db12b: lea    rsi,[rip+0x829e4a]        # 2f04f7c <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xbc>
    0x26db132: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26db137: mov    rdi,r12
    0x26db13a: lea    rsi,[rsp+0x8]
    0x26db13f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26db144: mov    rdi,rbp
    0x26db147: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db14c: add    rbx,0xc
    0x26db150: cmp    r13,rbx
    0x26db153: jne    26db100
    0x26db155: jmp    26db1bb
    0x26db157: mov    rdi,rbp
    0x26db15a: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26db15f: mov    rdi,rax
    0x26db162: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26db167: mov    r14d,DWORD PTR [rbx]
    0x26db16a: cmp    eax,0x5
    0x26db16d: jne    26db187
    0x26db16f: xor    eax,eax
    0x26db171: lea    rdi,[rsp+0x8]
    0x26db176: lea    rsi,[rip+0x829e0c]        # 2f04f89 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xc9>
    0x26db17d: mov    edx,r14d
    0x26db180: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db185: jmp    26db137
    0x26db187: mov    rax,QWORD PTR [rsp+0x20]
    0x26db18c: mov    r15d,DWORD PTR [rax+0x50]
    0x26db190: mov    rdi,QWORD PTR [rsp+0x30]
    0x26db195: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26db19a: mov    r8d,DWORD PTR [rax]
    0x26db19d: xor    eax,eax
    0x26db19f: lea    rdi,[rsp+0x8]
    0x26db1a4: lea    rsi,[rip+0x829df4]        # 2f04f9f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xdf>
    0x26db1ab: mov    edx,r14d
    0x26db1ae: mov    ecx,r15d
    0x26db1b1: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db1b6: jmp    26db137
    0x26db1bb: lea    rdi,[rsp+0x8]
    0x26db1c0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26db1c5: mov    rdi,r12
    0x26db1c8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db1cd: add    rsp,0x38
    0x26db1d1: pop    rbx
    0x26db1d2: pop    r12
    0x26db1d4: pop    r13
    0x26db1d6: pop    r14
    0x26db1d8: pop    r15
    0x26db1da: pop    rbp
    0x26db1db: ret
    0x26db1dc: mov    rdi,rbp
    0x26db1df: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26db1e4: mov    r14d,DWORD PTR [rax]
    0x26db1e7: mov    ebx,DWORD PTR [rbp+0x50]
    0x26db1ea: lea    rdi,[rbp+0x20]
    0x26db1ee: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26db1f3: mov    r8d,DWORD PTR [rax]
    0x26db1f6: lea    rsi,[rip+0x829da2]        # 2f04f9f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xdf>
    0x26db1fd: xor    eax,eax
    0x26db1ff: mov    rdi,r12
    0x26db202: mov    edx,r14d
    0x26db205: mov    ecx,ebx
    0x26db207: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db20c: jmp    26db08f
    0x26db211: jmp    26db228
    0x26db213: mov    rbx,rax
    0x26db216: lea    rdi,[rsp+0x10]
    0x26db21b: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db220: mov    rdi,rbx
    0x26db223: call   1f76d40 <_Unwind_Resume@plt>
    0x26db228: mov    rbx,rax
    0x26db22b: jmp    26db23a
    0x26db22d: mov    rbx,rax
    0x26db230: lea    rdi,[rsp+0x10]
    0x26db235: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26db23a: lea    rdi,[rsp+0x8]
    0x26db23f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26db244: mov    rdi,rbx
    0x26db247: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26daff0);
}

} // namespace GameCore::AI::BehaviorTree

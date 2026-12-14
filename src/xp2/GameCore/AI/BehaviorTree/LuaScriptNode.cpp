#include "xp2/GameCore/AI/BehaviorTree/LuaScriptNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d6770
GameCore::AI::BehaviorTree::ACTION_STATE LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6770: push   r14
    0x26d6772: push   rbx
    0x26d6773: sub    rsp,0x68
    0x26d6777: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26d677c: mov    rbx,rax
    0x26d677f: test   rbx,rbx
    0x26d6782: je     26d682e
    0x26d6788: lea    rdi,[rsp+0x8]
    0x26d678d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d6792: mov    al,BYTE PTR [rip+0x152b230]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6798: test   al,al
    0x26d679a: je     26d683d
    0x26d67a0: lea    rsi,[rip+0x152b1a1]        # 3c01948 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d67a7: lea    rdi,[rsp+0x10]
    0x26d67ac: call   1f2be10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantManager*)@plt>
    0x26d67b1: mov    rdi,rsp
    0x26d67b4: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x26d67b9: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x26d67be: mov    r14,rax
    0x26d67c1: mov    rdi,rbx
    0x26d67c4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d67c9: mov    rbx,rax
    0x26d67cc: mov    rdi,rsp
    0x26d67cf: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x26d67d4: lea    rcx,[rsp+0x10]
    0x26d67d9: mov    rdi,r14
    0x26d67dc: mov    rsi,rbx
    0x26d67df: mov    rdx,rax
    0x26d67e2: call   1ed1640 <GameCore::Lua::Utility::CallProcessor(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, Data::TypedVariantMap&)@plt>
    0x26d67e7: mov    ebx,0x3
    0x26d67ec: test   al,al
    0x26d67ee: je     26d681a
    0x26d67f0: lea    rdi,[rsp+0x10]
    0x26d67f5: mov    esi,0x7301dd9e
    0x26d67fa: call   1ee7910 <Data::TypedVariantMap::FindVariant(unsigned int)@plt>
    0x26d67ff: test   rax,rax
    0x26d6802: je     26d6815
    0x26d6804: mov    rdi,rax
    0x26d6807: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x26d680c: mov    ebx,0x1
    0x26d6811: test   eax,eax
    0x26d6813: jg     26d681a
    0x26d6815: mov    ebx,0x3
    0x26d681a: mov    rdi,rsp
    0x26d681d: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x26d6822: lea    rdi,[rsp+0x10]
    0x26d6827: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26d682c: jmp    26d6833
    0x26d682e: mov    ebx,0x4
    0x26d6833: mov    eax,ebx
    0x26d6835: add    rsp,0x68
    0x26d6839: pop    rbx
    0x26d683a: pop    r14
    0x26d683c: ret
    0x26d683d: lea    rdi,[rip+0x152b184]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6844: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x26d6849: test   eax,eax
    0x26d684b: je     26d67a0
    0x26d6851: lea    rdi,[rip+0x152b0f0]        # 3c01948 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6858: call   1f18200 <Data::TypedVariantManager::TypedVariantManager()@plt>
    0x26d685d: mov    rdi,QWORD PTR [rip+0x143c114]        # 3b12978 <Data::VariantManager::~VariantManager()>
    0x26d6864: lea    rsi,[rip+0x152b0dd]        # 3c01948 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d686b: lea    rdx,[rip+0x1528a4e]        # 3bff2c0 <__dso_handle>
    0x26d6872: call   1f47140 <__cxa_atexit@plt>
    0x26d6877: lea    rdi,[rip+0x152b14a]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d687e: call   1fb1160 <__cxa_guard_release@plt>
    0x26d6883: jmp    26d67a0
    0x26d6888: mov    rbx,rax
    0x26d688b: lea    rdi,[rip+0x152b136]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6892: call   1ee9f90 <__cxa_guard_abort@plt>
    0x26d6897: mov    rdi,rbx
    0x26d689a: call   1f76d40 <_Unwind_Resume@plt>
    0x26d689f: jmp    26d68a6
    0x26d68a1: mov    rbx,rax
    0x26d68a4: jmp    26d68b1
    0x26d68a6: mov    rbx,rax
    0x26d68a9: mov    rdi,rsp
    0x26d68ac: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x26d68b1: lea    rdi,[rsp+0x10]
    0x26d68b6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26d68bb: mov    rdi,rbx
    0x26d68be: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d6770);
}

// XP2 pending 0x26d68d0
const char * LuaScriptNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d68d0: mov    rdi,rcx
    0x26d68d3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d68d0);
}

} // namespace xp2::GameCore::AI::BehaviorTree

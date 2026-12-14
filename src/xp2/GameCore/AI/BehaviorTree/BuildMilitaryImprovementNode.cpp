#include "xp2/GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d3980
GameCore::AI::BehaviorTree::ACTION_STATE BuildMilitaryImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d3980: push   rbp
    0x26d3981: push   r15
    0x26d3983: push   r14
    0x26d3985: push   r13
    0x26d3987: push   r12
    0x26d3989: push   rbx
    0x26d398a: sub    rsp,0x98
    0x26d3991: mov    r15,rdx
    0x26d3994: mov    r14,rsi
    0x26d3997: mov    r12,rdi
    0x26d399a: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d399f: test   rax,rax
    0x26d39a2: je     26d39b5
    0x26d39a4: mov    rdi,r12
    0x26d39a7: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d39ac: cmp    BYTE PTR [rax],0x0
    0x26d39af: setne  bpl
    0x26d39b3: jmp    26d39b7
    0x26d39b5: xor    ebp,ebp
    0x26d39b7: lea    rbx,[r12+0x10]
    0x26d39bc: mov    rdi,rbx
    0x26d39bf: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d39c4: test   rax,rax
    0x26d39c7: je     26d39e0
    0x26d39c9: mov    rdi,rbx
    0x26d39cc: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d39d1: lea    rdi,[rsp+0x8]
    0x26d39d6: mov    rsi,rax
    0x26d39d9: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26d39de: jmp    26d39f1
    0x26d39e0: lea    rsi,[rip+0x72936b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d39e7: lea    rdi,[rsp+0x8]
    0x26d39ec: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26d39f1: mov    QWORD PTR [r12+0x20],0xffffffffffffffff
    0x26d39fa: test   bpl,bpl
    0x26d39fd: jne    26d3a16
    0x26d39ff: lea    rdi,[rsp+0x8]
    0x26d3a04: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26d3a09: mov    ebx,0x4
    0x26d3a0e: test   al,al
    0x26d3a10: jne    26d3e09
    0x26d3a16: lea    rdi,[rsp+0x38]
    0x26d3a1b: call   1f0b500 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3a20: lea    rdi,[rsp+0x38]
    0x26d3a25: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3a2a: test   eax,eax
    0x26d3a2c: jne    26d3b1c
    0x26d3a32: mov    QWORD PTR [rsp+0x10],r15
    0x26d3a37: test   bpl,bpl
    0x26d3a3a: je     26d3ab5
    0x26d3a40: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3a45: mov    rbp,rax
    0x26d3a48: mov    rdi,rbp
    0x26d3a4b: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x26d3a50: mov    rbx,rax
    0x26d3a53: mov    rdi,rbp
    0x26d3a56: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x26d3a5b: mov    rbp,rax
    0x26d3a5e: cmp    rbx,rbp
    0x26d3a61: je     26d3ab5
    0x26d3a63: lea    r13,[rsp+0x20]
    0x26d3a68: lea    r15,[rsp+0x38]
    0x26d3a6d: nop    DWORD PTR [rax]
    0x26d3a70: mov    rdi,QWORD PTR [rbx]
    0x26d3a73: call   1ebfaa0 <GameCore::Definition::Improvement::IsCanBuildOutsideTerritory() const@plt>
    0x26d3a78: test   al,al
    0x26d3a7a: je     26d3aac
    0x26d3a7c: mov    rdi,QWORD PTR [rbx]
    0x26d3a7f: call   1e8eb60 <GameCore::Definition::Improvement::GetDefenseModifier() const@plt>
    0x26d3a84: test   eax,eax
    0x26d3a86: jle    26d3aac
    0x26d3a88: mov    rdi,QWORD PTR [rbx]
    0x26d3a8b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3a90: mov    edx,0xffffffff
    0x26d3a95: xor    ecx,ecx
    0x26d3a97: mov    rdi,r13
    0x26d3a9a: mov    esi,eax
    0x26d3a9c: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d3aa1: mov    rdi,r15
    0x26d3aa4: mov    rsi,r13
    0x26d3aa7: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26d3aac: add    rbx,0x8
    0x26d3ab0: cmp    rbp,rbx
    0x26d3ab3: jne    26d3a70
    0x26d3ab5: lea    rdi,[rsp+0x8]
    0x26d3aba: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26d3abf: test   al,al
    0x26d3ac1: mov    r15,QWORD PTR [rsp+0x10]
    0x26d3ac6: jne    26d3b1c
    0x26d3ac8: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3acd: mov    rbx,rax
    0x26d3ad0: lea    rdi,[rsp+0x8]
    0x26d3ad5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d3ada: mov    rdi,rax
    0x26d3add: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d3ae2: mov    rdi,rbx
    0x26d3ae5: mov    esi,eax
    0x26d3ae7: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x26d3aec: test   rax,rax
    0x26d3aef: je     26d3b1c
    0x26d3af1: mov    rdi,rax
    0x26d3af4: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3af9: lea    rbx,[rsp+0x20]
    0x26d3afe: mov    edx,0xffffffff
    0x26d3b03: xor    ecx,ecx
    0x26d3b05: mov    rdi,rbx
    0x26d3b08: mov    esi,eax
    0x26d3b0a: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d3b0f: lea    rdi,[rsp+0x38]
    0x26d3b14: mov    rsi,rbx
    0x26d3b17: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26d3b1c: lea    rdi,[rsp+0x38]
    0x26d3b21: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3b26: test   eax,eax
    0x26d3b28: je     26d3dfa
    0x26d3b2e: lea    rdi,[rsp+0x20]
    0x26d3b33: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3b38: mov    rdi,r14
    0x26d3b3b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d3b40: mov    rbx,rax
    0x26d3b43: mov    rdi,r15
    0x26d3b46: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d3b4b: lea    rdx,[rsp+0x20]
    0x26d3b50: mov    rdi,rbx
    0x26d3b53: mov    esi,eax
    0x26d3b55: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d3b5a: lea    rdi,[rsp+0x20]
    0x26d3b5f: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3b64: test   eax,eax
    0x26d3b66: je     26d3df0
    0x26d3b6c: lea    rdi,[rsp+0x68]
    0x26d3b71: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3b76: lea    rdi,[rsp+0x20]
    0x26d3b7b: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3b80: mov    esi,eax
    0x26d3b82: lea    rdi,[rsp+0x68]
    0x26d3b87: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d3b8c: lea    rbx,[rsp+0x20]
    0x26d3b91: mov    rdi,rbx
    0x26d3b94: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3b99: mov    rbp,rax
    0x26d3b9c: mov    rdi,rbx
    0x26d3b9f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3ba4: mov    rbx,rax
    0x26d3ba7: cmp    rbp,rbx
    0x26d3baa: je     26d3c29
    0x26d3bac: lea    r13,[rsp+0x80]
    0x26d3bb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d3bc0: mov    rdi,r14
    0x26d3bc3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d3bc8: mov    esi,DWORD PTR [rbp+0x0]
    0x26d3bcb: mov    rdi,rax
    0x26d3bce: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d3bd3: mov    r15,rax
    0x26d3bd6: test   r15,r15
    0x26d3bd9: je     26d3c20
    0x26d3bdb: mov    rdi,r15
    0x26d3bde: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d3be3: test   al,al
    0x26d3be5: jne    26d3c20
    0x26d3be7: mov    rdi,r15
    0x26d3bea: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d3bef: mov    rdi,rax
    0x26d3bf2: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d3bf7: test   al,al
    0x26d3bf9: je     26d3c20
    0x26d3bfb: mov    rdi,r15
    0x26d3bfe: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26d3c03: test   eax,eax
    0x26d3c05: jle    26d3c20
    0x26d3c07: mov    QWORD PTR [rsp+0x80],r15
    0x26d3c0f: lea    rdi,[rsp+0x68]
    0x26d3c14: mov    rsi,r13
    0x26d3c17: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26d3c1c: nop    DWORD PTR [rax+0x0]
    0x26d3c20: add    rbp,0x4
    0x26d3c24: cmp    rbx,rbp
    0x26d3c27: jne    26d3bc0
    0x26d3c29: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d3c2e: mov    rdi,rax
    0x26d3c31: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x26d3c36: lea    rbx,[rsp+0x38]
    0x26d3c3b: mov    rdi,rbx
    0x26d3c3e: call   1f06c40 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3c43: mov    r15,rax
    0x26d3c46: mov    rdi,rbx
    0x26d3c49: call   1e631a0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3c4e: mov    rbx,rax
    0x26d3c51: cmp    r15,rbx
    0x26d3c54: je     26d3de6
    0x26d3c5a: lea    r13,[rsp+0x80]
    0x26d3c62: mov    QWORD PTR [rsp+0x50],rbx
    0x26d3c67: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3c6c: mov    esi,DWORD PTR [r15]
    0x26d3c6f: mov    rdi,rax
    0x26d3c72: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d3c77: mov    QWORD PTR [rsp+0x10],rax
    0x26d3c7c: mov    rdi,r13
    0x26d3c7f: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3c84: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d3c89: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x26d3c8e: mov    rbp,rax
    0x26d3c91: mov    rdi,rbp
    0x26d3c94: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x26d3c99: mov    rbx,rax
    0x26d3c9c: mov    rdi,rbp
    0x26d3c9f: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x26d3ca4: mov    rbp,rax
    0x26d3ca7: cmp    rbx,rbp
    0x26d3caa: je     26d3cdf
    0x26d3cac: nop    DWORD PTR [rax+0x0]
    0x26d3cb0: mov    rdi,QWORD PTR [rbx]
    0x26d3cb3: test   rdi,rdi
    0x26d3cb6: je     26d3cd6
    0x26d3cb8: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x26d3cbd: mov    rdi,rax
    0x26d3cc0: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26d3cc5: mov    DWORD PTR [rsp+0x1c],eax
    0x26d3cc9: mov    rdi,r13
    0x26d3ccc: lea    rsi,[rsp+0x1c]
    0x26d3cd1: call   1f761c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitTypes&&)@plt>
    0x26d3cd6: add    rbx,0x8
    0x26d3cda: cmp    rbp,rbx
    0x26d3cdd: jne    26d3cb0
    0x26d3cdf: mov    QWORD PTR [rsp+0x58],r15
    0x26d3ce4: lea    rbx,[rsp+0x68]
    0x26d3ce9: mov    rdi,rbx
    0x26d3cec: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3cf1: mov    rbp,rax
    0x26d3cf4: mov    rdi,rbx
    0x26d3cf7: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3cfc: mov    QWORD PTR [rsp+0x60],rax
    0x26d3d01: cmp    rbp,rax
    0x26d3d04: je     26d3d9b
    0x26d3d0a: nop    WORD PTR [rax+rax*1+0x0]
    0x26d3d10: mov    rdi,r13
    0x26d3d13: call   1ec7e20 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3d18: mov    rbx,rax
    0x26d3d1b: mov    rdi,r13
    0x26d3d1e: call   1f259f0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3d23: mov    r15,rax
    0x26d3d26: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d3d2a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d3d2f: cmp    rbx,r15
    0x26d3d32: je     26d3d4d
    0x26d3d34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d3d40: cmp    DWORD PTR [rbx],eax
    0x26d3d42: je     26d3d4d
    0x26d3d44: add    rbx,0x4
    0x26d3d48: cmp    r15,rbx
    0x26d3d4b: jne    26d3d40
    0x26d3d4d: mov    rdi,r13
    0x26d3d50: call   1f259f0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3d55: cmp    rbx,rax
    0x26d3d58: je     26d3d8c
    0x26d3d5a: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d3d5f: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3d64: mov    r15d,eax
    0x26d3d67: mov    rdi,r14
    0x26d3d6a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d3d6f: mov    ebx,eax
    0x26d3d71: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d3d75: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d3d7a: xor    ecx,ecx
    0x26d3d7c: mov    edi,r15d
    0x26d3d7f: mov    esi,ebx
    0x26d3d81: mov    edx,eax
    0x26d3d83: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x26d3d88: test   al,al
    0x26d3d8a: jne    26d3dbc
    0x26d3d8c: add    rbp,0x8
    0x26d3d90: cmp    rbp,QWORD PTR [rsp+0x60]
    0x26d3d95: jne    26d3d10
    0x26d3d9b: mov    rdi,r13
    0x26d3d9e: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3da3: mov    r15,QWORD PTR [rsp+0x58]
    0x26d3da8: add    r15,0xc
    0x26d3dac: mov    rbx,QWORD PTR [rsp+0x50]
    0x26d3db1: cmp    r15,rbx
    0x26d3db4: jne    26d3c67
    0x26d3dba: jmp    26d3de6
    0x26d3dbc: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d3dc0: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d3dc5: mov    DWORD PTR [r12+0x20],eax
    0x26d3dca: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d3dcf: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3dd4: mov    DWORD PTR [r12+0x24],eax
    0x26d3dd9: lea    rdi,[rsp+0x80]
    0x26d3de1: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3de6: lea    rdi,[rsp+0x68]
    0x26d3deb: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3df0: lea    rdi,[rsp+0x20]
    0x26d3df5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3dfa: lea    rdi,[rsp+0x38]
    0x26d3dff: call   1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e04: mov    ebx,0x1
    0x26d3e09: lea    rdi,[rsp+0x8]
    0x26d3e0e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26d3e13: mov    eax,ebx
    0x26d3e15: add    rsp,0x98
    0x26d3e1c: pop    rbx
    0x26d3e1d: pop    r12
    0x26d3e1f: pop    r13
    0x26d3e21: pop    r14
    0x26d3e23: pop    r15
    0x26d3e25: pop    rbp
    0x26d3e26: ret
    0x26d3e27: jmp    26d3e54
    0x26d3e29: jmp    26d3e4d
    0x26d3e2b: jmp    26d3e4d
    0x26d3e2d: jmp    26d3e4d
    0x26d3e2f: jmp    26d3e66
    0x26d3e31: jmp    26d3e40
    0x26d3e33: jmp    26d3e66
    0x26d3e35: jmp    26d3e4d
    0x26d3e37: jmp    26d3e3b
    0x26d3e39: jmp    26d3e4d
    0x26d3e3b: mov    rbx,rax
    0x26d3e3e: jmp    26d3e87
    0x26d3e40: mov    rbx,rax
    0x26d3e43: jmp    26d3e73
    0x26d3e45: jmp    26d3e66
    0x26d3e47: jmp    26d3e66
    0x26d3e49: jmp    26d3e66
    0x26d3e4b: jmp    26d3e54
    0x26d3e4d: mov    rbx,rax
    0x26d3e50: jmp    26d3e7d
    0x26d3e52: jmp    26d3e54
    0x26d3e54: mov    rbx,rax
    0x26d3e57: lea    rdi,[rsp+0x80]
    0x26d3e5f: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e64: jmp    26d3e69
    0x26d3e66: mov    rbx,rax
    0x26d3e69: lea    rdi,[rsp+0x68]
    0x26d3e6e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e73: lea    rdi,[rsp+0x20]
    0x26d3e78: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e7d: lea    rdi,[rsp+0x38]
    0x26d3e82: call   1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e87: lea    rdi,[rsp+0x8]
    0x26d3e8c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26d3e91: mov    rdi,rbx
    0x26d3e94: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d3980);
}

// XP2 pending 0x26d3ea0
const char * BuildMilitaryImprovementNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d3ea0: push   rbp
    0x26d3ea1: push   r14
    0x26d3ea3: push   rbx
    0x26d3ea4: mov    rbx,rcx
    0x26d3ea7: mov    ebp,esi
    0x26d3ea9: mov    r14,rdi
    0x26d3eac: lea    rsi,[rip+0x728e9f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d3eb3: mov    rdi,rbx
    0x26d3eb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3ebb: cmp    ebp,0x1
    0x26d3ebe: jne    26d3efc
    0x26d3ec0: cmp    DWORD PTR [r14+0x24],0xffffffff
    0x26d3ec5: je     26d3efc
    0x26d3ec7: lea    rsi,[rip+0x830cc3]        # 2f04b91 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x651>
    0x26d3ece: mov    rdi,rbx
    0x26d3ed1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3ed6: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3edb: mov    esi,DWORD PTR [r14+0x24]
    0x26d3edf: mov    rdi,rax
    0x26d3ee2: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d3ee7: mov    rdi,rax
    0x26d3eea: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26d3eef: mov    rdi,rbx
    0x26d3ef2: mov    rsi,rax
    0x26d3ef5: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d3efa: jmp    26d3f0b
    0x26d3efc: lea    rsi,[rip+0x830cae]        # 2f04bb1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x671>
    0x26d3f03: mov    rdi,rbx
    0x26d3f06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3f0b: mov    rdi,rbx
    0x26d3f0e: pop    rbx
    0x26d3f0f: pop    r14
    0x26d3f11: pop    rbp
    0x26d3f12: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d3ea0);
}

// XP2 pending 0x26d3f20
void BuildMilitaryImprovementNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d3f20: push   r15
    0x26d3f22: push   r14
    0x26d3f24: push   rbx
    0x26d3f25: sub    rsp,0x20
    0x26d3f29: mov    rbx,rcx
    0x26d3f2c: mov    r15,rdi
    0x26d3f2f: mov    rdi,rbx
    0x26d3f32: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d3f37: test   al,al
    0x26d3f39: jne    26d3f9f
    0x26d3f3b: mov    rdi,rbx
    0x26d3f3e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d3f43: mov    esi,DWORD PTR [r15+0x20]
    0x26d3f47: mov    rdi,rax
    0x26d3f4a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d3f4f: mov    r14,rax
    0x26d3f52: test   r14,r14
    0x26d3f55: je     26d3f9f
    0x26d3f57: mov    rdi,r14
    0x26d3f5a: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d3f5f: test   al,al
    0x26d3f61: jne    26d3f9f
    0x26d3f63: cmp    DWORD PTR [r15+0x24],0xffffffff
    0x26d3f68: je     26d3f9f
    0x26d3f6a: mov    rbx,rsp
    0x26d3f6d: mov    rdi,rbx
    0x26d3f70: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d3f75: mov    edi,DWORD PTR [r15+0x24]
    0x26d3f79: mov    rsi,rbx
    0x26d3f7c: call   1f8a5c0 <GameCore::Unit::Operations::BuildImprovement::MakeRequest(GameCore::ImprovementTypes, GameCore::Unit::Operations::Request*)@plt>
    0x26d3f81: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d3f86: mov    rbx,QWORD PTR [rax]
    0x26d3f89: mov    rdx,rsp
    0x26d3f8c: xor    ecx,ecx
    0x26d3f8e: mov    rdi,rax
    0x26d3f91: mov    rsi,r14
    0x26d3f94: call   QWORD PTR [rbx+0x68]
    0x26d3f97: mov    rdi,rsp
    0x26d3f9a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d3f9f: add    rsp,0x20
    0x26d3fa3: pop    rbx
    0x26d3fa4: pop    r14
    0x26d3fa6: pop    r15
    0x26d3fa8: ret
    0x26d3fa9: mov    rbx,rax
    0x26d3fac: mov    rdi,rsp
    0x26d3faf: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d3fb4: mov    rdi,rbx
    0x26d3fb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d3f20);
}

} // namespace xp2::GameCore::AI::BehaviorTree

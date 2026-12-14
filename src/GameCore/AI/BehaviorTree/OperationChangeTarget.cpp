#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fdac0
GameCore::AI::BehaviorTree::ACTION_STATE OperationChangeTarget::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fdac0: push   rbp
    0x26fdac1: push   r15
    0x26fdac3: push   r14
    0x26fdac5: push   r13
    0x26fdac7: push   r12
    0x26fdac9: push   rbx
    0x26fdaca: sub    rsp,0x68
    0x26fdace: mov    r13,rsi
    0x26fdad1: mov    rbp,rdi
    0x26fdad4: mov    WORD PTR [rbp+0x50],0x0
    0x26fdada: mov    rdi,rdx
    0x26fdadd: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fdae2: mov    r15,rax
    0x26fdae5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fdaea: mov    rcx,QWORD PTR [rax]
    0x26fdaed: mov    esi,0x52137a3f
    0x26fdaf2: mov    rdi,rax
    0x26fdaf5: call   QWORD PTR [rcx+0x48]
    0x26fdaf8: mov    r12,rax
    0x26fdafb: xor    esi,esi
    0x26fdafd: mov    rdi,r15
    0x26fdb00: call   1effe90 <GameCore::AI::Operation::Operation::IsTargetValid(bool) const@plt>
    0x26fdb05: test   al,al
    0x26fdb07: je     26fdb3f
    0x26fdb09: lea    rbx,[rbp+0x40]
    0x26fdb0d: mov    rdi,rbx
    0x26fdb10: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdb15: test   rax,rax
    0x26fdb18: je     26fdbd4
    0x26fdb1e: mov    rdi,rbx
    0x26fdb21: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdb26: cmp    BYTE PTR [rax],0x0
    0x26fdb29: je     26fdbd4
    0x26fdb2f: mov    rdi,r15
    0x26fdb32: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fdb37: test   al,al
    0x26fdb39: je     26fdbd4
    0x26fdb3f: mov    rdi,r15
    0x26fdb42: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fdb47: mov    BYTE PTR [rbp+0x51],al
    0x26fdb4a: test   r12,r12
    0x26fdb4d: je     26fdc46
    0x26fdb53: mov    rax,QWORD PTR [r12]
    0x26fdb57: mov    rbx,r15
    0x26fdb5a: mov    rax,QWORD PTR [rax+0x10]
    0x26fdb5e: mov    QWORD PTR [rsp],rax
    0x26fdb62: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fdb67: mov    rdi,rax
    0x26fdb6a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fdb6f: mov    r14d,eax
    0x26fdb72: mov    rdi,r13
    0x26fdb75: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fdb7a: mov    r13d,eax
    0x26fdb7d: mov    r15,r12
    0x26fdb80: mov    r12,rbx
    0x26fdb83: mov    rdi,rbx
    0x26fdb86: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fdb8b: mov    rdi,rax
    0x26fdb8e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdb93: mov    rbx,rax
    0x26fdb96: cmp    BYTE PTR [rbp+0x51],0x0
    0x26fdb9a: lea    rax,[rip+0x809777]        # 2f07318 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x318>
    0x26fdba1: lea    r9,[rip+0x80975d]        # 2f07305 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x305>
    0x26fdba8: cmove  r9,rax
    0x26fdbac: lea    rsi,[rip+0x809722]        # 2f072d5 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x2d5>
    0x26fdbb3: xor    eax,eax
    0x26fdbb5: mov    rdi,r15
    0x26fdbb8: mov    edx,r14d
    0x26fdbbb: mov    ecx,r13d
    0x26fdbbe: mov    r8,rbx
    0x26fdbc1: call   QWORD PTR [rsp]
    0x26fdbc4: mov    al,BYTE PTR [rbp+0x51]
    0x26fdbc7: test   al,al
    0x26fdbc9: jne    26fdc51
    0x26fdbcf: jmp    26fdef8
    0x26fdbd4: lea    rbx,[rbp+0x20]
    0x26fdbd8: mov    rdi,rbx
    0x26fdbdb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdbe0: test   rax,rax
    0x26fdbe3: je     26fdbfe
    0x26fdbe5: mov    rdi,rbx
    0x26fdbe8: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdbed: cmp    BYTE PTR [rax],0x0
    0x26fdbf0: je     26fdbfe
    0x26fdbf2: mov    rdi,r15
    0x26fdbf5: call   1f68f60 <GameCore::AI::Operation::Operation::MeetsMinimumRequirements() const@plt>
    0x26fdbfa: test   al,al
    0x26fdbfc: je     26fdc63
    0x26fdbfe: lea    rbx,[rbp+0x30]
    0x26fdc02: mov    rdi,rbx
    0x26fdc05: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fdc0a: test   rax,rax
    0x26fdc0d: mov    QWORD PTR [rsp+0x40],rbp
    0x26fdc12: je     26fdf0e
    0x26fdc18: mov    rdi,rbx
    0x26fdc1b: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fdc20: test   rax,rax
    0x26fdc23: je     26fdccd
    0x26fdc29: mov    rdi,rbx
    0x26fdc2c: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fdc31: mov    rdi,rax
    0x26fdc34: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdc39: mov    rdi,rax
    0x26fdc3c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26fdc41: jmp    26fdcd2
    0x26fdc46: mov    r12,r15
    0x26fdc49: test   al,al
    0x26fdc4b: je     26fdef8
    0x26fdc51: mov    rdi,r12
    0x26fdc54: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x26fdc59: mov    ebx,0x1
    0x26fdc5e: jmp    26fdefd
    0x26fdc63: mov    ebx,0x3
    0x26fdc68: test   r12,r12
    0x26fdc6b: je     26fdefd
    0x26fdc71: mov    rax,QWORD PTR [r12]
    0x26fdc75: mov    rax,QWORD PTR [rax+0x10]
    0x26fdc79: mov    QWORD PTR [rsp],rax
    0x26fdc7d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fdc82: mov    rdi,rax
    0x26fdc85: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fdc8a: mov    r14d,eax
    0x26fdc8d: mov    rdi,r13
    0x26fdc90: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fdc95: mov    rdi,r15
    0x26fdc98: mov    r15d,eax
    0x26fdc9b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fdca0: mov    rdi,rax
    0x26fdca3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdca8: mov    rbp,rax
    0x26fdcab: lea    rsi,[rip+0x809670]        # 2f07322 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x322>
    0x26fdcb2: xor    eax,eax
    0x26fdcb4: mov    rdi,r12
    0x26fdcb7: mov    edx,r14d
    0x26fdcba: mov    ebx,0x3
    0x26fdcbf: mov    ecx,r15d
    0x26fdcc2: mov    r8,rbp
    0x26fdcc5: call   QWORD PTR [rsp]
    0x26fdcc8: jmp    26fdefd
    0x26fdccd: mov    eax,0xffffffff
    0x26fdcd2: mov    QWORD PTR [rsp+0x18],r15
    0x26fdcd7: mov    QWORD PTR [rsp+0x20],r12
    0x26fdcdc: mov    DWORD PTR [rsp+0x3c],eax
    0x26fdce0: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26fdce5: mov    r14,rax
    0x26fdce8: mov    rdi,r14
    0x26fdceb: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x26fdcf0: mov    rbp,rax
    0x26fdcf3: mov    rdi,r14
    0x26fdcf6: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fdcfb: mov    rbx,rax
    0x26fdcfe: lea    rax,[rsp+0x3c]
    0x26fdd03: mov    QWORD PTR [rsp+0x30],rax
    0x26fdd08: cmp    rbp,rbx
    0x26fdd0b: je     26fdd41
    0x26fdd0d: lea    r15,[rsp+0x30]
    0x26fdd12: lea    r12,[rsp+0x28]
    0x26fdd17: nop    WORD PTR [rax+rax*1+0x0]
    0x26fdd20: mov    rax,QWORD PTR [rbp+0x0]
    0x26fdd24: mov    QWORD PTR [rsp+0x28],rax
    0x26fdd29: mov    rdi,r15
    0x26fdd2c: mov    rsi,r12
    0x26fdd2f: call   2702b60 <GameCore::AI::BehaviorTree::OperationChangeTarget::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_14::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x26fdd34: test   al,al
    0x26fdd36: jne    26fdd41
    0x26fdd38: add    rbp,0x8
    0x26fdd3c: cmp    rbx,rbp
    0x26fdd3f: jne    26fdd20
    0x26fdd41: mov    rdi,r14
    0x26fdd44: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fdd49: cmp    rbp,rax
    0x26fdd4c: je     26fdd5b
    0x26fdd4e: mov    rdi,QWORD PTR [rbp+0x0]
    0x26fdd52: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x26fdd57: mov    ebp,eax
    0x26fdd59: jmp    26fdd60
    0x26fdd5b: mov    ebp,0xffffffff
    0x26fdd60: mov    r12,QWORD PTR [rsp+0x20]
    0x26fdd65: mov    r15,QWORD PTR [rsp+0x18]
    0x26fdd6a: mov    rdi,r15
    0x26fdd6d: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fdd72: mov    rbx,rax
    0x26fdd75: mov    rdi,r15
    0x26fdd78: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fdd7d: mov    QWORD PTR [rsp+0x48],rax
    0x26fdd82: cmp    rbx,rax
    0x26fdd85: je     26fdea4
    0x26fdd8b: xor    eax,eax
    0x26fdd8d: mov    QWORD PTR [rsp],rax
    0x26fdd91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fdda0: mov    rdi,rbx
    0x26fdda3: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fdda8: mov    r12,rax
    0x26fddab: mov    rdi,rbx
    0x26fddae: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fddb3: mov    r15,rax
    0x26fddb6: cmp    r12,r15
    0x26fddb9: mov    QWORD PTR [rsp+0x50],rbx
    0x26fddbe: je     26fde7d
    0x26fddc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fddd0: mov    rdi,r13
    0x26fddd3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fddd8: mov    esi,DWORD PTR [r12]
    0x26fdddc: mov    rdi,rax
    0x26fdddf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fdde4: mov    rbx,rax
    0x26fdde7: test   rbx,rbx
    0x26fddea: je     26fde70
    0x26fddf0: mov    rdi,r13
    0x26fddf3: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x26fddf8: mov    rdi,rax
    0x26fddfb: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x26fde00: mov    rdi,rbx
    0x26fde03: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fde08: mov    edi,eax
    0x26fde0a: mov    esi,ebp
    0x26fde0c: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fde11: test   al,al
    0x26fde13: je     26fde70
    0x26fde15: mov    rdi,rbx
    0x26fde18: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fde1d: mov    cl,0x1
    0x26fde1f: mov    QWORD PTR [rsp],rcx
    0x26fde23: test   rax,rax
    0x26fde26: je     26fde70
    0x26fde28: mov    rdi,rbx
    0x26fde2b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fde30: mov    r14,r13
    0x26fde33: mov    r13,rax
    0x26fde36: mov    rdi,QWORD PTR [rsp+0x18]
    0x26fde3b: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26fde40: mov    ebx,0x1
    0x26fde45: mov    edx,0x1
    0x26fde4a: mov    ecx,0x1
    0x26fde4f: xor    r8d,r8d
    0x26fde52: xor    r9d,r9d
    0x26fde55: mov    rdi,r13
    0x26fde58: mov    r13,r14
    0x26fde5b: mov    rsi,rax
    0x26fde5e: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fde63: test   al,al
    0x26fde65: jne    26fdefd
    0x26fde6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fde70: add    r12,0x4
    0x26fde74: cmp    r15,r12
    0x26fde77: jne    26fddd0
    0x26fde7d: mov    rbx,QWORD PTR [rsp+0x50]
    0x26fde82: add    rbx,0x118
    0x26fde89: cmp    rbx,QWORD PTR [rsp+0x48]
    0x26fde8e: jne    26fdda0
    0x26fde94: test   BYTE PTR [rsp],0x1
    0x26fde98: mov    r12,QWORD PTR [rsp+0x20]
    0x26fde9d: mov    r15,QWORD PTR [rsp+0x18]
    0x26fdea2: jne    26fdf0e
    0x26fdea4: test   r12,r12
    0x26fdea7: je     26fdef8
    0x26fdea9: mov    rax,QWORD PTR [r12]
    0x26fdead: mov    rbx,r15
    0x26fdeb0: mov    r15,QWORD PTR [rax+0x10]
    0x26fdeb4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fdeb9: mov    rdi,rax
    0x26fdebc: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fdec1: mov    r14d,eax
    0x26fdec4: mov    rdi,r13
    0x26fdec7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fdecc: mov    ebp,eax
    0x26fdece: mov    rdi,rbx
    0x26fded1: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fded6: mov    rdi,rax
    0x26fded9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdede: mov    rbx,rax
    0x26fdee1: lea    rsi,[rip+0x80946b]        # 2f07353 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x353>
    0x26fdee8: xor    eax,eax
    0x26fdeea: mov    rdi,r12
    0x26fdeed: mov    edx,r14d
    0x26fdef0: mov    ecx,ebp
    0x26fdef2: mov    r8,rbx
    0x26fdef5: call   r15
    0x26fdef8: mov    ebx,0x3
    0x26fdefd: mov    eax,ebx
    0x26fdeff: add    rsp,0x68
    0x26fdf03: pop    rbx
    0x26fdf04: pop    r12
    0x26fdf06: pop    r13
    0x26fdf08: pop    r14
    0x26fdf0a: pop    r15
    0x26fdf0c: pop    rbp
    0x26fdf0d: ret
    0x26fdf0e: mov    rdi,r15
    0x26fdf11: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fdf16: cmp    eax,0xffffffff
    0x26fdf19: je     26fdf37
    0x26fdf1b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26fdf20: mov    rbx,rax
    0x26fdf23: mov    rdi,r15
    0x26fdf26: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fdf2b: mov    rdi,rbx
    0x26fdf2e: mov    esi,eax
    0x26fdf30: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26fdf35: jmp    26fdf39
    0x26fdf37: xor    eax,eax
    0x26fdf39: mov    QWORD PTR [rsp],rax
    0x26fdf3d: mov    rdi,r13
    0x26fdf40: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x26fdf45: mov    rbp,rax
    0x26fdf48: mov    r14,QWORD PTR [rsp+0x40]
    0x26fdf4d: mov    rdi,r14
    0x26fdf50: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdf55: test   rax,rax
    0x26fdf58: je     26fdf71
    0x26fdf5a: mov    rdi,r14
    0x26fdf5d: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdf62: lea    rdi,[rsp+0x10]
    0x26fdf67: mov    rsi,rax
    0x26fdf6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26fdf6f: jmp    26fdf7d
    0x26fdf71: lea    rdi,[rsp+0x10]
    0x26fdf76: xor    esi,esi
    0x26fdf78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fdf7d: mov    rdi,r15
    0x26fdf80: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fdf85: lea    rbx,[rsp+0x60]
    0x26fdf8a: mov    rdi,rbx
    0x26fdf8d: mov    esi,eax
    0x26fdf8f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fdf94: lea    rdi,[rsp+0x30]
    0x26fdf99: lea    rdx,[rsp+0x10]
    0x26fdf9e: mov    rsi,rbp
    0x26fdfa1: mov    rcx,QWORD PTR [rsp]
    0x26fdfa5: mov    r8,rbx
    0x26fdfa8: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x26fdfad: mov    rdi,r13
    0x26fdfb0: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x26fdfb5: mov    rbp,rax
    0x26fdfb8: lea    rbx,[r14+0x10]
    0x26fdfbc: mov    rdi,rbx
    0x26fdfbf: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdfc4: test   rax,rax
    0x26fdfc7: je     26fdfe0
    0x26fdfc9: mov    rdi,rbx
    0x26fdfcc: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdfd1: lea    rdi,[rsp+0x8]
    0x26fdfd6: mov    rsi,rax
    0x26fdfd9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26fdfde: jmp    26fdfef
    0x26fdfe0: lea    rdi,[rsp+0x8]
    0x26fdfe5: mov    esi,0xffffffff
    0x26fdfea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fdfef: mov    rdi,r15
    0x26fdff2: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fdff7: lea    rbx,[rsp+0x58]
    0x26fdffc: mov    rdi,rbx
    0x26fdfff: mov    esi,eax
    0x26fe001: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fe006: lea    rdi,[rsp+0x28]
    0x26fe00b: lea    rdx,[rsp+0x8]
    0x26fe010: mov    rsi,rbp
    0x26fe013: mov    rcx,QWORD PTR [rsp]
    0x26fe017: mov    r8,rbx
    0x26fe01a: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x26fe01f: mov    rdi,r15
    0x26fe022: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fe027: mov    ebx,0x1
    0x26fe02c: test   eax,eax
    0x26fe02e: jle    26fdefd
    0x26fe034: mov    rdi,r15
    0x26fe037: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x26fe03c: mov    r14d,eax
    0x26fe03f: lea    rdi,[rsp+0x30]
    0x26fe044: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26fe049: mov    ebp,eax
    0x26fe04b: mov    rdi,r15
    0x26fe04e: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fe053: add    eax,ebp
    0x26fe055: cmp    r14d,eax
    0x26fe058: jge    26fe0fc
    0x26fe05e: mov    rdi,r15
    0x26fe061: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fe066: test   al,al
    0x26fe068: je     26fe0fc
    0x26fe06e: mov    rbp,QWORD PTR [rsp+0x40]
    0x26fe073: mov    BYTE PTR [rbp+0x51],0x1
    0x26fe077: test   r12,r12
    0x26fe07a: je     26fe0ef
    0x26fe07c: mov    rax,QWORD PTR [r12]
    0x26fe080: mov    rax,QWORD PTR [rax+0x10]
    0x26fe084: mov    QWORD PTR [rsp],rax
    0x26fe088: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fe08d: mov    rdi,rax
    0x26fe090: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fe095: mov    rbx,rbp
    0x26fe098: mov    r14d,eax
    0x26fe09b: mov    rdi,r13
    0x26fe09e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe0a3: mov    r13,r12
    0x26fe0a6: mov    r12d,eax
    0x26fe0a9: mov    rdi,r15
    0x26fe0ac: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fe0b1: mov    rdi,rax
    0x26fe0b4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fe0b9: mov    rbp,rax
    0x26fe0bc: cmp    BYTE PTR [rbx+0x51],0x0
    0x26fe0c0: lea    rax,[rip+0x809251]        # 2f07318 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x318>
    0x26fe0c7: lea    r9,[rip+0x809237]        # 2f07305 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x305>
    0x26fe0ce: cmove  r9,rax
    0x26fe0d2: lea    rsi,[rip+0x8092b3]        # 2f0738c <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x38c>
    0x26fe0d9: xor    eax,eax
    0x26fe0db: mov    rdi,r13
    0x26fe0de: mov    edx,r14d
    0x26fe0e1: mov    ebx,0x1
    0x26fe0e6: mov    ecx,r12d
    0x26fe0e9: mov    r8,rbp
    0x26fe0ec: call   QWORD PTR [rsp]
    0x26fe0ef: mov    rdi,r15
    0x26fe0f2: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x26fe0f7: jmp    26fdefd
    0x26fe0fc: mov    rdi,r15
    0x26fe0ff: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fe104: test   al,al
    0x26fe106: jne    26fdefd
    0x26fe10c: mov    rdi,r15
    0x26fe10f: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x26fe114: mov    r14d,eax
    0x26fe117: lea    rdi,[rsp+0x28]
    0x26fe11c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26fe121: mov    ebp,eax
    0x26fe123: mov    rdi,r15
    0x26fe126: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fe12b: add    eax,ebp
    0x26fe12d: cmp    r14d,eax
    0x26fe130: jge    26fdefd
    0x26fe136: mov    ebx,0x3
    0x26fe13b: test   r12,r12
    0x26fe13e: je     26fdefd
    0x26fe144: mov    rax,QWORD PTR [r12]
    0x26fe148: mov    rbx,r15
    0x26fe14b: mov    r15,QWORD PTR [rax+0x10]
    0x26fe14f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fe154: mov    rdi,rax
    0x26fe157: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fe15c: mov    r14d,eax
    0x26fe15f: mov    rdi,r13
    0x26fe162: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe167: mov    r13d,eax
    0x26fe16a: mov    rdi,rbx
    0x26fe16d: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fe172: mov    rdi,rax
    0x26fe175: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fe17a: mov    rbp,rax
    0x26fe17d: lea    rsi,[rip+0x809235]        # 2f073b9 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3b9>
    0x26fe184: xor    eax,eax
    0x26fe186: mov    rdi,r12
    0x26fe189: mov    edx,r14d
    0x26fe18c: mov    ebx,0x3
    0x26fe191: mov    ecx,r13d
    0x26fe194: mov    r8,rbp
    0x26fe197: call   r15
    0x26fe19a: jmp    26fdefd
    */
    using enum ACTION_STATE;
    auto& state = data.get<OperationChangeTargetData>();
    state.Fighting = state.SwapTarget = false;
    auto* operation = currentTree.EditOperation();
    if (!operation) return BT_ERROR;
    if (!operation->IsTargetValid(false) ||
        (state.AlwaysSwap.Get() && *state.AlwaysSwap.Get() && operation->HasBackupTarget())) {
        state.SwapTarget = operation->HasBackupTarget();
        if (!state.SwapTarget) return BT_FAILURE;
        operation->SwitchToBackupTarget();
        return BT_SUCCESS;
    }
    if (state.FailOnInvalid.Get() && *state.FailOnInvalid.Get() &&
        !operation->MeetsMinimumRequirements()) return BT_FAILURE;

    if (const auto* tag = state.RequiredAiTag.Get()) {
        const auto hash = Utilities::MakeHash(tag->c_str());
        UnitAITypes required{-1};
        for (const auto& type : Definitions::GetUnitAiTypeDefinitions()) {
            if (type->GetAiTypeHash() == hash) {
                required = UnitAITypes(type->GetCollectionIndex());
                break;
            }
        }
        bool found = false;
        for (const auto& team : operation->m_teams) {
            for (auto id : team.m_teamMembers) {
                const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(owner.GetUnits()->units, id);
                if (!unit) continue;
                const auto& production = owner.GetGrandStrategicAI().GetUnitProduction();
                if (!production.HasUnitAiType(UnitTypes(unit->GetType()), required)) continue;
                found = true;
                const auto* planner = unit->GetAiPlanner();
                if (planner && planner->CanReach(operation->GetTargetPoint(), 1, true, 0, nullptr))
                    return BT_SUCCESS;
            }
        }
        if (!found) return BT_FAILURE;
    }

    const auto* enemy = int(operation->GetEnemyPlayer()) == -1 ? nullptr :
        owner.game->GetPlayer(int(operation->GetEnemyPlayer()));
    auto advantage = [&](const auto& input, int fallback) {
        const auto& military = owner.GetMilitaryAI();
        FixedPointT<8> multiplier, strength;
        if (const auto* value = input.Get()) multiplier = *value;
        else multiplier = fallback;
        strength = operation->GetTargetStrength();
        return military.GetOperationAdvantage(multiplier, enemy, strength);
    };
    const auto swap = advantage(state.StrengthWithBackup, 0);
    const auto fail = advantage(state.StrengthForFailure, -1);
    if (operation->GetTargetStrength() <= 0) return BT_SUCCESS;
    auto tooWeak = [&](FixedPointT<8> offset) {
        const int strength = operation->GetCombatStrength();
        const auto adjustment = offset.AsInt();
        return strength < int(unsigned(adjustment) + unsigned(operation->GetTargetStrength()));
    };
    if (tooWeak(swap) && operation->HasBackupTarget()) {
        state.SwapTarget = true;
        operation->SwitchToBackupTarget();
    } else if (!operation->HasBackupTarget() && tooWeak(fail)) {
        return BT_FAILURE;
    }
    return BT_SUCCESS;
}

// XP2 pending 0x26fe1a0
const char * OperationChangeTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe1a0: push   rbx
    0x26fe1a1: mov    rbx,rcx
    0x26fe1a4: cmp    BYTE PTR [rdi+0x50],0x0
    0x26fe1a8: je     26fe1b3
    0x26fe1aa: lea    rsi,[rip+0x809235]        # 2f073e6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3e6>
    0x26fe1b1: jmp    26fe1d7
    0x26fe1b3: cmp    BYTE PTR [rdi+0x51],0x0
    0x26fe1b7: je     26fe1c2
    0x26fe1b9: lea    rsi,[rip+0x80923e]        # 2f073fe <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3fe>
    0x26fe1c0: jmp    26fe1d7
    0x26fe1c2: cmp    esi,0x3
    0x26fe1c5: jne    26fe1d0
    0x26fe1c7: lea    rsi,[rip+0x809240]        # 2f0740e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x40e>
    0x26fe1ce: jmp    26fe1d7
    0x26fe1d0: lea    rsi,[rip+0x82885d]        # 2f26a34 <GameCore::Configuration::Game::CurrentVersion+0x1158>
    0x26fe1d7: mov    rdi,rbx
    0x26fe1da: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fe1df: mov    rdi,rbx
    0x26fe1e2: pop    rbx
    0x26fe1e3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fe1a0);
}

// Linux XP2 RVA 0x26fe1f0
void OperationChangeTarget::Execute(NodeData&, BehaviorTree& currentTree, Manager&, Player::Instance&) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree

#include "xp2/GameCore/AI/BehaviorTree/OperationMakeFormation.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26fc9a0
GameCore::AI::BehaviorTree::ACTION_STATE OperationMakeFormation::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fc9a0: push   rax
    0x26fc9a1: mov    rdi,rdx
    0x26fc9a4: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fc9a9: xor    ecx,ecx
    0x26fc9ab: test   rax,rax
    0x26fc9ae: sete   cl
    0x26fc9b1: lea    eax,[rcx+rcx*2]
    0x26fc9b4: add    eax,0x1
    0x26fc9b7: pop    rcx
    0x26fc9b8: ret
    */
    xp2::unimplemented(0x26fc9a0);
}

// XP2 pending 0x26fc9c0
const char * OperationMakeFormation::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fc9c0: mov    rdi,rcx
    0x26fc9c3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fc9c0);
}

// XP2 pending 0x26fc9d0
void OperationMakeFormation::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fc9d0: push   rbp
    0x26fc9d1: push   r15
    0x26fc9d3: push   r14
    0x26fc9d5: push   r13
    0x26fc9d7: push   r12
    0x26fc9d9: push   rbx
    0x26fc9da: sub    rsp,0x88
    0x26fc9e1: mov    rbp,rcx
    0x26fc9e4: mov    rbx,rsi
    0x26fc9e7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fc9ec: mov    QWORD PTR [rsp+0x48],rax
    0x26fc9f1: mov    rdi,rbx
    0x26fc9f4: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fc9f9: mov    r14,rax
    0x26fc9fc: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fca01: mov    rcx,QWORD PTR [rax]
    0x26fca04: mov    esi,0x52137a3f
    0x26fca09: mov    rdi,rax
    0x26fca0c: call   QWORD PTR [rcx+0x48]
    0x26fca0f: mov    QWORD PTR [rsp+0x18],rax
    0x26fca14: mov    rdi,r14
    0x26fca17: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fca1c: mov    rbx,rax
    0x26fca1f: mov    QWORD PTR [rsp+0x30],r14
    0x26fca24: mov    rdi,r14
    0x26fca27: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fca2c: mov    QWORD PTR [rsp+0x78],rax
    0x26fca31: cmp    rbx,rax
    0x26fca34: je     26fcf64
    0x26fca3a: lea    r15,[rsp+0x8]
    0x26fca3f: lea    r13,[rsp+0x50]
    0x26fca44: mov    QWORD PTR [rsp+0x10],rbp
    0x26fca49: nop    DWORD PTR [rax+0x0]
    0x26fca50: mov    rdi,rbx
    0x26fca53: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fca58: mov    r14,rax
    0x26fca5b: mov    rdi,rbx
    0x26fca5e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fca63: mov    QWORD PTR [rsp+0x80],rax
    0x26fca6b: cmp    r14,rax
    0x26fca6e: je     26fcf52
    0x26fca74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fca80: mov    rdi,rbp
    0x26fca83: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fca88: mov    esi,DWORD PTR [r14]
    0x26fca8b: mov    rdi,rax
    0x26fca8e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fca93: mov    r12,rax
    0x26fca96: test   r12,r12
    0x26fca99: je     26fcf40
    0x26fca9f: mov    rdi,r12
    0x26fcaa2: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fcaa7: test   al,al
    0x26fcaa9: jne    26fcf40
    0x26fcaaf: mov    rdi,r12
    0x26fcab2: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x26fcab7: test   al,al
    0x26fcab9: je     26fcf40
    0x26fcabf: mov    rdi,r15
    0x26fcac2: mov    rsi,r12
    0x26fcac5: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fcaca: xor    esi,esi
    0x26fcacc: mov    rdi,r13
    0x26fcacf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fcad4: mov    rdi,r15
    0x26fcad7: mov    rsi,r13
    0x26fcada: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fcadf: test   al,al
    0x26fcae1: je     26fcf40
    0x26fcae7: mov    rdi,r12
    0x26fcaea: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcaef: cmp    eax,0x2
    0x26fcaf2: je     26fcf40
    0x26fcaf8: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x26fcafd: mov    QWORD PTR [rsp],rax
    0x26fcb01: mov    rdi,rbp
    0x26fcb04: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcb09: mov    QWORD PTR [rsp+0x20],rbx
    0x26fcb0e: mov    r13d,eax
    0x26fcb11: mov    rdi,r12
    0x26fcb14: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fcb19: mov    r15d,eax
    0x26fcb1c: mov    rdi,r12
    0x26fcb1f: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcb24: cmp    eax,0x1
    0x26fcb27: mov    ecx,0x2
    0x26fcb2c: sbb    ecx,0x0
    0x26fcb2f: xor    r8d,r8d
    0x26fcb32: mov    rdi,QWORD PTR [rsp]
    0x26fcb36: mov    esi,r13d
    0x26fcb39: lea    r13,[rsp+0x50]
    0x26fcb3e: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcb43: mov    edx,r15d
    0x26fcb46: lea    r15,[rsp+0x8]
    0x26fcb4b: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x26fcb50: test   al,al
    0x26fcb52: je     26fcf40
    0x26fcb58: lea    rdi,[rsp+0x28]
    0x26fcb5d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fcb62: mov    rdi,rbx
    0x26fcb65: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fcb6a: mov    r15,rax
    0x26fcb6d: mov    rdi,rbx
    0x26fcb70: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fcb75: mov    r13,rax
    0x26fcb78: cmp    r15,r13
    0x26fcb7b: je     26fcc3f
    0x26fcb81: mov    DWORD PTR [rsp],0xffffffff
    0x26fcb88: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fcb90: mov    eax,DWORD PTR [r15]
    0x26fcb93: cmp    eax,DWORD PTR [r14]
    0x26fcb96: je     26fcc30
    0x26fcb9c: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcba1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fcba6: mov    esi,DWORD PTR [r15]
    0x26fcba9: mov    rdi,rax
    0x26fcbac: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fcbb1: mov    rbp,rax
    0x26fcbb4: test   rbp,rbp
    0x26fcbb7: je     26fcc30
    0x26fcbb9: mov    rdi,rbp
    0x26fcbbc: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fcbc1: mov    ebx,eax
    0x26fcbc3: mov    rdi,r12
    0x26fcbc6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fcbcb: cmp    ebx,eax
    0x26fcbcd: jne    26fcc30
    0x26fcbcf: mov    rdi,rbp
    0x26fcbd2: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcbd7: mov    ebx,eax
    0x26fcbd9: mov    rdi,r12
    0x26fcbdc: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcbe1: cmp    ebx,eax
    0x26fcbe3: jg     26fcc30
    0x26fcbe5: mov    rdi,r12
    0x26fcbe8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcbed: mov    rbx,rax
    0x26fcbf0: mov    rdi,rbp
    0x26fcbf3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcbf8: mov    rdi,QWORD PTR [rsp+0x48]
    0x26fcbfd: mov    rsi,rbx
    0x26fcc00: mov    rdx,rax
    0x26fcc03: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fcc08: mov    ebx,eax
    0x26fcc0a: cmp    DWORD PTR [rsp],0x0
    0x26fcc0e: js     26fcc15
    0x26fcc10: cmp    ebx,DWORD PTR [rsp]
    0x26fcc13: jge    26fcc30
    0x26fcc15: mov    rdi,rbp
    0x26fcc18: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcc1d: mov    rax,QWORD PTR [rax]
    0x26fcc20: mov    QWORD PTR [rsp+0x28],rax
    0x26fcc25: mov    DWORD PTR [rsp],ebx
    0x26fcc28: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fcc30: add    r15,0x4
    0x26fcc34: cmp    r13,r15
    0x26fcc37: jne    26fcb90
    0x26fcc3d: jmp    26fcc46
    0x26fcc3f: mov    DWORD PTR [rsp],0xffffffff
    0x26fcc46: lea    rdi,[rsp+0x28]
    0x26fcc4b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fcc50: test   al,al
    0x26fcc52: mov    rbp,QWORD PTR [rsp+0x10]
    0x26fcc57: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcc5c: lea    r15,[rsp+0x8]
    0x26fcc61: lea    r13,[rsp+0x50]
    0x26fcc66: je     26fcf40
    0x26fcc6c: cmp    DWORD PTR [rsp],0x2
    0x26fcc70: jl     26fcf26
    0x26fcc76: lea    rbp,[rsp+0x38]
    0x26fcc7b: mov    rdi,rbp
    0x26fcc7e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fcc83: mov    rdi,r12
    0x26fcc86: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcc8b: lea    rdi,[rsp+0x70]
    0x26fcc90: mov    rsi,rax
    0x26fcc93: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fcc98: mov    rdi,r12
    0x26fcc9b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fcca0: mov    edx,0x2
    0x26fcca5: xor    ecx,ecx
    0x26fcca7: mov    r8d,0x1
    0x26fccad: mov    rdi,rax
    0x26fccb0: lea    rsi,[rsp+0x28]
    0x26fccb5: mov    r9,rbp
    0x26fccb8: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fccbd: test   al,al
    0x26fccbf: je     26fcdac
    0x26fccc5: lea    rdi,[rsp+0x38]
    0x26fccca: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fcccf: test   al,al
    0x26fccd1: je     26fcdac
    0x26fccd7: mov    esi,DWORD PTR [rsp+0x38]
    0x26fccdb: mov    edx,DWORD PTR [rsp+0x3c]
    0x26fccdf: xor    ecx,ecx
    0x26fcce1: mov    rdi,r13
    0x26fcce4: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fcce9: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fccee: mov    rbp,QWORD PTR [rax]
    0x26fccf1: xor    ecx,ecx
    0x26fccf3: mov    rdi,rax
    0x26fccf6: mov    rsi,r12
    0x26fccf9: lea    rdx,[rsp+0x50]
    0x26fccfe: call   QWORD PTR [rbp+0x68]
    0x26fcd01: mov    rax,QWORD PTR [rsp+0x18]
    0x26fcd06: mov    rax,QWORD PTR [rax]
    0x26fcd09: mov    rax,QWORD PTR [rax+0x10]
    0x26fcd0d: mov    QWORD PTR [rsp],rax
    0x26fcd11: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fcd16: mov    rdi,rax
    0x26fcd19: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fcd1e: mov    DWORD PTR [rsp+0x44],eax
    0x26fcd22: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcd27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcd2c: mov    DWORD PTR [rsp+0x40],eax
    0x26fcd30: mov    rdi,QWORD PTR [rsp+0x30]
    0x26fcd35: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fcd3a: mov    rdi,rax
    0x26fcd3d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fcd42: mov    rbp,rax
    0x26fcd45: mov    r15d,DWORD PTR [rsp+0x70]
    0x26fcd4a: mov    ebx,DWORD PTR [rsp+0x74]
    0x26fcd4e: mov    rdi,r12
    0x26fcd51: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcd56: mov    r13d,DWORD PTR [rax]
    0x26fcd59: mov    rdi,r12
    0x26fcd5c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcd61: mov    r10d,DWORD PTR [rax+0x4]
    0x26fcd65: sub    rsp,0x8
    0x26fcd69: mov    eax,0x0
    0x26fcd6e: mov    rdi,QWORD PTR [rsp+0x20]
    0x26fcd73: lea    rsi,[rip+0x80a495]        # 2f0720f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x20f>
    0x26fcd7a: mov    edx,DWORD PTR [rsp+0x4c]
    0x26fcd7e: mov    ecx,DWORD PTR [rsp+0x48]
    0x26fcd82: mov    r8,rbp
    0x26fcd85: mov    r9d,r15d
    0x26fcd88: push   r10
    0x26fcd8a: push   r13
    0x26fcd8c: push   rbx
    0x26fcd8d: call   QWORD PTR [rsp+0x20]
    0x26fcd91: add    rsp,0x20
    0x26fcd95: lea    r13,[rsp+0x50]
    0x26fcd9a: mov    rdi,r13
    0x26fcd9d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fcda2: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcda7: lea    r15,[rsp+0x8]
    0x26fcdac: mov    rdi,r12
    0x26fcdaf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcdb4: mov    rdi,QWORD PTR [rsp+0x48]
    0x26fcdb9: mov    rsi,rax
    0x26fcdbc: lea    rdx,[rsp+0x28]
    0x26fcdc1: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fcdc6: cmp    eax,0x1
    0x26fcdc9: jne    26fcf21
    0x26fcdcf: mov    rdi,r13
    0x26fcdd2: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fcdd7: mov    rdi,r12
    0x26fcdda: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcddf: test   eax,eax
    0x26fcde1: je     26fce5d
    0x26fcde3: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcde8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcded: mov    ebx,eax
    0x26fcdef: mov    rdi,r12
    0x26fcdf2: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fcdf7: mov    edi,ebx
    0x26fcdf9: mov    esi,eax
    0x26fcdfb: lea    rdx,[rsp+0x50]
    0x26fce00: call   1f757e0 <GameCore::Unit::Commands::FormArmy::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26fce05: mov    rax,QWORD PTR [rsp+0x18]
    0x26fce0a: mov    rax,QWORD PTR [rax]
    0x26fce0d: mov    r13,QWORD PTR [rax+0x10]
    0x26fce11: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fce16: mov    rdi,rax
    0x26fce19: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fce1e: mov    r15d,eax
    0x26fce21: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fce26: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fce2b: mov    ebp,eax
    0x26fce2d: mov    rdi,QWORD PTR [rsp+0x30]
    0x26fce32: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fce37: mov    rdi,rax
    0x26fce3a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fce3f: mov    rbx,rax
    0x26fce42: xor    eax,eax
    0x26fce44: mov    rdi,QWORD PTR [rsp+0x18]
    0x26fce49: lea    rsi,[rip+0x80a427]        # 2f07277 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x277>
    0x26fce50: mov    edx,r15d
    0x26fce53: mov    ecx,ebp
    0x26fce55: mov    r8,rbx
    0x26fce58: call   r13
    0x26fce5b: jmp    26fced5
    0x26fce5d: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fce62: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fce67: mov    ebx,eax
    0x26fce69: mov    rdi,r12
    0x26fce6c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fce71: mov    edi,ebx
    0x26fce73: mov    esi,eax
    0x26fce75: lea    rdx,[rsp+0x50]
    0x26fce7a: call   1e657f0 <GameCore::Unit::Commands::FormCorps::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26fce7f: mov    rax,QWORD PTR [rsp+0x18]
    0x26fce84: mov    rax,QWORD PTR [rax]
    0x26fce87: mov    r13,QWORD PTR [rax+0x10]
    0x26fce8b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fce90: mov    rdi,rax
    0x26fce93: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fce98: mov    r15d,eax
    0x26fce9b: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcea0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcea5: mov    ebp,eax
    0x26fcea7: mov    rdi,QWORD PTR [rsp+0x30]
    0x26fceac: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fceb1: mov    rdi,rax
    0x26fceb4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fceb9: mov    rbx,rax
    0x26fcebc: xor    eax,eax
    0x26fcebe: mov    rdi,QWORD PTR [rsp+0x18]
    0x26fcec3: lea    rsi,[rip+0x80a37d]        # 2f07247 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x247>
    0x26fceca: mov    edx,r15d
    0x26fcecd: mov    ecx,ebp
    0x26fcecf: mov    r8,rbx
    0x26fced2: call   r13
    0x26fced5: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fceda: mov    rbp,QWORD PTR [rax]
    0x26fcedd: xor    ecx,ecx
    0x26fcedf: xor    r8d,r8d
    0x26fcee2: mov    rdi,rax
    0x26fcee5: mov    rsi,r12
    0x26fcee8: lea    rdx,[rsp+0x50]
    0x26fceed: call   QWORD PTR [rbp+0x50]
    0x26fcef0: test   al,al
    0x26fcef2: je     26fcf0a
    0x26fcef4: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fcef9: mov    rcx,QWORD PTR [rax]
    0x26fcefc: mov    rdi,rax
    0x26fceff: mov    rsi,r12
    0x26fcf02: lea    rdx,[rsp+0x50]
    0x26fcf07: call   QWORD PTR [rcx+0x60]
    0x26fcf0a: lea    r13,[rsp+0x50]
    0x26fcf0f: mov    rdi,r13
    0x26fcf12: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fcf17: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcf1c: lea    r15,[rsp+0x8]
    0x26fcf21: mov    rbp,QWORD PTR [rsp+0x10]
    0x26fcf26: mov    esi,0x1
    0x26fcf2b: mov    rdi,r12
    0x26fcf2e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26fcf33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fcf40: add    r14,0x4
    0x26fcf44: cmp    r14,QWORD PTR [rsp+0x80]
    0x26fcf4c: jne    26fca80
    0x26fcf52: add    rbx,0x118
    0x26fcf59: cmp    rbx,QWORD PTR [rsp+0x78]
    0x26fcf5e: jne    26fca50
    0x26fcf64: add    rsp,0x88
    0x26fcf6b: pop    rbx
    0x26fcf6c: pop    r12
    0x26fcf6e: pop    r13
    0x26fcf70: pop    r14
    0x26fcf72: pop    r15
    0x26fcf74: pop    rbp
    0x26fcf75: ret
    0x26fcf76: mov    rbx,rax
    0x26fcf79: lea    rdi,[rsp+0x50]
    0x26fcf7e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fcf83: jmp    26fcf92
    0x26fcf85: mov    rbx,rax
    0x26fcf88: lea    rdi,[rsp+0x50]
    0x26fcf8d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fcf92: mov    rdi,rbx
    0x26fcf95: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fc9d0);
}

} // namespace xp2::GameCore::AI::BehaviorTree

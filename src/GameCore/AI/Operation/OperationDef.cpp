#include "GameCore/AI/Operation/OperationDef.hpp"

namespace GameCore::AI::Operation {

// XP2 pending 0x215cbc0
AutoVariableString OperationDef::toString() const {
    /* XP2 assembly
    0x215cbc0: push   r14
    0x215cbc2: push   rbx
    0x215cbc3: push   rax
    0x215cbc4: mov    r14,rsi
    0x215cbc7: mov    rbx,rdi
    0x215cbca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cbcf: mov    esi,0x40
    0x215cbd4: mov    rdi,rbx
    0x215cbd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cbdc: mov    rdi,r14
    0x215cbdf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215cbe4: mov    rcx,rax
    0x215cbe7: lea    rsi,[rip+0xccf8b4]        # 2e2c4a2 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x42>
    0x215cbee: xor    eax,eax
    0x215cbf0: mov    rdi,rbx
    0x215cbf3: mov    rdx,rcx
    0x215cbf6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cbfb: mov    rax,rbx
    0x215cbfe: add    rsp,0x8
    0x215cc02: pop    rbx
    0x215cc03: pop    r14
    0x215cc05: ret
    0x215cc06: mov    r14,rax
    0x215cc09: mov    rdi,rbx
    0x215cc0c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215cc11: mov    rdi,r14
    0x215cc14: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cbc0);
}

// Linux XP2 RVA 0x215cec0
OperationDef::OperationDef()
    : NameHash(0), OpType(-1), TargetType{-1}, TargetParameter(0), UpdateTeamPoints(true),
      Priority{3}, MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// Linux XP2 RVA 0x215cf90
OperationDef::OperationDef(const char* opName, int nameHash, AiTargetType targetType, const char* treeName)
    : OpName(opName ? opName : ""), NameHash(nameHash), OpType(-1), TargetType(targetType),
      TargetParameter(0), UpdateTeamPoints(true), BehaviorTreeName(treeName ? treeName : ""),
      Priority{3}, MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// XP2 default-constructs the three optional strings and stops copying at SelfStart.
// Linux XP2 RVA 0x215d080
OperationDef::OperationDef(const OperationDef& rhs)
    : OpName(rhs.OpName), NameHash(rhs.NameHash), OpType(rhs.OpType), TargetType(rhs.TargetType),
      TargetParameter(rhs.TargetParameter), UpdateTeamPoints(rhs.UpdateTeamPoints),
      BehaviorTreeName(rhs.BehaviorTreeName), Priority(rhs.Priority), Teams(rhs.Teams),
      MaxDistInRegion(rhs.MaxDistInRegion), MaxDistInArea(rhs.MaxDistInArea),
      MaxDistInWorld(rhs.MaxDistInWorld), MaxTargetStrength(rhs.MaxTargetStrength),
      MaxTargetDefense(rhs.MaxTargetDefense), MinOddsOfSuccess(rhs.MinOddsOfSuccess), SelfStart(rhs.SelfStart) {}

// Linux XP2 RVA 0x2169ab0
GameCore::AI::Operation::OperationDef & OperationDef::operator=(const GameCore::AI::Operation::OperationDef &) = default;

} // namespace GameCore::AI::Operation

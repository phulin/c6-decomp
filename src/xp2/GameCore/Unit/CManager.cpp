#include "xp2/GameCore/Unit/CManager.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x26b0bf0
CManager::CManager() {
    /* XP2 assembly
    0x26b0bf0: push   rbx
    0x26b0bf1: mov    rbx,rdi
    0x26b0bf4: call   1f5bba0 <GameCore::Unit::IManager::IManager()@plt>
    0x26b0bf9: mov    rax,QWORD PTR [rip+0x1458728]        # 3b09328 <vtable for GameCore::Unit::CManager+0x56080>
    0x26b0c00: add    rax,0x10
    0x26b0c04: mov    QWORD PTR [rbx],rax
    0x26b0c07: pop    rbx
    0x26b0c08: ret
    */
    xp2::unimplemented(0x26b0bf0);
}

// XP2 pending 0x26b1210
CManager::~CManager() {
    /* XP2 assembly
    0x26b1210: ud2
    */
    xp2::unimplemented(0x26b1210);
}

// XP2 pending 0x2c158d0
const char * CManager::GetTypeName(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2c158d0: push   r14
    0x2c158d2: push   rbx
    0x2c158d3: push   rax
    0x2c158d4: mov    rbx,rdi
    0x2c158d7: test   rbx,rbx
    0x2c158da: je     2c1590a
    0x2c158dc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c158e1: mov    r14,rax
    0x2c158e4: mov    rdi,rbx
    0x2c158e7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2c158ec: mov    rdi,r14
    0x2c158ef: mov    esi,eax
    0x2c158f1: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c158f6: test   rax,rax
    0x2c158f9: je     2c15913
    0x2c158fb: mov    rdi,rax
    0x2c158fe: add    rsp,0x8
    0x2c15902: pop    rbx
    0x2c15903: pop    r14
    0x2c15905: jmp    1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c1590a: lea    rax,[rip+0x35b45e]        # 2f70d6f <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x3f>
    0x2c15911: jmp    2c1591a
    0x2c15913: lea    rax,[rip+0x35b443]        # 2f70d5d <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x2d>
    0x2c1591a: add    rsp,0x8
    0x2c1591e: pop    rbx
    0x2c1591f: pop    r14
    0x2c15921: ret
    */
    xp2::unimplemented(0x2c158d0);
}

// XP2 pending 0x2c15930
const char * CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2c15930: push   rbx
    0x2c15931: mov    rbx,rdi
    0x2c15934: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c15939: test   al,al
    0x2c1593b: je     2c1594e
    0x2c1593d: mov    rdi,rbx
    0x2c15940: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2c15945: mov    rdi,rax
    0x2c15948: pop    rbx
    0x2c15949: jmp    1f96fb0 <GameCore::Unit::CManager::GetTypeName(GameCore::Unit::Instance const*)@plt>
    0x2c1594e: lea    rax,[rip+0x35b408]        # 2f70d5d <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x2d>
    0x2c15955: pop    rbx
    0x2c15956: ret
    */
    xp2::unimplemented(0x2c15930);
}

// XP2 pending 0x2c15960
const char * CManager::GetOwnerName(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2c15960: push   r14
    0x2c15962: push   rbx
    0x2c15963: push   rax
    0x2c15964: mov    rbx,rdi
    0x2c15967: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c1596c: mov    r14,rax
    0x2c1596f: mov    rdi,rbx
    0x2c15972: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c15977: mov    rdi,r14
    0x2c1597a: mov    esi,eax
    0x2c1597c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c15981: test   rax,rax
    0x2c15984: je     2c15995
    0x2c15986: mov    rdi,rax
    0x2c15989: add    rsp,0x8
    0x2c1598d: pop    rbx
    0x2c1598e: pop    r14
    0x2c15990: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2c15995: lea    rax,[rip+0x30ba27]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x2c1599c: add    rsp,0x8
    0x2c159a0: pop    rbx
    0x2c159a1: pop    r14
    0x2c159a3: ret
    */
    xp2::unimplemented(0x2c15960);
}

// XP2 pending 0x2c159b0
const char * CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2c159b0: push   r14
    0x2c159b2: push   rbx
    0x2c159b3: push   rax
    0x2c159b4: mov    rbx,rdi
    0x2c159b7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c159bc: test   al,al
    0x2c159be: je     2c159ee
    0x2c159c0: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c159c5: mov    r14,rax
    0x2c159c8: mov    rdi,rbx
    0x2c159cb: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2c159d0: mov    rdi,r14
    0x2c159d3: mov    esi,eax
    0x2c159d5: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c159da: test   rax,rax
    0x2c159dd: je     2c159ee
    0x2c159df: mov    rdi,rax
    0x2c159e2: add    rsp,0x8
    0x2c159e6: pop    rbx
    0x2c159e7: pop    r14
    0x2c159e9: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2c159ee: lea    rax,[rip+0x30b9ce]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x2c159f5: add    rsp,0x8
    0x2c159f9: pop    rbx
    0x2c159fa: pop    r14
    0x2c159fc: ret
    */
    xp2::unimplemented(0x2c159b0);
}

// XP2 pending 0x2c15a00
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2c15a00: push   r14
    0x2c15a02: push   rbx
    0x2c15a03: push   rax
    0x2c15a04: mov    rbx,rdi
    0x2c15a07: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c15a0c: mov    r14,rax
    0x2c15a0f: mov    rdi,rbx
    0x2c15a12: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c15a17: mov    rdi,r14
    0x2c15a1a: mov    esi,eax
    0x2c15a1c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c15a21: test   rax,rax
    0x2c15a24: je     2c15a35
    0x2c15a26: mov    rdi,rax
    0x2c15a29: add    rsp,0x8
    0x2c15a2d: pop    rbx
    0x2c15a2e: pop    r14
    0x2c15a30: jmp    1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x2c15a35: lea    rax,[rip+0x35b340]        # 2f70d7c <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x4c>
    0x2c15a3c: add    rsp,0x8
    0x2c15a40: pop    rbx
    0x2c15a41: pop    r14
    0x2c15a43: ret
    */
    xp2::unimplemented(0x2c15a00);
}

// XP2 pending 0x2c15a50
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2c15a50: push   r14
    0x2c15a52: push   rbx
    0x2c15a53: push   rax
    0x2c15a54: mov    rbx,rdi
    0x2c15a57: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c15a5c: test   al,al
    0x2c15a5e: je     2c15a8e
    0x2c15a60: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c15a65: mov    r14,rax
    0x2c15a68: mov    rdi,rbx
    0x2c15a6b: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2c15a70: mov    rdi,r14
    0x2c15a73: mov    esi,eax
    0x2c15a75: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c15a7a: test   rax,rax
    0x2c15a7d: je     2c15a8e
    0x2c15a7f: mov    rdi,rax
    0x2c15a82: add    rsp,0x8
    0x2c15a86: pop    rbx
    0x2c15a87: pop    r14
    0x2c15a89: jmp    1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x2c15a8e: lea    rax,[rip+0x35b2e7]        # 2f70d7c <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x4c>
    0x2c15a95: add    rsp,0x8
    0x2c15a99: pop    rbx
    0x2c15a9a: pop    r14
    0x2c15a9c: ret
    */
    xp2::unimplemented(0x2c15a50);
}

} // namespace xp2::GameCore::Unit

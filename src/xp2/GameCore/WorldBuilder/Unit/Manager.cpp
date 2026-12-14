#include "xp2/GameCore/WorldBuilder/Unit/Manager.hpp"
#include "xp2/GameCore/Player/UnitID.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

// XP2 pending 0x2d73fe0
Manager::Manager() {
    /* XP2 assembly
    0x2d73fe0: ret
    */
    xp2::unimplemented(0x2d73fe0);
}

// XP2 pending 0x2d73ff0
Manager::~Manager() {
    /* XP2 assembly
    0x2d73ff0: ret
    */
    xp2::unimplemented(0x2d73ff0);
}

// XP2 pending 0x2d74000
void Manager::Initialize() {
    /* XP2 assembly
    0x2d74000: ret
    */
    xp2::unimplemented(0x2d74000);
}

// XP2 pending 0x2d74010
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2d74010: ret
    */
    xp2::unimplemented(0x2d74010);
}

// XP2 pending 0x2d74020
GameCore::Player::UnitID Manager::Create(GameCore::UnitTypes eUnit, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d74020: push   rbp
    0x2d74021: push   r15
    0x2d74023: push   r14
    0x2d74025: push   r12
    0x2d74027: push   rbx
    0x2d74028: sub    rsp,0x20
    0x2d7402c: mov    r12,r8
    0x2d7402f: mov    ebx,ecx
    0x2d74031: mov    r14d,edx
    0x2d74034: mov    r15,rdi
    0x2d74037: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d7403c: mov    rbp,rax
    0x2d7403f: mov    rdi,rbp
    0x2d74042: mov    esi,ebx
    0x2d74044: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d74049: test   al,al
    0x2d7404b: je     2d740e8
    0x2d74051: mov    rdi,rbp
    0x2d74054: mov    esi,ebx
    0x2d74056: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d7405b: mov    rdi,rax
    0x2d7405e: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d74063: mov    rbx,rax
    0x2d74066: mov    rbp,rsp
    0x2d74069: mov    rdi,rbp
    0x2d7406c: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2d74071: mov    DWORD PTR [rsp+0x4],r14d
    0x2d74076: mov    edx,DWORD PTR [r12]
    0x2d7407a: mov    ecx,DWORD PTR [r12+0x4]
    0x2d7407f: xor    r8d,r8d
    0x2d74082: mov    rdi,rbx
    0x2d74085: mov    rsi,rbp
    0x2d74088: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2d7408d: mov    r14,rax
    0x2d74090: test   r14,r14
    0x2d74093: je     2d740e8
    0x2d74095: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7409a: mov    ebp,eax
    0x2d7409c: lea    rdx,[rip+0x219741]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d740a3: mov    edi,0x20
    0x2d740a8: mov    ecx,0xf7
    0x2d740ad: mov    r8d,0x33
    0x2d740b3: xor    r9d,r9d
    0x2d740b6: mov    esi,ebp
    0x2d740b8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d740bd: mov    rbx,rax
    0x2d740c0: mov    rdi,rbx
    0x2d740c3: mov    rsi,r14
    0x2d740c6: call   1f38f60 <GameCore::WorldBuilder::Unit::CommandCreate::CommandCreate(GameCore::Unit::Instance*)@plt>
    0x2d740cb: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d740d0: mov    rdi,rax
    0x2d740d3: mov    rsi,rbx
    0x2d740d6: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d740db: mov    rdi,r15
    0x2d740de: mov    rsi,r14
    0x2d740e1: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d740e6: jmp    2d740f0
    0x2d740e8: mov    rdi,r15
    0x2d740eb: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2d740f0: mov    rax,r15
    0x2d740f3: add    rsp,0x20
    0x2d740f7: pop    rbx
    0x2d740f8: pop    r12
    0x2d740fa: pop    r14
    0x2d740fc: pop    r15
    0x2d740fe: pop    rbp
    0x2d740ff: ret
    0x2d74100: mov    r14,rax
    0x2d74103: lea    rdx,[rip+0x2196da]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d7410a: mov    ecx,0xf7
    0x2d7410f: mov    r8d,0x33
    0x2d74115: xor    r9d,r9d
    0x2d74118: mov    rdi,rbx
    0x2d7411b: mov    esi,ebp
    0x2d7411d: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d74122: mov    rdi,r14
    0x2d74125: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74020);
}

// XP2 pending 0x2d74130
void Manager::Remove(const GameCore::Player::UnitID & kUnit) {
    /* XP2 assembly
    0x2d74130: push   rbp
    0x2d74131: push   r14
    0x2d74133: push   rbx
    0x2d74134: mov    rbx,rsi
    0x2d74137: mov    rdi,rbx
    0x2d7413a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d7413f: test   al,al
    0x2d74141: je     2d741ae
    0x2d74143: mov    rdi,rbx
    0x2d74146: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d7414b: mov    rbx,rax
    0x2d7414e: test   rbx,rbx
    0x2d74151: je     2d741ae
    0x2d74153: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d74158: mov    r14d,eax
    0x2d7415b: lea    rdx,[rip+0x219682]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d74162: mov    edi,0x30
    0x2d74167: mov    ecx,0x109
    0x2d7416c: mov    r8d,0x33
    0x2d74172: xor    r9d,r9d
    0x2d74175: mov    esi,r14d
    0x2d74178: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7417d: mov    rbp,rax
    0x2d74180: mov    rdi,rbp
    0x2d74183: mov    rsi,rbx
    0x2d74186: call   1ed02f0 <GameCore::WorldBuilder::Unit::CommandRemove::CommandRemove(GameCore::Unit::Instance*)@plt>
    0x2d7418b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d74190: mov    rdi,rax
    0x2d74193: mov    rsi,rbp
    0x2d74196: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d7419b: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d741a0: mov    rcx,QWORD PTR [rax]
    0x2d741a3: xor    edx,edx
    0x2d741a5: mov    rdi,rax
    0x2d741a8: mov    rsi,rbx
    0x2d741ab: call   QWORD PTR [rcx+0x70]
    0x2d741ae: pop    rbx
    0x2d741af: pop    r14
    0x2d741b1: pop    rbp
    0x2d741b2: ret
    0x2d741b3: mov    rbx,rax
    0x2d741b6: lea    rdx,[rip+0x219627]        # 2f8d7e4 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xc4>
    0x2d741bd: mov    ecx,0x109
    0x2d741c2: mov    r8d,0x33
    0x2d741c8: xor    r9d,r9d
    0x2d741cb: mov    rdi,rbp
    0x2d741ce: mov    esi,r14d
    0x2d741d1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d741d6: mov    rdi,rbx
    0x2d741d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74130);
}

// XP2 pending 0x2d741e0
void Manager::RemoveAll(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d741e0: push   r15
    0x2d741e2: push   r14
    0x2d741e4: push   r12
    0x2d741e6: push   rbx
    0x2d741e7: sub    rsp,0x18
    0x2d741eb: mov    ebx,esi
    0x2d741ed: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d741f2: mov    rdi,rax
    0x2d741f5: mov    esi,ebx
    0x2d741f7: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d741fc: test   al,al
    0x2d741fe: je     2d742f5
    0x2d74204: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d74209: mov    rdi,rax
    0x2d7420c: mov    esi,ebx
    0x2d7420e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d74213: mov    rbx,rax
    0x2d74216: mov    rdi,rbx
    0x2d74219: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2d7421e: mov    rdi,rax
    0x2d74221: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x2d74226: test   eax,eax
    0x2d74228: je     2d742f5
    0x2d7422e: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74233: mov    rdi,rax
    0x2d74236: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d7423b: mov    rdi,rax
    0x2d7423e: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d74243: mov    rdi,rbx
    0x2d74246: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d7424b: mov    rbx,rax
    0x2d7424e: mov    rdi,rbx
    0x2d74251: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2d74256: mov    QWORD PTR [rsp+0x8],rax
    0x2d7425b: mov    rdi,rbx
    0x2d7425e: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2d74263: mov    QWORD PTR [rsp],rax
    0x2d74267: lea    rdi,[rsp+0x8]
    0x2d7426c: mov    rsi,rsp
    0x2d7426f: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d74274: test   al,al
    0x2d74276: je     2d742e0
    0x2d74278: lea    r14,[rsp+0x10]
    0x2d7427d: mov    r15,rsp
    0x2d74280: lea    r12,[rsp+0x8]
    0x2d74285: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d74290: mov    rdi,rbx
    0x2d74293: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2d74298: mov    QWORD PTR [rsp+0x10],rax
    0x2d7429d: mov    rdi,r14
    0x2d742a0: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2d742a5: mov    rdi,r15
    0x2d742a8: mov    rsi,rax
    0x2d742ab: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d742b0: mov    rsi,r15
    0x2d742b3: call   1ed9ca0 <GameCore::WorldBuilder::Unit::Manager::Remove(GameCore::Player::UnitID const&)@plt>
    0x2d742b8: mov    rdi,rbx
    0x2d742bb: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2d742c0: mov    QWORD PTR [rsp+0x8],rax
    0x2d742c5: mov    rdi,rbx
    0x2d742c8: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2d742cd: mov    QWORD PTR [rsp],rax
    0x2d742d1: mov    rdi,r12
    0x2d742d4: mov    rsi,r15
    0x2d742d7: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d742dc: test   al,al
    0x2d742de: jne    2d74290
    0x2d742e0: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d742e5: mov    rdi,rax
    0x2d742e8: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d742ed: mov    rdi,rax
    0x2d742f0: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d742f5: add    rsp,0x18
    0x2d742f9: pop    rbx
    0x2d742fa: pop    r12
    0x2d742fc: pop    r14
    0x2d742fe: pop    r15
    0x2d74300: ret
    */
    xp2::unimplemented(0x2d741e0);
}

// XP2 pending 0x2d74310
GameCore::WorldBuilder::Unit::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2d74310: push   rax
    0x2d74311: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74316: mov    rdi,rax
    0x2d74319: call   1efdc20 <GameCore::WorldBuilder::Manager::GetUnitManager()@plt>
    0x2d7431e: pop    rcx
    0x2d7431f: ret
    */
    xp2::unimplemented(0x2d74310);
}

} // namespace xp2::GameCore::WorldBuilder::Unit

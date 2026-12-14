#include "xp2/GameCore/Unit/functions.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c41200
void AdjustParent(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2c41200: push   rbp
    0x2c41201: push   r15
    0x2c41203: push   r14
    0x2c41205: push   r13
    0x2c41207: push   r12
    0x2c41209: push   rbx
    0x2c4120a: sub    rsp,0x28
    0x2c4120e: mov    r15,rsi
    0x2c41211: mov    r13,rdi
    0x2c41214: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2c41219: cmp    eax,0x1
    0x2c4121c: jne    2c41505
    0x2c41222: mov    rdi,r13
    0x2c41225: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2c4122a: cmp    eax,0x4
    0x2c4122d: jne    2c41505
    0x2c41233: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2c41238: mov    QWORD PTR [rsp+0x8],rax
    0x2c4123d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2c41242: mov    rcx,QWORD PTR [rax]
    0x2c41245: mov    rdi,rax
    0x2c41248: mov    rsi,r15
    0x2c4124b: call   QWORD PTR [rcx+0x78]
    0x2c4124e: mov    r12,rax
    0x2c41251: mov    rax,QWORD PTR [r12]
    0x2c41255: mov    rdi,r12
    0x2c41258: call   QWORD PTR [rax+0x38]
    0x2c4125b: lea    rbx,[rsp+0x20]
    0x2c41260: mov    rdi,rbx
    0x2c41263: mov    rsi,rax
    0x2c41266: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x2c4126b: mov    rdi,rbx
    0x2c4126e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c41273: test   al,al
    0x2c41275: je     2c41327
    0x2c4127b: mov    rdi,r13
    0x2c4127e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c41283: mov    ebx,eax
    0x2c41285: lea    rdi,[rsp+0x20]
    0x2c4128a: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c4128f: cmp    ebx,eax
    0x2c41291: jne    2c41327
    0x2c41297: lea    rbx,[rsp+0x20]
    0x2c4129c: mov    rdi,rbx
    0x2c4129f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c412a4: mov    edi,eax
    0x2c412a6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c412ab: mov    rdi,rax
    0x2c412ae: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2c412b3: mov    rbp,rax
    0x2c412b6: mov    rdi,rbx
    0x2c412b9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c412be: mov    rdi,rbp
    0x2c412c1: mov    esi,eax
    0x2c412c3: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2c412c8: mov    rbx,rax
    0x2c412cb: test   rbx,rbx
    0x2c412ce: je     2c41327
    0x2c412d0: mov    rdi,rbx
    0x2c412d3: call   1e16fc0 <GameCore::District::Instance::GetAirSlots() const@plt>
    0x2c412d8: test   eax,eax
    0x2c412da: jle    2c41327
    0x2c412dc: mov    rdi,rbx
    0x2c412df: call   1f2e690 <GameCore::District::Instance::GetAirUnitCount() const@plt>
    0x2c412e4: mov    ebp,eax
    0x2c412e6: mov    rdi,rbx
    0x2c412e9: call   1e16fc0 <GameCore::District::Instance::GetAirSlots() const@plt>
    0x2c412ee: cmp    ebp,eax
    0x2c412f0: jge    2c41327
    0x2c412f2: lea    rbp,[rsp+0x10]
    0x2c412f7: mov    rdi,rbp
    0x2c412fa: mov    rsi,rbx
    0x2c412fd: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2c41302: lea    rbx,[rsp+0x18]
    0x2c41307: mov    rdi,rbx
    0x2c4130a: mov    rsi,r13
    0x2c4130d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c41312: mov    rdi,QWORD PTR [rsp+0x8]
    0x2c41317: mov    rsi,rbp
    0x2c4131a: mov    rdx,rbx
    0x2c4131d: call   1eaaa00 <GameCore::ObjectPairing::Manager::MoveChild(GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x2c41322: jmp    2c41505
    0x2c41327: test   r12,r12
    0x2c4132a: je     2c413dc
    0x2c41330: mov    rdi,r12
    0x2c41333: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2c41338: cmp    eax,0xffffffff
    0x2c4133b: je     2c413dc
    0x2c41341: mov    rdi,r12
    0x2c41344: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2c41349: mov    ebx,eax
    0x2c4134b: mov    rdi,r13
    0x2c4134e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c41353: cmp    ebx,eax
    0x2c41355: jne    2c413dc
    0x2c4135b: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c41360: mov    rbx,rax
    0x2c41363: mov    rdi,r12
    0x2c41366: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2c4136b: mov    rdi,rbx
    0x2c4136e: mov    esi,eax
    0x2c41370: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2c41375: mov    rdi,rax
    0x2c41378: call   1f4eaa0 <GameCore::Definition::Improvement::GetAirSlots() const@plt>
    0x2c4137d: mov    ebx,eax
    0x2c4137f: test   ebx,ebx
    0x2c41381: jle    2c413dc
    0x2c41383: lea    rbp,[rsp+0x10]
    0x2c41388: mov    rdi,rbp
    0x2c4138b: mov    rsi,r12
    0x2c4138e: call   1e62dd0 <GameCore::Map::Plot::Instance::GetImprovementID() const@plt>
    0x2c41393: mov    rdi,QWORD PTR [rsp+0x8]
    0x2c41398: mov    rsi,rbp
    0x2c4139b: call   1e821e0 <GameCore::ObjectPairing::Manager::GetNumChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2c413a0: cmp    ebx,eax
    0x2c413a2: jle    2c413dc
    0x2c413a4: lea    rbx,[rsp+0x10]
    0x2c413a9: mov    rdi,rbx
    0x2c413ac: mov    rsi,r12
    0x2c413af: call   1e62dd0 <GameCore::Map::Plot::Instance::GetImprovementID() const@plt>
    0x2c413b4: lea    rbp,[rsp+0x18]
    0x2c413b9: mov    rdi,rbp
    0x2c413bc: mov    rsi,r13
    0x2c413bf: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c413c4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2c413c9: mov    rsi,rbx
    0x2c413cc: mov    rdx,rbp
    0x2c413cf: call   1eaaa00 <GameCore::ObjectPairing::Manager::MoveChild(GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x2c413d4: test   al,al
    0x2c413d6: jne    2c41505
    0x2c413dc: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2c413e1: mov    rcx,QWORD PTR [rax]
    0x2c413e4: mov    rdi,rax
    0x2c413e7: call   QWORD PTR [rcx+0xc0]
    0x2c413ed: xor    edx,edx
    0x2c413ef: mov    rdi,rax
    0x2c413f2: mov    rsi,r15
    0x2c413f5: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2c413fa: mov    r15,rax
    0x2c413fd: mov    rdi,r15
    0x2c41400: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2c41405: mov    rbx,rax
    0x2c41408: mov    rdi,r15
    0x2c4140b: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2c41410: cmp    rbx,rax
    0x2c41413: je     2c41505
    0x2c41419: lea    r12,[rsp+0x10]
    0x2c4141e: xchg   ax,ax
    0x2c41420: mov    rdi,rbx
    0x2c41423: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c41428: test   al,al
    0x2c4142a: je     2c414f0
    0x2c41430: mov    rdi,rbx
    0x2c41433: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c41438: mov    edi,eax
    0x2c4143a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c4143f: mov    r14,rax
    0x2c41442: mov    rdi,r14
    0x2c41445: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c4144a: mov    ebp,eax
    0x2c4144c: mov    rdi,r13
    0x2c4144f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c41454: cmp    ebp,eax
    0x2c41456: jne    2c414f0
    0x2c4145c: mov    rdi,r14
    0x2c4145f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2c41464: mov    rbp,rax
    0x2c41467: mov    rdi,rbx
    0x2c4146a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c4146f: mov    rdi,rbp
    0x2c41472: mov    esi,eax
    0x2c41474: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2c41479: mov    r14,rax
    0x2c4147c: test   r14,r14
    0x2c4147f: je     2c414f0
    0x2c41481: mov    rdi,r14
    0x2c41484: call   1e487f0 <GameCore::Unit::Instance::GetAirSlots() const@plt>
    0x2c41489: test   eax,eax
    0x2c4148b: jle    2c414f0
    0x2c4148d: mov    rdi,r14
    0x2c41490: call   1e487f0 <GameCore::Unit::Instance::GetAirSlots() const@plt>
    0x2c41495: mov    ebp,eax
    0x2c41497: mov    rdi,r12
    0x2c4149a: mov    rsi,r14
    0x2c4149d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c414a2: mov    rdi,QWORD PTR [rsp+0x8]
    0x2c414a7: mov    rsi,r12
    0x2c414aa: call   1e821e0 <GameCore::ObjectPairing::Manager::GetNumChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2c414af: cmp    ebp,eax
    0x2c414b1: jle    2c414f0
    0x2c414b3: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2c414b8: mov    rbp,rax
    0x2c414bb: mov    rdi,r12
    0x2c414be: mov    rsi,r14
    0x2c414c1: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c414c6: lea    r14,[rsp+0x18]
    0x2c414cb: mov    rdi,r14
    0x2c414ce: mov    rsi,r13
    0x2c414d1: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c414d6: mov    rdi,rbp
    0x2c414d9: mov    rsi,r12
    0x2c414dc: mov    rdx,r14
    0x2c414df: call   1eaaa00 <GameCore::ObjectPairing::Manager::MoveChild(GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x2c414e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c414f0: add    rbx,0x8
    0x2c414f4: mov    rdi,r15
    0x2c414f7: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2c414fc: cmp    rbx,rax
    0x2c414ff: jne    2c41420
    0x2c41505: add    rsp,0x28
    0x2c41509: pop    rbx
    0x2c4150a: pop    r12
    0x2c4150c: pop    r13
    0x2c4150e: pop    r14
    0x2c41510: pop    r15
    0x2c41512: pop    rbp
    0x2c41513: ret
    */
    xp2::unimplemented(0x2c41200);
}

} // namespace xp2::GameCore::Unit

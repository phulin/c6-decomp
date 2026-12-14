#include "xp2/GameCore/Unit/Operations/CoastalRaid.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9a0e0
GameCore::UnitOperationTypes CoastalRaid::GetOperationType() {
    /* XP2 assembly
    0x2d9a0e0: push   r14
    0x2d9a0e2: push   rbx
    0x2d9a0e3: push   rax
    0x2d9a0e4: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9a0e9: mov    rbx,rax
    0x2d9a0ec: mov    rax,QWORD PTR [rbx]
    0x2d9a0ef: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9a0f6: call   1ed3540 <GameCore::Unit::Operations::CoastalRaid::GetOperationHash()@plt>
    0x2d9a0fb: mov    rdi,rbx
    0x2d9a0fe: mov    esi,eax
    0x2d9a100: mov    rax,r14
    0x2d9a103: add    rsp,0x8
    0x2d9a107: pop    rbx
    0x2d9a108: pop    r14
    0x2d9a10a: jmp    rax
    */
    xp2::unimplemented(0x2d9a0e0);
}

// XP2 pending 0x2d9a140
void CoastalRaid::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2d9a140: push   rbp
    0x2d9a141: push   r15
    0x2d9a143: push   r14
    0x2d9a145: push   r13
    0x2d9a147: push   r12
    0x2d9a149: push   rbx
    0x2d9a14a: sub    rsp,0x118
    0x2d9a151: mov    rbp,rcx
    0x2d9a154: mov    r12,rsi
    0x2d9a157: mov    rax,QWORD PTR [rdi]
    0x2d9a15a: mov    rsi,QWORD PTR [rdx+0x8]
    0x2d9a15e: call   QWORD PTR [rax+0x90]
    0x2d9a164: lea    rsi,[rax+0xc]
    0x2d9a168: lea    rbx,[rsp+0x8]
    0x2d9a16d: mov    rdi,rbx
    0x2d9a170: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d9a175: mov    rdi,rbx
    0x2d9a178: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d9a17d: test   al,al
    0x2d9a17f: je     2d9a654
    0x2d9a185: mov    QWORD PTR [rsp+0x18],rbp
    0x2d9a18a: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d9a18f: mov    rbx,rax
    0x2d9a192: mov    rax,QWORD PTR [rbx]
    0x2d9a195: lea    rbp,[rsp+0x8]
    0x2d9a19a: mov    rdi,rbx
    0x2d9a19d: mov    rsi,rbp
    0x2d9a1a0: call   QWORD PTR [rax+0x70]
    0x2d9a1a3: mov    r15,rax
    0x2d9a1a6: mov    rax,QWORD PTR [rbx]
    0x2d9a1a9: mov    rdi,rbx
    0x2d9a1ac: call   QWORD PTR [rax+0xc0]
    0x2d9a1b2: mov    rbx,rax
    0x2d9a1b5: mov    rdi,r12
    0x2d9a1b8: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d9a1bd: mov    rdi,rbx
    0x2d9a1c0: mov    rsi,rbp
    0x2d9a1c3: mov    edx,eax
    0x2d9a1c5: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d9a1ca: mov    r13,rax
    0x2d9a1cd: mov    rdi,r13
    0x2d9a1d0: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d9a1d5: mov    rbx,rax
    0x2d9a1d8: jmp    2d9a1e4
    0x2d9a1da: nop    WORD PTR [rax+rax*1+0x0]
    0x2d9a1e0: add    rbx,0x8
    0x2d9a1e4: mov    rdi,r13
    0x2d9a1e7: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d9a1ec: cmp    rbx,rax
    0x2d9a1ef: je     2d9a315
    0x2d9a1f5: mov    rdi,rbx
    0x2d9a1f8: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d9a1fd: mov    rbp,rax
    0x2d9a200: mov    rdi,rbp
    0x2d9a203: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d9a208: test   al,al
    0x2d9a20a: jne    2d9a1e0
    0x2d9a20c: mov    rdi,rbp
    0x2d9a20f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2d9a214: test   al,al
    0x2d9a216: jne    2d9a1e0
    0x2d9a218: mov    rdi,rbp
    0x2d9a21b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a220: mov    edi,eax
    0x2d9a222: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d9a227: mov    r14,rax
    0x2d9a22a: mov    rdi,r12
    0x2d9a22d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a232: mov    rdi,r14
    0x2d9a235: mov    esi,eax
    0x2d9a237: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d9a23c: test   al,al
    0x2d9a23e: je     2d9a1e0
    0x2d9a240: test   rbp,rbp
    0x2d9a243: je     2d9a315
    0x2d9a249: mov    rdi,rbp
    0x2d9a24c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d9a251: lea    r14,[rsp+0x58]
    0x2d9a256: mov    rdi,r14
    0x2d9a259: mov    rsi,rax
    0x2d9a25c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d9a261: lea    rbx,[rsp+0x50]
    0x2d9a266: mov    rdi,rbx
    0x2d9a269: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d9a26e: mov    ecx,0xffffffff
    0x2d9a273: xor    r8d,r8d
    0x2d9a276: mov    rdi,rbp
    0x2d9a279: mov    rsi,r12
    0x2d9a27c: mov    rdx,r14
    0x2d9a27f: mov    r9,rbx
    0x2d9a282: call   1ecdd50 <GameCore::Combat::Manager::TryCaptureUnit(GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::PlotCoord, GameCore::UnitTypes, bool, GameCore::Player::CityID)@plt>
    0x2d9a287: cmp    eax,0x1
    0x2d9a28a: jne    2d9a666
    0x2d9a290: mov    rdi,r12
    0x2d9a293: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d9a298: mov    QWORD PTR [rsp+0x80],0x0
    0x2d9a2a4: lea    r9,[rsp+0x60]
    0x2d9a2a9: xor    edx,edx
    0x2d9a2ab: xor    ecx,ecx
    0x2d9a2ad: mov    r8d,0x7fffffff
    0x2d9a2b3: mov    rdi,rbp
    0x2d9a2b6: mov    rsi,rax
    0x2d9a2b9: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x2d9a2be: mov    ebx,eax
    0x2d9a2c0: lea    rdi,[rsp+0x60]
    0x2d9a2c5: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2d9a2ca: cmp    ebx,0x1
    0x2d9a2cd: jne    2d9a2f1
    0x2d9a2cf: mov    rdi,r12
    0x2d9a2d2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d9a2d7: mov    edx,0x2
    0x2d9a2dc: xor    ecx,ecx
    0x2d9a2de: mov    rdi,rbp
    0x2d9a2e1: mov    rsi,rax
    0x2d9a2e4: call   1e820d0 <GameCore::Unit::Placement::Set(GameCore::Unit::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x2d9a2e9: mov    rdi,rbp
    0x2d9a2ec: call   1f63180 <GameCore::Unit::Placement::CompleteMovement(GameCore::Unit::Instance*)@plt>
    0x2d9a2f1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d9a2f6: mov    rdi,rax
    0x2d9a2f9: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2d9a2fe: lea    rdi,[rax+0x258]
    0x2d9a305: mov    rsi,r12
    0x2d9a308: mov    rdx,rbp
    0x2d9a30b: call   1f213b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2d9a310: jmp    2d9a642
    0x2d9a315: mov    rdi,r15
    0x2d9a318: call   1e56420 <GameCore::Map::Plot::Instance::IsGoodyHut() const@plt>
    0x2d9a31d: mov    r13d,eax
    0x2d9a320: mov    rdi,r15
    0x2d9a323: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d9a328: mov    r14d,eax
    0x2d9a32b: cmp    r14d,0xffffffff
    0x2d9a32f: je     2d9a3c1
    0x2d9a335: mov    rdi,r15
    0x2d9a338: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x2d9a33d: test   al,al
    0x2d9a33f: jne    2d9a642
    0x2d9a345: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2d9a34a: mov    rdi,rax
    0x2d9a34d: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2d9a352: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x2d9a357: test   al,al
    0x2d9a359: je     2d9a457
    0x2d9a35f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d9a364: mov    rdi,rax
    0x2d9a367: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2d9a36c: mov    rdi,rax
    0x2d9a36f: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x2d9a374: cmp    r14d,eax
    0x2d9a377: jne    2d9a457
    0x2d9a37d: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2d9a382: mov    rdi,rax
    0x2d9a385: call   1f639f0 <GameCore::Barbarian::Manager::EditClansManager()@plt>
    0x2d9a38a: mov    rbx,rax
    0x2d9a38d: lea    rbp,[rsp+0x48]
    0x2d9a392: lea    rsi,[rsp+0x8]
    0x2d9a397: mov    rdi,rbp
    0x2d9a39a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d9a39f: mov    rdi,r12
    0x2d9a3a2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a3a7: mov    rdi,rbx
    0x2d9a3aa: mov    rsi,rbp
    0x2d9a3ad: mov    edx,eax
    0x2d9a3af: mov    rcx,r12
    0x2d9a3b2: call   1e29160 <GameCore::Barbarian::ClansManager::ClearCamp(GameCore::PlotCoord, GameCore::PlayerTypes, GameCore::Unit::Instance*)@plt>
    0x2d9a3b7: mov    ebp,0xffffffff
    0x2d9a3bc: jmp    2d9a49d
    0x2d9a3c1: lea    rdi,[rsp+0x8]
    0x2d9a3c6: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d9a3cb: test   rax,rax
    0x2d9a3ce: je     2d9a642
    0x2d9a3d4: mov    rdi,rax
    0x2d9a3d7: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x2d9a3dc: test   al,al
    0x2d9a3de: jne    2d9a642
    0x2d9a3e4: lea    rbx,[rsp+0x98]
    0x2d9a3ec: mov    rdi,rbx
    0x2d9a3ef: mov    rsi,r15
    0x2d9a3f2: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d9a3f7: mov    rdi,rbx
    0x2d9a3fa: call   1f68720 <GameCore::City::CManager::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d9a3ff: mov    rbx,rax
    0x2d9a402: test   rbx,rbx
    0x2d9a405: je     2d9a642
    0x2d9a40b: mov    rdi,rbx
    0x2d9a40e: call   1e72e10 <GameCore::District::Instance::GetFirstPillagableBuilding() const@plt>
    0x2d9a413: mov    ebp,eax
    0x2d9a415: cmp    ebp,0xffffffff
    0x2d9a418: je     2d9a6ea
    0x2d9a41e: mov    rdi,rbx
    0x2d9a421: call   1e5bee0 <GameCore::District::Instance::EditCity()@plt>
    0x2d9a426: mov    rdi,rax
    0x2d9a429: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d9a42e: mov    rbx,rax
    0x2d9a431: mov    rdi,r12
    0x2d9a434: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a439: mov    edx,0x1
    0x2d9a43e: xor    ecx,ecx
    0x2d9a440: mov    rdi,rbx
    0x2d9a443: mov    DWORD PTR [rsp],ebp
    0x2d9a446: mov    esi,ebp
    0x2d9a448: mov    r8d,eax
    0x2d9a44b: call   1fb8b08 <GameCore::City::Buildings::SetPillaged(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)@plt>
    0x2d9a450: mov    ebp,0xffffffff
    0x2d9a455: jmp    2d9a4a4
    0x2d9a457: call   1f5a4b0 <GameCore::Rules::Improvements::Get()@plt>
    0x2d9a45c: mov    rdi,rax
    0x2d9a45f: mov    rsi,r12
    0x2d9a462: mov    rdx,r15
    0x2d9a465: call   1f054e0 <GameCore::Rules::Improvements::Instance::UnitActivateImprovement(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d9a46a: mov    ebp,0xffffffff
    0x2d9a46f: test   al,al
    0x2d9a471: jne    2d9a49d
    0x2d9a473: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d9a478: mov    rdi,rax
    0x2d9a47b: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d9a480: mov    rbx,rax
    0x2d9a483: mov    rdi,r12
    0x2d9a486: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a48b: mov    edx,0x1
    0x2d9a490: mov    rdi,rbx
    0x2d9a493: mov    rsi,r15
    0x2d9a496: mov    ecx,eax
    0x2d9a498: call   1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    0x2d9a49d: mov    DWORD PTR [rsp],0xffffffff
    0x2d9a4a4: mov    rdi,r12
    0x2d9a4a7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a4ac: mov    edi,eax
    0x2d9a4ae: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d9a4b3: test   r13b,r13b
    0x2d9a4b6: jne    2d9a4cd
    0x2d9a4b8: mov    rdi,rax
    0x2d9a4bb: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x2d9a4c0: mov    esi,0x1
    0x2d9a4c5: mov    rdi,rax
    0x2d9a4c8: call   1e941a0 <GameCore::Player::Stats::ChangeNumPillagedTiles(int)@plt>
    0x2d9a4cd: mov    rdi,r12
    0x2d9a4d0: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2d9a4d5: mov    rdi,rax
    0x2d9a4d8: call   1eef5e0 <GameCore::Unit::CombatModifiers::GetRaidBonus() const@plt>
    0x2d9a4dd: mov    ebx,eax
    0x2d9a4df: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2d9a4e4: mov    rdi,rax
    0x2d9a4e7: mov    esi,ebx
    0x2d9a4e9: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2d9a4ee: mov    ebx,eax
    0x2d9a4f0: test   ebx,ebx
    0x2d9a4f2: jle    2d9a5a9
    0x2d9a4f8: mov    DWORD PTR [rsp+0x4],ebp
    0x2d9a4fc: mov    rdi,r12
    0x2d9a4ff: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a504: mov    edi,eax
    0x2d9a506: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d9a50b: mov    rdi,rax
    0x2d9a50e: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2d9a513: mov    rbp,rax
    0x2d9a516: lea    r13,[rsp+0x30]
    0x2d9a51b: mov    rdi,r13
    0x2d9a51e: mov    esi,ebx
    0x2d9a520: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d9a525: mov    rdi,rbp
    0x2d9a528: mov    rsi,r13
    0x2d9a52b: call   1fb8de8 <GameCore::Player::Treasury::ChangeGoldBalance(FixedPointT<8u>)@plt>
    0x2d9a530: lea    rsi,[rip+0x18ac69]        # 2f251a0 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x6b0>
    0x2d9a537: lea    rbp,[rsp+0x98]
    0x2d9a53f: mov    rdi,rbp
    0x2d9a542: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d9a547: mov    rdi,rbp
    0x2d9a54a: mov    esi,ebx
    0x2d9a54c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d9a551: mov    rax,QWORD PTR [rip+0xd724a8]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2d9a558: mov    edx,DWORD PTR [rax]
    0x2d9a55a: lea    rdi,[rsp+0x28]
    0x2d9a55f: mov    esi,0x45b517d6
    0x2d9a564: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d9a569: lea    rdi,[rsp+0x10]
    0x2d9a56e: mov    rsi,r12
    0x2d9a571: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d9a576: mov    rdi,r12
    0x2d9a579: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d9a57e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2d9a583: lea    rsi,[rsp+0x10]
    0x2d9a588: lea    rcx,[rsp+0x98]
    0x2d9a590: mov    rdx,rax
    0x2d9a593: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2d9a598: lea    rdi,[rsp+0x98]
    0x2d9a5a0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9a5a5: mov    ebp,DWORD PTR [rsp+0x4]
    0x2d9a5a9: mov    rdi,r12
    0x2d9a5ac: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2d9a5b1: mov    rdi,rax
    0x2d9a5b4: call   1f42b10 <GameCore::Unit::CombatModifiers::GetAdvancedPillaging() const@plt>
    0x2d9a5b9: mov    ebx,eax
    0x2d9a5bb: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2d9a5c0: mov    rdi,rax
    0x2d9a5c3: test   bl,bl
    0x2d9a5c5: je     2d9a5ce
    0x2d9a5c7: call   1ef2ed0 <GameCore::Game::GlobalParameters::PILLAGE_ADVANCED_MOVEMENT_COST() const@plt>
    0x2d9a5cc: jmp    2d9a5d3
    0x2d9a5ce: call   1e2f270 <GameCore::Game::GlobalParameters::PILLAGE_MOVEMENT_COST() const@plt>
    0x2d9a5d3: neg    eax
    0x2d9a5d5: lea    rbx,[rsp+0x20]
    0x2d9a5da: mov    rdi,rbx
    0x2d9a5dd: mov    esi,eax
    0x2d9a5df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d9a5e4: mov    rdi,r12
    0x2d9a5e7: mov    rsi,rbx
    0x2d9a5ea: call   1fb9000 <GameCore::Unit::Instance::ChangeMovesRemaining(FixedPointT<8u>)@plt>
    0x2d9a5ef: lea    rbx,[rsp+0x8]
    0x2d9a5f4: mov    rdi,r12
    0x2d9a5f7: mov    rsi,rbx
    0x2d9a5fa: call   1f9a200 <GameCore::Combat::Manager::AwardPlunder(GameCore::Unit::Instance*, GameCore::PlotCoord const&)@plt>
    0x2d9a5ff: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d9a604: mov    rdi,rax
    0x2d9a607: mov    rsi,rbx
    0x2d9a60a: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d9a60f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d9a614: mov    rdi,rax
    0x2d9a617: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2d9a61c: lea    rbx,[rax+0x8d0]
    0x2d9a623: mov    rdi,r15
    0x2d9a626: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d9a62b: mov    rdi,rbx
    0x2d9a62e: mov    rsi,r12
    0x2d9a631: mov    edx,r14d
    0x2d9a634: mov    ecx,DWORD PTR [rsp]
    0x2d9a637: mov    r8d,ebp
    0x2d9a63a: mov    r9d,eax
    0x2d9a63d: call   1f5d880 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)@plt>
    0x2d9a642: mov    rdi,r12
    0x2d9a645: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2d9a64a: mov    rax,QWORD PTR [rsp+0x18]
    0x2d9a64f: mov    WORD PTR [rax],0x101
    0x2d9a654: add    rsp,0x118
    0x2d9a65b: pop    rbx
    0x2d9a65c: pop    r12
    0x2d9a65e: pop    r13
    0x2d9a660: pop    r14
    0x2d9a662: pop    r15
    0x2d9a664: pop    rbp
    0x2d9a665: ret
    0x2d9a666: mov    rdi,rbp
    0x2d9a669: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2d9a66e: cmp    eax,0x1
    0x2d9a671: jne    2d9a642
    0x2d9a673: mov    rdi,rbp
    0x2d9a676: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2d9a67b: mov    r14d,eax
    0x2d9a67e: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d9a683: mov    rbx,rax
    0x2d9a686: mov    rax,QWORD PTR [rbx]
    0x2d9a689: mov    r15,QWORD PTR [rax+0x78]
    0x2d9a68d: mov    rdi,r12
    0x2d9a690: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a695: mov    rdi,rbx
    0x2d9a698: mov    rsi,rbp
    0x2d9a69b: mov    edx,r14d
    0x2d9a69e: mov    ecx,eax
    0x2d9a6a0: call   r15
    0x2d9a6a3: lea    rdi,[rsp+0x38]
    0x2d9a6a8: mov    esi,0x754cbd1b
    0x2d9a6ad: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d9a6b2: lea    rbx,[rsp+0x98]
    0x2d9a6ba: mov    rdi,rbx
    0x2d9a6bd: mov    rsi,rbp
    0x2d9a6c0: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d9a6c5: lea    rbp,[rsp+0x10]
    0x2d9a6ca: mov    rdi,rbp
    0x2d9a6cd: mov    rsi,r12
    0x2d9a6d0: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d9a6d5: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d9a6da: mov    rsi,rbx
    0x2d9a6dd: mov    rdx,rbp
    0x2d9a6e0: call   1e36790 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x2d9a6e5: jmp    2d9a642
    0x2d9a6ea: mov    rdi,rbx
    0x2d9a6ed: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2d9a6f2: test   al,al
    0x2d9a6f4: je     2d9a642
    0x2d9a6fa: mov    rdi,rbx
    0x2d9a6fd: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2d9a702: test   al,al
    0x2d9a704: jne    2d9a642
    0x2d9a70a: mov    rdi,rbx
    0x2d9a70d: call   1f017b0 <GameCore::District::Instance::GetDefinition() const@plt>
    0x2d9a712: mov    rdi,rax
    0x2d9a715: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x2d9a71a: test   al,al
    0x2d9a71c: jne    2d9a642
    0x2d9a722: mov    rdi,rbx
    0x2d9a725: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2d9a72a: mov    DWORD PTR [rsp+0x4],eax
    0x2d9a72e: mov    rdi,rbx
    0x2d9a731: call   1e5bee0 <GameCore::District::Instance::EditCity()@plt>
    0x2d9a736: mov    rdi,rax
    0x2d9a739: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d9a73e: mov    rbp,rax
    0x2d9a741: mov    rdi,rbx
    0x2d9a744: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2d9a749: lea    rbx,[rsp+0x40]
    0x2d9a74e: mov    rdi,rbx
    0x2d9a751: mov    rsi,rax
    0x2d9a754: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d9a759: mov    rdi,r12
    0x2d9a75c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a761: mov    DWORD PTR [rsp],0xffffffff
    0x2d9a768: mov    ecx,0x1
    0x2d9a76d: mov    r9d,0xffffffff
    0x2d9a773: mov    rdi,rbp
    0x2d9a776: mov    ebp,DWORD PTR [rsp+0x4]
    0x2d9a77a: mov    esi,ebp
    0x2d9a77c: mov    rdx,rbx
    0x2d9a77f: mov    r8d,eax
    0x2d9a782: call   1e302b0 <GameCore::City::Districts::SetPillaged(GameCore::DistrictTypes, GameCore::PlotCoord, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2d9a787: jmp    2d9a4a4
    0x2d9a78c: mov    rbx,rax
    0x2d9a78f: lea    rdi,[rsp+0x60]
    0x2d9a794: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2d9a799: mov    rdi,rbx
    0x2d9a79c: call   1f76d40 <_Unwind_Resume@plt>
    0x2d9a7a1: jmp    2d9a7a3
    0x2d9a7a3: mov    rbx,rax
    0x2d9a7a6: lea    rdi,[rsp+0x98]
    0x2d9a7ae: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9a7b3: mov    rdi,rbx
    0x2d9a7b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d9a140);
}

// XP2 pending 0x2d9a7c0
bool CoastalRaid::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d9a7c0: push   rbp
    0x2d9a7c1: push   r15
    0x2d9a7c3: push   r14
    0x2d9a7c5: push   r13
    0x2d9a7c7: push   r12
    0x2d9a7c9: push   rbx
    0x2d9a7ca: sub    rsp,0xb8
    0x2d9a7d1: mov    r14,r9
    0x2d9a7d4: mov    ebx,r8d
    0x2d9a7d7: mov    r13,rdx
    0x2d9a7da: mov    r15,rsi
    0x2d9a7dd: mov    r12,rdi
    0x2d9a7e0: mov    rdi,r15
    0x2d9a7e3: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d9a7e8: test   al,al
    0x2d9a7ea: je     2d9a805
    0x2d9a7ec: mov    rdi,r15
    0x2d9a7ef: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d9a7f4: test   rax,rax
    0x2d9a7f7: je     2d9a805
    0x2d9a7f9: mov    rdi,r15
    0x2d9a7fc: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2d9a801: test   eax,eax
    0x2d9a803: je     2d9a81b
    0x2d9a805: xor    ebp,ebp
    0x2d9a807: mov    eax,ebp
    0x2d9a809: add    rsp,0xb8
    0x2d9a810: pop    rbx
    0x2d9a811: pop    r12
    0x2d9a813: pop    r13
    0x2d9a815: pop    r14
    0x2d9a817: pop    r15
    0x2d9a819: pop    rbp
    0x2d9a81a: ret
    0x2d9a81b: mov    rdi,r15
    0x2d9a81e: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2d9a823: mov    rdi,rax
    0x2d9a826: call   1ecf330 <GameCore::Unit::CombatModifiers::CanConductRaid() const@plt>
    0x2d9a82b: mov    ebp,eax
    0x2d9a82d: test   bpl,bpl
    0x2d9a830: je     2d9a807
    0x2d9a832: test   bl,bl
    0x2d9a834: jne    2d9a807
    0x2d9a836: mov    rdi,r15
    0x2d9a839: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2d9a83e: mov    rdi,rax
    0x2d9a841: call   1f42b10 <GameCore::Unit::CombatModifiers::GetAdvancedPillaging() const@plt>
    0x2d9a846: mov    ebx,eax
    0x2d9a848: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2d9a84d: mov    rdi,rax
    0x2d9a850: test   bl,bl
    0x2d9a852: je     2d9a85b
    0x2d9a854: call   1ef2ed0 <GameCore::Game::GlobalParameters::PILLAGE_ADVANCED_MOVEMENT_COST() const@plt>
    0x2d9a859: jmp    2d9a860
    0x2d9a85b: call   1e2f270 <GameCore::Game::GlobalParameters::PILLAGE_MOVEMENT_COST() const@plt>
    0x2d9a860: mov    DWORD PTR [rsp+0x8],eax
    0x2d9a864: lea    rbx,[rsp+0x30]
    0x2d9a869: mov    rdi,rbx
    0x2d9a86c: mov    rsi,r15
    0x2d9a86f: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2d9a874: mov    rdi,r15
    0x2d9a877: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2d9a87c: lea    rbp,[rsp+0x38]
    0x2d9a881: mov    rdi,rbp
    0x2d9a884: mov    esi,eax
    0x2d9a886: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d9a88b: mov    rdi,rbx
    0x2d9a88e: mov    rsi,rbp
    0x2d9a891: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2d9a896: test   al,al
    0x2d9a898: je     2d9a906
    0x2d9a89a: lea    rbx,[rsp+0x28]
    0x2d9a89f: mov    rdi,rbx
    0x2d9a8a2: mov    rsi,r15
    0x2d9a8a5: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2d9a8aa: lea    rbp,[rsp+0x18]
    0x2d9a8af: mov    rdi,rbp
    0x2d9a8b2: mov    esi,DWORD PTR [rsp+0x8]
    0x2d9a8b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d9a8bb: mov    rdi,rbx
    0x2d9a8be: mov    rsi,rbp
    0x2d9a8c1: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2d9a8c6: test   al,al
    0x2d9a8c8: je     2d9a906
    0x2d9a8ca: test   r14,r14
    0x2d9a8cd: je     2d9a805
    0x2d9a8d3: lea    rsi,[rip+0x1fae1e]        # 2f956f8 <typeinfo name for GameCore::Unit::Operations::ClearContamination+0x98>
    0x2d9a8da: lea    rbx,[rsp+0x38]
    0x2d9a8df: mov    rdi,rbx
    0x2d9a8e2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d9a8e7: mov    esi,0x87150719
    0x2d9a8ec: mov    rdi,r14
    0x2d9a8ef: mov    rdx,rbx
    0x2d9a8f2: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d9a8f7: lea    rdi,[rsp+0x38]
    0x2d9a8fc: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9a901: jmp    2d9a805
    0x2d9a906: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d9a90b: mov    QWORD PTR [rsp+0x8],rax
    0x2d9a910: mov    rdi,r15
    0x2d9a913: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d9a918: lea    rdi,[rsp+0x18]
    0x2d9a91d: mov    rsi,rax
    0x2d9a920: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d9a925: mov    rdi,r15
    0x2d9a928: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a92d: mov    ebp,eax
    0x2d9a92f: lea    rdi,[rsp+0x10]
    0x2d9a934: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d9a939: mov    rsi,QWORD PTR [r13+0x8]
    0x2d9a93d: test   rsi,rsi
    0x2d9a940: je     2d9a967
    0x2d9a942: mov    rax,QWORD PTR [r12]
    0x2d9a946: mov    rdi,r12
    0x2d9a949: call   QWORD PTR [rax+0x90]
    0x2d9a94f: lea    rsi,[rax+0xc]
    0x2d9a953: lea    rdi,[rsp+0x38]
    0x2d9a958: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d9a95d: mov    rax,QWORD PTR [rsp+0x38]
    0x2d9a962: mov    QWORD PTR [rsp+0x10],rax
    0x2d9a967: mov    rdi,r15
    0x2d9a96a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9a96f: mov    edi,eax
    0x2d9a971: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d9a976: mov    rbx,rax
    0x2d9a979: lea    rdi,[rsp+0x10]
    0x2d9a97e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d9a983: test   al,al
    0x2d9a985: je     2d9a9d7
    0x2d9a987: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d9a98c: mov    rax,QWORD PTR [rdi]
    0x2d9a98f: lea    rsi,[rsp+0x10]
    0x2d9a994: call   QWORD PTR [rax+0x78]
    0x2d9a997: mov    rbx,rax
    0x2d9a99a: mov    rdi,rbx
    0x2d9a99d: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d9a9a2: cmp    eax,ebp
    0x2d9a9a4: je     2d9a805
    0x2d9a9aa: mov    rdi,r15
    0x2d9a9ad: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d9a9b2: mov    rdi,rbx
    0x2d9a9b5: mov    rsi,rax
    0x2d9a9b8: call   1ee98b0 <GameCore::Map::Plot::Instance::IsAdjacent(GameCore::Map::Plot::Instance const*) const@plt>
    0x2d9a9bd: test   al,al
    0x2d9a9bf: je     2d9a805
    0x2d9a9c5: mov    rdi,r15
    0x2d9a9c8: mov    rsi,rbx
    0x2d9a9cb: call   1e65560 <GameCore::Unit::Operations::CoastalRaid::CanRaidPlot(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d9a9d0: mov    ebp,eax
    0x2d9a9d2: jmp    2d9a807
    0x2d9a9d7: test   r14,r14
    0x2d9a9da: mov    r13d,ebp
    0x2d9a9dd: je     2d9a805
    0x2d9a9e3: mov    QWORD PTR [rsp+0x20],rbx
    0x2d9a9e8: lea    rdi,[rsp+0x38]
    0x2d9a9ed: call   1e16700 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::Vector()@plt>
    0x2d9a9f2: xor    ebp,ebp
    0x2d9a9f4: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d9a9f9: mov    rdi,rbx
    0x2d9a9fc: lea    rsi,[rsp+0x18]
    0x2d9aa01: mov    edx,ebp
    0x2d9aa03: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d9aa08: mov    r12,rax
    0x2d9aa0b: test   r12,r12
    0x2d9aa0e: je     2d9aa9c
    0x2d9aa14: mov    rdi,r12
    0x2d9aa17: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d9aa1c: cmp    eax,0xffffffff
    0x2d9aa1f: je     2d9aa72
    0x2d9aa21: mov    rdi,r12
    0x2d9aa24: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d9aa29: cmp    eax,r13d
    0x2d9aa2c: je     2d9aa9c
    0x2d9aa2e: mov    rdi,r12
    0x2d9aa31: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d9aa36: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d9aa3b: mov    esi,eax
    0x2d9aa3d: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d9aa42: test   al,al
    0x2d9aa44: je     2d9aa9c
    0x2d9aa46: mov    rdi,r15
    0x2d9aa49: mov    rsi,r12
    0x2d9aa4c: call   1e65560 <GameCore::Unit::Operations::CoastalRaid::CanRaidPlot(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d9aa51: test   al,al
    0x2d9aa53: je     2d9aa9c
    0x2d9aa55: mov    rdi,r12
    0x2d9aa58: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d9aa5d: mov    DWORD PTR [rsp+0x4],eax
    0x2d9aa61: lea    rdi,[rsp+0x38]
    0x2d9aa66: lea    rsi,[rsp+0x4]
    0x2d9aa6b: call   1f82d00 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::push_back(unsigned int&&)@plt>
    0x2d9aa70: jmp    2d9aa9c
    0x2d9aa72: mov    rdi,r15
    0x2d9aa75: mov    rsi,r12
    0x2d9aa78: call   1e65560 <GameCore::Unit::Operations::CoastalRaid::CanRaidPlot(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d9aa7d: test   al,al
    0x2d9aa7f: je     2d9aa9c
    0x2d9aa81: mov    rdi,r12
    0x2d9aa84: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d9aa89: mov    DWORD PTR [rsp+0x4],eax
    0x2d9aa8d: lea    rdi,[rsp+0x38]
    0x2d9aa92: lea    rsi,[rsp+0x4]
    0x2d9aa97: call   1f82d00 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::push_back(unsigned int&&)@plt>
    0x2d9aa9c: add    ebp,0x1
    0x2d9aa9f: cmp    ebp,0x6
    0x2d9aaa2: jb     2d9a9f9
    0x2d9aaa8: lea    rdi,[rsp+0x38]
    0x2d9aaad: call   1f03120 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::size() const@plt>
    0x2d9aab2: test   eax,eax
    0x2d9aab4: je     2d9ab08
    0x2d9aab6: mov    rax,QWORD PTR [r14]
    0x2d9aab9: mov    r15,QWORD PTR [rax+0xf0]
    0x2d9aac0: lea    rbx,[rsp+0x38]
    0x2d9aac5: mov    rdi,rbx
    0x2d9aac8: call   1edcc20 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::front()@plt>
    0x2d9aacd: mov    rbp,rax
    0x2d9aad0: mov    rdi,rbx
    0x2d9aad3: call   1f03120 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::size() const@plt>
    0x2d9aad8: mov    esi,0x7341ab55
    0x2d9aadd: mov    rdi,r14
    0x2d9aae0: mov    rdx,rbp
    0x2d9aae3: mov    ecx,eax
    0x2d9aae5: call   r15
    0x2d9aae8: lea    rbx,[rsp+0x38]
    0x2d9aaed: mov    rdi,rbx
    0x2d9aaf0: call   1f03120 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::size() const@plt>
    0x2d9aaf5: test   eax,eax
    0x2d9aaf7: setne  bpl
    0x2d9aafb: mov    rdi,rbx
    0x2d9aafe: call   1f4f050 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::~Vector()@plt>
    0x2d9ab03: jmp    2d9a807
    0x2d9ab08: lea    rdi,[rsp+0x38]
    0x2d9ab0d: call   1f4f050 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::~Vector()@plt>
    0x2d9ab12: jmp    2d9a805
    0x2d9ab17: jmp    2d9ab32
    0x2d9ab19: mov    rbx,rax
    0x2d9ab1c: lea    rdi,[rsp+0x38]
    0x2d9ab21: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9ab26: mov    rdi,rbx
    0x2d9ab29: call   1f76d40 <_Unwind_Resume@plt>
    0x2d9ab2e: jmp    2d9ab32
    0x2d9ab30: jmp    2d9ab32
    0x2d9ab32: mov    rbx,rax
    0x2d9ab35: lea    rdi,[rsp+0x38]
    0x2d9ab3a: call   1f4f050 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u> >::~Vector()@plt>
    0x2d9ab3f: mov    rdi,rbx
    0x2d9ab42: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d9a7c0);
}

// XP2 pending 0x2d9b040
CoastalRaid::~CoastalRaid() {
    /* XP2 assembly
    0x2d9b040: push   rbx
    0x2d9b041: mov    rbx,rdi
    0x2d9b044: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9b049: mov    rdi,rbx
    0x2d9b04c: pop    rbx
    0x2d9b04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9b040);
}

} // namespace xp2::GameCore::Unit::Operations

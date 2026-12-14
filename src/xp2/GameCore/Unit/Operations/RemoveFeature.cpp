#include "xp2/GameCore/Unit/Operations/RemoveFeature.hpp"
#include "xp2/GameCore/Unit/Operations/Request.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da8ad0
void RemoveFeature::Register() {
    /* XP2 assembly
    0x2da8ad0: push   r14
    0x2da8ad2: push   rbx
    0x2da8ad3: push   rax
    0x2da8ad4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2da8ad9: mov    rbx,rax
    0x2da8adc: mov    rax,QWORD PTR [rbx]
    0x2da8adf: mov    r14,QWORD PTR [rax+0xb8]
    0x2da8ae6: call   1e6e870 <GameCore::Unit::Operations::RemoveFeature::Create()@plt>
    0x2da8aeb: mov    rdi,rbx
    0x2da8aee: mov    rsi,rax
    0x2da8af1: mov    rax,r14
    0x2da8af4: add    rsp,0x8
    0x2da8af8: pop    rbx
    0x2da8af9: pop    r14
    0x2da8afb: jmp    rax
    */
    xp2::unimplemented(0x2da8ad0);
}

// XP2 pending 0x2da8b00
GameCore::Unit::Operations::RemoveFeature * RemoveFeature::Create() {
    /* XP2 assembly
    0x2da8b00: push   rbx
    0x2da8b01: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da8b06: lea    rdx,[rip+0x1ee41f]        # 2f96f2c <typeinfo name for GameCore::Unit::Operations::ReligiousHeal+0x2c>
    0x2da8b0d: mov    edi,0x10
    0x2da8b12: mov    ecx,0x2c
    0x2da8b17: mov    r8d,0x33
    0x2da8b1d: xor    r9d,r9d
    0x2da8b20: mov    esi,eax
    0x2da8b22: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da8b27: mov    rbx,rax
    0x2da8b2a: mov    rdi,rbx
    0x2da8b2d: call   1f51900 <GameCore::Unit::Operations::RemoveFeature::RemoveFeature()@plt>
    0x2da8b32: mov    rax,rbx
    0x2da8b35: pop    rbx
    0x2da8b36: ret
    */
    xp2::unimplemented(0x2da8b00);
}

// XP2 pending 0x2da8b40
GameCore::UnitOperationTypes RemoveFeature::GetOperationType() {
    /* XP2 assembly
    0x2da8b40: push   r14
    0x2da8b42: push   rbx
    0x2da8b43: push   rax
    0x2da8b44: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2da8b49: mov    rbx,rax
    0x2da8b4c: mov    rax,QWORD PTR [rbx]
    0x2da8b4f: mov    r14,QWORD PTR [rax+0xa0]
    0x2da8b56: call   1e80030 <GameCore::Unit::Operations::RemoveFeature::GetOperationHash()@plt>
    0x2da8b5b: mov    rdi,rbx
    0x2da8b5e: mov    esi,eax
    0x2da8b60: mov    rax,r14
    0x2da8b63: add    rsp,0x8
    0x2da8b67: pop    rbx
    0x2da8b68: pop    r14
    0x2da8b6a: jmp    rax
    */
    xp2::unimplemented(0x2da8b40);
}

// XP2 pending 0x2da8b70
RemoveFeature::RemoveFeature() {
    /* XP2 assembly
    0x2da8b70: push   rbx
    0x2da8b71: mov    rbx,rdi
    0x2da8b74: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2da8b79: mov    rax,QWORD PTR [rip+0xd77f38]        # 3b20ab8 <vtable for GameCore::Unit::Operations::RemoveFeature+0x20758>
    0x2da8b80: add    rax,0x10
    0x2da8b84: mov    QWORD PTR [rbx],rax
    0x2da8b87: call   1e80030 <GameCore::Unit::Operations::RemoveFeature::GetOperationHash()@plt>
    0x2da8b8c: mov    DWORD PTR [rbx+0xc],eax
    0x2da8b8f: pop    rbx
    0x2da8b90: ret
    */
    xp2::unimplemented(0x2da8b70);
}

// XP2 pending 0x2da8c30
void RemoveFeature::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2da8c30: push   rbp
    0x2da8c31: push   r15
    0x2da8c33: push   r14
    0x2da8c35: push   r13
    0x2da8c37: push   r12
    0x2da8c39: push   rbx
    0x2da8c3a: sub    rsp,0xf8
    0x2da8c41: mov    QWORD PTR [rsp+0x18],rcx
    0x2da8c46: mov    r13,rsi
    0x2da8c49: mov    r12,rdi
    0x2da8c4c: mov    rdi,r13
    0x2da8c4f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da8c54: mov    edi,eax
    0x2da8c56: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2da8c5b: test   al,al
    0x2da8c5d: je     2da8c8e
    0x2da8c5f: lea    rdi,[rsp+0x70]
    0x2da8c64: mov    esi,0xb6b48d9c
    0x2da8c69: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2da8c6e: mov    rdi,r13
    0x2da8c71: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2da8c76: mov    ebp,eax
    0x2da8c78: mov    rdi,r13
    0x2da8c7b: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2da8c80: mov    rdi,QWORD PTR [rsp+0x70]
    0x2da8c85: mov    esi,ebp
    0x2da8c87: mov    edx,eax
    0x2da8c89: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2da8c8e: mov    rdi,r13
    0x2da8c91: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da8c96: mov    edi,eax
    0x2da8c98: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2da8c9d: mov    rbx,rax
    0x2da8ca0: mov    rdi,r13
    0x2da8ca3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2da8ca8: mov    rdi,rax
    0x2da8cab: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2da8cb0: mov    r14d,eax
    0x2da8cb3: cmp    r14d,0xffffffff
    0x2da8cb7: je     2da8fbf
    0x2da8cbd: mov    QWORD PTR [rsp+0x10],rbx
    0x2da8cc2: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2da8cc7: mov    rbp,rax
    0x2da8cca: mov    rdi,r13
    0x2da8ccd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8cd2: mov    rdi,rbp
    0x2da8cd5: mov    rsi,rax
    0x2da8cd8: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2da8cdd: mov    ebp,eax
    0x2da8cdf: mov    rax,QWORD PTR [r12]
    0x2da8ce3: mov    rdi,r12
    0x2da8ce6: call   QWORD PTR [rax+0x10]
    0x2da8ce9: lea    rdi,[rsp+0x68]
    0x2da8cee: mov    esi,0x3d4006f2
    0x2da8cf3: mov    edx,eax
    0x2da8cf5: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2da8cfa: lea    r15,[rsp+0x78]
    0x2da8cff: mov    rdi,r15
    0x2da8d02: mov    rsi,r13
    0x2da8d05: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8d0a: mov    rdi,QWORD PTR [rsp+0x68]
    0x2da8d0f: xor    edx,edx
    0x2da8d11: mov    rsi,r15
    0x2da8d14: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2da8d19: test   bpl,bpl
    0x2da8d1c: je     2da8d4f
    0x2da8d1e: lea    rdi,[rsp+0x60]
    0x2da8d23: mov    esi,0x981a9186
    0x2da8d28: mov    edx,0xb208f5a8
    0x2da8d2d: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2da8d32: lea    rbp,[rsp+0x78]
    0x2da8d37: mov    rdi,rbp
    0x2da8d3a: mov    rsi,r13
    0x2da8d3d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8d42: mov    rdi,QWORD PTR [rsp+0x60]
    0x2da8d47: mov    rsi,rbp
    0x2da8d4a: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2da8d4f: lea    rdi,[rsp+0x58]
    0x2da8d54: mov    esi,0x878cd252
    0x2da8d59: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2da8d5e: mov    rdi,r13
    0x2da8d61: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8d66: mov    rdi,QWORD PTR [rsp+0x58]
    0x2da8d6b: xor    edx,edx
    0x2da8d6d: mov    rsi,rax
    0x2da8d70: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2da8d75: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2da8d7a: mov    rdi,rax
    0x2da8d7d: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2da8d82: mov    r15,rax
    0x2da8d85: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2da8d8a: mov    rbx,rax
    0x2da8d8d: mov    rax,QWORD PTR [rbx]
    0x2da8d90: mov    rbp,QWORD PTR [rax+0x70]
    0x2da8d94: mov    rdi,r13
    0x2da8d97: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8d9c: mov    rdi,rbx
    0x2da8d9f: mov    rsi,rax
    0x2da8da2: call   rbp
    0x2da8da4: mov    edx,0xffffffff
    0x2da8da9: mov    ecx,0xffffffff
    0x2da8dae: mov    rdi,r15
    0x2da8db1: mov    rsi,rax
    0x2da8db4: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2da8db9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2da8dbe: mov    rdi,rax
    0x2da8dc1: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2da8dc6: lea    r15,[rax+0x648]
    0x2da8dcd: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2da8dd2: mov    rbp,rax
    0x2da8dd5: mov    rax,QWORD PTR [rbp+0x0]
    0x2da8dd9: mov    rbx,QWORD PTR [rax+0x70]
    0x2da8ddd: mov    rdi,r13
    0x2da8de0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8de5: mov    rdi,rbp
    0x2da8de8: mov    rsi,rax
    0x2da8deb: call   rbx
    0x2da8ded: mov    rdi,r15
    0x2da8df0: mov    rsi,rax
    0x2da8df3: mov    edx,r14d
    0x2da8df6: call   1ecdda0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)@plt>
    0x2da8dfb: mov    rdi,r13
    0x2da8dfe: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8e03: lea    rbx,[rsp+0x50]
    0x2da8e08: mov    rdi,rbx
    0x2da8e0b: mov    rsi,rax
    0x2da8e0e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2da8e13: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2da8e18: mov    rcx,QWORD PTR [rax]
    0x2da8e1b: mov    rdi,rax
    0x2da8e1e: mov    rsi,rbx
    0x2da8e21: call   QWORD PTR [rcx+0x78]
    0x2da8e24: mov    rdi,rax
    0x2da8e27: call   1fb8880 <GameCore::Map::Plot::Instance::HasFeatureBeenAdded() const@plt>
    0x2da8e2c: test   al,al
    0x2da8e2e: mov    rbp,QWORD PTR [rsp+0x10]
    0x2da8e33: mov    ebx,0x0
    0x2da8e38: jne    2da8e52
    0x2da8e3a: mov    rax,QWORD PTR [r12]
    0x2da8e3e: mov    rdi,r12
    0x2da8e41: mov    rsi,rbp
    0x2da8e44: mov    edx,r14d
    0x2da8e47: mov    rcx,r13
    0x2da8e4a: call   QWORD PTR [rax+0xc8]
    0x2da8e50: mov    ebx,eax
    0x2da8e52: mov    rdi,rbp
    0x2da8e55: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2da8e5a: mov    rdi,rax
    0x2da8e5d: call   1dff5a0 <GameCore::Player::Religion::GetFaithHarvestModifier() const@plt>
    0x2da8e62: test   ebx,ebx
    0x2da8e64: jle    2da8f89
    0x2da8e6a: test   eax,eax
    0x2da8e6c: jle    2da8f89
    0x2da8e72: mov    rdi,rbp
    0x2da8e75: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2da8e7a: mov    rdi,rax
    0x2da8e7d: call   1dff5a0 <GameCore::Player::Religion::GetFaithHarvestModifier() const@plt>
    0x2da8e82: mov    r12,rbp
    0x2da8e85: lea    r15,[rsp+0x48]
    0x2da8e8a: mov    rdi,r15
    0x2da8e8d: mov    esi,eax
    0x2da8e8f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2da8e94: lea    r14,[rsp+0x40]
    0x2da8e99: mov    rdi,r14
    0x2da8e9c: mov    esi,ebx
    0x2da8e9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2da8ea3: lea    rbp,[rsp+0x20]
    0x2da8ea8: mov    esi,0x64
    0x2da8ead: mov    rdi,rbp
    0x2da8eb0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2da8eb5: lea    rbx,[rsp+0x78]
    0x2da8eba: mov    rdi,rbx
    0x2da8ebd: mov    rsi,r15
    0x2da8ec0: mov    rdx,rbp
    0x2da8ec3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2da8ec8: lea    r15,[rsp+0x8]
    0x2da8ecd: mov    rdi,r15
    0x2da8ed0: mov    rsi,r14
    0x2da8ed3: mov    rdx,rbx
    0x2da8ed6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2da8edb: mov    rdi,r12
    0x2da8ede: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2da8ee3: mov    rbx,rax
    0x2da8ee6: lea    rbp,[rsp+0x38]
    0x2da8eeb: mov    rdi,rbp
    0x2da8eee: mov    rsi,r15
    0x2da8ef1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2da8ef6: mov    rdi,rbx
    0x2da8ef9: mov    rsi,rbp
    0x2da8efc: call   1fb90a0 <GameCore::Player::Religion::ChangeFaithBalance(FixedPointT<8u>)@plt>
    0x2da8f01: mov    rdi,r13
    0x2da8f04: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da8f09: mov    edi,eax
    0x2da8f0b: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2da8f10: test   al,al
    0x2da8f12: je     2da8f84
    0x2da8f14: lea    rsi,[rip+0x1e9986]        # 2f928a1 <typeinfo name for GameCore::Unit::Commands::HeroForceLevyMilitary+0xc1>
    0x2da8f1b: lea    rbx,[rsp+0x78]
    0x2da8f20: mov    rdi,rbx
    0x2da8f23: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2da8f28: lea    rdi,[rsp+0x8]
    0x2da8f2d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2da8f32: mov    rdi,rbx
    0x2da8f35: mov    esi,eax
    0x2da8f37: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2da8f3c: mov    rax,QWORD PTR [rip+0xd66b35]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2da8f43: mov    edx,DWORD PTR [rax]
    0x2da8f45: lea    rdi,[rsp+0x30]
    0x2da8f4a: mov    esi,0x45b517d6
    0x2da8f4f: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2da8f54: lea    rdi,[rsp+0x20]
    0x2da8f59: mov    rsi,r13
    0x2da8f5c: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8f61: mov    rdi,QWORD PTR [rsp+0x30]
    0x2da8f66: lea    rsi,[rsp+0x20]
    0x2da8f6b: lea    rdx,[rsp+0x50]
    0x2da8f70: lea    rcx,[rsp+0x78]
    0x2da8f75: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2da8f7a: lea    rdi,[rsp+0x78]
    0x2da8f7f: call   1e2f960 <Localization::String::~String()@plt>
    0x2da8f84: mov    rbp,QWORD PTR [rsp+0x10]
    0x2da8f89: mov    esi,0xffffffff
    0x2da8f8e: mov    rdi,r13
    0x2da8f91: call   1f2c0f0 <GameCore::Unit::Instance::ChangeBuildCharges(int)@plt>
    0x2da8f96: mov    rdi,r13
    0x2da8f99: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2da8f9e: test   eax,eax
    0x2da8fa0: jg     2da8fae
    0x2da8fa2: mov    rdi,r13
    0x2da8fa5: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2da8faa: test   al,al
    0x2da8fac: je     2da8fd1
    0x2da8fae: mov    rdi,r13
    0x2da8fb1: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2da8fb6: mov    rax,QWORD PTR [rsp+0x18]
    0x2da8fbb: mov    BYTE PTR [rax+0x1],0x1
    0x2da8fbf: add    rsp,0xf8
    0x2da8fc6: pop    rbx
    0x2da8fc7: pop    r12
    0x2da8fc9: pop    r13
    0x2da8fcb: pop    r14
    0x2da8fcd: pop    r15
    0x2da8fcf: pop    rbp
    0x2da8fd0: ret
    0x2da8fd1: lea    rdi,[rsp+0x28]
    0x2da8fd6: mov    esi,0xc1300ee7
    0x2da8fdb: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2da8fe0: lea    rbx,[rsp+0x78]
    0x2da8fe5: mov    rdi,rbx
    0x2da8fe8: mov    rsi,r13
    0x2da8feb: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8ff0: mov    rdi,QWORD PTR [rsp+0x28]
    0x2da8ff5: xor    edx,edx
    0x2da8ff7: mov    rsi,rbx
    0x2da8ffa: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2da8fff: mov    rdi,rbp
    0x2da9002: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2da9007: mov    rdi,rax
    0x2da900a: mov    rsi,r13
    0x2da900d: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2da9012: jmp    2da8fb6
    0x2da9014: jmp    2da9016
    0x2da9016: mov    rbx,rax
    0x2da9019: lea    rdi,[rsp+0x78]
    0x2da901e: call   1e2f960 <Localization::String::~String()@plt>
    0x2da9023: mov    rdi,rbx
    0x2da9026: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da8c30);
}

// XP2 pending 0x2da9030
GameCore::Unit::Operations::Request RemoveFeature::MakeRequest() {
    /* XP2 assembly
    0x2da9030: push   rbx
    0x2da9031: mov    rbx,rdi
    0x2da9034: call   1e63830 <GameCore::Unit::Operations::RemoveFeature::GetOperationType()@plt>
    0x2da9039: mov    rdi,rbx
    0x2da903c: mov    esi,eax
    0x2da903e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2da9043: mov    rax,rbx
    0x2da9046: pop    rbx
    0x2da9047: ret
    */
    xp2::unimplemented(0x2da9030);
}

// XP2 pending 0x2da9730
RemoveFeature::~RemoveFeature() {
    /* XP2 assembly
    0x2da9730: push   rbx
    0x2da9731: mov    rbx,rdi
    0x2da9734: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da9739: mov    rdi,rbx
    0x2da973c: pop    rbx
    0x2da973d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da9730);
}

} // namespace xp2::GameCore::Unit::Operations

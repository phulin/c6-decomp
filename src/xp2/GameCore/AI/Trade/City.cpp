#include "xp2/GameCore/AI/Trade/City.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::AI::Trade {

// XP2 pending 0x1ff1df0
GameCore::AI::Trade::City & City::operator=(const GameCore::AI::Trade::City &) {
    /* XP2 assembly
    0x1ff1df0: push   r14
    0x1ff1df2: push   rbx
    0x1ff1df3: push   rax
    0x1ff1df4: mov    rbx,rsi
    0x1ff1df7: mov    r14,rdi
    0x1ff1dfa: movups xmm0,XMMWORD PTR [rbx]
    0x1ff1dfd: movups XMMWORD PTR [r14],xmm0
    0x1ff1e01: lea    rdi,[r14+0x10]
    0x1ff1e05: lea    rsi,[rbx+0x10]
    0x1ff1e09: call   1e900b0 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ff1e0e: lea    rdi,[r14+0x28]
    0x1ff1e12: add    rbx,0x28
    0x1ff1e16: mov    rsi,rbx
    0x1ff1e19: call   1eab500 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ff1e1e: mov    rax,r14
    0x1ff1e21: add    rsp,0x8
    0x1ff1e25: pop    rbx
    0x1ff1e26: pop    r14
    0x1ff1e28: ret
    */
    xp2::unimplemented(0x1ff1df0);
}

// XP2 pending 0x20f3740
xp2::Type<"GameCore::AI::Trade::City::const_iterator"> City::begin() const {
    /* XP2 assembly
    0x20f3740: add    rdi,0x10
    0x20f3744: jmp    1ef9620 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x20f3740);
}

// XP2 pending 0x20f3750
xp2::Type<"GameCore::AI::Trade::City::const_iterator"> City::end() const {
    /* XP2 assembly
    0x20f3750: add    rdi,0x10
    0x20f3754: jmp    1eab510 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x20f3750);
}

// XP2 pending 0x21b48e0
xp2::Type<"AutoVariableString"> City::toString() const {
    /* XP2 assembly
    0x21b48e0: push   r15
    0x21b48e2: push   r14
    0x21b48e4: push   rbx
    0x21b48e5: sub    rsp,0x20
    0x21b48e9: mov    rbx,rsi
    0x21b48ec: mov    r14,rdi
    0x21b48ef: mov    r15,rsp
    0x21b48f2: mov    rdi,r15
    0x21b48f5: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21b48fa: mov    esi,0x100
    0x21b48ff: mov    rdi,r15
    0x21b4902: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21b4907: mov    edx,DWORD PTR [rbx+0x8]
    0x21b490a: lea    rsi,[rip+0xc7d71b]        # 2e3202c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*)>+0x3c>
    0x21b4911: mov    rdi,rsp
    0x21b4914: xor    eax,eax
    0x21b4916: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21b491b: lea    rsi,[rip+0xc48430]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21b4922: mov    rdi,r14
    0x21b4925: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b492a: mov    rdi,rsp
    0x21b492d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b4932: mov    rax,r14
    0x21b4935: add    rsp,0x20
    0x21b4939: pop    rbx
    0x21b493a: pop    r14
    0x21b493c: pop    r15
    0x21b493e: ret
    0x21b493f: mov    rbx,rax
    0x21b4942: mov    rdi,rsp
    0x21b4945: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b494a: mov    rdi,rbx
    0x21b494d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b48e0);
}

// XP2 pending 0x21b49d0
City::City() {
    /* XP2 assembly
    0x21b49d0: push   r14
    0x21b49d2: push   rbx
    0x21b49d3: push   rax
    0x21b49d4: mov    rbx,rdi
    0x21b49d7: lea    r14,[rbx+0x10]
    0x21b49db: xorps  xmm0,xmm0
    0x21b49de: movups XMMWORD PTR [rbx],xmm0
    0x21b49e1: mov    rdi,r14
    0x21b49e4: call   1f33240 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b49e9: add    rbx,0x28
    0x21b49ed: mov    rdi,rbx
    0x21b49f0: call   1e0b7e0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b49f5: add    rsp,0x8
    0x21b49f9: pop    rbx
    0x21b49fa: pop    r14
    0x21b49fc: ret
    0x21b49fd: mov    rbx,rax
    0x21b4a00: mov    rdi,r14
    0x21b4a03: call   1e78790 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b4a08: mov    rdi,rbx
    0x21b4a0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b49d0);
}

// XP2 pending 0x21b4a10
City::~City() {
    /* XP2 assembly
    0x21b4a10: push   rbx
    0x21b4a11: mov    rbx,rdi
    0x21b4a14: lea    rdi,[rbx+0x28]
    0x21b4a18: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b4a1d: add    rbx,0x10
    0x21b4a21: mov    rdi,rbx
    0x21b4a24: pop    rbx
    0x21b4a25: jmp    1e78790 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x21b4a10);
}

// XP2 pending 0x21b4a30
void City::Initialize(GameCore::City::Instance * city) {
    /* XP2 assembly
    0x21b4a30: mov    QWORD PTR [rdi],rsi
    0x21b4a33: ret
    */
    xp2::unimplemented(0x21b4a30);
}

// XP2 pending 0x21b4a40
void City::Update() {
    /* XP2 assembly
    0x21b4a40: push   rbp
    0x21b4a41: push   r15
    0x21b4a43: push   r14
    0x21b4a45: push   r13
    0x21b4a47: push   r12
    0x21b4a49: push   rbx
    0x21b4a4a: sub    rsp,0x248
    0x21b4a51: mov    rbp,rdi
    0x21b4a54: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b4a58: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4a5d: mov    edi,eax
    0x21b4a5f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21b4a64: mov    r14,rax
    0x21b4a67: mov    rdi,r14
    0x21b4a6a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b4a6f: mov    rdi,rax
    0x21b4a72: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21b4a77: mov    rdi,rax
    0x21b4a7a: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21b4a7f: mov    rbx,rax
    0x21b4a82: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b4a86: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b4a8b: mov    QWORD PTR [rsp+0x38],rax
    0x21b4a90: mov    rdi,r14
    0x21b4a93: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x21b4a98: mov    QWORD PTR [rsp+0x48],rax
    0x21b4a9d: lea    rdi,[rbp+0x10]
    0x21b4aa1: mov    QWORD PTR [rsp+0x8],rdi
    0x21b4aa6: call   1f7c150 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b4aab: mov    DWORD PTR [rsp+0x2c],eax
    0x21b4aaf: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x21b4ab4: mov    QWORD PTR [rsp+0x40],rax
    0x21b4ab9: mov    rdi,rbx
    0x21b4abc: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b4ac1: mov    r15,rax
    0x21b4ac4: mov    rdi,rbx
    0x21b4ac7: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b4acc: mov    QWORD PTR [rsp+0x50],rax
    0x21b4ad1: cmp    r15,rax
    0x21b4ad4: je     21b4e26
    0x21b4ada: mov    QWORD PTR [rsp+0x30],r14
    0x21b4adf: mov    QWORD PTR [rsp+0x10],rbp
    0x21b4ae4: lea    rax,[rbp+0x28]
    0x21b4ae8: mov    QWORD PTR [rsp+0x20],rax
    0x21b4aed: xor    eax,eax
    0x21b4aef: mov    QWORD PTR [rsp+0x18],rax
    0x21b4af4: lea    rbp,[rsp+0x168]
    0x21b4afc: lea    r14,[rsp+0x78]
    0x21b4b01: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4b06: jmp    21b4d50
    0x21b4b0b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b4b10: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4b15: mov    rdi,rbx
    0x21b4b18: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4b1d: cmp    r13,rax
    0x21b4b20: je     21b4bd3
    0x21b4b26: mov    rdi,r15
    0x21b4b29: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21b4b2e: mov    ebx,eax
    0x21b4b30: mov    rbp,QWORD PTR [rsp+0x10]
    0x21b4b35: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b4b39: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4b3e: cmp    ebx,eax
    0x21b4b40: jne    21b4dfb
    0x21b4b46: lea    rbx,[rsp+0x68]
    0x21b4b4b: mov    rdi,rbx
    0x21b4b4e: mov    rsi,r15
    0x21b4b51: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4b56: mov    rsi,QWORD PTR [rbp+0x0]
    0x21b4b5a: mov    rdi,r14
    0x21b4b5d: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b4b62: mov    rdi,rbx
    0x21b4b65: mov    rsi,r14
    0x21b4b68: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x21b4b6d: test   al,al
    0x21b4b6f: je     21b4dfb
    0x21b4b75: cmp    BYTE PTR [r13+0x8],0x0
    0x21b4b7a: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4b7f: jne    21b4e00
    0x21b4b85: mov    rbx,QWORD PTR [rsp+0x10]
    0x21b4b8a: mov    rsi,QWORD PTR [rbx]
    0x21b4b8d: lea    r12,[rsp+0x60]
    0x21b4b92: mov    rdi,r12
    0x21b4b95: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b4b9a: lea    rbp,[rsp+0x58]
    0x21b4b9f: mov    rdi,rbp
    0x21b4ba2: mov    rsi,r15
    0x21b4ba5: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4baa: mov    rdi,QWORD PTR [rsp+0x40]
    0x21b4baf: mov    rsi,r12
    0x21b4bb2: mov    rdx,rbp
    0x21b4bb5: call   1efb2e0 <GameCore::Trade::Manager::BestPathConnectingValue(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x21b4bba: cmp    eax,0x5
    0x21b4bbd: jl     21b4d05
    0x21b4bc3: mov    BYTE PTR [r13+0x8],0x1
    0x21b4bc8: add    r13,0xc
    0x21b4bcc: xor    esi,esi
    0x21b4bce: jmp    21b4d23
    0x21b4bd3: mov    rdi,r14
    0x21b4bd6: mov    rsi,r15
    0x21b4bd9: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4bde: mov    rdi,r14
    0x21b4be1: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x21b4be6: mov    r12,rax
    0x21b4be9: mov    rax,QWORD PTR [rsp+0x10]
    0x21b4bee: cmp    r12,QWORD PTR [rax]
    0x21b4bf1: je     21b4e00
    0x21b4bf7: test   r12,r12
    0x21b4bfa: je     21b4c9d
    0x21b4c00: mov    rdi,r12
    0x21b4c03: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b4c08: mov    rdi,QWORD PTR [rsp+0x48]
    0x21b4c0d: mov    rsi,rax
    0x21b4c10: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x21b4c15: test   al,al
    0x21b4c17: je     21b4e00
    0x21b4c1d: cmp    DWORD PTR [rsp+0x2c],0x0
    0x21b4c22: je     21b4c3a
    0x21b4c24: mov    rcx,QWORD PTR [rsp+0x18]
    0x21b4c29: lea    eax,[rcx+0x1]
    0x21b4c2c: cmp    ecx,0x1
    0x21b4c2f: mov    QWORD PTR [rsp+0x18],rax
    0x21b4c34: jg     21b4e00
    0x21b4c3a: mov    rdi,QWORD PTR [rsp+0x30]
    0x21b4c3f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b4c44: mov    ebx,eax
    0x21b4c46: mov    rdi,r12
    0x21b4c49: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b4c4e: mov    ecx,0x1
    0x21b4c53: xor    r8d,r8d
    0x21b4c56: mov    edi,ebx
    0x21b4c58: mov    rsi,QWORD PTR [rsp+0x38]
    0x21b4c5d: mov    rdx,rax
    0x21b4c60: call   1e9a460 <GameCore::Trade::Movement::TestPath(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, unsigned int, GameCore::Pathfinder::ResultNodeArray*)@plt>
    0x21b4c65: test   al,al
    0x21b4c67: je     21b4d30
    0x21b4c6d: lea    rbx,[rsp+0x70]
    0x21b4c72: mov    rdi,rbx
    0x21b4c75: mov    rsi,r15
    0x21b4c78: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4c7d: mov    rdi,r14
    0x21b4c80: mov    rsi,rbx
    0x21b4c83: call   1fb2c80 <GameCore::AI::Trade::CityTradeConnection::CityTradeConnection(GameCore::Player::CityID const&)@plt>
    0x21b4c88: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4c8d: mov    rdi,rbx
    0x21b4c90: mov    rsi,r14
    0x21b4c93: call   1ebea30 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Trade::CityTradeConnection&&)@plt>
    0x21b4c98: jmp    21b4e00
    0x21b4c9d: mov    rdi,rbx
    0x21b4ca0: call   1f9ac80 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b4ca5: mov    r12,rax
    0x21b4ca8: mov    rdi,rbx
    0x21b4cab: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4cb0: mov    r13,rbx
    0x21b4cb3: mov    rbx,rax
    0x21b4cb6: lea    rbp,[rsp+0x88]
    0x21b4cbe: mov    rdi,rbp
    0x21b4cc1: mov    rsi,r15
    0x21b4cc4: call   1e64c30 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge const&)@plt>
    0x21b4cc9: mov    rdi,r12
    0x21b4ccc: mov    rsi,rbx
    0x21b4ccf: mov    rdx,rbp
    0x21b4cd2: call   21b4e90 <GameCore::AI::Trade::CityTradeConnection* std::__1::remove_if<GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::City::Update()::$_2>(GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::City::Update()::$_2)>
    0x21b4cd7: mov    rbx,rax
    0x21b4cda: mov    rdi,r13
    0x21b4cdd: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4ce2: mov    rdi,r13
    0x21b4ce5: mov    rsi,rbx
    0x21b4ce8: mov    rdx,rax
    0x21b4ceb: call   1e4c070 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::CityTradeConnection*)@plt>
    0x21b4cf0: lea    rdi,[rsp+0x88]
    0x21b4cf8: call   21b4f20 <GameCore::AI::Trade::City::Update()::$_2::~$_2()>
    0x21b4cfd: mov    rbx,r13
    0x21b4d00: jmp    21b4e00
    0x21b4d05: mov    rdi,QWORD PTR [rbx]
    0x21b4d08: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21b4d0d: mov    ebx,eax
    0x21b4d0f: mov    rdi,r15
    0x21b4d12: call   1f887e0 <GameCore::AI::CityKnowledge::GetPopulation() const@plt>
    0x21b4d17: cmp    ebx,eax
    0x21b4d19: cmovl  ebx,eax
    0x21b4d1c: imul   esi,ebx,0x64
    0x21b4d1f: add    r13,0xc
    0x21b4d23: mov    rdi,r13
    0x21b4d26: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21b4d2b: jmp    21b4dfb
    0x21b4d30: mov    rdi,r14
    0x21b4d33: mov    rsi,r15
    0x21b4d36: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4d3b: mov    rdi,QWORD PTR [rsp+0x20]
    0x21b4d40: mov    rsi,r14
    0x21b4d43: call   1f6e3c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Player::CityID&&)@plt>
    0x21b4d48: jmp    21b4dfb
    0x21b4d4d: nop    DWORD PTR [rax]
    0x21b4d50: mov    rdi,rbx
    0x21b4d53: call   1f9ac80 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b4d58: mov    r13,rax
    0x21b4d5b: mov    rdi,rbx
    0x21b4d5e: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4d63: mov    rbx,rax
    0x21b4d66: mov    rdi,rbp
    0x21b4d69: mov    rsi,r15
    0x21b4d6c: call   1e64c30 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge const&)@plt>
    0x21b4d71: cmp    r13,rbx
    0x21b4d74: je     21b4d98
    0x21b4d76: cs nop WORD PTR [rax+rax*1+0x0]
    0x21b4d80: mov    rdi,rbp
    0x21b4d83: mov    rsi,r13
    0x21b4d86: call   21b5ec0 <GameCore::AI::Trade::City::Update()::$_1::operator()(GameCore::AI::Trade::CityTradeConnection const&) const>
    0x21b4d8b: test   al,al
    0x21b4d8d: jne    21b4d98
    0x21b4d8f: add    r13,0x10
    0x21b4d93: cmp    rbx,r13
    0x21b4d96: jne    21b4d80
    0x21b4d98: mov    rdi,rbp
    0x21b4d9b: call   21b4e80 <GameCore::AI::Trade::City::Update()::$_1::~$_1()>
    0x21b4da0: mov    rbx,QWORD PTR [rsp+0x20]
    0x21b4da5: mov    rdi,rbx
    0x21b4da8: call   1fb06f0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b4dad: mov    r12,rax
    0x21b4db0: mov    rdi,rbx
    0x21b4db3: call   1ed0840 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4db8: mov    rbx,rax
    0x21b4dbb: mov    rdi,r14
    0x21b4dbe: mov    rsi,r15
    0x21b4dc1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4dc6: cmp    r12,rbx
    0x21b4dc9: je     21b4de8
    0x21b4dcb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b4dd0: mov    rdi,r12
    0x21b4dd3: mov    rsi,r14
    0x21b4dd6: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21b4ddb: test   al,al
    0x21b4ddd: jne    21b4de8
    0x21b4ddf: add    r12,0x8
    0x21b4de3: cmp    rbx,r12
    0x21b4de6: jne    21b4dd0
    0x21b4de8: mov    rdi,QWORD PTR [rsp+0x20]
    0x21b4ded: call   1ed0840 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4df2: cmp    r12,rax
    0x21b4df5: je     21b4b10
    0x21b4dfb: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4e00: add    r15,0xe0
    0x21b4e07: cmp    r15,QWORD PTR [rsp+0x50]
    0x21b4e0c: lea    rbp,[rsp+0x168]
    0x21b4e14: jne    21b4d50
    0x21b4e1a: cmp    DWORD PTR [rsp+0x18],0x0
    0x21b4e1f: mov    rbp,QWORD PTR [rsp+0x10]
    0x21b4e24: jne    21b4e32
    0x21b4e26: add    rbp,0x28
    0x21b4e2a: mov    rdi,rbp
    0x21b4e2d: call   1fb4560 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b4e32: add    rsp,0x248
    0x21b4e39: pop    rbx
    0x21b4e3a: pop    r12
    0x21b4e3c: pop    r13
    0x21b4e3e: pop    r14
    0x21b4e40: pop    r15
    0x21b4e42: pop    rbp
    0x21b4e43: ret
    0x21b4e44: mov    rbx,rax
    0x21b4e47: lea    rdi,[rsp+0x88]
    0x21b4e4f: call   21b4f20 <GameCore::AI::Trade::City::Update()::$_2::~$_2()>
    0x21b4e54: mov    rdi,rbx
    0x21b4e57: call   1f76d40 <_Unwind_Resume@plt>
    0x21b4e5c: mov    rbx,rax
    0x21b4e5f: lea    rdi,[rsp+0x168]
    0x21b4e67: call   21b4e80 <GameCore::AI::Trade::City::Update()::$_1::~$_1()>
    0x21b4e6c: mov    rdi,rbx
    0x21b4e6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b4a40);
}

// XP2 pending 0x21b4f30
bool City::HasAvailableTradeRoute() const {
    /* XP2 assembly
    0x21b4f30: push   r15
    0x21b4f32: push   r14
    0x21b4f34: push   rbx
    0x21b4f35: mov    rbx,rdi
    0x21b4f38: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x21b4f3d: mov    r14,rax
    0x21b4f40: mov    rdi,QWORD PTR [rbx]
    0x21b4f43: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4f48: mov    edi,eax
    0x21b4f4a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21b4f4f: mov    r15,rax
    0x21b4f52: add    rbx,0x10
    0x21b4f56: mov    rdi,rbx
    0x21b4f59: call   1f7c150 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b4f5e: cmp    eax,0x2
    0x21b4f61: jb     21b4f8e
    0x21b4f63: mov    rdi,r15
    0x21b4f66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b4f6b: mov    rdi,r14
    0x21b4f6e: mov    esi,eax
    0x21b4f70: call   1e665a0 <GameCore::Trade::Manager::CountOutgoingRoutes(GameCore::PlayerTypes) const@plt>
    0x21b4f75: mov    ebx,eax
    0x21b4f77: mov    rdi,r15
    0x21b4f7a: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21b4f7f: mov    rdi,rax
    0x21b4f82: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x21b4f87: cmp    ebx,eax
    0x21b4f89: setl   al
    0x21b4f8c: jmp    21b4f90
    0x21b4f8e: xor    eax,eax
    0x21b4f90: pop    rbx
    0x21b4f91: pop    r14
    0x21b4f93: pop    r15
    0x21b4f95: ret
    */
    xp2::unimplemented(0x21b4f30);
}

// XP2 pending 0x21b4fa0
bool City::HasTradePathTo(const GameCore::Player::CityID & city) const {
    /* XP2 assembly
    0x21b4fa0: push   r15
    0x21b4fa2: push   r14
    0x21b4fa4: push   r12
    0x21b4fa6: push   rbx
    0x21b4fa7: push   rax
    0x21b4fa8: mov    r12,rsi
    0x21b4fab: mov    r14,rdi
    0x21b4fae: add    r14,0x10
    0x21b4fb2: mov    rdi,r14
    0x21b4fb5: call   1ef9620 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b4fba: mov    rbx,rax
    0x21b4fbd: mov    rdi,r14
    0x21b4fc0: call   1eab510 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b4fc5: mov    r15,rax
    0x21b4fc8: mov    rdi,rsp
    0x21b4fcb: mov    rsi,r12
    0x21b4fce: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21b4fd3: cmp    rbx,r15
    0x21b4fd6: je     21b4ff8
    0x21b4fd8: mov    r12,rsp
    0x21b4fdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b4fe0: mov    rdi,r12
    0x21b4fe3: mov    rsi,rbx
    0x21b4fe6: call   21b5f20 <GameCore::AI::Trade::City::HasTradePathTo(GameCore::Player::CityID const&) const::$_3::operator()(GameCore::AI::Trade::CityTradeConnection const&) const>
    0x21b4feb: test   al,al
    0x21b4fed: jne    21b4ff8
    0x21b4fef: add    rbx,0x10
    0x21b4ff3: cmp    r15,rbx
    0x21b4ff6: jne    21b4fe0
    0x21b4ff8: mov    rdi,r14
    0x21b4ffb: call   1eab510 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b5000: cmp    rbx,rax
    0x21b5003: setne  al
    0x21b5006: add    rsp,0x8
    0x21b500a: pop    rbx
    0x21b500b: pop    r12
    0x21b500d: pop    r14
    0x21b500f: pop    r15
    0x21b5011: ret
    */
    xp2::unimplemented(0x21b4fa0);
}

// XP2 pending 0x21b5020
void City::StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination) {
    /* XP2 assembly
    0x21b5020: push   r15
    0x21b5022: push   r14
    0x21b5024: push   rbx
    0x21b5025: sub    rsp,0x10
    0x21b5029: mov    r14,rsi
    0x21b502c: mov    rbx,rdi
    0x21b502f: mov    rsi,QWORD PTR [rbx]
    0x21b5032: lea    r15,[rsp+0x8]
    0x21b5037: mov    rdi,r15
    0x21b503a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b503f: mov    rdi,r14
    0x21b5042: mov    rsi,r15
    0x21b5045: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21b504a: test   al,al
    0x21b504c: je     21b5052
    0x21b504e: add    DWORD PTR [rbx+0x8],0x1
    0x21b5052: add    rsp,0x10
    0x21b5056: pop    rbx
    0x21b5057: pop    r14
    0x21b5059: pop    r15
    0x21b505b: ret
    */
    xp2::unimplemented(0x21b5020);
}

// XP2 pending 0x21b5060
void City::EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID) {
    /* XP2 assembly
    0x21b5060: push   r15
    0x21b5062: push   r14
    0x21b5064: push   rbx
    0x21b5065: sub    rsp,0x10
    0x21b5069: mov    r14,rcx
    0x21b506c: mov    rbx,rdi
    0x21b506f: mov    rsi,QWORD PTR [rbx]
    0x21b5072: test   rsi,rsi
    0x21b5075: je     21b5097
    0x21b5077: lea    r15,[rsp+0x8]
    0x21b507c: mov    rdi,r15
    0x21b507f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b5084: mov    rdi,r15
    0x21b5087: mov    rsi,r14
    0x21b508a: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21b508f: test   al,al
    0x21b5091: je     21b5097
    0x21b5093: add    DWORD PTR [rbx+0x8],0xffffffff
    0x21b5097: add    rsp,0x10
    0x21b509b: pop    rbx
    0x21b509c: pop    r14
    0x21b509e: pop    r15
    0x21b50a0: ret
    */
    xp2::unimplemented(0x21b5060);
}

} // namespace xp2::GameCore::AI::Trade

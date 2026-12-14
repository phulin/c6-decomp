#include "xp2/GameCore/Emergency/Manager.hpp"

namespace xp2::GameCore::Emergency {

// XP2 pending 0x292a450
GameCore::Emergency::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x292a450: push   rbp
    0x292a451: push   r14
    0x292a453: push   rbx
    0x292a454: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x292a459: mov    ebp,eax
    0x292a45b: lea    rdx,[rip+0x609ece]        # 2f34330 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x70>
    0x292a462: mov    edi,0xb0
    0x292a467: mov    ecx,0xdc
    0x292a46c: mov    r8d,0x33
    0x292a472: xor    r9d,r9d
    0x292a475: mov    esi,ebp
    0x292a477: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x292a47c: mov    rbx,rax
    0x292a47f: mov    rdi,rbx
    0x292a482: call   1f018c0 <GameCore::Emergency::Manager::Manager()@plt>
    0x292a487: mov    rax,rbx
    0x292a48a: pop    rbx
    0x292a48b: pop    r14
    0x292a48d: pop    rbp
    0x292a48e: ret
    0x292a48f: mov    r14,rax
    0x292a492: lea    rdx,[rip+0x609e97]        # 2f34330 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x70>
    0x292a499: mov    ecx,0xdc
    0x292a49e: mov    r8d,0x33
    0x292a4a4: xor    r9d,r9d
    0x292a4a7: mov    rdi,rbx
    0x292a4aa: mov    esi,ebp
    0x292a4ac: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x292a4b1: mov    rdi,r14
    0x292a4b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x292a450);
}

// XP2 pending 0x292a620
// XP2 pending 0x292a680
Manager::~Manager() {
    /* XP2 assembly
    0x292a620: push   rbx
    0x292a621: mov    rbx,rdi
    0x292a624: mov    rax,QWORD PTR [rip+0x11e9d8d]        # 3b143b8 <vtable for GameCore::Emergency::Manager+0x4eca8>
    0x292a62b: add    rax,0x10
    0x292a62f: mov    QWORD PTR [rbx],rax
    0x292a632: lea    rdi,[rbx+0x98]
    0x292a639: call   1fae550 <eastl::ListBase<GameCore::Emergency::EmergencySignal, eastl::allocator>::~ListBase()@plt>
    0x292a63e: mov    rdi,rbx
    0x292a641: sub    rdi,0xffffffffffffff80
    0x292a645: call   1e030c0 <eastl::ListBase<GameCore::Emergency::Instance, eastl::allocator>::~ListBase()@plt>
    0x292a64a: lea    rdi,[rbx+0x68]
    0x292a64e: call   1e030c0 <eastl::ListBase<GameCore::Emergency::Instance, eastl::allocator>::~ListBase()@plt>
    0x292a653: lea    rdi,[rbx+0x50]
    0x292a657: call   1e769b0 <Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x292a65c: lea    rdi,[rbx+0x40]
    0x292a660: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x292a665: lea    rdi,[rbx+0x30]
    0x292a669: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x292a66e: lea    rdi,[rbx+0x18]
    0x292a672: call   1e769b0 <Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x292a677: mov    rdi,rbx
    0x292a67a: pop    rbx
    0x292a67b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x292a680: push   rbx
    0x292a681: mov    rbx,rdi
    0x292a684: call   1f30990 <GameCore::Emergency::Manager::~Manager()@plt>
    0x292a689: mov    rdi,rbx
    0x292a68c: pop    rbx
    0x292a68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x292a620);
}

// XP2 pending 0x292d0c0
const GameCore::Game::Instance * Manager::GetParent() const {
    /* XP2 assembly
    0x292d0c0: mov    rax,QWORD PTR [rdi+0x8]
    0x292d0c4: ret
    */
    xp2::unimplemented(0x292d0c0);
}

// XP2 pending 0x2931400
void Manager::CheckNuclearStart(const GameCore::Player::Instance * pTarget, const GameCore::PlotCoord &, const GameCore::Definition::EmergencyAllianceReference & kEmergency) {
    /* XP2 assembly
    0x2931400: push   rbp
    0x2931401: push   r15
    0x2931403: push   r14
    0x2931405: push   rbx
    0x2931406: sub    rsp,0x38
    0x293140a: mov    r14,rcx
    0x293140d: mov    rbx,rdi
    0x2931410: test   rsi,rsi
    0x2931413: je     2931442
    0x2931415: mov    rdi,rsi
    0x2931418: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x293141d: mov    ebp,eax
    0x293141f: mov    r15,rsp
    0x2931422: mov    rdi,r15
    0x2931425: call   2931460 <std::__1::function<void (GameCore::Emergency::Instance*)>::function<GameCore::Emergency::Manager::CheckNuclearStart(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::Definition::EmergencyAlliance const* const&)::$_40, void>(GameCore::Emergency::Manager::CheckNuclearStart(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::Definition::EmergencyAlliance const* const&)::$_40)>
    0x293142a: mov    rdi,rbx
    0x293142d: mov    esi,ebp
    0x293142f: mov    rdx,r14
    0x2931432: mov    rcx,r15
    0x2931435: call   1f55f00 <GameCore::Emergency::Manager::StartEmergency(GameCore::PlayerTypes, GameCore::Definition::EmergencyAlliance const* const&, std::__1::function<void (GameCore::Emergency::Instance*)>)@plt>
    0x293143a: mov    rdi,rsp
    0x293143d: call   1e97750 <std::__1::function<void (GameCore::Emergency::Instance*)>::~function()@plt>
    0x2931442: add    rsp,0x38
    0x2931446: pop    rbx
    0x2931447: pop    r14
    0x2931449: pop    r15
    0x293144b: pop    rbp
    0x293144c: ret
    0x293144d: mov    rbx,rax
    0x2931450: mov    rdi,rsp
    0x2931453: call   1e97750 <std::__1::function<void (GameCore::Emergency::Instance*)>::~function()@plt>
    0x2931458: mov    rdi,rbx
    0x293145b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2931400);
}

// XP2 pending 0x29319a0
void Manager::GetLowestLoyaltyCities(xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & sortedCities, unsigned int numCities, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x29319a0: push   rbp
    0x29319a1: push   r15
    0x29319a3: push   r14
    0x29319a5: push   r13
    0x29319a7: push   r12
    0x29319a9: push   rbx
    0x29319aa: sub    rsp,0x38
    0x29319ae: mov    ebx,ecx
    0x29319b0: mov    r15d,edx
    0x29319b3: mov    r14,rsi
    0x29319b6: call   1ef43e0 <GameCore::Emergency::Manager::GetParent() const@plt>
    0x29319bb: mov    rdi,rax
    0x29319be: mov    esi,ebx
    0x29319c0: call   1f71100 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x29319c5: mov    rbx,rax
    0x29319c8: lea    rdi,[rsp+0x10]
    0x29319cd: call   1f1e7b0 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x29319d2: mov    rdi,rbx
    0x29319d5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29319da: mov    rdi,rax
    0x29319dd: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x29319e2: mov    esi,eax
    0x29319e4: lea    rdi,[rsp+0x10]
    0x29319e9: call   1ee2820 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x29319ee: mov    rdi,rbx
    0x29319f1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29319f6: mov    rbx,rax
    0x29319f9: mov    rdi,rbx
    0x29319fc: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2931a01: mov    QWORD PTR [rsp+0x8],rax
    0x2931a06: mov    rdi,rbx
    0x2931a09: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2931a0e: mov    QWORD PTR [rsp+0x28],rax
    0x2931a13: lea    rdi,[rsp+0x8]
    0x2931a18: lea    rsi,[rsp+0x28]
    0x2931a1d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2931a22: test   al,al
    0x2931a24: je     2931a6f
    0x2931a26: lea    rbx,[rsp+0x8]
    0x2931a2b: lea    r12,[rsp+0x10]
    0x2931a30: lea    rbp,[rsp+0x30]
    0x2931a35: lea    r13,[rsp+0x28]
    0x2931a3a: nop    WORD PTR [rax+rax*1+0x0]
    0x2931a40: mov    rdi,rbx
    0x2931a43: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2931a48: mov    QWORD PTR [rsp+0x30],rax
    0x2931a4d: mov    rdi,r12
    0x2931a50: mov    rsi,rbp
    0x2931a53: call   1e276e0 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::City::Instance const*&&)@plt>
    0x2931a58: mov    rdi,rbx
    0x2931a5b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2931a60: mov    rdi,rbx
    0x2931a63: mov    rsi,r13
    0x2931a66: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2931a6b: test   al,al
    0x2931a6d: jne    2931a40
    0x2931a6f: lea    rbx,[rsp+0x10]
    0x2931a74: mov    rdi,rbx
    0x2931a77: call   1ec4b00 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2931a7c: mov    rbp,rax
    0x2931a7f: mov    rdi,rbx
    0x2931a82: call   1e5e050 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2931a87: mov    rdi,rbp
    0x2931a8a: mov    rsi,rax
    0x2931a8d: call   2931b60 <void ASL::StdLib::Sort::sort<GameCore::City::Instance const**, GameCore::Emergency::Manager::GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int, GameCore::PlayerTypes) const::$_49>(GameCore::City::Instance const**, GameCore::City::Instance const**, GameCore::Emergency::Manager::GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int, GameCore::PlayerTypes) const::$_49)>
    0x2931a92: lea    rdi,[rsp+0x10]
    0x2931a97: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931a9c: mov    ecx,eax
    0x2931a9e: mov    eax,r15d
    0x2931aa1: cmp    ecx,r15d
    0x2931aa4: jae    2931ab0
    0x2931aa6: lea    rdi,[rsp+0x10]
    0x2931aab: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931ab0: mov    esi,eax
    0x2931ab2: mov    rdi,r14
    0x2931ab5: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2931aba: lea    rdi,[rsp+0x10]
    0x2931abf: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931ac4: test   r15d,r15d
    0x2931ac7: je     2931b22
    0x2931ac9: test   eax,eax
    0x2931acb: je     2931b22
    0x2931acd: mov    r12d,r15d
    0x2931ad0: xor    ebp,ebp
    0x2931ad2: lea    rbx,[rsp+0x10]
    0x2931ad7: lea    r15,[rsp+0x8]
    0x2931adc: nop    DWORD PTR [rax+0x0]
    0x2931ae0: mov    rdi,rbx
    0x2931ae3: mov    rsi,rbp
    0x2931ae6: call   1f97250 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2931aeb: mov    rdi,QWORD PTR [rax]
    0x2931aee: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2931af3: mov    rdi,rax
    0x2931af6: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2931afb: mov    DWORD PTR [rsp+0x8],eax
    0x2931aff: mov    rdi,r14
    0x2931b02: mov    rsi,r15
    0x2931b05: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2931b0a: add    rbp,0x1
    0x2931b0e: mov    rdi,rbx
    0x2931b11: call   1e95b30 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2931b16: cmp    rbp,r12
    0x2931b19: jae    2931b22
    0x2931b1b: mov    eax,eax
    0x2931b1d: cmp    rbp,rax
    0x2931b20: jb     2931ae0
    0x2931b22: lea    rdi,[rsp+0x10]
    0x2931b27: call   1ef9870 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2931b2c: add    rsp,0x38
    0x2931b30: pop    rbx
    0x2931b31: pop    r12
    0x2931b33: pop    r13
    0x2931b35: pop    r14
    0x2931b37: pop    r15
    0x2931b39: pop    rbp
    0x2931b3a: ret
    0x2931b3b: jmp    2931b43
    0x2931b3d: jmp    2931b43
    0x2931b3f: jmp    2931b43
    0x2931b41: jmp    2931b43
    0x2931b43: mov    rbx,rax
    0x2931b46: lea    rdi,[rsp+0x10]
    0x2931b4b: call   1ef9870 <Types::Vector<GameCore::City::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2931b50: mov    rdi,rbx
    0x2931b53: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29319a0);
}

} // namespace xp2::GameCore::Emergency

#include "GameCore/Player/Cities.hpp"

namespace GameCore::Player {

// XP2 pending 0x1fe2870
xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator"> Cities::begin() const {
    /* XP2 assembly
    0x1fe2870: add    rdi,0xa0
    0x1fe2877: jmp    1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    */
    xp2::unimplemented(0x1fe2870);
}

// XP2 pending 0x1fe2880
xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator"> Cities::end() const {
    /* XP2 assembly
    0x1fe2880: add    rdi,0xa0
    0x1fe2887: jmp    1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    */
    xp2::unimplemented(0x1fe2880);
}

// XP2 pending 0x20a8cc0
xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator"> Cities::begin() {
    /* XP2 assembly
    0x20a8cc0: add    rdi,0xa0
    0x20a8cc7: jmp    1e46430 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin()@plt>
    */
    xp2::unimplemented(0x20a8cc0);
}

// XP2 pending 0x20a8cd0
xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator"> Cities::end() {
    /* XP2 assembly
    0x20a8cd0: add    rdi,0xa0
    0x20a8cd7: jmp    1f23e70 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end()@plt>
    */
    xp2::unimplemented(0x20a8cd0);
}

// XP2 pending 0x2a589c0
Cities::~Cities() {
    /* XP2 assembly
    0x2a589c0: push   rbx
    0x2a589c1: mov    rbx,rdi
    0x2a589c4: lea    rdi,[rbx+0x248]
    0x2a589cb: call   1e856a0 <FAutoVariable<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589d0: lea    rdi,[rbx+0x220]
    0x2a589d7: call   1e9b6e0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589dc: lea    rdi,[rbx+0x1f8]
    0x2a589e3: call   1e9b6e0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589e8: lea    rdi,[rbx+0x1d0]
    0x2a589ef: call   1efa8d0 <FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589f4: lea    rdi,[rbx+0x1b8]
    0x2a589fb: call   1f4d7e0 <FAutoVariable<int, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a00: lea    rdi,[rbx+0x1a0]
    0x2a58a07: call   1f4d7e0 <FAutoVariable<int, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a0c: lea    rdi,[rbx+0x170]
    0x2a58a13: call   1e72130 <FAutoVariable<eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>, eastl::allocator>, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a18: lea    rdi,[rbx+0x148]
    0x2a58a1f: call   1efa8d0 <FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a24: lea    rdi,[rbx+0x120]
    0x2a58a2b: call   1f0ca80 <FAutoVariable<Types::Vector<GameCore::ContinentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a30: lea    rdi,[rbx+0x108]
    0x2a58a37: call   1ee6860 <FAutoVariable<GameCore::ContinentTypes, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a3c: lea    rdi,[rbx+0xf8]
    0x2a58a43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a58a48: lea    rdi,[rbx+0xa0]
    0x2a58a4f: call   1f75490 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2a58a54: lea    rdi,[rbx+0x98]
    0x2a58a5b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a58a60: mov    rdi,rbx
    0x2a58a63: pop    rbx
    0x2a58a64: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2a589c0);
}

// XP2 pending 0x2a59720
GameCore::City::Instance * Cities::Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const xp2::Type<"GameCore::City::Placement::Parameters"> * pkPlacement) {
    /* XP2 assembly
    0x2a59720: push   rbp
    0x2a59721: push   r15
    0x2a59723: push   r14
    0x2a59725: push   r12
    0x2a59727: push   rbx
    0x2a59728: sub    rsp,0x10
    0x2a5972c: mov    rbp,r8
    0x2a5972f: mov    r12d,ecx
    0x2a59732: mov    ebx,edx
    0x2a59734: mov    r14,rsi
    0x2a59737: mov    r15,rdi
    0x2a5973a: mov    rdi,rsp
    0x2a5973d: call   1e24240 <GameCore::City::Placement::Parameters::Parameters()@plt>
    0x2a59742: test   rbp,rbp
    0x2a59745: je     2a5974f
    0x2a59747: mov    rax,QWORD PTR [rbp+0x0]
    0x2a5974b: mov    QWORD PTR [rsp],rax
    0x2a5974f: lea    rdi,[rsp+0x8]
    0x2a59754: mov    esi,ebx
    0x2a59756: mov    edx,r12d
    0x2a59759: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2a5975e: mov    rax,QWORD PTR [rsp+0x8]
    0x2a59763: mov    QWORD PTR [rsp],rax
    0x2a59767: mov    rdx,rsp
    0x2a5976a: xor    ecx,ecx
    0x2a5976c: mov    rdi,r15
    0x2a5976f: mov    rsi,r14
    0x2a59772: call   1e2a5a0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, GameCore::City::Placement::Parameters const&, bool)@plt>
    0x2a59777: add    rsp,0x10
    0x2a5977b: pop    rbx
    0x2a5977c: pop    r12
    0x2a5977e: pop    r14
    0x2a59780: pop    r15
    0x2a59782: pop    rbp
    0x2a59783: ret
    */
    xp2::unimplemented(0x2a59720);
}


} // namespace GameCore::Player

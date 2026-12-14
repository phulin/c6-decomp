#include "xp2/GameCore/Player/Cities.hpp"

namespace xp2::GameCore::Player {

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

// XP2 pending 0x2a59fd0
unsigned int Cities::GetAICitiesCaptured(bool neverHuman) const {
    /* XP2 assembly
    0x2a59fd0: push   rbp
    0x2a59fd1: push   r15
    0x2a59fd3: push   r14
    0x2a59fd5: push   r13
    0x2a59fd7: push   r12
    0x2a59fd9: push   rbx
    0x2a59fda: sub    rsp,0x28
    0x2a59fde: mov    DWORD PTR [rsp+0x14],esi
    0x2a59fe2: mov    r15,rdi
    0x2a59fe5: lea    rbx,[rsp+0x20]
    0x2a59fea: mov    rdi,rbx
    0x2a59fed: call   1f01ec0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::const_iterator()@plt>
    0x2a59ff2: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2a59ff7: mov    rdi,rax
    0x2a59ffa: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2a59fff: mov    QWORD PTR [rsp+0x18],rax
    0x2a5a004: mov    rdi,r15
    0x2a5a007: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2a5a00c: mov    QWORD PTR [rsp+0x8],rax
    0x2a5a011: lea    rsi,[rsp+0x8]
    0x2a5a016: mov    rdi,rbx
    0x2a5a019: call   1eccc60 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a5a01e: mov    rdi,r15
    0x2a5a021: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a5a026: mov    QWORD PTR [rsp+0x8],rax
    0x2a5a02b: lea    rsi,[rsp+0x8]
    0x2a5a030: mov    rdi,rbx
    0x2a5a033: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a5a038: xor    r12d,r12d
    0x2a5a03b: test   al,al
    0x2a5a03d: je     2a5a10a
    0x2a5a043: xor    r12d,r12d
    0x2a5a046: lea    rbp,[rsp+0x20]
    0x2a5a04b: lea    r13,[rsp+0x8]
    0x2a5a050: mov    rdi,rbp
    0x2a5a053: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2a5a058: mov    rbx,rax
    0x2a5a05b: mov    rdi,rbx
    0x2a5a05e: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x2a5a063: test   al,al
    0x2a5a065: jne    2a5a0e0
    0x2a5a067: mov    rdi,rbx
    0x2a5a06a: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2a5a06f: mov    r14d,eax
    0x2a5a072: cmp    r14d,0xffffffff
    0x2a5a076: je     2a5a0e0
    0x2a5a078: mov    rdi,r15
    0x2a5a07b: call   1f17980 <GameCore::Player::Cities::GetPlayer() const@plt>
    0x2a5a080: mov    rdi,rax
    0x2a5a083: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a5a088: cmp    r14d,eax
    0x2a5a08b: je     2a5a0e0
    0x2a5a08d: mov    edi,r14d
    0x2a5a090: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a5a095: mov    rbx,rax
    0x2a5a098: mov    rdi,rbx
    0x2a5a09b: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2a5a0a0: test   al,al
    0x2a5a0a2: je     2a5a0e0
    0x2a5a0a4: mov    rdi,rbx
    0x2a5a0a7: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2a5a0ac: test   al,al
    0x2a5a0ae: je     2a5a0e0
    0x2a5a0b0: cmp    BYTE PTR [rsp+0x14],0x0
    0x2a5a0b5: je     2a5a0d6
    0x2a5a0b7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a5a0bc: mov    esi,r14d
    0x2a5a0bf: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2a5a0c4: mov    rdi,rax
    0x2a5a0c7: call   1fb87c8 <GameCore::Configuration::Player::Instance::GetNickName() const@plt>
    0x2a5a0cc: test   rax,rax
    0x2a5a0cf: je     2a5a0d6
    0x2a5a0d1: cmp    BYTE PTR [rax],0x0
    0x2a5a0d4: jne    2a5a0e0
    0x2a5a0d6: add    r12d,0x1
    0x2a5a0da: nop    WORD PTR [rax+rax*1+0x0]
    0x2a5a0e0: xor    esi,esi
    0x2a5a0e2: mov    rdi,rbp
    0x2a5a0e5: call   1f604b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x2a5a0ea: mov    rdi,r15
    0x2a5a0ed: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a5a0f2: mov    QWORD PTR [rsp+0x8],rax
    0x2a5a0f7: mov    rdi,rbp
    0x2a5a0fa: mov    rsi,r13
    0x2a5a0fd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a5a102: test   al,al
    0x2a5a104: jne    2a5a050
    0x2a5a10a: mov    eax,r12d
    0x2a5a10d: add    rsp,0x28
    0x2a5a111: pop    rbx
    0x2a5a112: pop    r12
    0x2a5a114: pop    r13
    0x2a5a116: pop    r14
    0x2a5a118: pop    r15
    0x2a5a11a: pop    rbp
    0x2a5a11b: ret
    */
    xp2::unimplemented(0x2a59fd0);
}

} // namespace xp2::GameCore::Player

#include "xp2/GameCore/City/Manager.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28ba220
unsigned int Manager::GetNumOriginalAICities(bool neverHuman) {
    /* XP2 assembly
    0x28ba220: push   rbp
    0x28ba221: push   r15
    0x28ba223: push   r14
    0x28ba225: push   r13
    0x28ba227: push   r12
    0x28ba229: push   rbx
    0x28ba22a: sub    rsp,0x28
    0x28ba22e: mov    DWORD PTR [rsp+0x4],edi
    0x28ba232: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x28ba237: mov    QWORD PTR [rsp+0x10],rax
    0x28ba23c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28ba241: mov    rdi,rax
    0x28ba244: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x28ba249: mov    rbp,rax
    0x28ba24c: mov    rdi,rbp
    0x28ba24f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28ba254: mov    rbx,rax
    0x28ba257: mov    rdi,rbp
    0x28ba25a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28ba25f: mov    QWORD PTR [rsp+0x18],rax
    0x28ba264: cmp    rbx,rax
    0x28ba267: je     28ba371
    0x28ba26d: mov    DWORD PTR [rsp],0x0
    0x28ba274: lea    rbp,[rsp+0x20]
    0x28ba279: lea    r14,[rsp+0x8]
    0x28ba27e: xchg   ax,ax
    0x28ba280: mov    rdi,QWORD PTR [rbx]
    0x28ba283: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28ba288: mov    rdi,rax
    0x28ba28b: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x28ba290: mov    r15,rax
    0x28ba293: mov    rdi,r15
    0x28ba296: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x28ba29b: mov    QWORD PTR [rsp+0x20],rax
    0x28ba2a0: jmp    28ba2b8
    0x28ba2a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28ba2b0: mov    rdi,rbp
    0x28ba2b3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x28ba2b8: mov    rdi,r15
    0x28ba2bb: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x28ba2c0: mov    QWORD PTR [rsp+0x8],rax
    0x28ba2c5: mov    rdi,rbp
    0x28ba2c8: mov    rsi,r14
    0x28ba2cb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x28ba2d0: test   al,al
    0x28ba2d2: je     28ba360
    0x28ba2d8: mov    rdi,rbp
    0x28ba2db: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28ba2e0: mov    rdi,rax
    0x28ba2e3: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x28ba2e8: test   al,al
    0x28ba2ea: jne    28ba2b0
    0x28ba2ec: mov    rdi,rbp
    0x28ba2ef: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28ba2f4: mov    rdi,rax
    0x28ba2f7: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x28ba2fc: mov    r12d,eax
    0x28ba2ff: cmp    r12d,0xffffffff
    0x28ba303: je     28ba2b0
    0x28ba305: mov    edi,r12d
    0x28ba308: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28ba30d: mov    r13,rax
    0x28ba310: mov    rdi,r13
    0x28ba313: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x28ba318: test   al,al
    0x28ba31a: je     28ba2b0
    0x28ba31c: mov    rdi,r13
    0x28ba31f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x28ba324: test   al,al
    0x28ba326: je     28ba2b0
    0x28ba328: cmp    BYTE PTR [rsp+0x4],0x0
    0x28ba32d: je     28ba352
    0x28ba32f: mov    rdi,QWORD PTR [rsp+0x10]
    0x28ba334: mov    esi,r12d
    0x28ba337: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x28ba33c: mov    rdi,rax
    0x28ba33f: call   1fb87c8 <GameCore::Configuration::Player::Instance::GetNickName() const@plt>
    0x28ba344: test   rax,rax
    0x28ba347: je     28ba352
    0x28ba349: cmp    BYTE PTR [rax],0x0
    0x28ba34c: jne    28ba2b0
    0x28ba352: add    DWORD PTR [rsp],0x1
    0x28ba356: jmp    28ba2b0
    0x28ba35b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28ba360: add    rbx,0x8
    0x28ba364: cmp    rbx,QWORD PTR [rsp+0x18]
    0x28ba369: jne    28ba280
    0x28ba36f: jmp    28ba378
    0x28ba371: mov    DWORD PTR [rsp],0x0
    0x28ba378: mov    eax,DWORD PTR [rsp]
    0x28ba37b: add    rsp,0x28
    0x28ba37f: pop    rbx
    0x28ba380: pop    r12
    0x28ba382: pop    r13
    0x28ba384: pop    r14
    0x28ba386: pop    r15
    0x28ba388: pop    rbp
    0x28ba389: ret
    */
    xp2::unimplemented(0x28ba220);
}

// XP2 pending 0x28bc470
xp2::Type<"FAutoArchive"> * Manager::CreateCity(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x28bc470: push   r15
    0x28bc472: push   r14
    0x28bc474: push   rbx
    0x28bc475: sub    rsp,0x10
    0x28bc479: mov    r14,rsi
    0x28bc47c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc481: lea    r15,[rsp+0x8]
    0x28bc486: mov    rdi,r15
    0x28bc489: mov    rsi,rax
    0x28bc48c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc491: mov    rdi,r15
    0x28bc494: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28bc499: mov    edi,eax
    0x28bc49b: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x28bc4a0: mov    rdi,rax
    0x28bc4a3: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x28bc4a8: mov    rbx,rax
    0x28bc4ab: mov    rdi,r15
    0x28bc4ae: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28bc4b3: mov    rdi,rbx
    0x28bc4b6: mov    esi,eax
    0x28bc4b8: call   1f59ea0 <GameCore::Player::Cities::CreateAt(unsigned int)@plt>
    0x28bc4bd: mov    rbx,rax
    0x28bc4c0: test   rbx,rbx
    0x28bc4c3: je     28bc4f2
    0x28bc4c5: mov    rdi,rbx
    0x28bc4c8: call   1f620e0 <GameCore::City::Instance::GetAutoArchive()@plt>
    0x28bc4cd: mov    rdi,rax
    0x28bc4d0: mov    rsi,r14
    0x28bc4d3: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x28bc4d8: mov    rdi,rbx
    0x28bc4db: call   1e66ff0 <GameCore::City::Instance::PostAutoArchiveCreate()@plt>
    0x28bc4e0: mov    rdi,rbx
    0x28bc4e3: call   1e8d1b0 <GameCore::City::Instance::RestoreVisualState()@plt>
    0x28bc4e8: mov    rdi,rbx
    0x28bc4eb: call   1f620e0 <GameCore::City::Instance::GetAutoArchive()@plt>
    0x28bc4f0: jmp    28bc4f4
    0x28bc4f2: xor    eax,eax
    0x28bc4f4: add    rsp,0x10
    0x28bc4f8: pop    rbx
    0x28bc4f9: pop    r14
    0x28bc4fb: pop    r15
    0x28bc4fd: ret
    */
    xp2::unimplemented(0x28bc470);
}

// XP2 pending 0x28bc500
bool Manager::DestroyCity(xp2::Type<"FAutoArchiveHeader"> & destroyArchive) {
    /* XP2 assembly
    0x28bc500: push   rbx
    0x28bc501: sub    rsp,0x10
    0x28bc505: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc50a: lea    rbx,[rsp+0x8]
    0x28bc50f: mov    rdi,rbx
    0x28bc512: mov    rsi,rax
    0x28bc515: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc51a: mov    rdi,rbx
    0x28bc51d: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x28bc522: test   rax,rax
    0x28bc525: je     28bc538
    0x28bc527: mov    esi,0x1
    0x28bc52c: mov    rdi,rax
    0x28bc52f: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x28bc534: mov    al,0x1
    0x28bc536: jmp    28bc53a
    0x28bc538: xor    eax,eax
    0x28bc53a: add    rsp,0x10
    0x28bc53e: pop    rbx
    0x28bc53f: ret
    */
    xp2::unimplemented(0x28bc500);
}

// XP2 pending 0x28bc600
xp2::Type<"FAutoArchive"> * Manager::CreateDistrict(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x28bc600: push   r15
    0x28bc602: push   r14
    0x28bc604: push   rbx
    0x28bc605: sub    rsp,0x10
    0x28bc609: mov    r14,rsi
    0x28bc60c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc611: lea    r15,[rsp+0x8]
    0x28bc616: mov    rdi,r15
    0x28bc619: mov    rsi,rax
    0x28bc61c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc621: mov    rdi,r15
    0x28bc624: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28bc629: mov    edi,eax
    0x28bc62b: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x28bc630: mov    rdi,rax
    0x28bc633: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x28bc638: mov    rbx,rax
    0x28bc63b: mov    rdi,r15
    0x28bc63e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28bc643: mov    rdi,rbx
    0x28bc646: mov    esi,eax
    0x28bc648: call   1e155a0 <GameCore::Player::Districts::CreateAt(unsigned int)@plt>
    0x28bc64d: mov    rbx,rax
    0x28bc650: test   rbx,rbx
    0x28bc653: je     28bc67a
    0x28bc655: mov    rdi,rbx
    0x28bc658: call   1eaf030 <GameCore::District::Instance::GetAutoArchive()@plt>
    0x28bc65d: mov    rdi,rax
    0x28bc660: mov    rsi,r14
    0x28bc663: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x28bc668: mov    rdi,rbx
    0x28bc66b: call   1efea00 <GameCore::District::Instance::RestoreVisualState()@plt>
    0x28bc670: mov    rdi,rbx
    0x28bc673: call   1eaf030 <GameCore::District::Instance::GetAutoArchive()@plt>
    0x28bc678: jmp    28bc67c
    0x28bc67a: xor    eax,eax
    0x28bc67c: add    rsp,0x10
    0x28bc680: pop    rbx
    0x28bc681: pop    r14
    0x28bc683: pop    r15
    0x28bc685: ret
    */
    xp2::unimplemented(0x28bc600);
}

// XP2 pending 0x28bc690
bool Manager::DestroyDistrict(xp2::Type<"FAutoArchiveHeader"> & destroyArchive) {
    /* XP2 assembly
    0x28bc690: push   r14
    0x28bc692: push   rbx
    0x28bc693: push   rax
    0x28bc694: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc699: mov    r14,rsp
    0x28bc69c: mov    rdi,r14
    0x28bc69f: mov    rsi,rax
    0x28bc6a2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc6a7: mov    rdi,r14
    0x28bc6aa: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28bc6af: mov    edi,eax
    0x28bc6b1: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x28bc6b6: mov    rdi,rax
    0x28bc6b9: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x28bc6be: mov    rbx,rax
    0x28bc6c1: mov    rdi,r14
    0x28bc6c4: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x28bc6c9: test   rax,rax
    0x28bc6cc: je     28bc6dd
    0x28bc6ce: mov    rdi,rbx
    0x28bc6d1: mov    rsi,rax
    0x28bc6d4: call   1e6e070 <GameCore::Player::Districts::Destroy(GameCore::District::Instance*)@plt>
    0x28bc6d9: mov    al,0x1
    0x28bc6db: jmp    28bc6df
    0x28bc6dd: xor    eax,eax
    0x28bc6df: add    rsp,0x8
    0x28bc6e3: pop    rbx
    0x28bc6e4: pop    r14
    0x28bc6e6: ret
    */
    xp2::unimplemented(0x28bc690);
}

} // namespace xp2::GameCore::City

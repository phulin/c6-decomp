#include "xp2/GameCore/City/CManager.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x286e4d0
const char * CManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    /* XP2 assembly
    0x286e4d0: push   r14
    0x286e4d2: push   rbx
    0x286e4d3: push   rax
    0x286e4d4: mov    rbx,rdi
    0x286e4d7: test   rbx,rbx
    0x286e4da: je     286e50a
    0x286e4dc: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x286e4e1: mov    r14,rax
    0x286e4e4: mov    rdi,rbx
    0x286e4e7: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x286e4ec: mov    rdi,r14
    0x286e4ef: mov    esi,eax
    0x286e4f1: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x286e4f6: test   rax,rax
    0x286e4f9: je     286e50a
    0x286e4fb: mov    rdi,rax
    0x286e4fe: add    rsp,0x8
    0x286e502: pop    rbx
    0x286e503: pop    r14
    0x286e505: jmp    1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x286e50a: lea    rax,[rip+0x6b2e9c]        # 2f213ad <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x2d>
    0x286e511: add    rsp,0x8
    0x286e515: pop    rbx
    0x286e516: pop    r14
    0x286e518: ret
    */
    xp2::unimplemented(0x286e4d0);
}

// XP2 pending 0x286e520
const char * CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e520: push   rbx
    0x286e521: mov    rbx,rdi
    0x286e524: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x286e529: cmp    eax,0x3
    0x286e52c: jne    286e53f
    0x286e52e: mov    rdi,rbx
    0x286e531: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x286e536: mov    rdi,rax
    0x286e539: pop    rbx
    0x286e53a: jmp    1e0f9d0 <GameCore::City::CManager::GetTypeName(GameCore::District::Instance const*)@plt>
    0x286e53f: lea    rax,[rip+0x6b2e67]        # 2f213ad <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x2d>
    0x286e546: pop    rbx
    0x286e547: ret
    */
    xp2::unimplemented(0x286e520);
}

// XP2 pending 0x286e550
const char * CManager::GetOwnerName(const GameCore::District::Instance * pkDistrict) {
    /* XP2 assembly
    0x286e550: push   rbx
    0x286e551: test   rdi,rdi
    0x286e554: je     286e57f
    0x286e556: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x286e55b: mov    ebx,eax
    0x286e55d: cmp    ebx,0xffffffff
    0x286e560: je     286e57f
    0x286e562: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e567: mov    rdi,rax
    0x286e56a: mov    esi,ebx
    0x286e56c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e571: test   rax,rax
    0x286e574: je     286e57f
    0x286e576: mov    rdi,rax
    0x286e579: pop    rbx
    0x286e57a: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x286e57f: lea    rax,[rip+0x6b2e3d]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e586: pop    rbx
    0x286e587: ret
    */
    xp2::unimplemented(0x286e550);
}

// XP2 pending 0x286e5d0
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e5d0: push   rbx
    0x286e5d1: mov    rbx,rdi
    0x286e5d4: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x286e5d9: cmp    eax,0x3
    0x286e5dc: jne    286e617
    0x286e5de: mov    rdi,rbx
    0x286e5e1: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x286e5e6: test   rax,rax
    0x286e5e9: je     286e617
    0x286e5eb: mov    rdi,rax
    0x286e5ee: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x286e5f3: mov    ebx,eax
    0x286e5f5: cmp    ebx,0xffffffff
    0x286e5f8: je     286e617
    0x286e5fa: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e5ff: mov    rdi,rax
    0x286e602: mov    esi,ebx
    0x286e604: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e609: test   rax,rax
    0x286e60c: je     286e617
    0x286e60e: mov    rdi,rax
    0x286e611: pop    rbx
    0x286e612: jmp    1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x286e617: lea    rax,[rip+0x6b2da5]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e61e: pop    rbx
    0x286e61f: ret
    */
    xp2::unimplemented(0x286e5d0);
}

// XP2 pending 0x286e650
const char * CManager::GetName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e650: push   rbx
    0x286e651: mov    rbx,rdi
    0x286e654: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x286e659: cmp    eax,0x2
    0x286e65c: jne    286e66f
    0x286e65e: mov    rdi,rbx
    0x286e661: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x286e666: mov    rdi,rax
    0x286e669: pop    rbx
    0x286e66a: jmp    1e776a0 <GameCore::City::CManager::GetName(GameCore::City::Instance const*)@plt>
    0x286e66f: lea    rax,[rip+0x63698d]        # 2ea5003 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8d3>
    0x286e676: pop    rbx
    0x286e677: ret
    */
    xp2::unimplemented(0x286e650);
}

// XP2 pending 0x286e680
const char * CManager::GetOwnerName(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x286e680: push   rbx
    0x286e681: test   rdi,rdi
    0x286e684: je     286e6af
    0x286e686: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x286e68b: mov    ebx,eax
    0x286e68d: cmp    ebx,0xffffffff
    0x286e690: je     286e6af
    0x286e692: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e697: mov    rdi,rax
    0x286e69a: mov    esi,ebx
    0x286e69c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e6a1: test   rax,rax
    0x286e6a4: je     286e6af
    0x286e6a6: mov    rdi,rax
    0x286e6a9: pop    rbx
    0x286e6aa: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x286e6af: lea    rax,[rip+0x6b2d0d]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e6b6: pop    rbx
    0x286e6b7: ret
    */
    xp2::unimplemented(0x286e680);
}

// XP2 pending 0x286e6c0
const char * CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e6c0: push   r14
    0x286e6c2: push   rbx
    0x286e6c3: push   rax
    0x286e6c4: mov    rbx,rdi
    0x286e6c7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x286e6cc: test   al,al
    0x286e6ce: je     286e6fe
    0x286e6d0: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e6d5: mov    r14,rax
    0x286e6d8: mov    rdi,rbx
    0x286e6db: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x286e6e0: mov    rdi,r14
    0x286e6e3: mov    esi,eax
    0x286e6e5: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e6ea: test   rax,rax
    0x286e6ed: je     286e6fe
    0x286e6ef: mov    rdi,rax
    0x286e6f2: add    rsp,0x8
    0x286e6f6: pop    rbx
    0x286e6f7: pop    r14
    0x286e6f9: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x286e6fe: lea    rax,[rip+0x6b2cbe]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e705: add    rsp,0x8
    0x286e709: pop    rbx
    0x286e70a: pop    r14
    0x286e70c: ret
    */
    xp2::unimplemented(0x286e6c0);
}

} // namespace xp2::GameCore::City

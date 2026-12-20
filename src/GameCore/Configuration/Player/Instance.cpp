#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28eae80
void Instance::UnInitialize() {
    SetSlotStatus(2, m_pkParentManager);
    using GameCore::Utilities::MakeHash;
    variants.RemoveVariant(MakeHash("CIVILIZATION_TYPE_ID"));
    civilization = 0;
    variants.RemoveVariant(MakeHash("CIVILIZATION_TYPE_NAME"));
    civilization_name.reset();
    variants.RemoveVariant(MakeHash("CIVILIZATION_TYPE_ID")); // Repeated at 0x28eaec8.
    variants.RemoveVariant(MakeHash("CIVILIZATION_DESCRIPTION"));
    description.clear();
    variants.RemoveVariant(MakeHash("CIVILIZATION_SHORT_DESCRIPTION"));
    short_description.clear();
    variants.RemoveVariant(MakeHash("LEADER_TYPE_ID"));
    leader = 0;
    variants.RemoveVariant(MakeHash("LEADER_TYPE_NAME"));
    leader_name.reset();
    variants.RemoveVariant(MakeHash("LEADER_DESCRIPTION"));
    variants.RemoveVariant(MakeHash("LEADER_SHORT_DESCRIPTION"));
    variants.RemoveVariant(MakeHash("LEADER_NAME"));
    display_name.clear();
    variants.RemoveVariant(MakeHash("LEADER_RANDOM_POOL_ID"));
    leader_pool = 0;
    variants.RemoveVariant(MakeHash("TEAM"));
    team = -1;
    variants.RemoveVariant(MakeHash("NICK_NAME"));
    nickname.clear();
}

// XP2 pending 0x28ebf40
const char * Instance::GetAgendaTypeName() const {
    /* XP2 assembly
    0x28ebf40: push   rax
    0x28ebf41: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ebf45: mov    rax,QWORD PTR [rdi]
    0x28ebf48: mov    rcx,QWORD PTR [rip+0x121bca1]        # 3b07bf0 <GameCore::Configuration::Player::Key_AgendaTypeName-0xfd214>
    0x28ebf4f: mov    esi,DWORD PTR [rcx]
    0x28ebf51: call   QWORD PTR [rax+0x70]
    0x28ebf54: mov    rdi,rax
    0x28ebf57: pop    rax
    0x28ebf58: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    ::xp2::unimplemented(0x28ebf40);
}

// XP2 pending 0x28ec240
bool Instance::IsAI() const {
    /* XP2 assembly
    0x28ec240: push   rax
    0x28ec241: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x28ec246: cmp    eax,0x1
    0x28ec249: sete   al
    0x28ec24c: pop    rcx
    0x28ec24d: ret
    */
    ::xp2::unimplemented(0x28ec240);
}

// XP2 pending 0x28ec250
bool Instance::IsClosed() const {
    /* XP2 assembly
    0x28ec250: push   rax
    0x28ec251: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x28ec256: cmp    eax,0x2
    0x28ec259: sete   al
    0x28ec25c: pop    rcx
    0x28ec25d: ret
    */
    ::xp2::unimplemented(0x28ec250);
}

// XP2 pending 0x28ec260
bool Instance::IsLocked() const {
    /* XP2 assembly
    0x28ec260: push   rax
    0x28ec261: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec265: mov    rax,QWORD PTR [rdi]
    0x28ec268: mov    rcx,QWORD PTR [rip+0x1222201]        # 3b0e470 <GameCore::Configuration::Player::Key_IsLocked-0xf69ac>
    0x28ec26f: mov    esi,DWORD PTR [rcx]
    0x28ec271: call   QWORD PTR [rax+0x70]
    0x28ec274: mov    rdi,rax
    0x28ec277: pop    rax
    0x28ec278: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    */
    ::xp2::unimplemented(0x28ec260);
}

// XP2 pending 0x28ec280
void Instance::SetLocked(bool bState) {
    /* XP2 assembly
    0x28ec280: mov    eax,esi
    0x28ec282: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec286: mov    rcx,QWORD PTR [rdi]
    0x28ec289: mov    rcx,QWORD PTR [rcx+0x88]
    0x28ec290: mov    rdx,QWORD PTR [rip+0x12221d9]        # 3b0e470 <GameCore::Configuration::Player::Key_IsLocked-0xf69ac>
    0x28ec297: mov    esi,DWORD PTR [rdx]
    0x28ec299: mov    edx,eax
    0x28ec29b: jmp    rcx
    */
    ::xp2::unimplemented(0x28ec280);
}

// XP2 pending 0x28ec310
bool Instance::IsAlive() const {
    /* XP2 assembly
    0x28ec310: push   rax
    0x28ec311: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec315: mov    rax,QWORD PTR [rdi]
    0x28ec318: mov    rcx,QWORD PTR [rip+0x121aaf1]        # 3b06e10 <GameCore::Configuration::Player::Key_IsAlive-0xfe014>
    0x28ec31f: mov    esi,DWORD PTR [rcx]
    0x28ec321: call   QWORD PTR [rax+0x68]
    0x28ec324: test   rax,rax
    0x28ec327: je     28ec338
    0x28ec329: mov    rdi,rax
    0x28ec32c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28ec331: test   eax,eax
    0x28ec333: setne  al
    0x28ec336: pop    rcx
    0x28ec337: ret
    0x28ec338: mov    al,0x1
    0x28ec33a: pop    rcx
    0x28ec33b: ret
    */
    ::xp2::unimplemented(0x28ec310);
}

// XP2 pending 0x28ec340
bool Instance::IsBarbarian() const {
    /* XP2 assembly
    0x28ec340: push   rax
    0x28ec341: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x28ec346: cmp    eax,0xd959ec24
    0x28ec34b: sete   al
    0x28ec34e: pop    rcx
    0x28ec34f: ret
    */
    ::xp2::unimplemented(0x28ec340);
}

} // namespace GameCore::Configuration::Player

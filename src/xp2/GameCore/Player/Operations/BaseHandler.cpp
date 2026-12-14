#include "xp2/GameCore/Player/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x26a4d70
// XP2 pending 0x2b56080
BaseHandler::~BaseHandler() {
    /* XP2 assembly
    0x26a4d70: mov    rax,QWORD PTR [rip+0x1464cc1]        # 3b09a38 <vtable for GameCore::Player::Operations::BaseHandler+0x2ab10>
    0x26a4d77: add    rax,0x10
    0x26a4d7b: mov    QWORD PTR [rdi],rax
    0x26a4d7e: add    rdi,0x10
    0x26a4d82: jmp    1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    */
    /* XP2 assembly
    0x2b56080: ud2
    */
    xp2::unimplemented(0x26a4d70);
}

// XP2 pending 0x2b55fc0
BaseHandler::BaseHandler() {
    /* XP2 assembly
    0x2b55fc0: mov    rax,QWORD PTR [rip+0xfb3a71]        # 3b09a38 <vtable for GameCore::Player::Operations::BaseHandler+0x2ab10>
    0x2b55fc7: add    rax,0x10
    0x2b55fcb: mov    QWORD PTR [rdi],rax
    0x2b55fce: mov    QWORD PTR [rdi+0x8],0xffffffffffffffff
    0x2b55fd6: add    rdi,0x10
    0x2b55fda: jmp    1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    */
    xp2::unimplemented(0x2b55fc0);
}

// XP2 pending 0x2b55fe0
void BaseHandler::Initialize(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters) {
    /* XP2 assembly
    0x2b55fe0: mov    DWORD PTR [rdi+0xc],esi
    0x2b55fe3: add    rdi,0x10
    0x2b55fe7: mov    rsi,rdx
    0x2b55fea: jmp    1f14400 <Data::TypedVariantVectorMap::operator=(Data::TypedVariantVectorMap const&)@plt>
    */
    xp2::unimplemented(0x2b55fe0);
}

// XP2 pending 0x2b56040
bool BaseHandler::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2b56040: mov    al,0x1
    0x2b56042: ret
    */
    xp2::unimplemented(0x2b56040);
}

// XP2 pending 0x2b56050
bool BaseHandler::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2b56050: mov    al,0x1
    0x2b56052: ret
    */
    xp2::unimplemented(0x2b56050);
}

// XP2 pending 0x2b56070
GameCore::Player::Operations::Types::TypeHash BaseHandler::GetType() const {
    /* XP2 assembly
    0x2b56070: mov    eax,DWORD PTR [rdi+0x8]
    0x2b56073: ret
    */
    xp2::unimplemented(0x2b56070);
}

// XP2 pending 0x2b56090
void BaseHandler::Start() {
    /* XP2 assembly
    0x2b56090: ret
    */
    xp2::unimplemented(0x2b56090);
}

} // namespace xp2::GameCore::Player::Operations

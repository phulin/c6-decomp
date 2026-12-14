#include "xp2/GameCore/WorldBuilder/Configuration/RulesetHandler.hpp"

namespace xp2::GameCore::WorldBuilder::Configuration {

// XP2 pending 0x2d5dc90
RulesetHandler::RulesetHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d5dc90: push   rbx
    0x2d5dc91: mov    rbx,rdi
    0x2d5dc94: call   1ee69b0 <GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5dc99: mov    rax,QWORD PTR [rip+0xdb5340]        # 3b12fe0 <vtable for GameCore::WorldBuilder::Configuration::RulesetHandler+0x1b5f8>
    0x2d5dca0: add    rax,0x10
    0x2d5dca4: mov    QWORD PTR [rbx],rax
    0x2d5dca7: pop    rbx
    0x2d5dca8: ret
    */
    xp2::unimplemented(0x2d5dc90);
}

// XP2 pending 0x2d5dde0
bool RulesetHandler::Validate(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d5dde0: push   rax
    0x2d5dde1: mov    rdi,rsi
    0x2d5dde4: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d5dde9: cmp    eax,0xc45925de
    0x2d5ddee: sete   al
    0x2d5ddf1: pop    rcx
    0x2d5ddf2: ret
    */
    xp2::unimplemented(0x2d5dde0);
}

// XP2 pending 0x2d5de00
bool RulesetHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d5de00: push   rbx
    0x2d5de01: mov    rbx,rdx
    0x2d5de04: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2d5de09: mov    rdi,rax
    0x2d5de0c: call   1f18aa0 <GameCore::Configuration::Game::Instance::GetRuleSet() const@plt>
    0x2d5de11: mov    rdi,rbx
    0x2d5de14: mov    rsi,rax
    0x2d5de17: call   1fa4a80 <GameCore::WorldBuilder::ValueEntry::SetValue(char const*)@plt>
    0x2d5de1c: mov    al,0x1
    0x2d5de1e: pop    rbx
    0x2d5de1f: ret
    */
    xp2::unimplemented(0x2d5de00);
}

// XP2 pending 0x2d5de20
bool RulesetHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue) {
    /* XP2 assembly
    0x2d5de20: push   rbx
    0x2d5de21: mov    rdi,rdx
    0x2d5de24: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d5de29: mov    rdi,rax
    0x2d5de2c: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2d5de31: mov    rbx,rax
    0x2d5de34: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d5de39: mov    rdi,rax
    0x2d5de3c: mov    rsi,rbx
    0x2d5de3f: call   1f70b40 <GameCore::Configuration::Game::Instance::SetRuleSet(char const*)@plt>
    0x2d5de44: mov    al,0x1
    0x2d5de46: pop    rbx
    0x2d5de47: ret
    */
    xp2::unimplemented(0x2d5de20);
}

// XP2 pending 0x2d5de90
RulesetHandler::~RulesetHandler() {
    /* XP2 assembly
    0x2d5de90: push   rbx
    0x2d5de91: mov    rbx,rdi
    0x2d5de94: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d5de99: mov    rdi,rbx
    0x2d5de9c: pop    rbx
    0x2d5de9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5de90);
}

} // namespace xp2::GameCore::WorldBuilder::Configuration

#include "xp2/GameCore/WorldBuilder/Configuration/MapScriptHandler.hpp"

namespace xp2::GameCore::WorldBuilder::Configuration {

// XP2 pending 0x2d5dc70
MapScriptHandler::MapScriptHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d5dc70: push   rbx
    0x2d5dc71: mov    rbx,rdi
    0x2d5dc74: call   1ee69b0 <GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5dc79: mov    rax,QWORD PTR [rip+0xdb2b90]        # 3b10810 <vtable for GameCore::WorldBuilder::Configuration::MapScriptHandler+0x18ec0>
    0x2d5dc80: add    rax,0x10
    0x2d5dc84: mov    QWORD PTR [rbx],rax
    0x2d5dc87: pop    rbx
    0x2d5dc88: ret
    */
    xp2::unimplemented(0x2d5dc70);
}

// XP2 pending 0x2d5dcd0
bool MapScriptHandler::Validate(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d5dcd0: push   rax
    0x2d5dcd1: mov    rdi,rsi
    0x2d5dcd4: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d5dcd9: cmp    eax,0x6ced5ca0
    0x2d5dcde: sete   al
    0x2d5dce1: pop    rcx
    0x2d5dce2: ret
    */
    xp2::unimplemented(0x2d5dcd0);
}

// XP2 pending 0x2d5dcf0
bool MapScriptHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d5dcf0: push   r15
    0x2d5dcf2: push   r14
    0x2d5dcf4: push   rbx
    0x2d5dcf5: sub    rsp,0x530
    0x2d5dcfc: mov    r14,rdx
    0x2d5dcff: call   1ed27a0 <GameCore::Configuration::Map::GetInstance()@plt>
    0x2d5dd04: mov    r15,rax
    0x2d5dd07: lea    rbx,[rsp+0x10]
    0x2d5dd0c: mov    rdi,rbx
    0x2d5dd0f: call   1e09720 <String::Buffer<1300u, (String::Encoding)0>::Buffer()@plt>
    0x2d5dd14: lea    rdi,[rsp+0x8]
    0x2d5dd19: mov    rsi,rbx
    0x2d5dd1c: call   1e02a80 <String::Buffer<1300u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d5dd21: lea    rdi,[rsp+0x8]
    0x2d5dd26: call   1f0f770 <String::Buffer<1300u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d5dd2b: mov    rbx,rax
    0x2d5dd2e: lea    rdi,[rsp+0x10]
    0x2d5dd33: call   1f2fb20 <String::Buffer<1300u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d5dd38: mov    rdi,r15
    0x2d5dd3b: mov    rsi,rbx
    0x2d5dd3e: mov    edx,eax
    0x2d5dd40: call   1f4d3c0 <GameCore::Configuration::Map::Instance::GetScript(char*, unsigned int) const@plt>
    0x2d5dd45: lea    rdi,[rsp+0x8]
    0x2d5dd4a: call   1e67610 <String::Buffer<1300u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d5dd4f: lea    rdi,[rsp+0x10]
    0x2d5dd54: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d5dd59: mov    rdi,r14
    0x2d5dd5c: mov    rsi,rax
    0x2d5dd5f: call   1fa4a80 <GameCore::WorldBuilder::ValueEntry::SetValue(char const*)@plt>
    0x2d5dd64: lea    rdi,[rsp+0x10]
    0x2d5dd69: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d5dd6e: mov    al,0x1
    0x2d5dd70: add    rsp,0x530
    0x2d5dd77: pop    rbx
    0x2d5dd78: pop    r14
    0x2d5dd7a: pop    r15
    0x2d5dd7c: ret
    0x2d5dd7d: mov    rbx,rax
    0x2d5dd80: lea    rdi,[rsp+0x8]
    0x2d5dd85: call   1e67610 <String::Buffer<1300u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d5dd8a: jmp    2d5dd8f
    0x2d5dd8c: mov    rbx,rax
    0x2d5dd8f: lea    rdi,[rsp+0x10]
    0x2d5dd94: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d5dd99: mov    rdi,rbx
    0x2d5dd9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5dcf0);
}

// XP2 pending 0x2d5ddb0
bool MapScriptHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue) {
    /* XP2 assembly
    0x2d5ddb0: push   rbx
    0x2d5ddb1: mov    rdi,rdx
    0x2d5ddb4: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d5ddb9: mov    rdi,rax
    0x2d5ddbc: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2d5ddc1: mov    rbx,rax
    0x2d5ddc4: call   1f6c260 <GameCore::Configuration::Map::EditInstance()@plt>
    0x2d5ddc9: mov    rdi,rax
    0x2d5ddcc: mov    rsi,rbx
    0x2d5ddcf: call   1ec1b30 <GameCore::Configuration::Map::Instance::SetScript(char const*)@plt>
    0x2d5ddd4: mov    al,0x1
    0x2d5ddd6: pop    rbx
    0x2d5ddd7: ret
    */
    xp2::unimplemented(0x2d5ddb0);
}

// XP2 pending 0x2d5de70
MapScriptHandler::~MapScriptHandler() {
    /* XP2 assembly
    0x2d5de70: push   rbx
    0x2d5de71: mov    rbx,rdi
    0x2d5de74: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d5de79: mov    rdi,rbx
    0x2d5de7c: pop    rbx
    0x2d5de7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5de70);
}

} // namespace xp2::GameCore::WorldBuilder::Configuration

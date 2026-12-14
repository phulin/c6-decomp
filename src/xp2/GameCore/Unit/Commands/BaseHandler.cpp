#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7d0c0
BaseHandler::BaseHandler() {
    /* XP2 assembly
    0x2d7d0c0: mov    rax,QWORD PTR [rip+0xd8c679]        # 3b09740 <vtable for GameCore::Unit::Commands::BaseHandler+0xdbc8>
    0x2d7d0c7: add    rax,0x10
    0x2d7d0cb: mov    QWORD PTR [rdi],rax
    0x2d7d0ce: ret
    */
    xp2::unimplemented(0x2d7d0c0);
}

// XP2 pending 0x2d7d1c0
// XP2 pending 0x2d7e940
BaseHandler::~BaseHandler() {
    /* XP2 assembly
    0x2d7d1c0: ret
    */
    /* XP2 assembly
    0x2d7e940: ud2
    */
    xp2::unimplemented(0x2d7d1c0);
}

// XP2 pending 0x2d7e880
xp2::Type<"Localization::String"> BaseHandler::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d7e880: push   r15
    0x2d7e882: push   r14
    0x2d7e884: push   rbx
    0x2d7e885: sub    rsp,0x80
    0x2d7e88c: mov    rbx,rsi
    0x2d7e88f: mov    r15,rdi
    0x2d7e892: call   1eeb740 <Localization::String::String()@plt>
    0x2d7e897: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d7e89c: mov    esi,DWORD PTR [rbx+0xc]
    0x2d7e89f: mov    rdi,rax
    0x2d7e8a2: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d7e8a7: test   rax,rax
    0x2d7e8aa: je     2d7e8d2
    0x2d7e8ac: mov    rdi,rax
    0x2d7e8af: call   1e67e10 <GameCore::Definition::UnitCommand::GetHelp() const@plt>
    0x2d7e8b4: mov    rdi,rsp
    0x2d7e8b7: mov    rsi,rax
    0x2d7e8ba: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d7e8bf: mov    rsi,rsp
    0x2d7e8c2: mov    rdi,r15
    0x2d7e8c5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2d7e8ca: mov    rdi,rsp
    0x2d7e8cd: call   1e2f960 <Localization::String::~String()@plt>
    0x2d7e8d2: mov    rax,r15
    0x2d7e8d5: add    rsp,0x80
    0x2d7e8dc: pop    rbx
    0x2d7e8dd: pop    r14
    0x2d7e8df: pop    r15
    0x2d7e8e1: ret
    0x2d7e8e2: mov    r14,rax
    0x2d7e8e5: mov    rdi,rsp
    0x2d7e8e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2d7e8ed: jmp    2d7e8f4
    0x2d7e8ef: jmp    2d7e8f1
    0x2d7e8f1: mov    r14,rax
    0x2d7e8f4: mov    rdi,r15
    0x2d7e8f7: call   1e2f960 <Localization::String::~String()@plt>
    0x2d7e8fc: mov    rdi,r14
    0x2d7e8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d7e880);
}

} // namespace xp2::GameCore::Unit::Commands

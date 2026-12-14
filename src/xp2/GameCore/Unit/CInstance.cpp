#include "xp2/GameCore/Unit/CInstance.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c12ad0
// XP2 pending 0x2c12b40
CInstance::~CInstance() {
    /* XP2 assembly
    0x2c12ad0: push   rbx
    0x2c12ad1: mov    rbx,rdi
    0x2c12ad4: mov    rax,QWORD PTR [rip+0xf0289d]        # 3b15378 <vtable for GameCore::Unit::CInstance+0x30268>
    0x2c12adb: add    rax,0x10
    0x2c12adf: mov    QWORD PTR [rbx],rax
    0x2c12ae2: lea    rdi,[rbx+0x2e0]
    0x2c12ae9: call   1ea5f00 <FAutoVariable<bool, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12aee: lea    rdi,[rbx+0x2c8]
    0x2c12af5: call   1ea5f00 <FAutoVariable<bool, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12afa: lea    rdi,[rbx+0x2b0]
    0x2c12b01: call   1ea5f00 <FAutoVariable<bool, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b06: lea    rdi,[rbx+0x298]
    0x2c12b0d: call   1ea6230 <FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b12: lea    rdi,[rbx+0x280]
    0x2c12b19: call   1e67a10 <FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b1e: lea    rdi,[rbx+0x268]
    0x2c12b25: call   1fa2c60 <FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b2a: mov    rdi,rbx
    0x2c12b2d: pop    rbx
    0x2c12b2e: jmp    1ee6340 <GameCore::Unit::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2c12b40: ud2
    */
    xp2::unimplemented(0x2c12ad0);
}

} // namespace xp2::GameCore::Unit

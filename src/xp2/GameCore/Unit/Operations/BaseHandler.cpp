#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d95600
BaseHandler::BaseHandler() {
    /* XP2 assembly
    0x2d95600: mov    rax,QWORD PTR [rip+0xd81bd9]        # 3b171e0 <vtable for GameCore::Unit::Operations::BaseHandler+0x19398>
    0x2d95607: add    rax,0x10
    0x2d9560b: mov    QWORD PTR [rdi],rax
    0x2d9560e: ret
    */
    xp2::unimplemented(0x2d95600);
}

// XP2 pending 0x2d95620
// XP2 pending 0x2d96880
BaseHandler::~BaseHandler() {
    /* XP2 assembly
    0x2d95620: ret
    */
    /* XP2 assembly
    0x2d96880: ud2
    */
    xp2::unimplemented(0x2d95620);
}

// XP2 pending 0x2d96840
xp2::Type<"Localization::String"> BaseHandler::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d96840: push   rbx
    0x2d96841: mov    rbx,rdi
    0x2d96844: lea    rsi,[rip+0x66507]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2d9684b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d96850: mov    rax,rbx
    0x2d96853: pop    rbx
    0x2d96854: ret
    */
    xp2::unimplemented(0x2d96840);
}

// XP2 pending 0x2d96860
xp2::Type<"Localization::String"> BaseHandler::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2d96860: push   rbx
    0x2d96861: mov    rbx,rdi
    0x2d96864: lea    rsi,[rip+0x664e7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2d9686b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d96870: mov    rax,rbx
    0x2d96873: pop    rbx
    0x2d96874: ret
    */
    xp2::unimplemented(0x2d96860);
}

} // namespace xp2::GameCore::Unit::Operations

#include "xp2/GameCore/Message/functions.hpp"

namespace xp2::GameCore::Message {

// XP2 pending 0x1fd02f0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::CityManager * object, xp2::Type<"void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x1fd02f0: push   rbx
    0x1fd02f1: sub    rsp,0x30
    0x1fd02f5: mov    rbx,rdi
    0x1fd02f8: mov    QWORD PTR [rsp+0x18],rsi
    0x1fd02fd: mov    QWORD PTR [rsp+0x20],rdx
    0x1fd0302: mov    QWORD PTR [rsp+0x28],rcx
    0x1fd0307: mov    rax,QWORD PTR [rsp+0x28]
    0x1fd030c: mov    QWORD PTR [rsp+0x10],rax
    0x1fd0311: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fd0316: movups XMMWORD PTR [rsp],xmm0
    0x1fd031a: call   1e53a50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager*, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager*, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x1fd031f: mov    rax,rbx
    0x1fd0322: add    rsp,0x30
    0x1fd0326: pop    rbx
    0x1fd0327: ret
    */
    xp2::unimplemented(0x1fd02f0);
}

// XP2 pending 0x1fd0390
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::CityManager * object, xp2::Type<"bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x1fd0390: push   rbx
    0x1fd0391: sub    rsp,0x30
    0x1fd0395: mov    rbx,rdi
    0x1fd0398: mov    QWORD PTR [rsp+0x18],rsi
    0x1fd039d: mov    QWORD PTR [rsp+0x20],rdx
    0x1fd03a2: mov    QWORD PTR [rsp+0x28],rcx
    0x1fd03a7: mov    rax,QWORD PTR [rsp+0x28]
    0x1fd03ac: mov    QWORD PTR [rsp+0x10],rax
    0x1fd03b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fd03b6: movups XMMWORD PTR [rsp],xmm0
    0x1fd03ba: call   1f95580 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager*, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager*, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x1fd03bf: mov    rax,rbx
    0x1fd03c2: add    rsp,0x30
    0x1fd03c6: pop    rbx
    0x1fd03c7: ret
    */
    xp2::unimplemented(0x1fd0390);
}

// XP2 pending 0x1fd0430
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::CityManager * object, xp2::Type<"void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x1fd0430: push   rbx
    0x1fd0431: sub    rsp,0x30
    0x1fd0435: mov    rbx,rdi
    0x1fd0438: mov    QWORD PTR [rsp+0x18],rsi
    0x1fd043d: mov    QWORD PTR [rsp+0x20],rdx
    0x1fd0442: mov    QWORD PTR [rsp+0x28],rcx
    0x1fd0447: mov    rax,QWORD PTR [rsp+0x28]
    0x1fd044c: mov    QWORD PTR [rsp+0x10],rax
    0x1fd0451: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fd0456: movups XMMWORD PTR [rsp],xmm0
    0x1fd045a: call   1ecef40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager*, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager*, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x1fd045f: mov    rax,rbx
    0x1fd0462: add    rsp,0x30
    0x1fd0466: pop    rbx
    0x1fd0467: ret
    */
    xp2::unimplemented(0x1fd0430);
}

// XP2 pending 0x1fd0510
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::CityManager * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x1fd0510: push   rbx
    0x1fd0511: sub    rsp,0x30
    0x1fd0515: mov    rbx,rdi
    0x1fd0518: mov    QWORD PTR [rsp+0x18],rsi
    0x1fd051d: mov    QWORD PTR [rsp+0x20],rdx
    0x1fd0522: mov    QWORD PTR [rsp+0x28],rcx
    0x1fd0527: mov    rax,QWORD PTR [rsp+0x28]
    0x1fd052c: mov    QWORD PTR [rsp+0x10],rax
    0x1fd0531: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fd0536: movups XMMWORD PTR [rsp],xmm0
    0x1fd053a: call   1f80360 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x1fd053f: mov    rax,rbx
    0x1fd0542: add    rsp,0x30
    0x1fd0546: pop    rbx
    0x1fd0547: ret
    */
    xp2::unimplemented(0x1fd0510);
}

// XP2 pending 0x1fe4010
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::CityBuild * object, xp2::Type<"bool (GameCore::AI::CityBuild::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::CityBuild, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x1fe4010: push   rbx
    0x1fe4011: sub    rsp,0x30
    0x1fe4015: mov    rbx,rdi
    0x1fe4018: mov    QWORD PTR [rsp+0x18],rsi
    0x1fe401d: mov    QWORD PTR [rsp+0x20],rdx
    0x1fe4022: mov    QWORD PTR [rsp+0x28],rcx
    0x1fe4027: mov    rax,QWORD PTR [rsp+0x28]
    0x1fe402c: mov    QWORD PTR [rsp+0x10],rax
    0x1fe4031: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fe4036: movups XMMWORD PTR [rsp],xmm0
    0x1fe403a: call   1e07980 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::CityBuild, bool, GameCore::AI::Control::Handle&>(GameCore::AI::CityBuild*, bool (GameCore::AI::CityBuild::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityBuild, bool, GameCore::AI::Control::Handle&>(GameCore::AI::CityBuild*, bool (GameCore::AI::CityBuild::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x1fe403f: mov    rax,rbx
    0x1fe4042: add    rsp,0x30
    0x1fe4046: pop    rbx
    0x1fe4047: ret
    */
    xp2::unimplemented(0x1fe4010);
}

// XP2 pending 0x1fe40b0
xp2::Type<"std::__1::function<void (GameCore::DistrictTypes)>"> Slot(GameCore::AI::CityBuild * object, xp2::Type<"void (GameCore::AI::CityBuild::*)(GameCore::DistrictTypes)"> method, xp2::Specialization<"GameCore::AI::CityBuild, void, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x1fe40b0: push   rbx
    0x1fe40b1: sub    rsp,0x30
    0x1fe40b5: mov    rbx,rdi
    0x1fe40b8: mov    QWORD PTR [rsp+0x18],rsi
    0x1fe40bd: mov    QWORD PTR [rsp+0x20],rdx
    0x1fe40c2: mov    QWORD PTR [rsp+0x28],rcx
    0x1fe40c7: mov    rax,QWORD PTR [rsp+0x28]
    0x1fe40cc: mov    QWORD PTR [rsp+0x10],rax
    0x1fe40d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fe40d6: movups XMMWORD PTR [rsp],xmm0
    0x1fe40da: call   1e6bcc0 <std::__1::function<void (GameCore::DistrictTypes)>::function<GameCore::Message::Slot<GameCore::AI::CityBuild, void, GameCore::DistrictTypes>(GameCore::AI::CityBuild*, void (GameCore::AI::CityBuild::*)(GameCore::DistrictTypes))::{lambda(GameCore::DistrictTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityBuild, void, GameCore::DistrictTypes>(GameCore::AI::CityBuild*, void (GameCore::AI::CityBuild::*)(GameCore::DistrictTypes))::{lambda(GameCore::DistrictTypes)#1})@plt>
    0x1fe40df: mov    rax,rbx
    0x1fe40e2: add    rsp,0x30
    0x1fe40e6: pop    rbx
    0x1fe40e7: ret
    */
    xp2::unimplemented(0x1fe40b0);
}

// XP2 pending 0x1fe4150
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes)>"> Slot(GameCore::AI::CityBuild * object, xp2::Type<"void (GameCore::AI::CityBuild::*)(GameCore::City::Instance *, GameCore::BuildingTypes)"> method, xp2::Specialization<"GameCore::AI::CityBuild, void, GameCore::City::Instance *, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x1fe4150: push   rbx
    0x1fe4151: sub    rsp,0x30
    0x1fe4155: mov    rbx,rdi
    0x1fe4158: mov    QWORD PTR [rsp+0x18],rsi
    0x1fe415d: mov    QWORD PTR [rsp+0x20],rdx
    0x1fe4162: mov    QWORD PTR [rsp+0x28],rcx
    0x1fe4167: mov    rax,QWORD PTR [rsp+0x28]
    0x1fe416c: mov    QWORD PTR [rsp+0x10],rax
    0x1fe4171: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x1fe4176: movups XMMWORD PTR [rsp],xmm0
    0x1fe417a: call   1e43320 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::function<GameCore::Message::Slot<GameCore::AI::CityBuild, void, GameCore::City::Instance*, GameCore::BuildingTypes>(GameCore::AI::CityBuild*, void (GameCore::AI::CityBuild::*)(GameCore::City::Instance*, GameCore::BuildingTypes))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityBuild, void, GameCore::City::Instance*, GameCore::BuildingTypes>(GameCore::AI::CityBuild*, void (GameCore::AI::CityBuild::*)(GameCore::City::Instance*, GameCore::BuildingTypes))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes)#1})@plt>
    0x1fe417f: mov    rax,rbx
    0x1fe4182: add    rsp,0x30
    0x1fe4186: pop    rbx
    0x1fe4187: ret
    */
    xp2::unimplemented(0x1fe4150);
}

// XP2 pending 0x200da10
xp2::Type<"std::__1::function<void (GameCore::BuildingTypes, unsigned int)>"> Slot(GameCore::AI::Control::UnitRequestContract * object, xp2::Type<"void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::BuildingTypes, unsigned int)"> method, xp2::Specialization<"GameCore::AI::Control::UnitRequestContract, void, GameCore::BuildingTypes, unsigned int">) {
    /* XP2 assembly
    0x200da10: push   rbx
    0x200da11: sub    rsp,0x30
    0x200da15: mov    rbx,rdi
    0x200da18: mov    QWORD PTR [rsp+0x18],rsi
    0x200da1d: mov    QWORD PTR [rsp+0x20],rdx
    0x200da22: mov    QWORD PTR [rsp+0x28],rcx
    0x200da27: mov    rax,QWORD PTR [rsp+0x28]
    0x200da2c: mov    QWORD PTR [rsp+0x10],rax
    0x200da31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x200da36: movups XMMWORD PTR [rsp],xmm0
    0x200da3a: call   1eb36f0 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::function<GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::BuildingTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::BuildingTypes, unsigned int))::{lambda(GameCore::BuildingTypes, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::BuildingTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::BuildingTypes, unsigned int))::{lambda(GameCore::BuildingTypes, unsigned int)#1})@plt>
    0x200da3f: mov    rax,rbx
    0x200da42: add    rsp,0x30
    0x200da46: pop    rbx
    0x200da47: ret
    */
    xp2::unimplemented(0x200da10);
}

// XP2 pending 0x200dac0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, unsigned int)>"> Slot(GameCore::AI::Control::UnitRequestContract * object, xp2::Type<"void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::Unit::Instance *, unsigned int)"> method, xp2::Specialization<"GameCore::AI::Control::UnitRequestContract, void, GameCore::Unit::Instance *, unsigned int">) {
    /* XP2 assembly
    0x200dac0: push   rbx
    0x200dac1: sub    rsp,0x30
    0x200dac5: mov    rbx,rdi
    0x200dac8: mov    QWORD PTR [rsp+0x18],rsi
    0x200dacd: mov    QWORD PTR [rsp+0x20],rdx
    0x200dad2: mov    QWORD PTR [rsp+0x28],rcx
    0x200dad7: mov    rax,QWORD PTR [rsp+0x28]
    0x200dadc: mov    QWORD PTR [rsp+0x10],rax
    0x200dae1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x200dae6: movups XMMWORD PTR [rsp],xmm0
    0x200daea: call   1f8e180 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::function<GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::Unit::Instance*, unsigned int))::{lambda(GameCore::Unit::Instance*, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::Unit::Instance*, unsigned int))::{lambda(GameCore::Unit::Instance*, unsigned int)#1})@plt>
    0x200daef: mov    rax,rbx
    0x200daf2: add    rsp,0x30
    0x200daf6: pop    rbx
    0x200daf7: ret
    */
    xp2::unimplemented(0x200dac0);
}

// XP2 pending 0x200db70
xp2::Type<"std::__1::function<void (GameCore::DistrictTypes, unsigned int)>"> Slot(GameCore::AI::Control::UnitRequestContract * object, xp2::Type<"void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::DistrictTypes, unsigned int)"> method, xp2::Specialization<"GameCore::AI::Control::UnitRequestContract, void, GameCore::DistrictTypes, unsigned int">) {
    /* XP2 assembly
    0x200db70: push   rbx
    0x200db71: sub    rsp,0x30
    0x200db75: mov    rbx,rdi
    0x200db78: mov    QWORD PTR [rsp+0x18],rsi
    0x200db7d: mov    QWORD PTR [rsp+0x20],rdx
    0x200db82: mov    QWORD PTR [rsp+0x28],rcx
    0x200db87: mov    rax,QWORD PTR [rsp+0x28]
    0x200db8c: mov    QWORD PTR [rsp+0x10],rax
    0x200db91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x200db96: movups XMMWORD PTR [rsp],xmm0
    0x200db9a: call   1ee5190 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::function<GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::DistrictTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::DistrictTypes, unsigned int))::{lambda(GameCore::DistrictTypes, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::DistrictTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::DistrictTypes, unsigned int))::{lambda(GameCore::DistrictTypes, unsigned int)#1})@plt>
    0x200db9f: mov    rax,rbx
    0x200dba2: add    rsp,0x30
    0x200dba6: pop    rbx
    0x200dba7: ret
    */
    xp2::unimplemented(0x200db70);
}

// XP2 pending 0x201ffc0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *)>"> Slot(GameCore::AI::Control::Manager * object, xp2::Type<"void (GameCore::AI::Control::Manager::*)(GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::AI::Control::Manager, void, GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x201ffc0: push   rbx
    0x201ffc1: sub    rsp,0x30
    0x201ffc5: mov    rbx,rdi
    0x201ffc8: mov    QWORD PTR [rsp+0x18],rsi
    0x201ffcd: mov    QWORD PTR [rsp+0x20],rdx
    0x201ffd2: mov    QWORD PTR [rsp+0x28],rcx
    0x201ffd7: mov    rax,QWORD PTR [rsp+0x28]
    0x201ffdc: mov    QWORD PTR [rsp+0x10],rax
    0x201ffe1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x201ffe6: movups XMMWORD PTR [rsp],xmm0
    0x201ffea: call   1e61c80 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::Unit::Instance*>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::Unit::Instance*))::{lambda(GameCore::Unit::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::Unit::Instance*>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::Unit::Instance*))::{lambda(GameCore::Unit::Instance*)#1})@plt>
    0x201ffef: mov    rax,rbx
    0x201fff2: add    rsp,0x30
    0x201fff6: pop    rbx
    0x201fff7: ret
    */
    xp2::unimplemented(0x201ffc0);
}

// XP2 pending 0x2020040
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes)>"> Slot(GameCore::AI::Control::Manager * object, xp2::Type<"void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::AI::Control::Manager, void, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2020040: push   rbx
    0x2020041: sub    rsp,0x30
    0x2020045: mov    rbx,rdi
    0x2020048: mov    QWORD PTR [rsp+0x18],rsi
    0x202004d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020052: mov    QWORD PTR [rsp+0x28],rcx
    0x2020057: mov    rax,QWORD PTR [rsp+0x28]
    0x202005c: mov    QWORD PTR [rsp+0x10],rax
    0x2020061: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020066: movups XMMWORD PTR [rsp],xmm0
    0x202006a: call   1fb32b0 <std::__1::function<void (GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::PlayerTypes>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::PlayerTypes>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1})@plt>
    0x202006f: mov    rax,rbx
    0x2020072: add    rsp,0x30
    0x2020076: pop    rbx
    0x2020077: ret
    */
    xp2::unimplemented(0x2020040);
}

// XP2 pending 0x20200f0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::CityManager & object, xp2::Type<"void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::CityManager, GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20200f0: push   rbx
    0x20200f1: sub    rsp,0x30
    0x20200f5: mov    rbx,rdi
    0x20200f8: mov    QWORD PTR [rsp+0x18],rsi
    0x20200fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2020102: mov    QWORD PTR [rsp+0x28],rcx
    0x2020107: mov    rax,QWORD PTR [rsp+0x28]
    0x202010c: mov    QWORD PTR [rsp+0x10],rax
    0x2020111: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020116: movups XMMWORD PTR [rsp],xmm0
    0x202011a: call   1ed9600 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager&, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager&, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202011f: mov    rax,rbx
    0x2020122: add    rsp,0x30
    0x2020126: pop    rbx
    0x2020127: ret
    */
    xp2::unimplemented(0x20200f0);
}

// XP2 pending 0x2020130
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::Barbarian::Manager & object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020130: push   rbx
    0x2020131: sub    rsp,0x30
    0x2020135: mov    rbx,rdi
    0x2020138: mov    QWORD PTR [rsp+0x18],rsi
    0x202013d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020142: mov    QWORD PTR [rsp+0x28],rcx
    0x2020147: mov    rax,QWORD PTR [rsp+0x28]
    0x202014c: mov    QWORD PTR [rsp+0x10],rax
    0x2020151: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020156: movups XMMWORD PTR [rsp],xmm0
    0x202015a: call   1f3c3c0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager&, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager&, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202015f: mov    rax,rbx
    0x2020162: add    rsp,0x30
    0x2020166: pop    rbx
    0x2020167: ret
    */
    xp2::unimplemented(0x2020130);
}

// XP2 pending 0x2020170
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::FreeCities::Manager & object, xp2::Type<"void (GameCore::FreeCities::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, GameCore::FreeCities::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020170: push   rbx
    0x2020171: sub    rsp,0x30
    0x2020175: mov    rbx,rdi
    0x2020178: mov    QWORD PTR [rsp+0x18],rsi
    0x202017d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020182: mov    QWORD PTR [rsp+0x28],rcx
    0x2020187: mov    rax,QWORD PTR [rsp+0x28]
    0x202018c: mov    QWORD PTR [rsp+0x10],rax
    0x2020191: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020196: movups XMMWORD PTR [rsp],xmm0
    0x202019a: call   1f235e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::FreeCities::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::FreeCities::Manager&, void (GameCore::FreeCities::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::FreeCities::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::FreeCities::Manager&, void (GameCore::FreeCities::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202019f: mov    rax,rbx
    0x20201a2: add    rsp,0x30
    0x20201a6: pop    rbx
    0x20201a7: ret
    */
    xp2::unimplemented(0x2020170);
}

// XP2 pending 0x20201b0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::BehaviorTree::Manager & object, xp2::Type<"void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20201b0: push   rbx
    0x20201b1: sub    rsp,0x30
    0x20201b5: mov    rbx,rdi
    0x20201b8: mov    QWORD PTR [rsp+0x18],rsi
    0x20201bd: mov    QWORD PTR [rsp+0x20],rdx
    0x20201c2: mov    QWORD PTR [rsp+0x28],rcx
    0x20201c7: mov    rax,QWORD PTR [rsp+0x28]
    0x20201cc: mov    QWORD PTR [rsp+0x10],rax
    0x20201d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20201d6: movups XMMWORD PTR [rsp],xmm0
    0x20201da: call   1e04640 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20201df: mov    rax,rbx
    0x20201e2: add    rsp,0x30
    0x20201e6: pop    rbx
    0x20201e7: ret
    */
    xp2::unimplemented(0x20201b0);
}

// XP2 pending 0x20201f0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Planning::Manager & object, xp2::Type<"void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Planning::Manager, GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20201f0: push   rbx
    0x20201f1: sub    rsp,0x30
    0x20201f5: mov    rbx,rdi
    0x20201f8: mov    QWORD PTR [rsp+0x18],rsi
    0x20201fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2020202: mov    QWORD PTR [rsp+0x28],rcx
    0x2020207: mov    rax,QWORD PTR [rsp+0x28]
    0x202020c: mov    QWORD PTR [rsp+0x10],rax
    0x2020211: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020216: movups XMMWORD PTR [rsp],xmm0
    0x202021a: call   1e061b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Planning::Manager, GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager&, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Planning::Manager, GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager&, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202021f: mov    rax,rbx
    0x2020222: add    rsp,0x30
    0x2020226: pop    rbx
    0x2020227: ret
    */
    xp2::unimplemented(0x20201f0);
}

// XP2 pending 0x2020240
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Diplomatic & object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020240: push   rbx
    0x2020241: sub    rsp,0x30
    0x2020245: mov    rbx,rdi
    0x2020248: mov    QWORD PTR [rsp+0x18],rsi
    0x202024d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020252: mov    QWORD PTR [rsp+0x28],rcx
    0x2020257: mov    rax,QWORD PTR [rsp+0x28]
    0x202025c: mov    QWORD PTR [rsp+0x10],rax
    0x2020261: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020266: movups XMMWORD PTR [rsp],xmm0
    0x202026a: call   1e50e30 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic&, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic&, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202026f: mov    rax,rbx
    0x2020272: add    rsp,0x30
    0x2020276: pop    rbx
    0x2020277: ret
    */
    xp2::unimplemented(0x2020240);
}

// XP2 pending 0x2020290
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Religious & object, xp2::Type<"void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Religious, GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020290: push   rbx
    0x2020291: sub    rsp,0x30
    0x2020295: mov    rbx,rdi
    0x2020298: mov    QWORD PTR [rsp+0x18],rsi
    0x202029d: mov    QWORD PTR [rsp+0x20],rdx
    0x20202a2: mov    QWORD PTR [rsp+0x28],rcx
    0x20202a7: mov    rax,QWORD PTR [rsp+0x28]
    0x20202ac: mov    QWORD PTR [rsp+0x10],rax
    0x20202b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20202b6: movups XMMWORD PTR [rsp],xmm0
    0x20202ba: call   1f61900 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious&, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious&, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20202bf: mov    rax,rbx
    0x20202c2: add    rsp,0x30
    0x20202c6: pop    rbx
    0x20202c7: ret
    */
    xp2::unimplemented(0x2020290);
}

// XP2 pending 0x20202d0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Targets & object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Targets, GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20202d0: push   rbx
    0x20202d1: sub    rsp,0x30
    0x20202d5: mov    rbx,rdi
    0x20202d8: mov    QWORD PTR [rsp+0x18],rsi
    0x20202dd: mov    QWORD PTR [rsp+0x20],rdx
    0x20202e2: mov    QWORD PTR [rsp+0x28],rcx
    0x20202e7: mov    rax,QWORD PTR [rsp+0x28]
    0x20202ec: mov    QWORD PTR [rsp+0x10],rax
    0x20202f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20202f6: movups XMMWORD PTR [rsp],xmm0
    0x20202fa: call   1eec9e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets&, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets&, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20202ff: mov    rax,rbx
    0x2020302: add    rsp,0x30
    0x2020306: pop    rbx
    0x2020307: ret
    */
    xp2::unimplemented(0x20202d0);
}

// XP2 pending 0x2020320
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::GrandStrategic & object, xp2::Type<"void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020320: push   rbx
    0x2020321: sub    rsp,0x30
    0x2020325: mov    rbx,rdi
    0x2020328: mov    QWORD PTR [rsp+0x18],rsi
    0x202032d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020332: mov    QWORD PTR [rsp+0x28],rcx
    0x2020337: mov    rax,QWORD PTR [rsp+0x28]
    0x202033c: mov    QWORD PTR [rsp+0x10],rax
    0x2020341: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020346: movups XMMWORD PTR [rsp],xmm0
    0x202034a: call   1ed8190 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic&, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic&, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202034f: mov    rax,rbx
    0x2020352: add    rsp,0x30
    0x2020356: pop    rbx
    0x2020357: ret
    */
    xp2::unimplemented(0x2020320);
}

// XP2 pending 0x2020360
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Governors & object, xp2::Type<"void (GameCore::AI::Governors::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Governors, GameCore::AI::Governors, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020360: push   rbx
    0x2020361: sub    rsp,0x30
    0x2020365: mov    rbx,rdi
    0x2020368: mov    QWORD PTR [rsp+0x18],rsi
    0x202036d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020372: mov    QWORD PTR [rsp+0x28],rcx
    0x2020377: mov    rax,QWORD PTR [rsp+0x28]
    0x202037c: mov    QWORD PTR [rsp+0x10],rax
    0x2020381: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020386: movups XMMWORD PTR [rsp],xmm0
    0x202038a: call   1f3fd60 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::Governors, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Governors&, void (GameCore::AI::Governors::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::Governors, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Governors&, void (GameCore::AI::Governors::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202038f: mov    rax,rbx
    0x2020392: add    rsp,0x30
    0x2020396: pop    rbx
    0x2020397: ret
    */
    xp2::unimplemented(0x2020360);
}

// XP2 pending 0x20203a0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Research & object, xp2::Type<"void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Research, GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20203a0: push   rbx
    0x20203a1: sub    rsp,0x30
    0x20203a5: mov    rbx,rdi
    0x20203a8: mov    QWORD PTR [rsp+0x18],rsi
    0x20203ad: mov    QWORD PTR [rsp+0x20],rdx
    0x20203b2: mov    QWORD PTR [rsp+0x28],rcx
    0x20203b7: mov    rax,QWORD PTR [rsp+0x28]
    0x20203bc: mov    QWORD PTR [rsp+0x10],rax
    0x20203c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20203c6: movups XMMWORD PTR [rsp],xmm0
    0x20203ca: call   1e236f0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research&, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research&, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20203cf: mov    rax,rbx
    0x20203d2: add    rsp,0x30
    0x20203d6: pop    rbx
    0x20203d7: ret
    */
    xp2::unimplemented(0x20203a0);
}

// XP2 pending 0x20203e0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Economic & object, xp2::Type<"void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Economic, GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20203e0: push   rbx
    0x20203e1: sub    rsp,0x30
    0x20203e5: mov    rbx,rdi
    0x20203e8: mov    QWORD PTR [rsp+0x18],rsi
    0x20203ed: mov    QWORD PTR [rsp+0x20],rdx
    0x20203f2: mov    QWORD PTR [rsp+0x28],rcx
    0x20203f7: mov    rax,QWORD PTR [rsp+0x28]
    0x20203fc: mov    QWORD PTR [rsp+0x10],rax
    0x2020401: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020406: movups XMMWORD PTR [rsp],xmm0
    0x202040a: call   1f6bd10 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic&, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic&, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202040f: mov    rax,rbx
    0x2020412: add    rsp,0x30
    0x2020416: pop    rbx
    0x2020417: ret
    */
    xp2::unimplemented(0x20203e0);
}

// XP2 pending 0x2020420
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Espionage & object, xp2::Type<"void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Espionage, GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020420: push   rbx
    0x2020421: sub    rsp,0x30
    0x2020425: mov    rbx,rdi
    0x2020428: mov    QWORD PTR [rsp+0x18],rsi
    0x202042d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020432: mov    QWORD PTR [rsp+0x28],rcx
    0x2020437: mov    rax,QWORD PTR [rsp+0x28]
    0x202043c: mov    QWORD PTR [rsp+0x10],rax
    0x2020441: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020446: movups XMMWORD PTR [rsp],xmm0
    0x202044a: call   1ebe090 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage&, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage&, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202044f: mov    rax,rbx
    0x2020452: add    rsp,0x30
    0x2020456: pop    rbx
    0x2020457: ret
    */
    xp2::unimplemented(0x2020420);
}

// XP2 pending 0x2020460
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Homeland & object, xp2::Type<"void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020460: push   rbx
    0x2020461: sub    rsp,0x30
    0x2020465: mov    rbx,rdi
    0x2020468: mov    QWORD PTR [rsp+0x18],rsi
    0x202046d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020472: mov    QWORD PTR [rsp+0x28],rcx
    0x2020477: mov    rax,QWORD PTR [rsp+0x28]
    0x202047c: mov    QWORD PTR [rsp+0x10],rax
    0x2020481: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020486: movups XMMWORD PTR [rsp],xmm0
    0x202048a: call   1e0cdc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202048f: mov    rax,rbx
    0x2020492: add    rsp,0x30
    0x2020496: pop    rbx
    0x2020497: ret
    */
    xp2::unimplemented(0x2020460);
}

// XP2 pending 0x20204b0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::CultureAi & object, xp2::Type<"void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::CultureAi, GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20204b0: push   rbx
    0x20204b1: sub    rsp,0x30
    0x20204b5: mov    rbx,rdi
    0x20204b8: mov    QWORD PTR [rsp+0x18],rsi
    0x20204bd: mov    QWORD PTR [rsp+0x20],rdx
    0x20204c2: mov    QWORD PTR [rsp+0x28],rcx
    0x20204c7: mov    rax,QWORD PTR [rsp+0x28]
    0x20204cc: mov    QWORD PTR [rsp+0x10],rax
    0x20204d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20204d6: movups XMMWORD PTR [rsp],xmm0
    0x20204da: call   1e12730 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi&, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi&, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20204df: mov    rax,rbx
    0x20204e2: add    rsp,0x30
    0x20204e6: pop    rbx
    0x20204e7: ret
    */
    xp2::unimplemented(0x20204b0);
}

// XP2 pending 0x20204f0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Military & object, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Military, GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20204f0: push   rbx
    0x20204f1: sub    rsp,0x30
    0x20204f5: mov    rbx,rdi
    0x20204f8: mov    QWORD PTR [rsp+0x18],rsi
    0x20204fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2020502: mov    QWORD PTR [rsp+0x28],rcx
    0x2020507: mov    rax,QWORD PTR [rsp+0x28]
    0x202050c: mov    QWORD PTR [rsp+0x10],rax
    0x2020511: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020516: movups XMMWORD PTR [rsp],xmm0
    0x202051a: call   1e4b8c0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military&, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military&, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202051f: mov    rax,rbx
    0x2020522: add    rsp,0x30
    0x2020526: pop    rbx
    0x2020527: ret
    */
    xp2::unimplemented(0x20204f0);
}

// XP2 pending 0x2020530
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Tactical & object, xp2::Type<"void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2020530: push   rbx
    0x2020531: sub    rsp,0x30
    0x2020535: mov    rbx,rdi
    0x2020538: mov    QWORD PTR [rsp+0x18],rsi
    0x202053d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020542: mov    QWORD PTR [rsp+0x28],rcx
    0x2020547: mov    rax,QWORD PTR [rsp+0x28]
    0x202054c: mov    QWORD PTR [rsp+0x10],rax
    0x2020551: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020556: movups XMMWORD PTR [rsp],xmm0
    0x202055a: call   1f00660 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x202055f: mov    rax,rbx
    0x2020562: add    rsp,0x30
    0x2020566: pop    rbx
    0x2020567: ret
    */
    xp2::unimplemented(0x2020530);
}

// XP2 pending 0x20205d0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Targets & object, xp2::Type<"bool (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Targets, GameCore::AI::Targets, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x20205d0: push   rbx
    0x20205d1: sub    rsp,0x30
    0x20205d5: mov    rbx,rdi
    0x20205d8: mov    QWORD PTR [rsp+0x18],rsi
    0x20205dd: mov    QWORD PTR [rsp+0x20],rdx
    0x20205e2: mov    QWORD PTR [rsp+0x28],rcx
    0x20205e7: mov    rax,QWORD PTR [rsp+0x28]
    0x20205ec: mov    QWORD PTR [rsp+0x10],rax
    0x20205f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20205f6: movups XMMWORD PTR [rsp],xmm0
    0x20205fa: call   1e27f40 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets&, bool (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets&, bool (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x20205ff: mov    rax,rbx
    0x2020602: add    rsp,0x30
    0x2020606: pop    rbx
    0x2020607: ret
    */
    xp2::unimplemented(0x20205d0);
}

// XP2 pending 0x2020610
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::CityManager & object, xp2::Type<"bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::CityManager, GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x2020610: push   rbx
    0x2020611: sub    rsp,0x30
    0x2020615: mov    rbx,rdi
    0x2020618: mov    QWORD PTR [rsp+0x18],rsi
    0x202061d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020622: mov    QWORD PTR [rsp+0x28],rcx
    0x2020627: mov    rax,QWORD PTR [rsp+0x28]
    0x202062c: mov    QWORD PTR [rsp+0x10],rax
    0x2020631: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020636: movups XMMWORD PTR [rsp],xmm0
    0x202063a: call   1e47720 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager&, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager&, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x202063f: mov    rax,rbx
    0x2020642: add    rsp,0x30
    0x2020646: pop    rbx
    0x2020647: ret
    */
    xp2::unimplemented(0x2020610);
}

// XP2 pending 0x2020650
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::BehaviorTree::Manager & object, xp2::Type<"bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x2020650: push   rbx
    0x2020651: sub    rsp,0x30
    0x2020655: mov    rbx,rdi
    0x2020658: mov    QWORD PTR [rsp+0x18],rsi
    0x202065d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020662: mov    QWORD PTR [rsp+0x28],rcx
    0x2020667: mov    rax,QWORD PTR [rsp+0x28]
    0x202066c: mov    QWORD PTR [rsp+0x10],rax
    0x2020671: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020676: movups XMMWORD PTR [rsp],xmm0
    0x202067a: call   1e49bd0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x202067f: mov    rax,rbx
    0x2020682: add    rsp,0x30
    0x2020686: pop    rbx
    0x2020687: ret
    */
    xp2::unimplemented(0x2020650);
}

// XP2 pending 0x2020690
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Religious & object, xp2::Type<"bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Religious, GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x2020690: push   rbx
    0x2020691: sub    rsp,0x30
    0x2020695: mov    rbx,rdi
    0x2020698: mov    QWORD PTR [rsp+0x18],rsi
    0x202069d: mov    QWORD PTR [rsp+0x20],rdx
    0x20206a2: mov    QWORD PTR [rsp+0x28],rcx
    0x20206a7: mov    rax,QWORD PTR [rsp+0x28]
    0x20206ac: mov    QWORD PTR [rsp+0x10],rax
    0x20206b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20206b6: movups XMMWORD PTR [rsp],xmm0
    0x20206ba: call   1f8c670 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious&, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious&, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x20206bf: mov    rax,rbx
    0x20206c2: add    rsp,0x30
    0x20206c6: pop    rbx
    0x20206c7: ret
    */
    xp2::unimplemented(0x2020690);
}

// XP2 pending 0x20206d0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Homeland & object, xp2::Type<"bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Homeland, GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x20206d0: push   rbx
    0x20206d1: sub    rsp,0x30
    0x20206d5: mov    rbx,rdi
    0x20206d8: mov    QWORD PTR [rsp+0x18],rsi
    0x20206dd: mov    QWORD PTR [rsp+0x20],rdx
    0x20206e2: mov    QWORD PTR [rsp+0x28],rcx
    0x20206e7: mov    rax,QWORD PTR [rsp+0x28]
    0x20206ec: mov    QWORD PTR [rsp+0x10],rax
    0x20206f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20206f6: movups XMMWORD PTR [rsp],xmm0
    0x20206fa: call   1e285b0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x20206ff: mov    rax,rbx
    0x2020702: add    rsp,0x30
    0x2020706: pop    rbx
    0x2020707: ret
    */
    xp2::unimplemented(0x20206d0);
}

// XP2 pending 0x2020710
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Tactical & object, xp2::Type<"bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Tactical, GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x2020710: push   rbx
    0x2020711: sub    rsp,0x30
    0x2020715: mov    rbx,rdi
    0x2020718: mov    QWORD PTR [rsp+0x18],rsi
    0x202071d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020722: mov    QWORD PTR [rsp+0x28],rcx
    0x2020727: mov    rax,QWORD PTR [rsp+0x28]
    0x202072c: mov    QWORD PTR [rsp+0x10],rax
    0x2020731: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020736: movups XMMWORD PTR [rsp],xmm0
    0x202073a: call   1eb1b10 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x202073f: mov    rax,rbx
    0x2020742: add    rsp,0x30
    0x2020746: pop    rbx
    0x2020747: ret
    */
    xp2::unimplemented(0x2020710);
}

// XP2 pending 0x20207a0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Homeland & object, xp2::Type<"void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x20207a0: push   rbx
    0x20207a1: sub    rsp,0x30
    0x20207a5: mov    rbx,rdi
    0x20207a8: mov    QWORD PTR [rsp+0x18],rsi
    0x20207ad: mov    QWORD PTR [rsp+0x20],rdx
    0x20207b2: mov    QWORD PTR [rsp+0x28],rcx
    0x20207b7: mov    rax,QWORD PTR [rsp+0x28]
    0x20207bc: mov    QWORD PTR [rsp+0x10],rax
    0x20207c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20207c6: movups XMMWORD PTR [rsp],xmm0
    0x20207ca: call   1e4cda0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x20207cf: mov    rax,rbx
    0x20207d2: add    rsp,0x30
    0x20207d6: pop    rbx
    0x20207d7: ret
    */
    xp2::unimplemented(0x20207a0);
}

// XP2 pending 0x20207e0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Tactical & object, xp2::Type<"void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x20207e0: push   rbx
    0x20207e1: sub    rsp,0x30
    0x20207e5: mov    rbx,rdi
    0x20207e8: mov    QWORD PTR [rsp+0x18],rsi
    0x20207ed: mov    QWORD PTR [rsp+0x20],rdx
    0x20207f2: mov    QWORD PTR [rsp+0x28],rcx
    0x20207f7: mov    rax,QWORD PTR [rsp+0x28]
    0x20207fc: mov    QWORD PTR [rsp+0x10],rax
    0x2020801: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020806: movups XMMWORD PTR [rsp],xmm0
    0x202080a: call   1e372f0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x202080f: mov    rax,rbx
    0x2020812: add    rsp,0x30
    0x2020816: pop    rbx
    0x2020817: ret
    */
    xp2::unimplemented(0x20207e0);
}

// XP2 pending 0x2020820
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::BehaviorTree::Manager & object, xp2::Type<"void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x2020820: push   rbx
    0x2020821: sub    rsp,0x30
    0x2020825: mov    rbx,rdi
    0x2020828: mov    QWORD PTR [rsp+0x18],rsi
    0x202082d: mov    QWORD PTR [rsp+0x20],rdx
    0x2020832: mov    QWORD PTR [rsp+0x28],rcx
    0x2020837: mov    rax,QWORD PTR [rsp+0x28]
    0x202083c: mov    QWORD PTR [rsp+0x10],rax
    0x2020841: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2020846: movups XMMWORD PTR [rsp],xmm0
    0x202084a: call   1e86ce0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x202084f: mov    rax,rbx
    0x2020852: add    rsp,0x30
    0x2020856: pop    rbx
    0x2020857: ret
    */
    xp2::unimplemented(0x2020820);
}

// XP2 pending 0x203a500
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::CultureAi * object, xp2::Type<"void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x203a500: push   rbx
    0x203a501: sub    rsp,0x30
    0x203a505: mov    rbx,rdi
    0x203a508: mov    QWORD PTR [rsp+0x18],rsi
    0x203a50d: mov    QWORD PTR [rsp+0x20],rdx
    0x203a512: mov    QWORD PTR [rsp+0x28],rcx
    0x203a517: mov    rax,QWORD PTR [rsp+0x28]
    0x203a51c: mov    QWORD PTR [rsp+0x10],rax
    0x203a521: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x203a526: movups XMMWORD PTR [rsp],xmm0
    0x203a52a: call   1e45c50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x203a52f: mov    rax,rbx
    0x203a532: add    rsp,0x30
    0x203a536: pop    rbx
    0x203a537: ret
    */
    xp2::unimplemented(0x203a500);
}

// XP2 pending 0x203a5a0
xp2::Type<"std::__1::function<void (GameCore::CivicTypes)>"> Slot(GameCore::AI::CultureAi * object, xp2::Type<"void (GameCore::AI::CultureAi::*)(GameCore::CivicTypes)"> method, xp2::Specialization<"GameCore::AI::CultureAi, void, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x203a5a0: push   rbx
    0x203a5a1: sub    rsp,0x30
    0x203a5a5: mov    rbx,rdi
    0x203a5a8: mov    QWORD PTR [rsp+0x18],rsi
    0x203a5ad: mov    QWORD PTR [rsp+0x20],rdx
    0x203a5b2: mov    QWORD PTR [rsp+0x28],rcx
    0x203a5b7: mov    rax,QWORD PTR [rsp+0x28]
    0x203a5bc: mov    QWORD PTR [rsp+0x10],rax
    0x203a5c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x203a5c6: movups XMMWORD PTR [rsp],xmm0
    0x203a5ca: call   1f29b70 <std::__1::function<void (GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::CivicTypes>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::CivicTypes))::{lambda(GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::CivicTypes>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::CivicTypes))::{lambda(GameCore::CivicTypes)#1})@plt>
    0x203a5cf: mov    rax,rbx
    0x203a5d2: add    rsp,0x30
    0x203a5d6: pop    rbx
    0x203a5d7: ret
    */
    xp2::unimplemented(0x203a5a0);
}

// XP2 pending 0x203a5e0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::CultureAi * object, xp2::Type<"bool (GameCore::AI::CultureAi::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::CultureAi, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x203a5e0: push   rbx
    0x203a5e1: sub    rsp,0x30
    0x203a5e5: mov    rbx,rdi
    0x203a5e8: mov    QWORD PTR [rsp+0x18],rsi
    0x203a5ed: mov    QWORD PTR [rsp+0x20],rdx
    0x203a5f2: mov    QWORD PTR [rsp+0x28],rcx
    0x203a5f7: mov    rax,QWORD PTR [rsp+0x28]
    0x203a5fc: mov    QWORD PTR [rsp+0x10],rax
    0x203a601: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x203a606: movups XMMWORD PTR [rsp],xmm0
    0x203a60a: call   1f45290 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, bool, GameCore::AI::Control::Handle&>(GameCore::AI::CultureAi*, bool (GameCore::AI::CultureAi::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, bool, GameCore::AI::Control::Handle&>(GameCore::AI::CultureAi*, bool (GameCore::AI::CultureAi::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x203a60f: mov    rax,rbx
    0x203a612: add    rsp,0x30
    0x203a616: pop    rbx
    0x203a617: ret
    */
    xp2::unimplemented(0x203a5e0);
}

// XP2 pending 0x203a620
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::CultureAi * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CultureAi::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::CultureAi, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x203a620: push   rbx
    0x203a621: sub    rsp,0x30
    0x203a625: mov    rbx,rdi
    0x203a628: mov    QWORD PTR [rsp+0x18],rsi
    0x203a62d: mov    QWORD PTR [rsp+0x20],rdx
    0x203a632: mov    QWORD PTR [rsp+0x28],rcx
    0x203a637: mov    rax,QWORD PTR [rsp+0x28]
    0x203a63c: mov    QWORD PTR [rsp+0x10],rax
    0x203a641: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x203a646: movups XMMWORD PTR [rsp],xmm0
    0x203a64a: call   1f982d0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CultureAi*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CultureAi::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CultureAi*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CultureAi::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x203a64f: mov    rax,rbx
    0x203a652: add    rsp,0x30
    0x203a656: pop    rbx
    0x203a657: ret
    */
    xp2::unimplemented(0x203a620);
}

// XP2 pending 0x203a6a0
xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &)>"> Slot(GameCore::AI::CultureAi * object, xp2::Type<"void (GameCore::AI::CultureAi::*)(GameCore::Congress::Manager &)"> method, xp2::Specialization<"GameCore::AI::CultureAi, void, GameCore::Congress::Manager &">) {
    /* XP2 assembly
    0x203a6a0: push   rbx
    0x203a6a1: sub    rsp,0x30
    0x203a6a5: mov    rbx,rdi
    0x203a6a8: mov    QWORD PTR [rsp+0x18],rsi
    0x203a6ad: mov    QWORD PTR [rsp+0x20],rdx
    0x203a6b2: mov    QWORD PTR [rsp+0x28],rcx
    0x203a6b7: mov    rax,QWORD PTR [rsp+0x28]
    0x203a6bc: mov    QWORD PTR [rsp+0x10],rax
    0x203a6c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x203a6c6: movups XMMWORD PTR [rsp],xmm0
    0x203a6ca: call   1ef9080 <std::__1::function<void (GameCore::Congress::Manager&)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::Congress::Manager&>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::Congress::Manager&))::{lambda(GameCore::Congress::Manager&)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::Congress::Manager&>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::Congress::Manager&))::{lambda(GameCore::Congress::Manager&)#1})@plt>
    0x203a6cf: mov    rax,rbx
    0x203a6d2: add    rsp,0x30
    0x203a6d6: pop    rbx
    0x203a6d7: ret
    */
    xp2::unimplemented(0x203a6a0);
}

// XP2 pending 0x203a740
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> Slot(GameCore::AI::CultureAi * object, xp2::Type<"void (GameCore::AI::CultureAi::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)"> method, xp2::Specialization<"GameCore::AI::CultureAi, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int">) {
    /* XP2 assembly
    0x203a740: push   rbx
    0x203a741: sub    rsp,0x30
    0x203a745: mov    rbx,rdi
    0x203a748: mov    QWORD PTR [rsp+0x18],rsi
    0x203a74d: mov    QWORD PTR [rsp+0x20],rdx
    0x203a752: mov    QWORD PTR [rsp+0x28],rcx
    0x203a757: mov    rax,QWORD PTR [rsp+0x28]
    0x203a75c: mov    QWORD PTR [rsp+0x10],rax
    0x203a761: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x203a766: movups XMMWORD PTR [rsp],xmm0
    0x203a76a: call   1f21080 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::function<GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))::{lambda(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))::{lambda(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)#1})@plt>
    0x203a76f: mov    rax,rbx
    0x203a772: add    rsp,0x30
    0x203a776: pop    rbx
    0x203a777: ret
    */
    xp2::unimplemented(0x203a740);
}

// XP2 pending 0x206e700
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance *, GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::Player::Instance *, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x206e700: push   rbx
    0x206e701: sub    rsp,0x30
    0x206e705: mov    rbx,rdi
    0x206e708: mov    QWORD PTR [rsp+0x18],rsi
    0x206e70d: mov    QWORD PTR [rsp+0x20],rdx
    0x206e712: mov    QWORD PTR [rsp+0x28],rcx
    0x206e717: mov    rax,QWORD PTR [rsp+0x28]
    0x206e71c: mov    QWORD PTR [rsp+0x10],rax
    0x206e721: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206e726: movups XMMWORD PTR [rsp],xmm0
    0x206e72a: call   1e050e0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1})@plt>
    0x206e72f: mov    rax,rbx
    0x206e732: add    rsp,0x30
    0x206e736: pop    rbx
    0x206e737: ret
    */
    xp2::unimplemented(0x206e700);
}

// XP2 pending 0x206e7a0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool">) {
    /* XP2 assembly
    0x206e7a0: push   rbx
    0x206e7a1: sub    rsp,0x30
    0x206e7a5: mov    rbx,rdi
    0x206e7a8: mov    QWORD PTR [rsp+0x18],rsi
    0x206e7ad: mov    QWORD PTR [rsp+0x20],rdx
    0x206e7b2: mov    QWORD PTR [rsp+0x28],rcx
    0x206e7b7: mov    rax,QWORD PTR [rsp+0x28]
    0x206e7bc: mov    QWORD PTR [rsp+0x10],rax
    0x206e7c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206e7c6: movups XMMWORD PTR [rsp],xmm0
    0x206e7ca: call   1eb0eb0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1})@plt>
    0x206e7cf: mov    rax,rbx
    0x206e7d2: add    rsp,0x30
    0x206e7d6: pop    rbx
    0x206e7d7: ret
    */
    xp2::unimplemented(0x206e7a0);
}

// XP2 pending 0x206e840
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &">) {
    /* XP2 assembly
    0x206e840: push   rbx
    0x206e841: sub    rsp,0x30
    0x206e845: mov    rbx,rdi
    0x206e848: mov    QWORD PTR [rsp+0x18],rsi
    0x206e84d: mov    QWORD PTR [rsp+0x20],rdx
    0x206e852: mov    QWORD PTR [rsp+0x28],rcx
    0x206e857: mov    rax,QWORD PTR [rsp+0x28]
    0x206e85c: mov    QWORD PTR [rsp+0x10],rax
    0x206e861: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206e866: movups XMMWORD PTR [rsp],xmm0
    0x206e86a: call   1eeb6f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&))::{lambda(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&))::{lambda(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)#1})@plt>
    0x206e86f: mov    rax,rbx
    0x206e872: add    rsp,0x30
    0x206e876: pop    rbx
    0x206e877: ret
    */
    xp2::unimplemented(0x206e840);
}

// XP2 pending 0x206e8e0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &">) {
    /* XP2 assembly
    0x206e8e0: push   rbx
    0x206e8e1: sub    rsp,0x30
    0x206e8e5: mov    rbx,rdi
    0x206e8e8: mov    QWORD PTR [rsp+0x18],rsi
    0x206e8ed: mov    QWORD PTR [rsp+0x20],rdx
    0x206e8f2: mov    QWORD PTR [rsp+0x28],rcx
    0x206e8f7: mov    rax,QWORD PTR [rsp+0x28]
    0x206e8fc: mov    QWORD PTR [rsp+0x10],rax
    0x206e901: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206e906: movups XMMWORD PTR [rsp],xmm0
    0x206e90a: call   1e670c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&))::{lambda(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&))::{lambda(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)#1})@plt>
    0x206e90f: mov    rax,rbx
    0x206e912: add    rsp,0x30
    0x206e916: pop    rbx
    0x206e917: ret
    */
    xp2::unimplemented(0x206e8e0);
}

// XP2 pending 0x206e980
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x206e980: push   rbx
    0x206e981: sub    rsp,0x30
    0x206e985: mov    rbx,rdi
    0x206e988: mov    QWORD PTR [rsp+0x18],rsi
    0x206e98d: mov    QWORD PTR [rsp+0x20],rdx
    0x206e992: mov    QWORD PTR [rsp+0x28],rcx
    0x206e997: mov    rax,QWORD PTR [rsp+0x28]
    0x206e99c: mov    QWORD PTR [rsp+0x10],rax
    0x206e9a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206e9a6: movups XMMWORD PTR [rsp],xmm0
    0x206e9aa: call   1f58480 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*)#1})@plt>
    0x206e9af: mov    rax,rbx
    0x206e9b2: add    rsp,0x30
    0x206e9b6: pop    rbx
    0x206e9b7: ret
    */
    xp2::unimplemented(0x206e980);
}

// XP2 pending 0x206ea70
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int">) {
    /* XP2 assembly
    0x206ea70: push   rbx
    0x206ea71: sub    rsp,0x30
    0x206ea75: mov    rbx,rdi
    0x206ea78: mov    QWORD PTR [rsp+0x18],rsi
    0x206ea7d: mov    QWORD PTR [rsp+0x20],rdx
    0x206ea82: mov    QWORD PTR [rsp+0x28],rcx
    0x206ea87: mov    rax,QWORD PTR [rsp+0x28]
    0x206ea8c: mov    QWORD PTR [rsp+0x10],rax
    0x206ea91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206ea96: movups XMMWORD PTR [rsp],xmm0
    0x206ea9a: call   1e3fdc0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)#1})@plt>
    0x206ea9f: mov    rax,rbx
    0x206eaa2: add    rsp,0x30
    0x206eaa6: pop    rbx
    0x206eaa7: ret
    */
    xp2::unimplemented(0x206ea70);
}

// XP2 pending 0x206eb80
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(const GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, const GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x206eb80: push   rbx
    0x206eb81: sub    rsp,0x30
    0x206eb85: mov    rbx,rdi
    0x206eb88: mov    QWORD PTR [rsp+0x18],rsi
    0x206eb8d: mov    QWORD PTR [rsp+0x20],rdx
    0x206eb92: mov    QWORD PTR [rsp+0x28],rcx
    0x206eb97: mov    rax,QWORD PTR [rsp+0x28]
    0x206eb9c: mov    QWORD PTR [rsp+0x10],rax
    0x206eba1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206eba6: movups XMMWORD PTR [rsp],xmm0
    0x206ebaa: call   1f15f90 <std::__1::function<void (GameCore::Player::Instance const*)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1})@plt>
    0x206ebaf: mov    rax,rbx
    0x206ebb2: add    rsp,0x30
    0x206ebb6: pop    rbx
    0x206ebb7: ret
    */
    xp2::unimplemented(0x206eb80);
}

// XP2 pending 0x206ec20
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes">) {
    /* XP2 assembly
    0x206ec20: push   rbx
    0x206ec21: sub    rsp,0x30
    0x206ec25: mov    rbx,rdi
    0x206ec28: mov    QWORD PTR [rsp+0x18],rsi
    0x206ec2d: mov    QWORD PTR [rsp+0x20],rdx
    0x206ec32: mov    QWORD PTR [rsp+0x28],rcx
    0x206ec37: mov    rax,QWORD PTR [rsp+0x28]
    0x206ec3c: mov    QWORD PTR [rsp+0x10],rax
    0x206ec41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206ec46: movups XMMWORD PTR [rsp],xmm0
    0x206ec4a: call   1fa4be0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)#1})@plt>
    0x206ec4f: mov    rax,rbx
    0x206ec52: add    rsp,0x30
    0x206ec56: pop    rbx
    0x206ec57: ret
    */
    xp2::unimplemented(0x206ec20);
}

// XP2 pending 0x206ec80
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int">) {
    /* XP2 assembly
    0x206ec80: push   rbx
    0x206ec81: sub    rsp,0x30
    0x206ec85: mov    rbx,rdi
    0x206ec88: mov    QWORD PTR [rsp+0x18],rsi
    0x206ec8d: mov    QWORD PTR [rsp+0x20],rdx
    0x206ec92: mov    QWORD PTR [rsp+0x28],rcx
    0x206ec97: mov    rax,QWORD PTR [rsp+0x28]
    0x206ec9c: mov    QWORD PTR [rsp+0x10],rax
    0x206eca1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206eca6: movups XMMWORD PTR [rsp],xmm0
    0x206ecaa: call   1eb7450 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))::{lambda(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))::{lambda(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)#1})@plt>
    0x206ecaf: mov    rax,rbx
    0x206ecb2: add    rsp,0x30
    0x206ecb6: pop    rbx
    0x206ecb7: ret
    */
    xp2::unimplemented(0x206ec80);
}

// XP2 pending 0x206ecc0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x206ecc0: push   rbx
    0x206ecc1: sub    rsp,0x30
    0x206ecc5: mov    rbx,rdi
    0x206ecc8: mov    QWORD PTR [rsp+0x18],rsi
    0x206eccd: mov    QWORD PTR [rsp+0x20],rdx
    0x206ecd2: mov    QWORD PTR [rsp+0x28],rcx
    0x206ecd7: mov    rax,QWORD PTR [rsp+0x28]
    0x206ecdc: mov    QWORD PTR [rsp+0x10],rax
    0x206ece1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206ece6: movups XMMWORD PTR [rsp],xmm0
    0x206ecea: call   1f477e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x206ecef: mov    rax,rbx
    0x206ecf2: add    rsp,0x30
    0x206ecf6: pop    rbx
    0x206ecf7: ret
    */
    xp2::unimplemented(0x206ecc0);
}

// XP2 pending 0x206ed00
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Diplomatic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x206ed00: push   rbx
    0x206ed01: sub    rsp,0x30
    0x206ed05: mov    rbx,rdi
    0x206ed08: mov    QWORD PTR [rsp+0x18],rsi
    0x206ed0d: mov    QWORD PTR [rsp+0x20],rdx
    0x206ed12: mov    QWORD PTR [rsp+0x28],rcx
    0x206ed17: mov    rax,QWORD PTR [rsp+0x28]
    0x206ed1c: mov    QWORD PTR [rsp+0x10],rax
    0x206ed21: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206ed26: movups XMMWORD PTR [rsp],xmm0
    0x206ed2a: call   1ec4290 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Diplomatic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Diplomatic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Diplomatic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Diplomatic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x206ed2f: mov    rax,rbx
    0x206ed32: add    rsp,0x30
    0x206ed36: pop    rbx
    0x206ed37: ret
    */
    xp2::unimplemented(0x206ed00);
}

// XP2 pending 0x206eda0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"bool (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x206eda0: push   rbx
    0x206eda1: sub    rsp,0x30
    0x206eda5: mov    rbx,rdi
    0x206eda8: mov    QWORD PTR [rsp+0x18],rsi
    0x206edad: mov    QWORD PTR [rsp+0x20],rdx
    0x206edb2: mov    QWORD PTR [rsp+0x28],rcx
    0x206edb7: mov    rax,QWORD PTR [rsp+0x28]
    0x206edbc: mov    QWORD PTR [rsp+0x10],rax
    0x206edc1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206edc6: movups XMMWORD PTR [rsp],xmm0
    0x206edca: call   1f2c980 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Diplomatic*, bool (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Diplomatic*, bool (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x206edcf: mov    rax,rbx
    0x206edd2: add    rsp,0x30
    0x206edd6: pop    rbx
    0x206edd7: ret
    */
    xp2::unimplemented(0x206eda0);
}

// XP2 pending 0x206ee20
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, int)>"> Slot(GameCore::AI::Diplomatic * object, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int)"> method, xp2::Specialization<"GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int">) {
    /* XP2 assembly
    0x206ee20: push   rbx
    0x206ee21: sub    rsp,0x30
    0x206ee25: mov    rbx,rdi
    0x206ee28: mov    QWORD PTR [rsp+0x18],rsi
    0x206ee2d: mov    QWORD PTR [rsp+0x20],rdx
    0x206ee32: mov    QWORD PTR [rsp+0x28],rcx
    0x206ee37: mov    rax,QWORD PTR [rsp+0x28]
    0x206ee3c: mov    QWORD PTR [rsp+0x10],rax
    0x206ee41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x206ee46: movups XMMWORD PTR [rsp],xmm0
    0x206ee4a: call   1f146f0 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::function<GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1})@plt>
    0x206ee4f: mov    rax,rbx
    0x206ee52: add    rsp,0x30
    0x206ee56: pop    rbx
    0x206ee57: ret
    */
    xp2::unimplemented(0x206ee20);
}

// XP2 pending 0x20a0310
xp2::Type<"std::__1::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &)>"> Slot(GameCore::AI::DiplomaticSupport * object, xp2::Type<"bool (GameCore::AI::DiplomaticSupport::*)(const GameCore::Player::Instance &, const GameCore::Player::Instance &)"> method, xp2::Specialization<"GameCore::AI::DiplomaticSupport, bool, const GameCore::Player::Instance &, const GameCore::Player::Instance &">) {
    /* XP2 assembly
    0x20a0310: push   rbx
    0x20a0311: sub    rsp,0x30
    0x20a0315: mov    rbx,rdi
    0x20a0318: mov    QWORD PTR [rsp+0x18],rsi
    0x20a031d: mov    QWORD PTR [rsp+0x20],rdx
    0x20a0322: mov    QWORD PTR [rsp+0x28],rcx
    0x20a0327: mov    rax,QWORD PTR [rsp+0x28]
    0x20a032c: mov    QWORD PTR [rsp+0x10],rax
    0x20a0331: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20a0336: movups XMMWORD PTR [rsp],xmm0
    0x20a033a: call   1f4d1d0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::function<GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&)#1}, void>(GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance const&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&))::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&)#1})@plt>
    0x20a033f: mov    rax,rbx
    0x20a0342: add    rsp,0x30
    0x20a0346: pop    rbx
    0x20a0347: ret
    */
    xp2::unimplemented(0x20a0310);
}

// XP2 pending 0x20a04d0
xp2::Type<"std::__1::function<bool (GameCore::Player::Instance &, const GameCore::Player::Instance &)>"> Slot(GameCore::AI::DiplomaticSupport * object, xp2::Type<"bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance &, const GameCore::Player::Instance &)"> method, xp2::Specialization<"GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance &, const GameCore::Player::Instance &">) {
    /* XP2 assembly
    0x20a04d0: push   rbx
    0x20a04d1: sub    rsp,0x30
    0x20a04d5: mov    rbx,rdi
    0x20a04d8: mov    QWORD PTR [rsp+0x18],rsi
    0x20a04dd: mov    QWORD PTR [rsp+0x20],rdx
    0x20a04e2: mov    QWORD PTR [rsp+0x28],rcx
    0x20a04e7: mov    rax,QWORD PTR [rsp+0x28]
    0x20a04ec: mov    QWORD PTR [rsp+0x10],rax
    0x20a04f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20a04f6: movups XMMWORD PTR [rsp],xmm0
    0x20a04fa: call   1f98560 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function<GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::Message::Slot<GameCore::AI::DiplomaticSupport, bool, GameCore::Player::Instance&, GameCore::Player::Instance const&>(GameCore::AI::DiplomaticSupport*, bool (GameCore::AI::DiplomaticSupport::*)(GameCore::Player::Instance&, GameCore::Player::Instance const&))::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1})@plt>
    0x20a04ff: mov    rax,rbx
    0x20a0502: add    rsp,0x30
    0x20a0506: pop    rbx
    0x20a0507: ret
    */
    xp2::unimplemented(0x20a04d0);
}

// XP2 pending 0x20a09e0
xp2::Type<"std::__1::function<bool (const GameCore::Player::Instance &, int, GameCore::AI::GameModifierAnalysis &)>"> Slot(GameCore::AI::CongressSupport * object, xp2::Type<"bool (GameCore::AI::CongressSupport::*)(const GameCore::Player::Instance &, int, GameCore::AI::GameModifierAnalysis &)"> method, xp2::Specialization<"GameCore::AI::CongressSupport, bool, const GameCore::Player::Instance &, int, GameCore::AI::GameModifierAnalysis &">) {
    /* XP2 assembly
    0x20a09e0: push   rbx
    0x20a09e1: sub    rsp,0x30
    0x20a09e5: mov    rbx,rdi
    0x20a09e8: mov    QWORD PTR [rsp+0x18],rsi
    0x20a09ed: mov    QWORD PTR [rsp+0x20],rdx
    0x20a09f2: mov    QWORD PTR [rsp+0x28],rcx
    0x20a09f7: mov    rax,QWORD PTR [rsp+0x28]
    0x20a09fc: mov    QWORD PTR [rsp+0x10],rax
    0x20a0a01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20a0a06: movups XMMWORD PTR [rsp],xmm0
    0x20a0a0a: call   1f8bf50 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::function<GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}, void>(GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1})@plt>
    0x20a0a0f: mov    rax,rbx
    0x20a0a12: add    rsp,0x30
    0x20a0a16: pop    rbx
    0x20a0a17: ret
    */
    xp2::unimplemented(0x20a09e0);
}

// XP2 pending 0x20a8e90
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Economic * object, xp2::Type<"void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20a8e90: push   rbx
    0x20a8e91: sub    rsp,0x30
    0x20a8e95: mov    rbx,rdi
    0x20a8e98: mov    QWORD PTR [rsp+0x18],rsi
    0x20a8e9d: mov    QWORD PTR [rsp+0x20],rdx
    0x20a8ea2: mov    QWORD PTR [rsp+0x28],rcx
    0x20a8ea7: mov    rax,QWORD PTR [rsp+0x28]
    0x20a8eac: mov    QWORD PTR [rsp+0x10],rax
    0x20a8eb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20a8eb6: movups XMMWORD PTR [rsp],xmm0
    0x20a8eba: call   1fa7d50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic*, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic*, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20a8ebf: mov    rax,rbx
    0x20a8ec2: add    rsp,0x30
    0x20a8ec6: pop    rbx
    0x20a8ec7: ret
    */
    xp2::unimplemented(0x20a8e90);
}

// XP2 pending 0x20a8ed0
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Economic * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Economic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Economic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x20a8ed0: push   rbx
    0x20a8ed1: sub    rsp,0x30
    0x20a8ed5: mov    rbx,rdi
    0x20a8ed8: mov    QWORD PTR [rsp+0x18],rsi
    0x20a8edd: mov    QWORD PTR [rsp+0x20],rdx
    0x20a8ee2: mov    QWORD PTR [rsp+0x28],rcx
    0x20a8ee7: mov    rax,QWORD PTR [rsp+0x28]
    0x20a8eec: mov    QWORD PTR [rsp+0x10],rax
    0x20a8ef1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20a8ef6: movups XMMWORD PTR [rsp],xmm0
    0x20a8efa: call   1e6d530 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Economic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Economic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Economic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Economic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x20a8eff: mov    rax,rbx
    0x20a8f02: add    rsp,0x30
    0x20a8f06: pop    rbx
    0x20a8f07: ret
    */
    xp2::unimplemented(0x20a8ed0);
}

// XP2 pending 0x20a8f10
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::Economic * object, xp2::Type<"bool (GameCore::AI::Economic::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::Economic, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x20a8f10: push   rbx
    0x20a8f11: sub    rsp,0x30
    0x20a8f15: mov    rbx,rdi
    0x20a8f18: mov    QWORD PTR [rsp+0x18],rsi
    0x20a8f1d: mov    QWORD PTR [rsp+0x20],rdx
    0x20a8f22: mov    QWORD PTR [rsp+0x28],rcx
    0x20a8f27: mov    rax,QWORD PTR [rsp+0x28]
    0x20a8f2c: mov    QWORD PTR [rsp+0x10],rax
    0x20a8f31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20a8f36: movups XMMWORD PTR [rsp],xmm0
    0x20a8f3a: call   1e079a0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::Economic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Economic*, bool (GameCore::AI::Economic::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Economic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Economic*, bool (GameCore::AI::Economic::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x20a8f3f: mov    rax,rbx
    0x20a8f42: add    rsp,0x30
    0x20a8f46: pop    rbx
    0x20a8f47: ret
    */
    xp2::unimplemented(0x20a8f10);
}

// XP2 pending 0x20b4620
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Espionage * object, xp2::Type<"void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x20b4620: push   rbx
    0x20b4621: sub    rsp,0x30
    0x20b4625: mov    rbx,rdi
    0x20b4628: mov    QWORD PTR [rsp+0x18],rsi
    0x20b462d: mov    QWORD PTR [rsp+0x20],rdx
    0x20b4632: mov    QWORD PTR [rsp+0x28],rcx
    0x20b4637: mov    rax,QWORD PTR [rsp+0x28]
    0x20b463c: mov    QWORD PTR [rsp+0x10],rax
    0x20b4641: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20b4646: movups XMMWORD PTR [rsp],xmm0
    0x20b464a: call   1f43f40 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage*, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage*, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x20b464f: mov    rax,rbx
    0x20b4652: add    rsp,0x30
    0x20b4656: pop    rbx
    0x20b4657: ret
    */
    xp2::unimplemented(0x20b4620);
}

// XP2 pending 0x20b4660
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Espionage * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Espionage::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Espionage, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x20b4660: push   rbx
    0x20b4661: sub    rsp,0x30
    0x20b4665: mov    rbx,rdi
    0x20b4668: mov    QWORD PTR [rsp+0x18],rsi
    0x20b466d: mov    QWORD PTR [rsp+0x20],rdx
    0x20b4672: mov    QWORD PTR [rsp+0x28],rcx
    0x20b4677: mov    rax,QWORD PTR [rsp+0x28]
    0x20b467c: mov    QWORD PTR [rsp+0x10],rax
    0x20b4681: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x20b4686: movups XMMWORD PTR [rsp],xmm0
    0x20b468a: call   1ea1f50 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Espionage*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Espionage::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Espionage*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Espionage::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x20b468f: mov    rax,rbx
    0x20b4692: add    rsp,0x30
    0x20b4696: pop    rbx
    0x20b4697: ret
    */
    xp2::unimplemented(0x20b4660);
}

// XP2 pending 0x2103670
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>"> Slot(GameCore::AI::GlobalAi * object, xp2::Type<"void (GameCore::AI::GlobalAi::*)(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)"> method, xp2::Specialization<"GameCore::AI::GlobalAi, void, const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes">) {
    /* XP2 assembly
    0x2103670: push   rbx
    0x2103671: sub    rsp,0x30
    0x2103675: mov    rbx,rdi
    0x2103678: mov    QWORD PTR [rsp+0x18],rsi
    0x210367d: mov    QWORD PTR [rsp+0x20],rdx
    0x2103682: mov    QWORD PTR [rsp+0x28],rcx
    0x2103687: mov    rax,QWORD PTR [rsp+0x28]
    0x210368c: mov    QWORD PTR [rsp+0x10],rax
    0x2103691: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2103696: movups XMMWORD PTR [rsp],xmm0
    0x210369a: call   1eb79f0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::function<GameCore::Message::Slot<GameCore::AI::GlobalAi, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::GlobalAi*, void (GameCore::AI::GlobalAi::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::GlobalAi, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::GlobalAi*, void (GameCore::AI::GlobalAi::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)#1})@plt>
    0x210369f: mov    rax,rbx
    0x21036a2: add    rsp,0x30
    0x21036a6: pop    rbx
    0x21036a7: ret
    */
    xp2::unimplemented(0x2103670);
}

// XP2 pending 0x21193d0
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Governors * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Governors::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Governors, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x21193d0: push   rbx
    0x21193d1: sub    rsp,0x30
    0x21193d5: mov    rbx,rdi
    0x21193d8: mov    QWORD PTR [rsp+0x18],rsi
    0x21193dd: mov    QWORD PTR [rsp+0x20],rdx
    0x21193e2: mov    QWORD PTR [rsp+0x28],rcx
    0x21193e7: mov    rax,QWORD PTR [rsp+0x28]
    0x21193ec: mov    QWORD PTR [rsp+0x10],rax
    0x21193f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21193f6: movups XMMWORD PTR [rsp],xmm0
    0x21193fa: call   1e588c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Governors*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Governors::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Governors*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Governors::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x21193ff: mov    rax,rbx
    0x2119402: add    rsp,0x30
    0x2119406: pop    rbx
    0x2119407: ret
    */
    xp2::unimplemented(0x21193d0);
}

// XP2 pending 0x2119410
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::Governors * object, xp2::Type<"bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::Governors, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x2119410: push   rbx
    0x2119411: sub    rsp,0x30
    0x2119415: mov    rbx,rdi
    0x2119418: mov    QWORD PTR [rsp+0x18],rsi
    0x211941d: mov    QWORD PTR [rsp+0x20],rdx
    0x2119422: mov    QWORD PTR [rsp+0x28],rcx
    0x2119427: mov    rax,QWORD PTR [rsp+0x28]
    0x211942c: mov    QWORD PTR [rsp+0x10],rax
    0x2119431: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2119436: movups XMMWORD PTR [rsp],xmm0
    0x211943a: call   1eb3550 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x211943f: mov    rax,rbx
    0x2119442: add    rsp,0x30
    0x2119446: pop    rbx
    0x2119447: ret
    */
    xp2::unimplemented(0x2119410);
}

// XP2 pending 0x2128370
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2128370: push   rbx
    0x2128371: sub    rsp,0x30
    0x2128375: mov    rbx,rdi
    0x2128378: mov    QWORD PTR [rsp+0x18],rsi
    0x212837d: mov    QWORD PTR [rsp+0x20],rdx
    0x2128382: mov    QWORD PTR [rsp+0x28],rcx
    0x2128387: mov    rax,QWORD PTR [rsp+0x28]
    0x212838c: mov    QWORD PTR [rsp+0x10],rax
    0x2128391: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2128396: movups XMMWORD PTR [rsp],xmm0
    0x212839a: call   1f407f0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x212839f: mov    rax,rbx
    0x21283a2: add    rsp,0x30
    0x21283a6: pop    rbx
    0x21283a7: ret
    */
    xp2::unimplemented(0x2128370);
}

// XP2 pending 0x21283b0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"bool (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x21283b0: push   rbx
    0x21283b1: sub    rsp,0x30
    0x21283b5: mov    rbx,rdi
    0x21283b8: mov    QWORD PTR [rsp+0x18],rsi
    0x21283bd: mov    QWORD PTR [rsp+0x20],rdx
    0x21283c2: mov    QWORD PTR [rsp+0x28],rcx
    0x21283c7: mov    rax,QWORD PTR [rsp+0x28]
    0x21283cc: mov    QWORD PTR [rsp+0x10],rax
    0x21283d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21283d6: movups XMMWORD PTR [rsp],xmm0
    0x21283da: call   1ed0190 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::GrandStrategic*, bool (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::GrandStrategic*, bool (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x21283df: mov    rax,rbx
    0x21283e2: add    rsp,0x30
    0x21283e6: pop    rbx
    0x21283e7: ret
    */
    xp2::unimplemented(0x21283b0);
}

// XP2 pending 0x21283f0
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::GrandStrategic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x21283f0: push   rbx
    0x21283f1: sub    rsp,0x30
    0x21283f5: mov    rbx,rdi
    0x21283f8: mov    QWORD PTR [rsp+0x18],rsi
    0x21283fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2128402: mov    QWORD PTR [rsp+0x28],rcx
    0x2128407: mov    rax,QWORD PTR [rsp+0x28]
    0x212840c: mov    QWORD PTR [rsp+0x10],rax
    0x2128411: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2128416: movups XMMWORD PTR [rsp],xmm0
    0x212841a: call   1e28e10 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::GrandStrategic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::GrandStrategic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::GrandStrategic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::GrandStrategic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x212841f: mov    rax,rbx
    0x2128422: add    rsp,0x30
    0x2128426: pop    rbx
    0x2128427: ret
    */
    xp2::unimplemented(0x21283f0);
}

// XP2 pending 0x2128470
xp2::Type<"std::__1::function<FixedPointT<8> (GameCore::YieldTypes)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"FixedPointT<8> (GameCore::AI::GrandStrategic::*)(GameCore::YieldTypes)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, FixedPointT<8>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2128470: push   rbx
    0x2128471: sub    rsp,0x30
    0x2128475: mov    rbx,rdi
    0x2128478: mov    QWORD PTR [rsp+0x18],rsi
    0x212847d: mov    QWORD PTR [rsp+0x20],rdx
    0x2128482: mov    QWORD PTR [rsp+0x28],rcx
    0x2128487: mov    rax,QWORD PTR [rsp+0x28]
    0x212848c: mov    QWORD PTR [rsp+0x10],rax
    0x2128491: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2128496: movups XMMWORD PTR [rsp],xmm0
    0x212849a: call   1eb3b10 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, FixedPointT<8u>, GameCore::YieldTypes>(GameCore::AI::GrandStrategic*, FixedPointT<8u> (GameCore::AI::GrandStrategic::*)(GameCore::YieldTypes))::{lambda(GameCore::YieldTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, FixedPointT<8u>, GameCore::YieldTypes>(GameCore::AI::GrandStrategic*, FixedPointT<8u> (GameCore::AI::GrandStrategic::*)(GameCore::YieldTypes))::{lambda(GameCore::YieldTypes)#1})@plt>
    0x212849f: mov    rax,rbx
    0x21284a2: add    rsp,0x30
    0x21284a6: pop    rbx
    0x21284a7: ret
    */
    xp2::unimplemented(0x2128470);
}

// XP2 pending 0x2128510
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, void, GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2128510: push   rbx
    0x2128511: sub    rsp,0x30
    0x2128515: mov    rbx,rdi
    0x2128518: mov    QWORD PTR [rsp+0x18],rsi
    0x212851d: mov    QWORD PTR [rsp+0x20],rdx
    0x2128522: mov    QWORD PTR [rsp+0x28],rcx
    0x2128527: mov    rax,QWORD PTR [rsp+0x28]
    0x212852c: mov    QWORD PTR [rsp+0x10],rax
    0x2128531: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2128536: movups XMMWORD PTR [rsp],xmm0
    0x212853a: call   1e8cde0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1})@plt>
    0x212853f: mov    rax,rbx
    0x2128542: add    rsp,0x30
    0x2128546: pop    rbx
    0x2128547: ret
    */
    xp2::unimplemented(0x2128510);
}

// XP2 pending 0x21285b0
xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"void (GameCore::AI::GrandStrategic::*)(GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, void, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x21285b0: push   rbx
    0x21285b1: sub    rsp,0x30
    0x21285b5: mov    rbx,rdi
    0x21285b8: mov    QWORD PTR [rsp+0x18],rsi
    0x21285bd: mov    QWORD PTR [rsp+0x20],rdx
    0x21285c2: mov    QWORD PTR [rsp+0x28],rcx
    0x21285c7: mov    rax,QWORD PTR [rsp+0x28]
    0x21285cc: mov    QWORD PTR [rsp+0x10],rax
    0x21285d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21285d6: movups XMMWORD PTR [rsp],xmm0
    0x21285da: call   1ecdfb0 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x21285df: mov    rax,rbx
    0x21285e2: add    rsp,0x30
    0x21285e6: pop    rbx
    0x21285e7: ret
    */
    xp2::unimplemented(0x21285b0);
}

// XP2 pending 0x2128650
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, int)>"> Slot(GameCore::AI::GrandStrategic * object, xp2::Type<"void (GameCore::AI::GrandStrategic::*)(const GameCore::City::Instance *, int)"> method, xp2::Specialization<"GameCore::AI::GrandStrategic, void, const GameCore::City::Instance *, int">) {
    /* XP2 assembly
    0x2128650: push   rbx
    0x2128651: sub    rsp,0x30
    0x2128655: mov    rbx,rdi
    0x2128658: mov    QWORD PTR [rsp+0x18],rsi
    0x212865d: mov    QWORD PTR [rsp+0x20],rdx
    0x2128662: mov    QWORD PTR [rsp+0x28],rcx
    0x2128667: mov    rax,QWORD PTR [rsp+0x28]
    0x212866c: mov    QWORD PTR [rsp+0x10],rax
    0x2128671: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2128676: movups XMMWORD PTR [rsp],xmm0
    0x212867a: call   1e8fc40 <std::__1::function<void (GameCore::City::Instance const*, int)>::function<GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}, void>(GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1})@plt>
    0x212867f: mov    rax,rbx
    0x2128682: add    rsp,0x30
    0x2128686: pop    rbx
    0x2128687: ret
    */
    xp2::unimplemented(0x2128650);
}

// XP2 pending 0x213c890
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Homeland * object, xp2::Type<"void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x213c890: push   rbx
    0x213c891: sub    rsp,0x30
    0x213c895: mov    rbx,rdi
    0x213c898: mov    QWORD PTR [rsp+0x18],rsi
    0x213c89d: mov    QWORD PTR [rsp+0x20],rdx
    0x213c8a2: mov    QWORD PTR [rsp+0x28],rcx
    0x213c8a7: mov    rax,QWORD PTR [rsp+0x28]
    0x213c8ac: mov    QWORD PTR [rsp+0x10],rax
    0x213c8b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x213c8b6: movups XMMWORD PTR [rsp],xmm0
    0x213c8ba: call   1ee67d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x213c8bf: mov    rax,rbx
    0x213c8c2: add    rsp,0x30
    0x213c8c6: pop    rbx
    0x213c8c7: ret
    */
    xp2::unimplemented(0x213c890);
}

// XP2 pending 0x213c8d0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Homeland * object, xp2::Type<"bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x213c8d0: push   rbx
    0x213c8d1: sub    rsp,0x30
    0x213c8d5: mov    rbx,rdi
    0x213c8d8: mov    QWORD PTR [rsp+0x18],rsi
    0x213c8dd: mov    QWORD PTR [rsp+0x20],rdx
    0x213c8e2: mov    QWORD PTR [rsp+0x28],rcx
    0x213c8e7: mov    rax,QWORD PTR [rsp+0x28]
    0x213c8ec: mov    QWORD PTR [rsp+0x10],rax
    0x213c8f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x213c8f6: movups XMMWORD PTR [rsp],xmm0
    0x213c8fa: call   1e4c4b0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x213c8ff: mov    rax,rbx
    0x213c902: add    rsp,0x30
    0x213c906: pop    rbx
    0x213c907: ret
    */
    xp2::unimplemented(0x213c8d0);
}

// XP2 pending 0x213c910
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Homeland * object, xp2::Type<"void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x213c910: push   rbx
    0x213c911: sub    rsp,0x30
    0x213c915: mov    rbx,rdi
    0x213c918: mov    QWORD PTR [rsp+0x18],rsi
    0x213c91d: mov    QWORD PTR [rsp+0x20],rdx
    0x213c922: mov    QWORD PTR [rsp+0x28],rcx
    0x213c927: mov    rax,QWORD PTR [rsp+0x28]
    0x213c92c: mov    QWORD PTR [rsp+0x10],rax
    0x213c931: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x213c936: movups XMMWORD PTR [rsp],xmm0
    0x213c93a: call   1fb3c70 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x213c93f: mov    rax,rbx
    0x213c942: add    rsp,0x30
    0x213c946: pop    rbx
    0x213c947: ret
    */
    xp2::unimplemented(0x213c910);
}

// XP2 pending 0x214f740
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Military * object, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x214f740: push   rbx
    0x214f741: sub    rsp,0x30
    0x214f745: mov    rbx,rdi
    0x214f748: mov    QWORD PTR [rsp+0x18],rsi
    0x214f74d: mov    QWORD PTR [rsp+0x20],rdx
    0x214f752: mov    QWORD PTR [rsp+0x28],rcx
    0x214f757: mov    rax,QWORD PTR [rsp+0x28]
    0x214f75c: mov    QWORD PTR [rsp+0x10],rax
    0x214f761: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x214f766: movups XMMWORD PTR [rsp],xmm0
    0x214f76a: call   1f16b20 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x214f76f: mov    rax,rbx
    0x214f772: add    rsp,0x30
    0x214f776: pop    rbx
    0x214f777: ret
    */
    xp2::unimplemented(0x214f740);
}

// XP2 pending 0x214f780
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Military * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Military::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Military, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x214f780: push   rbx
    0x214f781: sub    rsp,0x30
    0x214f785: mov    rbx,rdi
    0x214f788: mov    QWORD PTR [rsp+0x18],rsi
    0x214f78d: mov    QWORD PTR [rsp+0x20],rdx
    0x214f792: mov    QWORD PTR [rsp+0x28],rcx
    0x214f797: mov    rax,QWORD PTR [rsp+0x28]
    0x214f79c: mov    QWORD PTR [rsp+0x10],rax
    0x214f7a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x214f7a6: movups XMMWORD PTR [rsp],xmm0
    0x214f7aa: call   1e9e620 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Military*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Military::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Military*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Military::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x214f7af: mov    rax,rbx
    0x214f7b2: add    rsp,0x30
    0x214f7b6: pop    rbx
    0x214f7b7: ret
    */
    xp2::unimplemented(0x214f780);
}

// XP2 pending 0x214f800
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::AI::Military * object, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::AI::Military, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x214f800: push   rbx
    0x214f801: sub    rsp,0x30
    0x214f805: mov    rbx,rdi
    0x214f808: mov    QWORD PTR [rsp+0x18],rsi
    0x214f80d: mov    QWORD PTR [rsp+0x20],rdx
    0x214f812: mov    QWORD PTR [rsp+0x28],rcx
    0x214f817: mov    rax,QWORD PTR [rsp+0x28]
    0x214f81c: mov    QWORD PTR [rsp+0x10],rax
    0x214f821: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x214f826: movups XMMWORD PTR [rsp],xmm0
    0x214f82a: call   1ec1ae0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x214f82f: mov    rax,rbx
    0x214f832: add    rsp,0x30
    0x214f836: pop    rbx
    0x214f837: ret
    */
    xp2::unimplemented(0x214f800);
}

// XP2 pending 0x214f860
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes)>"> Slot(GameCore::AI::Military * object, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::AI::Military, void, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x214f860: push   rbx
    0x214f861: sub    rsp,0x30
    0x214f865: mov    rbx,rdi
    0x214f868: mov    QWORD PTR [rsp+0x18],rsi
    0x214f86d: mov    QWORD PTR [rsp+0x20],rdx
    0x214f872: mov    QWORD PTR [rsp+0x28],rcx
    0x214f877: mov    rax,QWORD PTR [rsp+0x28]
    0x214f87c: mov    QWORD PTR [rsp+0x10],rax
    0x214f881: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x214f886: movups XMMWORD PTR [rsp],xmm0
    0x214f88a: call   1f6ef70 <std::__1::function<void (GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1})@plt>
    0x214f88f: mov    rax,rbx
    0x214f892: add    rsp,0x30
    0x214f896: pop    rbx
    0x214f897: ret
    */
    xp2::unimplemented(0x214f860);
}

// XP2 pending 0x2166510
xp2::Type<"std::__1::function<bool (const GameCore::AI::Operation::Operation *)>"> Slot(GameCore::AI::Operation::OperationConditionFunctions * object, xp2::Type<"bool (GameCore::AI::Operation::OperationConditionFunctions::*)(const GameCore::AI::Operation::Operation *)"> method, xp2::Specialization<"GameCore::AI::Operation::OperationConditionFunctions, bool, const GameCore::AI::Operation::Operation *">) {
    /* XP2 assembly
    0x2166510: push   rbx
    0x2166511: sub    rsp,0x30
    0x2166515: mov    rbx,rdi
    0x2166518: mov    QWORD PTR [rsp+0x18],rsi
    0x216651d: mov    QWORD PTR [rsp+0x20],rdx
    0x2166522: mov    QWORD PTR [rsp+0x28],rcx
    0x2166527: mov    rax,QWORD PTR [rsp+0x28]
    0x216652c: mov    QWORD PTR [rsp+0x10],rax
    0x2166531: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2166536: movups XMMWORD PTR [rsp],xmm0
    0x216653a: call   1e504f0 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::function<GameCore::Message::Slot<GameCore::AI::Operation::OperationConditionFunctions, bool, GameCore::AI::Operation::Operation const*>(GameCore::AI::Operation::OperationConditionFunctions*, bool (GameCore::AI::Operation::OperationConditionFunctions::*)(GameCore::AI::Operation::Operation const*))::{lambda(GameCore::AI::Operation::Operation const*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Operation::OperationConditionFunctions, bool, GameCore::AI::Operation::Operation const*>(GameCore::AI::Operation::OperationConditionFunctions*, bool (GameCore::AI::Operation::OperationConditionFunctions::*)(GameCore::AI::Operation::Operation const*))::{lambda(GameCore::AI::Operation::Operation const*)#1})@plt>
    0x216653f: mov    rax,rbx
    0x2166542: add    rsp,0x30
    0x2166546: pop    rbx
    0x2166547: ret
    */
    xp2::unimplemented(0x2166510);
}

// XP2 pending 0x2179f90
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Religious * object, xp2::Type<"void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2179f90: push   rbx
    0x2179f91: sub    rsp,0x30
    0x2179f95: mov    rbx,rdi
    0x2179f98: mov    QWORD PTR [rsp+0x18],rsi
    0x2179f9d: mov    QWORD PTR [rsp+0x20],rdx
    0x2179fa2: mov    QWORD PTR [rsp+0x28],rcx
    0x2179fa7: mov    rax,QWORD PTR [rsp+0x28]
    0x2179fac: mov    QWORD PTR [rsp+0x10],rax
    0x2179fb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2179fb6: movups XMMWORD PTR [rsp],xmm0
    0x2179fba: call   1f484d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x2179fbf: mov    rax,rbx
    0x2179fc2: add    rsp,0x30
    0x2179fc6: pop    rbx
    0x2179fc7: ret
    */
    xp2::unimplemented(0x2179f90);
}

// XP2 pending 0x2179fd0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Religious * object, xp2::Type<"bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x2179fd0: push   rbx
    0x2179fd1: sub    rsp,0x30
    0x2179fd5: mov    rbx,rdi
    0x2179fd8: mov    QWORD PTR [rsp+0x18],rsi
    0x2179fdd: mov    QWORD PTR [rsp+0x20],rdx
    0x2179fe2: mov    QWORD PTR [rsp+0x28],rcx
    0x2179fe7: mov    rax,QWORD PTR [rsp+0x28]
    0x2179fec: mov    QWORD PTR [rsp+0x10],rax
    0x2179ff1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2179ff6: movups XMMWORD PTR [rsp],xmm0
    0x2179ffa: call   1f350c0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x2179fff: mov    rax,rbx
    0x217a002: add    rsp,0x30
    0x217a006: pop    rbx
    0x217a007: ret
    */
    xp2::unimplemented(0x2179fd0);
}

// XP2 pending 0x217a050
xp2::Type<"std::__1::function<void ()>"> Slot(GameCore::AI::Religious * object, xp2::Type<"void (GameCore::AI::Religious::*)()"> method, xp2::Specialization<"GameCore::AI::Religious, void">) {
    /* XP2 assembly
    0x217a050: push   rbx
    0x217a051: sub    rsp,0x30
    0x217a055: mov    rbx,rdi
    0x217a058: mov    QWORD PTR [rsp+0x18],rsi
    0x217a05d: mov    QWORD PTR [rsp+0x20],rdx
    0x217a062: mov    QWORD PTR [rsp+0x28],rcx
    0x217a067: mov    rax,QWORD PTR [rsp+0x28]
    0x217a06c: mov    QWORD PTR [rsp+0x10],rax
    0x217a071: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x217a076: movups XMMWORD PTR [rsp],xmm0
    0x217a07a: call   1e52cc0 <std::__1::function<void ()>::function<GameCore::Message::Slot<GameCore::AI::Religious, void>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)())::{lambda()#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, void>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)())::{lambda()#1})@plt>
    0x217a07f: mov    rax,rbx
    0x217a082: add    rsp,0x30
    0x217a086: pop    rbx
    0x217a087: ret
    */
    xp2::unimplemented(0x217a050);
}

// XP2 pending 0x217a0b0
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::Religious * object, xp2::Type<"bool (GameCore::AI::Religious::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::Religious, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x217a0b0: push   rbx
    0x217a0b1: sub    rsp,0x30
    0x217a0b5: mov    rbx,rdi
    0x217a0b8: mov    QWORD PTR [rsp+0x18],rsi
    0x217a0bd: mov    QWORD PTR [rsp+0x20],rdx
    0x217a0c2: mov    QWORD PTR [rsp+0x28],rcx
    0x217a0c7: mov    rax,QWORD PTR [rsp+0x28]
    0x217a0cc: mov    QWORD PTR [rsp+0x10],rax
    0x217a0d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x217a0d6: movups XMMWORD PTR [rsp],xmm0
    0x217a0da: call   1f27270 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x217a0df: mov    rax,rbx
    0x217a0e2: add    rsp,0x30
    0x217a0e6: pop    rbx
    0x217a0e7: ret
    */
    xp2::unimplemented(0x217a0b0);
}

// XP2 pending 0x217a130
xp2::Type<"std::__1::function<bool (GameCore::UnitTypes)>"> Slot(GameCore::AI::Religious * object, xp2::Type<"bool (GameCore::AI::Religious::*)(GameCore::UnitTypes)"> method, xp2::Specialization<"GameCore::AI::Religious, bool, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x217a130: push   rbx
    0x217a131: sub    rsp,0x30
    0x217a135: mov    rbx,rdi
    0x217a138: mov    QWORD PTR [rsp+0x18],rsi
    0x217a13d: mov    QWORD PTR [rsp+0x20],rdx
    0x217a142: mov    QWORD PTR [rsp+0x28],rcx
    0x217a147: mov    rax,QWORD PTR [rsp+0x28]
    0x217a14c: mov    QWORD PTR [rsp+0x10],rax
    0x217a151: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x217a156: movups XMMWORD PTR [rsp],xmm0
    0x217a15a: call   1f242c0 <std::__1::function<bool (GameCore::UnitTypes)>::function<GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::UnitTypes>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::UnitTypes))::{lambda(GameCore::UnitTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::UnitTypes>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::UnitTypes))::{lambda(GameCore::UnitTypes)#1})@plt>
    0x217a15f: mov    rax,rbx
    0x217a162: add    rsp,0x30
    0x217a166: pop    rbx
    0x217a167: ret
    */
    xp2::unimplemented(0x217a130);
}

// XP2 pending 0x217a1d0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> Slot(GameCore::AI::Religious * object, xp2::Type<"void (GameCore::AI::Religious::*)(GameCore::PlayerTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::AI::Religious, void, GameCore::PlayerTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x217a1d0: push   rbx
    0x217a1d1: sub    rsp,0x30
    0x217a1d5: mov    rbx,rdi
    0x217a1d8: mov    QWORD PTR [rsp+0x18],rsi
    0x217a1dd: mov    QWORD PTR [rsp+0x20],rdx
    0x217a1e2: mov    QWORD PTR [rsp+0x28],rcx
    0x217a1e7: mov    rax,QWORD PTR [rsp+0x28]
    0x217a1ec: mov    QWORD PTR [rsp+0x10],rax
    0x217a1f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x217a1f6: movups XMMWORD PTR [rsp],xmm0
    0x217a1fa: call   1f72750 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes)#1})@plt>
    0x217a1ff: mov    rax,rbx
    0x217a202: add    rsp,0x30
    0x217a206: pop    rbx
    0x217a207: ret
    */
    xp2::unimplemented(0x217a1d0);
}

// XP2 pending 0x217a230
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Religious * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x217a230: push   rbx
    0x217a231: sub    rsp,0x30
    0x217a235: mov    rbx,rdi
    0x217a238: mov    QWORD PTR [rsp+0x18],rsi
    0x217a23d: mov    QWORD PTR [rsp+0x20],rdx
    0x217a242: mov    QWORD PTR [rsp+0x28],rcx
    0x217a247: mov    rax,QWORD PTR [rsp+0x28]
    0x217a24c: mov    QWORD PTR [rsp+0x10],rax
    0x217a251: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x217a256: movups XMMWORD PTR [rsp],xmm0
    0x217a25a: call   1ecd2b0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x217a25f: mov    rax,rbx
    0x217a262: add    rsp,0x30
    0x217a266: pop    rbx
    0x217a267: ret
    */
    xp2::unimplemented(0x217a230);
}

// XP2 pending 0x218a160
xp2::Type<"std::__1::function<void (GameCore::TechTypes)>"> Slot(GameCore::AI::Research * object, xp2::Type<"void (GameCore::AI::Research::*)(GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::AI::Research, void, GameCore::TechTypes">) {
    /* XP2 assembly
    0x218a160: push   rbx
    0x218a161: sub    rsp,0x30
    0x218a165: mov    rbx,rdi
    0x218a168: mov    QWORD PTR [rsp+0x18],rsi
    0x218a16d: mov    QWORD PTR [rsp+0x20],rdx
    0x218a172: mov    QWORD PTR [rsp+0x28],rcx
    0x218a177: mov    rax,QWORD PTR [rsp+0x28]
    0x218a17c: mov    QWORD PTR [rsp+0x10],rax
    0x218a181: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x218a186: movups XMMWORD PTR [rsp],xmm0
    0x218a18a: call   1fb7780 <std::__1::function<void (GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::TechTypes>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::TechTypes))::{lambda(GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::TechTypes>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::TechTypes))::{lambda(GameCore::TechTypes)#1})@plt>
    0x218a18f: mov    rax,rbx
    0x218a192: add    rsp,0x30
    0x218a196: pop    rbx
    0x218a197: ret
    */
    xp2::unimplemented(0x218a160);
}

// XP2 pending 0x218a1c0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Research * object, xp2::Type<"void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x218a1c0: push   rbx
    0x218a1c1: sub    rsp,0x30
    0x218a1c5: mov    rbx,rdi
    0x218a1c8: mov    QWORD PTR [rsp+0x18],rsi
    0x218a1cd: mov    QWORD PTR [rsp+0x20],rdx
    0x218a1d2: mov    QWORD PTR [rsp+0x28],rcx
    0x218a1d7: mov    rax,QWORD PTR [rsp+0x28]
    0x218a1dc: mov    QWORD PTR [rsp+0x10],rax
    0x218a1e1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x218a1e6: movups XMMWORD PTR [rsp],xmm0
    0x218a1ea: call   1e44e60 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x218a1ef: mov    rax,rbx
    0x218a1f2: add    rsp,0x30
    0x218a1f6: pop    rbx
    0x218a1f7: ret
    */
    xp2::unimplemented(0x218a1c0);
}

// XP2 pending 0x218a200
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Research * object, xp2::Type<"void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x218a200: push   rbx
    0x218a201: sub    rsp,0x30
    0x218a205: mov    rbx,rdi
    0x218a208: mov    QWORD PTR [rsp+0x18],rsi
    0x218a20d: mov    QWORD PTR [rsp+0x20],rdx
    0x218a212: mov    QWORD PTR [rsp+0x28],rcx
    0x218a217: mov    rax,QWORD PTR [rsp+0x28]
    0x218a21c: mov    QWORD PTR [rsp+0x10],rax
    0x218a221: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x218a226: movups XMMWORD PTR [rsp],xmm0
    0x218a22a: call   1e004e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x218a22f: mov    rax,rbx
    0x218a232: add    rsp,0x30
    0x218a236: pop    rbx
    0x218a237: ret
    */
    xp2::unimplemented(0x218a200);
}

// XP2 pending 0x218a240
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> Slot(GameCore::AI::Research * object, xp2::Type<"bool (GameCore::AI::Research::*)(GameCore::AI::Control::Handle &)"> method, xp2::Specialization<"GameCore::AI::Research, bool, GameCore::AI::Control::Handle &">) {
    /* XP2 assembly
    0x218a240: push   rbx
    0x218a241: sub    rsp,0x30
    0x218a245: mov    rbx,rdi
    0x218a248: mov    QWORD PTR [rsp+0x18],rsi
    0x218a24d: mov    QWORD PTR [rsp+0x20],rdx
    0x218a252: mov    QWORD PTR [rsp+0x28],rcx
    0x218a257: mov    rax,QWORD PTR [rsp+0x28]
    0x218a25c: mov    QWORD PTR [rsp+0x10],rax
    0x218a261: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x218a266: movups XMMWORD PTR [rsp],xmm0
    0x218a26a: call   1e44ef0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function<GameCore::Message::Slot<GameCore::AI::Research, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Research*, bool (GameCore::AI::Research::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Research, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Research*, bool (GameCore::AI::Research::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1})@plt>
    0x218a26f: mov    rax,rbx
    0x218a272: add    rsp,0x30
    0x218a276: pop    rbx
    0x218a277: ret
    */
    xp2::unimplemented(0x218a240);
}

// XP2 pending 0x218a280
xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> Slot(GameCore::AI::Research * object, xp2::Type<"GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)"> method, xp2::Specialization<"GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> ">) {
    /* XP2 assembly
    0x218a280: push   rbx
    0x218a281: sub    rsp,0x30
    0x218a285: mov    rbx,rdi
    0x218a288: mov    QWORD PTR [rsp+0x18],rsi
    0x218a28d: mov    QWORD PTR [rsp+0x20],rdx
    0x218a292: mov    QWORD PTR [rsp+0x28],rcx
    0x218a297: mov    rax,QWORD PTR [rsp+0x28]
    0x218a29c: mov    QWORD PTR [rsp+0x10],rax
    0x218a2a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x218a2a6: movups XMMWORD PTR [rsp],xmm0
    0x218a2aa: call   1fa34d0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}, void>(GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1})@plt>
    0x218a2af: mov    rax,rbx
    0x218a2b2: add    rsp,0x30
    0x218a2b6: pop    rbx
    0x218a2b7: ret
    */
    xp2::unimplemented(0x218a280);
}

// XP2 pending 0x21a3410
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Tactical * object, xp2::Type<"void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x21a3410: push   rbx
    0x21a3411: sub    rsp,0x30
    0x21a3415: mov    rbx,rdi
    0x21a3418: mov    QWORD PTR [rsp+0x18],rsi
    0x21a341d: mov    QWORD PTR [rsp+0x20],rdx
    0x21a3422: mov    QWORD PTR [rsp+0x28],rcx
    0x21a3427: mov    rax,QWORD PTR [rsp+0x28]
    0x21a342c: mov    QWORD PTR [rsp+0x10],rax
    0x21a3431: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21a3436: movups XMMWORD PTR [rsp],xmm0
    0x21a343a: call   1fa8580 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x21a343f: mov    rax,rbx
    0x21a3442: add    rsp,0x30
    0x21a3446: pop    rbx
    0x21a3447: ret
    */
    xp2::unimplemented(0x21a3410);
}

// XP2 pending 0x21a3450
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Tactical * object, xp2::Type<"bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x21a3450: push   rbx
    0x21a3451: sub    rsp,0x30
    0x21a3455: mov    rbx,rdi
    0x21a3458: mov    QWORD PTR [rsp+0x18],rsi
    0x21a345d: mov    QWORD PTR [rsp+0x20],rdx
    0x21a3462: mov    QWORD PTR [rsp+0x28],rcx
    0x21a3467: mov    rax,QWORD PTR [rsp+0x28]
    0x21a346c: mov    QWORD PTR [rsp+0x10],rax
    0x21a3471: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21a3476: movups XMMWORD PTR [rsp],xmm0
    0x21a347a: call   1fa0b50 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x21a347f: mov    rax,rbx
    0x21a3482: add    rsp,0x30
    0x21a3486: pop    rbx
    0x21a3487: ret
    */
    xp2::unimplemented(0x21a3450);
}

// XP2 pending 0x21a3490
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Tactical * object, xp2::Type<"void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x21a3490: push   rbx
    0x21a3491: sub    rsp,0x30
    0x21a3495: mov    rbx,rdi
    0x21a3498: mov    QWORD PTR [rsp+0x18],rsi
    0x21a349d: mov    QWORD PTR [rsp+0x20],rdx
    0x21a34a2: mov    QWORD PTR [rsp+0x28],rcx
    0x21a34a7: mov    rax,QWORD PTR [rsp+0x28]
    0x21a34ac: mov    QWORD PTR [rsp+0x10],rax
    0x21a34b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21a34b6: movups XMMWORD PTR [rsp],xmm0
    0x21a34ba: call   1f4ea10 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x21a34bf: mov    rax,rbx
    0x21a34c2: add    rsp,0x30
    0x21a34c6: pop    rbx
    0x21a34c7: ret
    */
    xp2::unimplemented(0x21a3490);
}

// XP2 pending 0x21acb70
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x21acb70: push   rbx
    0x21acb71: sub    rsp,0x30
    0x21acb75: mov    rbx,rdi
    0x21acb78: mov    QWORD PTR [rsp+0x18],rsi
    0x21acb7d: mov    QWORD PTR [rsp+0x20],rdx
    0x21acb82: mov    QWORD PTR [rsp+0x28],rcx
    0x21acb87: mov    rax,QWORD PTR [rsp+0x28]
    0x21acb8c: mov    QWORD PTR [rsp+0x10],rax
    0x21acb91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21acb96: movups XMMWORD PTR [rsp],xmm0
    0x21acb9a: call   1efb7b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x21acb9f: mov    rax,rbx
    0x21acba2: add    rsp,0x30
    0x21acba6: pop    rbx
    0x21acba7: ret
    */
    xp2::unimplemented(0x21acb70);
}

// XP2 pending 0x21acbb0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x21acbb0: push   rbx
    0x21acbb1: sub    rsp,0x30
    0x21acbb5: mov    rbx,rdi
    0x21acbb8: mov    QWORD PTR [rsp+0x18],rsi
    0x21acbbd: mov    QWORD PTR [rsp+0x20],rdx
    0x21acbc2: mov    QWORD PTR [rsp+0x28],rcx
    0x21acbc7: mov    rax,QWORD PTR [rsp+0x28]
    0x21acbcc: mov    QWORD PTR [rsp+0x10],rax
    0x21acbd1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21acbd6: movups XMMWORD PTR [rsp],xmm0
    0x21acbda: call   1f0cef0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x21acbdf: mov    rax,rbx
    0x21acbe2: add    rsp,0x30
    0x21acbe6: pop    rbx
    0x21acbe7: ret
    */
    xp2::unimplemented(0x21acbb0);
}

// XP2 pending 0x21acc30
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)"> method, xp2::Specialization<"GameCore::AI::Targets, void, const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *">) {
    /* XP2 assembly
    0x21acc30: push   rbx
    0x21acc31: sub    rsp,0x30
    0x21acc35: mov    rbx,rdi
    0x21acc38: mov    QWORD PTR [rsp+0x18],rsi
    0x21acc3d: mov    QWORD PTR [rsp+0x20],rdx
    0x21acc42: mov    QWORD PTR [rsp+0x28],rcx
    0x21acc47: mov    rax,QWORD PTR [rsp+0x28]
    0x21acc4c: mov    QWORD PTR [rsp+0x10],rax
    0x21acc51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21acc56: movups XMMWORD PTR [rsp],xmm0
    0x21acc5a: call   1f65490 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*))::{lambda(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*))::{lambda(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)#1})@plt>
    0x21acc5f: mov    rax,rbx
    0x21acc62: add    rsp,0x30
    0x21acc66: pop    rbx
    0x21acc67: ret
    */
    xp2::unimplemented(0x21acc30);
}

// XP2 pending 0x21acc90
xp2::Type<"std::__1::function<void (const GameCore::Combat::Results &)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(const GameCore::Combat::Results &)"> method, xp2::Specialization<"GameCore::AI::Targets, void, const GameCore::Combat::Results &">) {
    /* XP2 assembly
    0x21acc90: push   rbx
    0x21acc91: sub    rsp,0x30
    0x21acc95: mov    rbx,rdi
    0x21acc98: mov    QWORD PTR [rsp+0x18],rsi
    0x21acc9d: mov    QWORD PTR [rsp+0x20],rdx
    0x21acca2: mov    QWORD PTR [rsp+0x28],rcx
    0x21acca7: mov    rax,QWORD PTR [rsp+0x28]
    0x21accac: mov    QWORD PTR [rsp+0x10],rax
    0x21accb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21accb6: movups XMMWORD PTR [rsp],xmm0
    0x21accba: call   1f1a3c0 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Combat::Results const&>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Combat::Results const&>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1})@plt>
    0x21accbf: mov    rax,rbx
    0x21accc2: add    rsp,0x30
    0x21accc6: pop    rbx
    0x21accc7: ret
    */
    xp2::unimplemented(0x21acc90);
}

// XP2 pending 0x21accd0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)"> method, xp2::Specialization<"GameCore::AI::Targets, void, GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool">) {
    /* XP2 assembly
    0x21accd0: push   rbx
    0x21accd1: sub    rsp,0x30
    0x21accd5: mov    rbx,rdi
    0x21accd8: mov    QWORD PTR [rsp+0x18],rsi
    0x21accdd: mov    QWORD PTR [rsp+0x20],rdx
    0x21acce2: mov    QWORD PTR [rsp+0x28],rcx
    0x21acce7: mov    rax,QWORD PTR [rsp+0x28]
    0x21accec: mov    QWORD PTR [rsp+0x10],rax
    0x21accf1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21accf6: movups XMMWORD PTR [rsp],xmm0
    0x21accfa: call   1e21300 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1})@plt>
    0x21accff: mov    rax,rbx
    0x21acd02: add    rsp,0x30
    0x21acd06: pop    rbx
    0x21acd07: ret
    */
    xp2::unimplemented(0x21accd0);
}

// XP2 pending 0x21acd10
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)"> method, xp2::Specialization<"GameCore::AI::Targets, void, const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes">) {
    /* XP2 assembly
    0x21acd10: push   rbx
    0x21acd11: sub    rsp,0x30
    0x21acd15: mov    rbx,rdi
    0x21acd18: mov    QWORD PTR [rsp+0x18],rsi
    0x21acd1d: mov    QWORD PTR [rsp+0x20],rdx
    0x21acd22: mov    QWORD PTR [rsp+0x28],rcx
    0x21acd27: mov    rax,QWORD PTR [rsp+0x28]
    0x21acd2c: mov    QWORD PTR [rsp+0x10],rax
    0x21acd31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21acd36: movups XMMWORD PTR [rsp],xmm0
    0x21acd3a: call   1e26090 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)#1})@plt>
    0x21acd3f: mov    rax,rbx
    0x21acd42: add    rsp,0x30
    0x21acd46: pop    rbx
    0x21acd47: ret
    */
    xp2::unimplemented(0x21acd10);
}

// XP2 pending 0x21acd90
xp2::Type<"std::__1::function<void (GameCore::City::Instance *)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::AI::Targets, void, GameCore::City::Instance *">) {
    /* XP2 assembly
    0x21acd90: push   rbx
    0x21acd91: sub    rsp,0x30
    0x21acd95: mov    rbx,rdi
    0x21acd98: mov    QWORD PTR [rsp+0x18],rsi
    0x21acd9d: mov    QWORD PTR [rsp+0x20],rdx
    0x21acda2: mov    QWORD PTR [rsp+0x28],rcx
    0x21acda7: mov    rax,QWORD PTR [rsp+0x28]
    0x21acdac: mov    QWORD PTR [rsp+0x10],rax
    0x21acdb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21acdb6: movups XMMWORD PTR [rsp],xmm0
    0x21acdba: call   1e427b0 <std::__1::function<void (GameCore::City::Instance*)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::City::Instance*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::City::Instance*))::{lambda(GameCore::City::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::City::Instance*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::City::Instance*))::{lambda(GameCore::City::Instance*)#1})@plt>
    0x21acdbf: mov    rax,rbx
    0x21acdc2: add    rsp,0x30
    0x21acdc6: pop    rbx
    0x21acdc7: ret
    */
    xp2::unimplemented(0x21acd90);
}

// XP2 pending 0x21ace30
xp2::Type<"std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)"> method, xp2::Specialization<"GameCore::AI::Targets, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *">) {
    /* XP2 assembly
    0x21ace30: push   rbx
    0x21ace31: sub    rsp,0x30
    0x21ace35: mov    rbx,rdi
    0x21ace38: mov    QWORD PTR [rsp+0x18],rsi
    0x21ace3d: mov    QWORD PTR [rsp+0x20],rdx
    0x21ace42: mov    QWORD PTR [rsp+0x28],rcx
    0x21ace47: mov    rax,QWORD PTR [rsp+0x28]
    0x21ace4c: mov    QWORD PTR [rsp+0x10],rax
    0x21ace51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21ace56: movups XMMWORD PTR [rsp],xmm0
    0x21ace5a: call   1f85b00 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*))::{lambda(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*))::{lambda(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)#1})@plt>
    0x21ace5f: mov    rax,rbx
    0x21ace62: add    rsp,0x30
    0x21ace66: pop    rbx
    0x21ace67: ret
    */
    xp2::unimplemented(0x21ace30);
}

// XP2 pending 0x21ace70
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, unsigned int)>"> Slot(GameCore::AI::Targets * object, xp2::Type<"void (GameCore::AI::Targets::*)(GameCore::Unit::Instance *, unsigned int)"> method, xp2::Specialization<"GameCore::AI::Targets, void, GameCore::Unit::Instance *, unsigned int">) {
    /* XP2 assembly
    0x21ace70: push   rbx
    0x21ace71: sub    rsp,0x30
    0x21ace75: mov    rbx,rdi
    0x21ace78: mov    QWORD PTR [rsp+0x18],rsi
    0x21ace7d: mov    QWORD PTR [rsp+0x20],rdx
    0x21ace82: mov    QWORD PTR [rsp+0x28],rcx
    0x21ace87: mov    rax,QWORD PTR [rsp+0x28]
    0x21ace8c: mov    QWORD PTR [rsp+0x10],rax
    0x21ace91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21ace96: movups XMMWORD PTR [rsp],xmm0
    0x21ace9a: call   1e20150 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::function<GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Unit::Instance*, unsigned int))::{lambda(GameCore::Unit::Instance*, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::AI::Targets, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Targets*, void (GameCore::AI::Targets::*)(GameCore::Unit::Instance*, unsigned int))::{lambda(GameCore::Unit::Instance*, unsigned int)#1})@plt>
    0x21ace9f: mov    rax,rbx
    0x21acea2: add    rsp,0x30
    0x21acea6: pop    rbx
    0x21acea7: ret
    */
    xp2::unimplemented(0x21ace70);
}

// XP2 pending 0x21b9e30
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::Planning::Manager * object, xp2::Type<"void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x21b9e30: push   rbx
    0x21b9e31: sub    rsp,0x30
    0x21b9e35: mov    rbx,rdi
    0x21b9e38: mov    QWORD PTR [rsp+0x18],rsi
    0x21b9e3d: mov    QWORD PTR [rsp+0x20],rdx
    0x21b9e42: mov    QWORD PTR [rsp+0x28],rcx
    0x21b9e47: mov    rax,QWORD PTR [rsp+0x28]
    0x21b9e4c: mov    QWORD PTR [rsp+0x10],rax
    0x21b9e51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21b9e56: movups XMMWORD PTR [rsp],xmm0
    0x21b9e5a: call   1faf110 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x21b9e5f: mov    rax,rbx
    0x21b9e62: add    rsp,0x30
    0x21b9e66: pop    rbx
    0x21b9e67: ret
    */
    xp2::unimplemented(0x21b9e30);
}

// XP2 pending 0x21b9e70
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::Planning::Manager * object, xp2::Type<"void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x21b9e70: push   rbx
    0x21b9e71: sub    rsp,0x30
    0x21b9e75: mov    rbx,rdi
    0x21b9e78: mov    QWORD PTR [rsp+0x18],rsi
    0x21b9e7d: mov    QWORD PTR [rsp+0x20],rdx
    0x21b9e82: mov    QWORD PTR [rsp+0x28],rcx
    0x21b9e87: mov    rax,QWORD PTR [rsp+0x28]
    0x21b9e8c: mov    QWORD PTR [rsp+0x10],rax
    0x21b9e91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21b9e96: movups XMMWORD PTR [rsp],xmm0
    0x21b9e9a: call   1fb5710 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x21b9e9f: mov    rax,rbx
    0x21b9ea2: add    rsp,0x30
    0x21b9ea6: pop    rbx
    0x21b9ea7: ret
    */
    xp2::unimplemented(0x21b9e70);
}

// XP2 pending 0x21ddfc0
xp2::Type<"std::__1::function<bool (const GameCore::Player::Instance &, int, const char *)>"> Slot(GameCore::AI::VictorySupportFunctions * object, xp2::Type<"bool (GameCore::AI::VictorySupportFunctions::*)(const GameCore::Player::Instance &, int, const char *)"> method, xp2::Specialization<"GameCore::AI::VictorySupportFunctions, bool, const GameCore::Player::Instance &, int, const char *">) {
    /* XP2 assembly
    0x21ddfc0: push   rbx
    0x21ddfc1: sub    rsp,0x30
    0x21ddfc5: mov    rbx,rdi
    0x21ddfc8: mov    QWORD PTR [rsp+0x18],rsi
    0x21ddfcd: mov    QWORD PTR [rsp+0x20],rdx
    0x21ddfd2: mov    QWORD PTR [rsp+0x28],rcx
    0x21ddfd7: mov    rax,QWORD PTR [rsp+0x28]
    0x21ddfdc: mov    QWORD PTR [rsp+0x10],rax
    0x21ddfe1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21ddfe6: movups XMMWORD PTR [rsp],xmm0
    0x21ddfea: call   1e78a30 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::function<GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}, void>(GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1})@plt>
    0x21ddfef: mov    rax,rbx
    0x21ddff2: add    rsp,0x30
    0x21ddff6: pop    rbx
    0x21ddff7: ret
    */
    xp2::unimplemented(0x21ddfc0);
}

// XP2 pending 0x21e3f00
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *)>"> Slot(GameCore::Analysis::Manager * object, xp2::Type<"void (GameCore::Analysis::Manager::*)(const GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Analysis::Manager, void, const GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x21e3f00: push   rbx
    0x21e3f01: sub    rsp,0x30
    0x21e3f05: mov    rbx,rdi
    0x21e3f08: mov    QWORD PTR [rsp+0x18],rsi
    0x21e3f0d: mov    QWORD PTR [rsp+0x20],rdx
    0x21e3f12: mov    QWORD PTR [rsp+0x28],rcx
    0x21e3f17: mov    rax,QWORD PTR [rsp+0x28]
    0x21e3f1c: mov    QWORD PTR [rsp+0x10],rax
    0x21e3f21: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x21e3f26: movups XMMWORD PTR [rsp],xmm0
    0x21e3f2a: call   1f45da0 <std::__1::function<void (GameCore::Player::Instance const*)>::function<GameCore::Message::Slot<GameCore::Analysis::Manager, void, GameCore::Player::Instance const*>(GameCore::Analysis::Manager*, void (GameCore::Analysis::Manager::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Analysis::Manager, void, GameCore::Player::Instance const*>(GameCore::Analysis::Manager*, void (GameCore::Analysis::Manager::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1})@plt>
    0x21e3f2f: mov    rax,rbx
    0x21e3f32: add    rsp,0x30
    0x21e3f36: pop    rbx
    0x21e3f37: ret
    */
    xp2::unimplemented(0x21e3f00);
}

// XP2 pending 0x241c460
xp2::Type<"std::__1::function<void ()>"> Slot(GameEffects::Modifiers::DynamicModifier * object, xp2::Type<"void (GameEffects::Modifiers::DynamicModifier::*)()"> method, xp2::Specialization<"GameEffects::Modifiers::DynamicModifier, void">) {
    /* XP2 assembly
    0x241c460: push   rbx
    0x241c461: sub    rsp,0x30
    0x241c465: mov    rbx,rdi
    0x241c468: mov    QWORD PTR [rsp+0x18],rsi
    0x241c46d: mov    QWORD PTR [rsp+0x20],rdx
    0x241c472: mov    QWORD PTR [rsp+0x28],rcx
    0x241c477: mov    rax,QWORD PTR [rsp+0x28]
    0x241c47c: mov    QWORD PTR [rsp+0x10],rax
    0x241c481: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x241c486: movups XMMWORD PTR [rsp],xmm0
    0x241c48a: call   1e221f0 <std::__1::function<void ()>::function<GameCore::Message::Slot<GameEffects::Modifiers::DynamicModifier, void>(GameEffects::Modifiers::DynamicModifier*, void (GameEffects::Modifiers::DynamicModifier::*)())::{lambda()#1}, void>(GameCore::Message::Slot<GameEffects::Modifiers::DynamicModifier, void>(GameEffects::Modifiers::DynamicModifier*, void (GameEffects::Modifiers::DynamicModifier::*)())::{lambda()#1})@plt>
    0x241c48f: mov    rax,rbx
    0x241c492: add    rsp,0x30
    0x241c496: pop    rbx
    0x241c497: ret
    */
    xp2::unimplemented(0x241c460);
}

// XP2 pending 0x241c4e0
xp2::Type<"std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)>"> Slot(GameEffects::Modifiers::DynamicModifier * object, xp2::Type<"void (GameEffects::Modifiers::DynamicModifier::*)(std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)"> method, xp2::Specialization<"GameEffects::Modifiers::DynamicModifier, void, std::__1::shared_ptr<GameEffects::IModifierObject> &, bool">) {
    /* XP2 assembly
    0x241c4e0: push   rbx
    0x241c4e1: sub    rsp,0x30
    0x241c4e5: mov    rbx,rdi
    0x241c4e8: mov    QWORD PTR [rsp+0x18],rsi
    0x241c4ed: mov    QWORD PTR [rsp+0x20],rdx
    0x241c4f2: mov    QWORD PTR [rsp+0x28],rcx
    0x241c4f7: mov    rax,QWORD PTR [rsp+0x28]
    0x241c4fc: mov    QWORD PTR [rsp+0x10],rax
    0x241c501: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x241c506: movups XMMWORD PTR [rsp],xmm0
    0x241c50a: call   1e6fcb0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)>::function<GameCore::Message::Slot<GameEffects::Modifiers::DynamicModifier, void, std::__1::shared_ptr<GameEffects::IModifierObject>&, bool>(GameEffects::Modifiers::DynamicModifier*, void (GameEffects::Modifiers::DynamicModifier::*)(std::__1::shared_ptr<GameEffects::IModifierObject>&, bool))::{lambda(std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)#1}, void>(GameCore::Message::Slot<GameEffects::Modifiers::DynamicModifier, void, std::__1::shared_ptr<GameEffects::IModifierObject>&, bool>(GameEffects::Modifiers::DynamicModifier*, void (GameEffects::Modifiers::DynamicModifier::*)(std::__1::shared_ptr<GameEffects::IModifierObject>&, bool))::{lambda(std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)#1})@plt>
    0x241c50f: mov    rax,rbx
    0x241c512: add    rsp,0x30
    0x241c516: pop    rbx
    0x241c517: ret
    */
    xp2::unimplemented(0x241c4e0);
}

// XP2 pending 0x241c9b0
xp2::Type<"std::__1::function<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)>"> Slot(GameEffects::Modifiers::DynamicModifier * object, xp2::Type<"void (GameEffects::Modifiers::DynamicModifier::*)(const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)"> method, xp2::Specialization<"GameEffects::Modifiers::DynamicModifier, void, const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState">) {
    /* XP2 assembly
    0x241c9b0: push   rbx
    0x241c9b1: sub    rsp,0x30
    0x241c9b5: mov    rbx,rdi
    0x241c9b8: mov    QWORD PTR [rsp+0x18],rsi
    0x241c9bd: mov    QWORD PTR [rsp+0x20],rdx
    0x241c9c2: mov    QWORD PTR [rsp+0x28],rcx
    0x241c9c7: mov    rax,QWORD PTR [rsp+0x28]
    0x241c9cc: mov    QWORD PTR [rsp+0x10],rax
    0x241c9d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x241c9d6: movups XMMWORD PTR [rsp],xmm0
    0x241c9da: call   1e286f0 <std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)>::function<GameCore::Message::Slot<GameEffects::Modifiers::DynamicModifier, void, GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState>(GameEffects::Modifiers::DynamicModifier*, void (GameEffects::Modifiers::DynamicModifier::*)(GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState))::{lambda(GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)#1}, void>(GameCore::Message::Slot<GameEffects::Modifiers::DynamicModifier, void, GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState>(GameEffects::Modifiers::DynamicModifier*, void (GameEffects::Modifiers::DynamicModifier::*)(GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState))::{lambda(GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)#1})@plt>
    0x241c9df: mov    rax,rbx
    0x241c9e2: add    rsp,0x30
    0x241c9e6: pop    rbx
    0x241c9e7: ret
    */
    xp2::unimplemented(0x241c9b0);
}

// XP2 pending 0x2424b70
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)>"> Slot(GameEffects::Requirements::AttackerPlotRequirement * object, xp2::Type<"void (GameEffects::Requirements::AttackerPlotRequirement::*)(GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)"> method, xp2::Specialization<"GameEffects::Requirements::AttackerPlotRequirement, void, GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &">) {
    /* XP2 assembly
    0x2424b70: push   rbx
    0x2424b71: sub    rsp,0x30
    0x2424b75: mov    rbx,rdi
    0x2424b78: mov    QWORD PTR [rsp+0x18],rsi
    0x2424b7d: mov    QWORD PTR [rsp+0x20],rdx
    0x2424b82: mov    QWORD PTR [rsp+0x28],rcx
    0x2424b87: mov    rax,QWORD PTR [rsp+0x28]
    0x2424b8c: mov    QWORD PTR [rsp+0x10],rax
    0x2424b91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2424b96: movups XMMWORD PTR [rsp],xmm0
    0x2424b9a: call   1eed740 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::function<GameCore::Message::Slot<GameEffects::Requirements::AttackerPlotRequirement, void, GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&>(GameEffects::Requirements::AttackerPlotRequirement*, void (GameEffects::Requirements::AttackerPlotRequirement::*)(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&))::{lambda(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)#1}, void>(GameCore::Message::Slot<GameEffects::Requirements::AttackerPlotRequirement, void, GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&>(GameEffects::Requirements::AttackerPlotRequirement*, void (GameEffects::Requirements::AttackerPlotRequirement::*)(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&))::{lambda(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)#1})@plt>
    0x2424b9f: mov    rax,rbx
    0x2424ba2: add    rsp,0x30
    0x2424ba6: pop    rbx
    0x2424ba7: ret
    */
    xp2::unimplemented(0x2424b70);
}

// XP2 pending 0x242e7f0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::City::Instance *, GameCore::BuildingTypes, int, bool">) {
    /* XP2 assembly
    0x242e7f0: push   rbx
    0x242e7f1: sub    rsp,0x30
    0x242e7f5: mov    rbx,rdi
    0x242e7f8: mov    QWORD PTR [rsp+0x18],rsi
    0x242e7fd: mov    QWORD PTR [rsp+0x20],rdx
    0x242e802: mov    QWORD PTR [rsp+0x28],rcx
    0x242e807: mov    rax,QWORD PTR [rsp+0x28]
    0x242e80c: mov    QWORD PTR [rsp+0x10],rax
    0x242e811: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242e816: movups XMMWORD PTR [rsp],xmm0
    0x242e81a: call   1ee9c90 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool)#1})@plt>
    0x242e81f: mov    rax,rbx
    0x242e822: add    rsp,0x30
    0x242e826: pop    rbx
    0x242e827: ret
    */
    xp2::unimplemented(0x242e7f0);
}

// XP2 pending 0x242e8a0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::City::Instance *, GameCore::BuildingTypes, bool)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::City::Instance *, GameCore::BuildingTypes, bool">) {
    /* XP2 assembly
    0x242e8a0: push   rbx
    0x242e8a1: sub    rsp,0x30
    0x242e8a5: mov    rbx,rdi
    0x242e8a8: mov    QWORD PTR [rsp+0x18],rsi
    0x242e8ad: mov    QWORD PTR [rsp+0x20],rdx
    0x242e8b2: mov    QWORD PTR [rsp+0x28],rcx
    0x242e8b7: mov    rax,QWORD PTR [rsp+0x28]
    0x242e8bc: mov    QWORD PTR [rsp+0x10],rax
    0x242e8c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242e8c6: movups XMMWORD PTR [rsp],xmm0
    0x242e8ca: call   1e07cd0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance const*, GameCore::BuildingTypes, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance const*, GameCore::BuildingTypes, bool))::{lambda(GameCore::City::Instance const*, GameCore::BuildingTypes, bool)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance const*, GameCore::BuildingTypes, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance const*, GameCore::BuildingTypes, bool))::{lambda(GameCore::City::Instance const*, GameCore::BuildingTypes, bool)#1})@plt>
    0x242e8cf: mov    rax,rbx
    0x242e8d2: add    rsp,0x30
    0x242e8d6: pop    rbx
    0x242e8d7: ret
    */
    xp2::unimplemented(0x242e8a0);
}

// XP2 pending 0x242e8e0
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ProjectTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::City::Instance *, GameCore::ProjectTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::City::Instance *, GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x242e8e0: push   rbx
    0x242e8e1: sub    rsp,0x30
    0x242e8e5: mov    rbx,rdi
    0x242e8e8: mov    QWORD PTR [rsp+0x18],rsi
    0x242e8ed: mov    QWORD PTR [rsp+0x20],rdx
    0x242e8f2: mov    QWORD PTR [rsp+0x28],rcx
    0x242e8f7: mov    rax,QWORD PTR [rsp+0x28]
    0x242e8fc: mov    QWORD PTR [rsp+0x10],rax
    0x242e901: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242e906: movups XMMWORD PTR [rsp],xmm0
    0x242e90a: call   1e677f0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance*, GameCore::ProjectTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance*, GameCore::ProjectTypes))::{lambda(GameCore::City::Instance*, GameCore::ProjectTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance*, GameCore::ProjectTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance*, GameCore::ProjectTypes))::{lambda(GameCore::City::Instance*, GameCore::ProjectTypes)#1})@plt>
    0x242e90f: mov    rax,rbx
    0x242e912: add    rsp,0x30
    0x242e916: pop    rbx
    0x242e917: ret
    */
    xp2::unimplemented(0x242e8e0);
}

// XP2 pending 0x242e920
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::CivicTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Player::Instance *, GameCore::CivicTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x242e920: push   rbx
    0x242e921: sub    rsp,0x30
    0x242e925: mov    rbx,rdi
    0x242e928: mov    QWORD PTR [rsp+0x18],rsi
    0x242e92d: mov    QWORD PTR [rsp+0x20],rdx
    0x242e932: mov    QWORD PTR [rsp+0x28],rcx
    0x242e937: mov    rax,QWORD PTR [rsp+0x28]
    0x242e93c: mov    QWORD PTR [rsp+0x10],rax
    0x242e941: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242e946: movups XMMWORD PTR [rsp],xmm0
    0x242e94a: call   1fa3920 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::CivicTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance const*, GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::CivicTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance const*, GameCore::CivicTypes)#1})@plt>
    0x242e94f: mov    rax,rbx
    0x242e952: add    rsp,0x30
    0x242e956: pop    rbx
    0x242e957: ret
    */
    xp2::unimplemented(0x242e920);
}

// XP2 pending 0x242ea30
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool">) {
    /* XP2 assembly
    0x242ea30: push   rbx
    0x242ea31: sub    rsp,0x30
    0x242ea35: mov    rbx,rdi
    0x242ea38: mov    QWORD PTR [rsp+0x18],rsi
    0x242ea3d: mov    QWORD PTR [rsp+0x20],rdx
    0x242ea42: mov    QWORD PTR [rsp+0x28],rcx
    0x242ea47: mov    rax,QWORD PTR [rsp+0x28]
    0x242ea4c: mov    QWORD PTR [rsp+0x10],rax
    0x242ea51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ea56: movups XMMWORD PTR [rsp],xmm0
    0x242ea5a: call   1e6ae50 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1})@plt>
    0x242ea5f: mov    rax,rbx
    0x242ea62: add    rsp,0x30
    0x242ea66: pop    rbx
    0x242ea67: ret
    */
    xp2::unimplemented(0x242ea30);
}

// XP2 pending 0x242ea70
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x242ea70: push   rbx
    0x242ea71: sub    rsp,0x30
    0x242ea75: mov    rbx,rdi
    0x242ea78: mov    QWORD PTR [rsp+0x18],rsi
    0x242ea7d: mov    QWORD PTR [rsp+0x20],rdx
    0x242ea82: mov    QWORD PTR [rsp+0x28],rcx
    0x242ea87: mov    rax,QWORD PTR [rsp+0x28]
    0x242ea8c: mov    QWORD PTR [rsp+0x10],rax
    0x242ea91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ea96: movups XMMWORD PTR [rsp],xmm0
    0x242ea9a: call   1f57c30 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1})@plt>
    0x242ea9f: mov    rax,rbx
    0x242eaa2: add    rsp,0x30
    0x242eaa6: pop    rbx
    0x242eaa7: ret
    */
    xp2::unimplemented(0x242ea70);
}

// XP2 pending 0x242eb10
xp2::Type<"std::__1::function<void (GameCore::District::Instance *const &, bool)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::District::Instance *const &, bool)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::District::Instance *const &, bool">) {
    /* XP2 assembly
    0x242eb10: push   rbx
    0x242eb11: sub    rsp,0x30
    0x242eb15: mov    rbx,rdi
    0x242eb18: mov    QWORD PTR [rsp+0x18],rsi
    0x242eb1d: mov    QWORD PTR [rsp+0x20],rdx
    0x242eb22: mov    QWORD PTR [rsp+0x28],rcx
    0x242eb27: mov    rax,QWORD PTR [rsp+0x28]
    0x242eb2c: mov    QWORD PTR [rsp+0x10],rax
    0x242eb31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242eb36: movups XMMWORD PTR [rsp],xmm0
    0x242eb3a: call   1f0e540 <std::__1::function<void (GameCore::District::Instance* const&, bool)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::District::Instance* const&, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::District::Instance* const&, bool))::{lambda(GameCore::District::Instance* const&, bool)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::District::Instance* const&, bool>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::District::Instance* const&, bool))::{lambda(GameCore::District::Instance* const&, bool)#1})@plt>
    0x242eb3f: mov    rax,rbx
    0x242eb42: add    rsp,0x30
    0x242eb46: pop    rbx
    0x242eb47: ret
    */
    xp2::unimplemented(0x242eb10);
}

// XP2 pending 0x242ec20
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *const &)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance *const &)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Player::Instance *const &">) {
    /* XP2 assembly
    0x242ec20: push   rbx
    0x242ec21: sub    rsp,0x30
    0x242ec25: mov    rbx,rdi
    0x242ec28: mov    QWORD PTR [rsp+0x18],rsi
    0x242ec2d: mov    QWORD PTR [rsp+0x20],rdx
    0x242ec32: mov    QWORD PTR [rsp+0x28],rcx
    0x242ec37: mov    rax,QWORD PTR [rsp+0x28]
    0x242ec3c: mov    QWORD PTR [rsp+0x10],rax
    0x242ec41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ec46: movups XMMWORD PTR [rsp],xmm0
    0x242ec4a: call   1ec9f50 <std::__1::function<void (GameCore::Player::Instance* const&)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance* const&>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance* const&))::{lambda(GameCore::Player::Instance* const&)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance* const&>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance* const&))::{lambda(GameCore::Player::Instance* const&)#1})@plt>
    0x242ec4f: mov    rax,rbx
    0x242ec52: add    rsp,0x30
    0x242ec56: pop    rbx
    0x242ec57: ret
    */
    xp2::unimplemented(0x242ec20);
}

// XP2 pending 0x242ed10
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *const &, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance *const &, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Player::Instance *const &, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes">) {
    /* XP2 assembly
    0x242ed10: push   rbx
    0x242ed11: sub    rsp,0x30
    0x242ed15: mov    rbx,rdi
    0x242ed18: mov    QWORD PTR [rsp+0x18],rsi
    0x242ed1d: mov    QWORD PTR [rsp+0x20],rdx
    0x242ed22: mov    QWORD PTR [rsp+0x28],rcx
    0x242ed27: mov    rax,QWORD PTR [rsp+0x28]
    0x242ed2c: mov    QWORD PTR [rsp+0x10],rax
    0x242ed31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ed36: movups XMMWORD PTR [rsp],xmm0
    0x242ed3a: call   1f9cec0 <std::__1::function<void (GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes))::{lambda(GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes))::{lambda(GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)#1})@plt>
    0x242ed3f: mov    rax,rbx
    0x242ed42: add    rsp,0x30
    0x242ed46: pop    rbx
    0x242ed47: ret
    */
    xp2::unimplemented(0x242ed10);
}

// XP2 pending 0x242ee20
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::PolicyTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Player::Instance *, GameCore::PolicyTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x242ee20: push   rbx
    0x242ee21: sub    rsp,0x30
    0x242ee25: mov    rbx,rdi
    0x242ee28: mov    QWORD PTR [rsp+0x18],rsi
    0x242ee2d: mov    QWORD PTR [rsp+0x20],rdx
    0x242ee32: mov    QWORD PTR [rsp+0x28],rcx
    0x242ee37: mov    rax,QWORD PTR [rsp+0x28]
    0x242ee3c: mov    QWORD PTR [rsp+0x10],rax
    0x242ee41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ee46: movups XMMWORD PTR [rsp],xmm0
    0x242ee4a: call   1f903d0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PolicyTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::PolicyTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::PolicyTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PolicyTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::PolicyTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::PolicyTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PolicyTypes)#1})@plt>
    0x242ee4f: mov    rax,rbx
    0x242ee52: add    rsp,0x30
    0x242ee56: pop    rbx
    0x242ee57: ret
    */
    xp2::unimplemented(0x242ee20);
}

// XP2 pending 0x242eef0
xp2::Type<"std::__1::function<void ()>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)()"> method, xp2::Specialization<"GameEffects::GameEventHandler, void">) {
    /* XP2 assembly
    0x242eef0: push   rbx
    0x242eef1: sub    rsp,0x30
    0x242eef5: mov    rbx,rdi
    0x242eef8: mov    QWORD PTR [rsp+0x18],rsi
    0x242eefd: mov    QWORD PTR [rsp+0x20],rdx
    0x242ef02: mov    QWORD PTR [rsp+0x28],rcx
    0x242ef07: mov    rax,QWORD PTR [rsp+0x28]
    0x242ef0c: mov    QWORD PTR [rsp+0x10],rax
    0x242ef11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ef16: movups XMMWORD PTR [rsp],xmm0
    0x242ef1a: call   1f031c0 <std::__1::function<void ()>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)())::{lambda()#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)())::{lambda()#1})@plt>
    0x242ef1f: mov    rax,rbx
    0x242ef22: add    rsp,0x30
    0x242ef26: pop    rbx
    0x242ef27: ret
    */
    xp2::unimplemented(0x242eef0);
}

// XP2 pending 0x242ef30
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Player::Instance *, GameCore::GovernmentTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x242ef30: push   rbx
    0x242ef31: sub    rsp,0x30
    0x242ef35: mov    rbx,rdi
    0x242ef38: mov    QWORD PTR [rsp+0x18],rsi
    0x242ef3d: mov    QWORD PTR [rsp+0x20],rdx
    0x242ef42: mov    QWORD PTR [rsp+0x28],rcx
    0x242ef47: mov    rax,QWORD PTR [rsp+0x28]
    0x242ef4c: mov    QWORD PTR [rsp+0x10],rax
    0x242ef51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242ef56: movups XMMWORD PTR [rsp],xmm0
    0x242ef5a: call   1edead0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::GovernmentTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::GovernmentTypes))::{lambda(GameCore::Player::Instance const*, GameCore::GovernmentTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::GovernmentTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::GovernmentTypes))::{lambda(GameCore::Player::Instance const*, GameCore::GovernmentTypes)#1})@plt>
    0x242ef5f: mov    rax,rbx
    0x242ef62: add    rsp,0x30
    0x242ef66: pop    rbx
    0x242ef67: ret
    */
    xp2::unimplemented(0x242ef30);
}

// XP2 pending 0x242efe0
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x242efe0: push   rbx
    0x242efe1: sub    rsp,0x30
    0x242efe5: mov    rbx,rdi
    0x242efe8: mov    QWORD PTR [rsp+0x18],rsi
    0x242efed: mov    QWORD PTR [rsp+0x20],rdx
    0x242eff2: mov    QWORD PTR [rsp+0x28],rcx
    0x242eff7: mov    rax,QWORD PTR [rsp+0x28]
    0x242effc: mov    QWORD PTR [rsp+0x10],rax
    0x242f001: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f006: movups XMMWORD PTR [rsp],xmm0
    0x242f00a: call   1f46340 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::TechTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance const*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::TechTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance const*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance const*, GameCore::TechTypes)#1})@plt>
    0x242f00f: mov    rax,rbx
    0x242f012: add    rsp,0x30
    0x242f016: pop    rbx
    0x242f017: ret
    */
    xp2::unimplemented(0x242efe0);
}

// XP2 pending 0x242f090
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *const &)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance *const &)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Unit::Instance *const &">) {
    /* XP2 assembly
    0x242f090: push   rbx
    0x242f091: sub    rsp,0x30
    0x242f095: mov    rbx,rdi
    0x242f098: mov    QWORD PTR [rsp+0x18],rsi
    0x242f09d: mov    QWORD PTR [rsp+0x20],rdx
    0x242f0a2: mov    QWORD PTR [rsp+0x28],rcx
    0x242f0a7: mov    rax,QWORD PTR [rsp+0x28]
    0x242f0ac: mov    QWORD PTR [rsp+0x10],rax
    0x242f0b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f0b6: movups XMMWORD PTR [rsp],xmm0
    0x242f0ba: call   1e8ef60 <std::__1::function<void (GameCore::Unit::Instance* const&)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance* const&>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance* const&))::{lambda(GameCore::Unit::Instance* const&)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance* const&>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance* const&))::{lambda(GameCore::Unit::Instance* const&)#1})@plt>
    0x242f0bf: mov    rax,rbx
    0x242f0c2: add    rsp,0x30
    0x242f0c6: pop    rbx
    0x242f0c7: ret
    */
    xp2::unimplemented(0x242f090);
}

// XP2 pending 0x242f140
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Unit::Instance *, GameCore::UnitAbilityTypes">) {
    /* XP2 assembly
    0x242f140: push   rbx
    0x242f141: sub    rsp,0x30
    0x242f145: mov    rbx,rdi
    0x242f148: mov    QWORD PTR [rsp+0x18],rsi
    0x242f14d: mov    QWORD PTR [rsp+0x20],rdx
    0x242f152: mov    QWORD PTR [rsp+0x28],rcx
    0x242f157: mov    rax,QWORD PTR [rsp+0x28]
    0x242f15c: mov    QWORD PTR [rsp+0x10],rax
    0x242f161: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f166: movups XMMWORD PTR [rsp],xmm0
    0x242f16a: call   1e5d5d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes)#1})@plt>
    0x242f16f: mov    rax,rbx
    0x242f172: add    rsp,0x30
    0x242f176: pop    rbx
    0x242f177: ret
    */
    xp2::unimplemented(0x242f140);
}

// XP2 pending 0x242f1f0
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x242f1f0: push   rbx
    0x242f1f1: sub    rsp,0x30
    0x242f1f5: mov    rbx,rdi
    0x242f1f8: mov    QWORD PTR [rsp+0x18],rsi
    0x242f1fd: mov    QWORD PTR [rsp+0x20],rdx
    0x242f202: mov    QWORD PTR [rsp+0x28],rcx
    0x242f207: mov    rax,QWORD PTR [rsp+0x28]
    0x242f20c: mov    QWORD PTR [rsp+0x10],rax
    0x242f211: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f216: movups XMMWORD PTR [rsp],xmm0
    0x242f21a: call   1f55bf0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)#1})@plt>
    0x242f21f: mov    rax,rbx
    0x242f222: add    rsp,0x30
    0x242f226: pop    rbx
    0x242f227: ret
    */
    xp2::unimplemented(0x242f1f0);
}

// XP2 pending 0x242f460
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int">) {
    /* XP2 assembly
    0x242f460: push   rbx
    0x242f461: sub    rsp,0x30
    0x242f465: mov    rbx,rdi
    0x242f468: mov    QWORD PTR [rsp+0x18],rsi
    0x242f46d: mov    QWORD PTR [rsp+0x20],rdx
    0x242f472: mov    QWORD PTR [rsp+0x28],rcx
    0x242f477: mov    rax,QWORD PTR [rsp+0x28]
    0x242f47c: mov    QWORD PTR [rsp+0x10],rax
    0x242f481: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f486: movups XMMWORD PTR [rsp],xmm0
    0x242f48a: call   1f71db0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1})@plt>
    0x242f48f: mov    rax,rbx
    0x242f492: add    rsp,0x30
    0x242f496: pop    rbx
    0x242f497: ret
    */
    xp2::unimplemented(0x242f460);
}

// XP2 pending 0x242f4a0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x242f4a0: push   rbx
    0x242f4a1: sub    rsp,0x30
    0x242f4a5: mov    rbx,rdi
    0x242f4a8: mov    QWORD PTR [rsp+0x18],rsi
    0x242f4ad: mov    QWORD PTR [rsp+0x20],rdx
    0x242f4b2: mov    QWORD PTR [rsp+0x28],rcx
    0x242f4b7: mov    rax,QWORD PTR [rsp+0x28]
    0x242f4bc: mov    QWORD PTR [rsp+0x10],rax
    0x242f4c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f4c6: movups XMMWORD PTR [rsp],xmm0
    0x242f4ca: call   1fa1ce0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)#1})@plt>
    0x242f4cf: mov    rax,rbx
    0x242f4d2: add    rsp,0x30
    0x242f4d6: pop    rbx
    0x242f4d7: ret
    */
    xp2::unimplemented(0x242f4a0);
}

// XP2 pending 0x242f4e0
xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Governor::Instance *, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Governor::Instance *, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x242f4e0: push   rbx
    0x242f4e1: sub    rsp,0x30
    0x242f4e5: mov    rbx,rdi
    0x242f4e8: mov    QWORD PTR [rsp+0x18],rsi
    0x242f4ed: mov    QWORD PTR [rsp+0x20],rdx
    0x242f4f2: mov    QWORD PTR [rsp+0x28],rcx
    0x242f4f7: mov    rax,QWORD PTR [rsp+0x28]
    0x242f4fc: mov    QWORD PTR [rsp+0x10],rax
    0x242f501: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f506: movups XMMWORD PTR [rsp],xmm0
    0x242f50a: call   1ed39d0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Governor::Instance const*, GameCore::City::Instance const*>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Governor::Instance const*, GameCore::City::Instance const*))::{lambda(GameCore::Governor::Instance const*, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Governor::Instance const*, GameCore::City::Instance const*>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Governor::Instance const*, GameCore::City::Instance const*))::{lambda(GameCore::Governor::Instance const*, GameCore::City::Instance const*)#1})@plt>
    0x242f50f: mov    rax,rbx
    0x242f512: add    rsp,0x30
    0x242f516: pop    rbx
    0x242f517: ret
    */
    xp2::unimplemented(0x242f4e0);
}

// XP2 pending 0x242f520
xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes">) {
    /* XP2 assembly
    0x242f520: push   rbx
    0x242f521: sub    rsp,0x30
    0x242f525: mov    rbx,rdi
    0x242f528: mov    QWORD PTR [rsp+0x18],rsi
    0x242f52d: mov    QWORD PTR [rsp+0x20],rdx
    0x242f532: mov    QWORD PTR [rsp+0x28],rcx
    0x242f537: mov    rax,QWORD PTR [rsp+0x28]
    0x242f53c: mov    QWORD PTR [rsp+0x10],rax
    0x242f541: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f546: movups XMMWORD PTR [rsp],xmm0
    0x242f54a: call   1f9fa30 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes))::{lambda(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes))::{lambda(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)#1})@plt>
    0x242f54f: mov    rax,rbx
    0x242f552: add    rsp,0x30
    0x242f556: pop    rbx
    0x242f557: ret
    */
    xp2::unimplemented(0x242f520);
}

// XP2 pending 0x242f5b0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance &, GameCore::Player::Instance &, int)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Player::Instance &, GameCore::Player::Instance &, int">) {
    /* XP2 assembly
    0x242f5b0: push   rbx
    0x242f5b1: sub    rsp,0x30
    0x242f5b5: mov    rbx,rdi
    0x242f5b8: mov    QWORD PTR [rsp+0x18],rsi
    0x242f5bd: mov    QWORD PTR [rsp+0x20],rdx
    0x242f5c2: mov    QWORD PTR [rsp+0x28],rcx
    0x242f5c7: mov    rax,QWORD PTR [rsp+0x28]
    0x242f5cc: mov    QWORD PTR [rsp+0x10],rax
    0x242f5d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f5d6: movups XMMWORD PTR [rsp],xmm0
    0x242f5da: call   1f0a260 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance&, GameCore::Player::Instance&, int>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance&, GameCore::Player::Instance&, int))::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance&, int)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance&, GameCore::Player::Instance&, int>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::Player::Instance&, GameCore::Player::Instance&, int))::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance&, int)#1})@plt>
    0x242f5df: mov    rax,rbx
    0x242f5e2: add    rsp,0x30
    0x242f5e6: pop    rbx
    0x242f5e7: ret
    */
    xp2::unimplemented(0x242f5b0);
}

// XP2 pending 0x242f5f0
xp2::Type<"std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::CommemorationTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::CommemorationTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x242f5f0: push   rbx
    0x242f5f1: sub    rsp,0x30
    0x242f5f5: mov    rbx,rdi
    0x242f5f8: mov    QWORD PTR [rsp+0x18],rsi
    0x242f5fd: mov    QWORD PTR [rsp+0x20],rdx
    0x242f602: mov    QWORD PTR [rsp+0x28],rcx
    0x242f607: mov    rax,QWORD PTR [rsp+0x28]
    0x242f60c: mov    QWORD PTR [rsp+0x10],rax
    0x242f611: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f616: movups XMMWORD PTR [rsp],xmm0
    0x242f61a: call   1e664c0 <std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::CommemorationTypes, GameCore::PlayerTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::CommemorationTypes, GameCore::PlayerTypes))::{lambda(GameCore::CommemorationTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::CommemorationTypes, GameCore::PlayerTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::CommemorationTypes, GameCore::PlayerTypes))::{lambda(GameCore::CommemorationTypes, GameCore::PlayerTypes)#1})@plt>
    0x242f61f: mov    rax,rbx
    0x242f622: add    rsp,0x30
    0x242f626: pop    rbx
    0x242f627: ret
    */
    xp2::unimplemented(0x242f5f0);
}

// XP2 pending 0x242f670
xp2::Type<"std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x242f670: push   rbx
    0x242f671: sub    rsp,0x30
    0x242f675: mov    rbx,rdi
    0x242f678: mov    QWORD PTR [rsp+0x18],rsi
    0x242f67d: mov    QWORD PTR [rsp+0x20],rdx
    0x242f682: mov    QWORD PTR [rsp+0x28],rcx
    0x242f687: mov    rax,QWORD PTR [rsp+0x28]
    0x242f68c: mov    QWORD PTR [rsp+0x10],rax
    0x242f691: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f696: movups XMMWORD PTR [rsp],xmm0
    0x242f69a: call   1f49e20 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)#1})@plt>
    0x242f69f: mov    rax,rbx
    0x242f6a2: add    rsp,0x30
    0x242f6a6: pop    rbx
    0x242f6a7: ret
    */
    xp2::unimplemented(0x242f670);
}

// XP2 pending 0x242f6d0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID">) {
    /* XP2 assembly
    0x242f6d0: push   rbx
    0x242f6d1: sub    rsp,0x30
    0x242f6d5: mov    rbx,rdi
    0x242f6d8: mov    QWORD PTR [rsp+0x18],rsi
    0x242f6dd: mov    QWORD PTR [rsp+0x20],rdx
    0x242f6e2: mov    QWORD PTR [rsp+0x28],rcx
    0x242f6e7: mov    rax,QWORD PTR [rsp+0x28]
    0x242f6ec: mov    QWORD PTR [rsp+0x10],rax
    0x242f6f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f6f6: movups XMMWORD PTR [rsp],xmm0
    0x242f6fa: call   1e10ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)#1})@plt>
    0x242f6ff: mov    rax,rbx
    0x242f702: add    rsp,0x30
    0x242f706: pop    rbx
    0x242f707: ret
    */
    xp2::unimplemented(0x242f6d0);
}

// XP2 pending 0x242f750
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::GreatWorkTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::City::Instance *, GameCore::GreatWorkTypes)"> method, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::City::Instance *, GameCore::GreatWorkTypes">) {
    /* XP2 assembly
    0x242f750: push   rbx
    0x242f751: sub    rsp,0x30
    0x242f755: mov    rbx,rdi
    0x242f758: mov    QWORD PTR [rsp+0x18],rsi
    0x242f75d: mov    QWORD PTR [rsp+0x20],rdx
    0x242f762: mov    QWORD PTR [rsp+0x28],rcx
    0x242f767: mov    rax,QWORD PTR [rsp+0x28]
    0x242f76c: mov    QWORD PTR [rsp+0x10],rax
    0x242f771: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x242f776: movups XMMWORD PTR [rsp],xmm0
    0x242f77a: call   1e11a50 <std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)>::function<GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance*, GameCore::GreatWorkTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance*, GameCore::GreatWorkTypes))::{lambda(GameCore::City::Instance*, GameCore::GreatWorkTypes)#1}, void>(GameCore::Message::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance*, GameCore::GreatWorkTypes>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance*, GameCore::GreatWorkTypes))::{lambda(GameCore::City::Instance*, GameCore::GreatWorkTypes)#1})@plt>
    0x242f77f: mov    rax,rbx
    0x242f782: add    rsp,0x30
    0x242f786: pop    rbx
    0x242f787: ret
    */
    xp2::unimplemented(0x242f750);
}

// XP2 pending 0x263dbb0
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *">) {
    /* XP2 assembly
    0x263dbb0: push   rbx
    0x263dbb1: sub    rsp,0x30
    0x263dbb5: mov    rbx,rdi
    0x263dbb8: mov    QWORD PTR [rsp+0x18],rsi
    0x263dbbd: mov    QWORD PTR [rsp+0x20],rdx
    0x263dbc2: mov    QWORD PTR [rsp+0x28],rcx
    0x263dbc7: mov    rax,QWORD PTR [rsp+0x28]
    0x263dbcc: mov    QWORD PTR [rsp+0x10],rax
    0x263dbd1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263dbd6: movups XMMWORD PTR [rsp],xmm0
    0x263dbda: call   1e79b70 <std::__1::function<void (GameCore::Barbarian::Instance*)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*))::{lambda(GameCore::Barbarian::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*))::{lambda(GameCore::Barbarian::Instance*)#1})@plt>
    0x263dbdf: mov    rax,rbx
    0x263dbe2: add    rsp,0x30
    0x263dbe6: pop    rbx
    0x263dbe7: ret
    */
    xp2::unimplemented(0x263dbb0);
}

// XP2 pending 0x263dc50
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x263dc50: push   rbx
    0x263dc51: sub    rsp,0x30
    0x263dc55: mov    rbx,rdi
    0x263dc58: mov    QWORD PTR [rsp+0x18],rsi
    0x263dc5d: mov    QWORD PTR [rsp+0x20],rdx
    0x263dc62: mov    QWORD PTR [rsp+0x28],rcx
    0x263dc67: mov    rax,QWORD PTR [rsp+0x28]
    0x263dc6c: mov    QWORD PTR [rsp+0x10],rax
    0x263dc71: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263dc76: movups XMMWORD PTR [rsp],xmm0
    0x263dc7a: call   1e10200 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::TechTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::TechTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::TechTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::TechTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::TechTypes)#1})@plt>
    0x263dc7f: mov    rax,rbx
    0x263dc82: add    rsp,0x30
    0x263dc86: pop    rbx
    0x263dc87: ret
    */
    xp2::unimplemented(0x263dc50);
}

// XP2 pending 0x263dcf0
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *, GameCore::UnitTypes)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x263dcf0: push   rbx
    0x263dcf1: sub    rsp,0x30
    0x263dcf5: mov    rbx,rdi
    0x263dcf8: mov    QWORD PTR [rsp+0x18],rsi
    0x263dcfd: mov    QWORD PTR [rsp+0x20],rdx
    0x263dd02: mov    QWORD PTR [rsp+0x28],rcx
    0x263dd07: mov    rax,QWORD PTR [rsp+0x28]
    0x263dd0c: mov    QWORD PTR [rsp+0x10],rax
    0x263dd11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263dd16: movups XMMWORD PTR [rsp],xmm0
    0x263dd1a: call   1f659d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::UnitTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::UnitTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::UnitTypes)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::UnitTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::UnitTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::UnitTypes)#1})@plt>
    0x263dd1f: mov    rax,rbx
    0x263dd22: add    rsp,0x30
    0x263dd26: pop    rbx
    0x263dd27: ret
    */
    xp2::unimplemented(0x263dcf0);
}

// XP2 pending 0x263dd90
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x263dd90: push   rbx
    0x263dd91: sub    rsp,0x30
    0x263dd95: mov    rbx,rdi
    0x263dd98: mov    QWORD PTR [rsp+0x18],rsi
    0x263dd9d: mov    QWORD PTR [rsp+0x20],rdx
    0x263dda2: mov    QWORD PTR [rsp+0x28],rcx
    0x263dda7: mov    rax,QWORD PTR [rsp+0x28]
    0x263ddac: mov    QWORD PTR [rsp+0x10],rax
    0x263ddb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263ddb6: movups XMMWORD PTR [rsp],xmm0
    0x263ddba: call   1e845e0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes)#1})@plt>
    0x263ddbf: mov    rax,rbx
    0x263ddc2: add    rsp,0x30
    0x263ddc6: pop    rbx
    0x263ddc7: ret
    */
    xp2::unimplemented(0x263dd90);
}

// XP2 pending 0x263de30
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x263de30: push   rbx
    0x263de31: sub    rsp,0x30
    0x263de35: mov    rbx,rdi
    0x263de38: mov    QWORD PTR [rsp+0x18],rsi
    0x263de3d: mov    QWORD PTR [rsp+0x20],rdx
    0x263de42: mov    QWORD PTR [rsp+0x28],rcx
    0x263de47: mov    rax,QWORD PTR [rsp+0x28]
    0x263de4c: mov    QWORD PTR [rsp+0x10],rax
    0x263de51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263de56: movups XMMWORD PTR [rsp],xmm0
    0x263de5a: call   1fa1460 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)#1})@plt>
    0x263de5f: mov    rax,rbx
    0x263de62: add    rsp,0x30
    0x263de66: pop    rbx
    0x263de67: ret
    */
    xp2::unimplemented(0x263de30);
}

// XP2 pending 0x263ded0
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x263ded0: push   rbx
    0x263ded1: sub    rsp,0x30
    0x263ded5: mov    rbx,rdi
    0x263ded8: mov    QWORD PTR [rsp+0x18],rsi
    0x263dedd: mov    QWORD PTR [rsp+0x20],rdx
    0x263dee2: mov    QWORD PTR [rsp+0x28],rcx
    0x263dee7: mov    rax,QWORD PTR [rsp+0x28]
    0x263deec: mov    QWORD PTR [rsp+0x10],rax
    0x263def1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263def6: movups XMMWORD PTR [rsp],xmm0
    0x263defa: call   1ef8530 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)#1})@plt>
    0x263deff: mov    rax,rbx
    0x263df02: add    rsp,0x30
    0x263df06: pop    rbx
    0x263df07: ret
    */
    xp2::unimplemented(0x263ded0);
}

// XP2 pending 0x263df70
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x263df70: push   rbx
    0x263df71: sub    rsp,0x30
    0x263df75: mov    rbx,rdi
    0x263df78: mov    QWORD PTR [rsp+0x18],rsi
    0x263df7d: mov    QWORD PTR [rsp+0x20],rdx
    0x263df82: mov    QWORD PTR [rsp+0x28],rcx
    0x263df87: mov    rax,QWORD PTR [rsp+0x28]
    0x263df8c: mov    QWORD PTR [rsp+0x10],rax
    0x263df91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263df96: movups XMMWORD PTR [rsp],xmm0
    0x263df9a: call   1e569d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)#1})@plt>
    0x263df9f: mov    rax,rbx
    0x263dfa2: add    rsp,0x30
    0x263dfa6: pop    rbx
    0x263dfa7: ret
    */
    xp2::unimplemented(0x263df70);
}

// XP2 pending 0x263dfd0
xp2::Type<"std::__1::function<void (unsigned int)>"> Slot(GameCore::Barbarian::ClansManager * object, xp2::Type<"void (GameCore::Barbarian::ClansManager::*)(unsigned int)"> method, xp2::Specialization<"GameCore::Barbarian::ClansManager, void, unsigned int">) {
    /* XP2 assembly
    0x263dfd0: push   rbx
    0x263dfd1: sub    rsp,0x30
    0x263dfd5: mov    rbx,rdi
    0x263dfd8: mov    QWORD PTR [rsp+0x18],rsi
    0x263dfdd: mov    QWORD PTR [rsp+0x20],rdx
    0x263dfe2: mov    QWORD PTR [rsp+0x28],rcx
    0x263dfe7: mov    rax,QWORD PTR [rsp+0x28]
    0x263dfec: mov    QWORD PTR [rsp+0x10],rax
    0x263dff1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x263dff6: movups XMMWORD PTR [rsp],xmm0
    0x263dffa: call   1e03a40 <std::__1::function<void (unsigned int)>::function<GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1})@plt>
    0x263dfff: mov    rax,rbx
    0x263e002: add    rsp,0x30
    0x263e006: pop    rbx
    0x263e007: ret
    */
    xp2::unimplemented(0x263dfd0);
}

// XP2 pending 0x264c7d0
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &">) {
    /* XP2 assembly
    0x264c7d0: push   rbx
    0x264c7d1: sub    rsp,0x30
    0x264c7d5: mov    rbx,rdi
    0x264c7d8: mov    QWORD PTR [rsp+0x18],rsi
    0x264c7dd: mov    QWORD PTR [rsp+0x20],rdx
    0x264c7e2: mov    QWORD PTR [rsp+0x28],rcx
    0x264c7e7: mov    rax,QWORD PTR [rsp+0x28]
    0x264c7ec: mov    QWORD PTR [rsp+0x10],rax
    0x264c7f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264c7f6: movups XMMWORD PTR [rsp],xmm0
    0x264c7fa: call   1f63c70 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1})@plt>
    0x264c7ff: mov    rax,rbx
    0x264c802: add    rsp,0x30
    0x264c806: pop    rbx
    0x264c807: ret
    */
    xp2::unimplemented(0x264c7d0);
}

// XP2 pending 0x264c810
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x264c810: push   rbx
    0x264c811: sub    rsp,0x30
    0x264c815: mov    rbx,rdi
    0x264c818: mov    QWORD PTR [rsp+0x18],rsi
    0x264c81d: mov    QWORD PTR [rsp+0x20],rdx
    0x264c822: mov    QWORD PTR [rsp+0x28],rcx
    0x264c827: mov    rax,QWORD PTR [rsp+0x28]
    0x264c82c: mov    QWORD PTR [rsp+0x10],rax
    0x264c831: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264c836: movups XMMWORD PTR [rsp],xmm0
    0x264c83a: call   1e9c5f0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1})@plt>
    0x264c83f: mov    rax,rbx
    0x264c842: add    rsp,0x30
    0x264c846: pop    rbx
    0x264c847: ret
    */
    xp2::unimplemented(0x264c810);
}

// XP2 pending 0x264c850
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool">) {
    /* XP2 assembly
    0x264c850: push   rbx
    0x264c851: sub    rsp,0x30
    0x264c855: mov    rbx,rdi
    0x264c858: mov    QWORD PTR [rsp+0x18],rsi
    0x264c85d: mov    QWORD PTR [rsp+0x20],rdx
    0x264c862: mov    QWORD PTR [rsp+0x28],rcx
    0x264c867: mov    rax,QWORD PTR [rsp+0x28]
    0x264c86c: mov    QWORD PTR [rsp+0x10],rax
    0x264c871: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264c876: movups XMMWORD PTR [rsp],xmm0
    0x264c87a: call   1f918a0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1})@plt>
    0x264c87f: mov    rax,rbx
    0x264c882: add    rsp,0x30
    0x264c886: pop    rbx
    0x264c887: ret
    */
    xp2::unimplemented(0x264c850);
}

// XP2 pending 0x264c8d0
xp2::Type<"std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(GameCore::ImprovementTypes, const GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, GameCore::ImprovementTypes, const GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x264c8d0: push   rbx
    0x264c8d1: sub    rsp,0x30
    0x264c8d5: mov    rbx,rdi
    0x264c8d8: mov    QWORD PTR [rsp+0x18],rsi
    0x264c8dd: mov    QWORD PTR [rsp+0x20],rdx
    0x264c8e2: mov    QWORD PTR [rsp+0x28],rcx
    0x264c8e7: mov    rax,QWORD PTR [rsp+0x28]
    0x264c8ec: mov    QWORD PTR [rsp+0x10],rax
    0x264c8f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264c8f6: movups XMMWORD PTR [rsp],xmm0
    0x264c8fa: call   1fa8a50 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1})@plt>
    0x264c8ff: mov    rax,rbx
    0x264c902: add    rsp,0x30
    0x264c906: pop    rbx
    0x264c907: ret
    */
    xp2::unimplemented(0x264c8d0);
}

// XP2 pending 0x264c910
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x264c910: push   rbx
    0x264c911: sub    rsp,0x30
    0x264c915: mov    rbx,rdi
    0x264c918: mov    QWORD PTR [rsp+0x18],rsi
    0x264c91d: mov    QWORD PTR [rsp+0x20],rdx
    0x264c922: mov    QWORD PTR [rsp+0x28],rcx
    0x264c927: mov    rax,QWORD PTR [rsp+0x28]
    0x264c92c: mov    QWORD PTR [rsp+0x10],rax
    0x264c931: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264c936: movups XMMWORD PTR [rsp],xmm0
    0x264c93a: call   1ed72e0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1})@plt>
    0x264c93f: mov    rax,rbx
    0x264c942: add    rsp,0x30
    0x264c946: pop    rbx
    0x264c947: ret
    */
    xp2::unimplemented(0x264c910);
}

// XP2 pending 0x264c990
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes">) {
    /* XP2 assembly
    0x264c990: push   rbx
    0x264c991: sub    rsp,0x30
    0x264c995: mov    rbx,rdi
    0x264c998: mov    QWORD PTR [rsp+0x18],rsi
    0x264c99d: mov    QWORD PTR [rsp+0x20],rdx
    0x264c9a2: mov    QWORD PTR [rsp+0x28],rcx
    0x264c9a7: mov    rax,QWORD PTR [rsp+0x28]
    0x264c9ac: mov    QWORD PTR [rsp+0x10],rax
    0x264c9b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264c9b6: movups XMMWORD PTR [rsp],xmm0
    0x264c9ba: call   1edb350 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1})@plt>
    0x264c9bf: mov    rax,rbx
    0x264c9c2: add    rsp,0x30
    0x264c9c6: pop    rbx
    0x264c9c7: ret
    */
    xp2::unimplemented(0x264c990);
}

// XP2 pending 0x264c9f0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes)>"> Slot(GameCore::Game::Economic::Manager * object, xp2::Type<"void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance *, GameCore::ResourceTypes)"> method, xp2::Specialization<"GameCore::Game::Economic::Manager, void, GameCore::Player::Instance *, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x264c9f0: push   rbx
    0x264c9f1: sub    rsp,0x30
    0x264c9f5: mov    rbx,rdi
    0x264c9f8: mov    QWORD PTR [rsp+0x18],rsi
    0x264c9fd: mov    QWORD PTR [rsp+0x20],rdx
    0x264ca02: mov    QWORD PTR [rsp+0x28],rcx
    0x264ca07: mov    rax,QWORD PTR [rsp+0x28]
    0x264ca0c: mov    QWORD PTR [rsp+0x10],rax
    0x264ca11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x264ca16: movups XMMWORD PTR [rsp],xmm0
    0x264ca1a: call   1ef1c00 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)>::function<GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Player::Instance*, GameCore::ResourceTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance*, GameCore::ResourceTypes))::{lambda(GameCore::Player::Instance*, GameCore::ResourceTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Player::Instance*, GameCore::ResourceTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance*, GameCore::ResourceTypes))::{lambda(GameCore::Player::Instance*, GameCore::ResourceTypes)#1})@plt>
    0x264ca1f: mov    rax,rbx
    0x264ca22: add    rsp,0x30
    0x264ca26: pop    rbx
    0x264ca27: ret
    */
    xp2::unimplemented(0x264c9f0);
}

// XP2 pending 0x265a7a0
xp2::Type<"std::__1::function<void ()>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)()"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void">) {
    /* XP2 assembly
    0x265a7a0: push   rbx
    0x265a7a1: sub    rsp,0x30
    0x265a7a5: mov    rbx,rdi
    0x265a7a8: mov    QWORD PTR [rsp+0x18],rsi
    0x265a7ad: mov    QWORD PTR [rsp+0x20],rdx
    0x265a7b2: mov    QWORD PTR [rsp+0x28],rcx
    0x265a7b7: mov    rax,QWORD PTR [rsp+0x28]
    0x265a7bc: mov    QWORD PTR [rsp+0x10],rax
    0x265a7c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265a7c6: movups XMMWORD PTR [rsp],xmm0
    0x265a7ca: call   1f39120 <std::__1::function<void ()>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)())::{lambda()#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)())::{lambda()#1})@plt>
    0x265a7cf: mov    rax,rbx
    0x265a7d2: add    rsp,0x30
    0x265a7d6: pop    rbx
    0x265a7d7: ret
    */
    xp2::unimplemented(0x265a7a0);
}

// XP2 pending 0x265a7e0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance *, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::Unit::Instance *, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x265a7e0: push   rbx
    0x265a7e1: sub    rsp,0x30
    0x265a7e5: mov    rbx,rdi
    0x265a7e8: mov    QWORD PTR [rsp+0x18],rsi
    0x265a7ed: mov    QWORD PTR [rsp+0x20],rdx
    0x265a7f2: mov    QWORD PTR [rsp+0x28],rcx
    0x265a7f7: mov    rax,QWORD PTR [rsp+0x28]
    0x265a7fc: mov    QWORD PTR [rsp+0x10],rax
    0x265a801: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265a806: movups XMMWORD PTR [rsp],xmm0
    0x265a80a: call   1f4f090 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, GameCore::City::Instance const*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, GameCore::City::Instance const*))::{lambda(GameCore::Unit::Instance*, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, GameCore::City::Instance const*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, GameCore::City::Instance const*))::{lambda(GameCore::Unit::Instance*, GameCore::City::Instance const*)#1})@plt>
    0x265a80f: mov    rax,rbx
    0x265a812: add    rsp,0x30
    0x265a816: pop    rbx
    0x265a817: ret
    */
    xp2::unimplemented(0x265a7e0);
}

// XP2 pending 0x265a820
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x265a820: push   rbx
    0x265a821: sub    rsp,0x30
    0x265a825: mov    rbx,rdi
    0x265a828: mov    QWORD PTR [rsp+0x18],rsi
    0x265a82d: mov    QWORD PTR [rsp+0x20],rdx
    0x265a832: mov    QWORD PTR [rsp+0x28],rcx
    0x265a837: mov    rax,QWORD PTR [rsp+0x28]
    0x265a83c: mov    QWORD PTR [rsp+0x10],rax
    0x265a841: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265a846: movups XMMWORD PTR [rsp],xmm0
    0x265a84a: call   1ec9280 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*))::{lambda(GameCore::Unit::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*))::{lambda(GameCore::Unit::Instance*)#1})@plt>
    0x265a84f: mov    rax,rbx
    0x265a852: add    rsp,0x30
    0x265a856: pop    rbx
    0x265a857: ret
    */
    xp2::unimplemented(0x265a820);
}

// XP2 pending 0x265a860
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(const GameCore::Unit::Instance *, GameCore::GoodyHutTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, const GameCore::Unit::Instance *, GameCore::GoodyHutTypes">) {
    /* XP2 assembly
    0x265a860: push   rbx
    0x265a861: sub    rsp,0x30
    0x265a865: mov    rbx,rdi
    0x265a868: mov    QWORD PTR [rsp+0x18],rsi
    0x265a86d: mov    QWORD PTR [rsp+0x20],rdx
    0x265a872: mov    QWORD PTR [rsp+0x28],rcx
    0x265a877: mov    rax,QWORD PTR [rsp+0x28]
    0x265a87c: mov    QWORD PTR [rsp+0x10],rax
    0x265a881: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265a886: movups XMMWORD PTR [rsp],xmm0
    0x265a88a: call   1f3aac0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::GoodyHutTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::GoodyHutTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)#1})@plt>
    0x265a88f: mov    rax,rbx
    0x265a892: add    rsp,0x30
    0x265a896: pop    rbx
    0x265a897: ret
    */
    xp2::unimplemented(0x265a860);
}

// XP2 pending 0x265a910
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, unsigned int)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance *, unsigned int)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::Unit::Instance *, unsigned int">) {
    /* XP2 assembly
    0x265a910: push   rbx
    0x265a911: sub    rsp,0x30
    0x265a915: mov    rbx,rdi
    0x265a918: mov    QWORD PTR [rsp+0x18],rsi
    0x265a91d: mov    QWORD PTR [rsp+0x20],rdx
    0x265a922: mov    QWORD PTR [rsp+0x28],rcx
    0x265a927: mov    rax,QWORD PTR [rsp+0x28]
    0x265a92c: mov    QWORD PTR [rsp+0x10],rax
    0x265a931: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265a936: movups XMMWORD PTR [rsp],xmm0
    0x265a93a: call   1f3f0d0 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, unsigned int>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, unsigned int))::{lambda(GameCore::Unit::Instance*, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, unsigned int>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, unsigned int))::{lambda(GameCore::Unit::Instance*, unsigned int)#1})@plt>
    0x265a93f: mov    rax,rbx
    0x265a942: add    rsp,0x30
    0x265a946: pop    rbx
    0x265a947: ret
    */
    xp2::unimplemented(0x265a910);
}

// XP2 pending 0x265a990
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::UnitTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x265a990: push   rbx
    0x265a991: sub    rsp,0x30
    0x265a995: mov    rbx,rdi
    0x265a998: mov    QWORD PTR [rsp+0x18],rsi
    0x265a99d: mov    QWORD PTR [rsp+0x20],rdx
    0x265a9a2: mov    QWORD PTR [rsp+0x28],rcx
    0x265a9a7: mov    rax,QWORD PTR [rsp+0x28]
    0x265a9ac: mov    QWORD PTR [rsp+0x10],rax
    0x265a9b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265a9b6: movups XMMWORD PTR [rsp],xmm0
    0x265a9ba: call   1f888b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::UnitTypes))::{lambda(GameCore::PlayerTypes, GameCore::UnitTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::UnitTypes))::{lambda(GameCore::PlayerTypes, GameCore::UnitTypes)#1})@plt>
    0x265a9bf: mov    rax,rbx
    0x265a9c2: add    rsp,0x30
    0x265a9c6: pop    rbx
    0x265a9c7: ret
    */
    xp2::unimplemented(0x265a990);
}

// XP2 pending 0x265a9f0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x265a9f0: push   rbx
    0x265a9f1: sub    rsp,0x30
    0x265a9f5: mov    rbx,rdi
    0x265a9f8: mov    QWORD PTR [rsp+0x18],rsi
    0x265a9fd: mov    QWORD PTR [rsp+0x20],rdx
    0x265aa02: mov    QWORD PTR [rsp+0x28],rcx
    0x265aa07: mov    rax,QWORD PTR [rsp+0x28]
    0x265aa0c: mov    QWORD PTR [rsp+0x10],rax
    0x265aa11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265aa16: movups XMMWORD PTR [rsp],xmm0
    0x265aa1a: call   1faca90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x265aa1f: mov    rax,rbx
    0x265aa22: add    rsp,0x30
    0x265aa26: pop    rbx
    0x265aa27: ret
    */
    xp2::unimplemented(0x265a9f0);
}

// XP2 pending 0x265aa30
xp2::Type<"std::__1::function<void (const GameCore::Combat::Results &)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(const GameCore::Combat::Results &)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, const GameCore::Combat::Results &">) {
    /* XP2 assembly
    0x265aa30: push   rbx
    0x265aa31: sub    rsp,0x30
    0x265aa35: mov    rbx,rdi
    0x265aa38: mov    QWORD PTR [rsp+0x18],rsi
    0x265aa3d: mov    QWORD PTR [rsp+0x20],rdx
    0x265aa42: mov    QWORD PTR [rsp+0x28],rcx
    0x265aa47: mov    rax,QWORD PTR [rsp+0x28]
    0x265aa4c: mov    QWORD PTR [rsp+0x10],rax
    0x265aa51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265aa56: movups XMMWORD PTR [rsp],xmm0
    0x265aa5a: call   1e51dd0 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Combat::Results const&>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Combat::Results const&>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1})@plt>
    0x265aa5f: mov    rax,rbx
    0x265aa62: add    rsp,0x30
    0x265aa66: pop    rbx
    0x265aa67: ret
    */
    xp2::unimplemented(0x265aa30);
}

// XP2 pending 0x265aa70
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x265aa70: push   rbx
    0x265aa71: sub    rsp,0x30
    0x265aa75: mov    rbx,rdi
    0x265aa78: mov    QWORD PTR [rsp+0x18],rsi
    0x265aa7d: mov    QWORD PTR [rsp+0x20],rdx
    0x265aa82: mov    QWORD PTR [rsp+0x28],rcx
    0x265aa87: mov    rax,QWORD PTR [rsp+0x28]
    0x265aa8c: mov    QWORD PTR [rsp+0x10],rax
    0x265aa91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265aa96: movups XMMWORD PTR [rsp],xmm0
    0x265aa9a: call   1e5e170 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x265aa9f: mov    rax,rbx
    0x265aaa2: add    rsp,0x30
    0x265aaa6: pop    rbx
    0x265aaa7: ret
    */
    xp2::unimplemented(0x265aa70);
}

// XP2 pending 0x265aab0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x265aab0: push   rbx
    0x265aab1: sub    rsp,0x30
    0x265aab5: mov    rbx,rdi
    0x265aab8: mov    QWORD PTR [rsp+0x18],rsi
    0x265aabd: mov    QWORD PTR [rsp+0x20],rdx
    0x265aac2: mov    QWORD PTR [rsp+0x28],rcx
    0x265aac7: mov    rax,QWORD PTR [rsp+0x28]
    0x265aacc: mov    QWORD PTR [rsp+0x10],rax
    0x265aad1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265aad6: movups XMMWORD PTR [rsp],xmm0
    0x265aada: call   1e543f0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1})@plt>
    0x265aadf: mov    rax,rbx
    0x265aae2: add    rsp,0x30
    0x265aae6: pop    rbx
    0x265aae7: ret
    */
    xp2::unimplemented(0x265aab0);
}

// XP2 pending 0x265aaf0
xp2::Type<"std::__1::function<void (GameCore::District::Instance *, bool)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::District::Instance *, bool)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::District::Instance *, bool">) {
    /* XP2 assembly
    0x265aaf0: push   rbx
    0x265aaf1: sub    rsp,0x30
    0x265aaf5: mov    rbx,rdi
    0x265aaf8: mov    QWORD PTR [rsp+0x18],rsi
    0x265aafd: mov    QWORD PTR [rsp+0x20],rdx
    0x265ab02: mov    QWORD PTR [rsp+0x28],rcx
    0x265ab07: mov    rax,QWORD PTR [rsp+0x28]
    0x265ab0c: mov    QWORD PTR [rsp+0x10],rax
    0x265ab11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265ab16: movups XMMWORD PTR [rsp],xmm0
    0x265ab1a: call   1f5bd60 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::District::Instance*, bool>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::District::Instance*, bool>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1})@plt>
    0x265ab1f: mov    rax,rbx
    0x265ab22: add    rsp,0x30
    0x265ab26: pop    rbx
    0x265ab27: ret
    */
    xp2::unimplemented(0x265aaf0);
}

// XP2 pending 0x265ab30
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes">) {
    /* XP2 assembly
    0x265ab30: push   rbx
    0x265ab31: sub    rsp,0x30
    0x265ab35: mov    rbx,rdi
    0x265ab38: mov    QWORD PTR [rsp+0x18],rsi
    0x265ab3d: mov    QWORD PTR [rsp+0x20],rdx
    0x265ab42: mov    QWORD PTR [rsp+0x28],rcx
    0x265ab47: mov    rax,QWORD PTR [rsp+0x28]
    0x265ab4c: mov    QWORD PTR [rsp+0x10],rax
    0x265ab51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265ab56: movups XMMWORD PTR [rsp],xmm0
    0x265ab5a: call   1f0f140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes))::{lambda(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes))::{lambda(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)#1})@plt>
    0x265ab5f: mov    rax,rbx
    0x265ab62: add    rsp,0x30
    0x265ab66: pop    rbx
    0x265ab67: ret
    */
    xp2::unimplemented(0x265ab30);
}

// XP2 pending 0x265ab70
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord">) {
    /* XP2 assembly
    0x265ab70: push   rbx
    0x265ab71: sub    rsp,0x30
    0x265ab75: mov    rbx,rdi
    0x265ab78: mov    QWORD PTR [rsp+0x18],rsi
    0x265ab7d: mov    QWORD PTR [rsp+0x20],rdx
    0x265ab82: mov    QWORD PTR [rsp+0x28],rcx
    0x265ab87: mov    rax,QWORD PTR [rsp+0x28]
    0x265ab8c: mov    QWORD PTR [rsp+0x10],rax
    0x265ab91: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265ab96: movups XMMWORD PTR [rsp],xmm0
    0x265ab9a: call   1ee3700 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)#1})@plt>
    0x265ab9f: mov    rax,rbx
    0x265aba2: add    rsp,0x30
    0x265aba6: pop    rbx
    0x265aba7: ret
    */
    xp2::unimplemented(0x265ab70);
}

// XP2 pending 0x265abf0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::ContinentTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x265abf0: push   rbx
    0x265abf1: sub    rsp,0x30
    0x265abf5: mov    rbx,rdi
    0x265abf8: mov    QWORD PTR [rsp+0x18],rsi
    0x265abfd: mov    QWORD PTR [rsp+0x20],rdx
    0x265ac02: mov    QWORD PTR [rsp+0x28],rcx
    0x265ac07: mov    rax,QWORD PTR [rsp+0x28]
    0x265ac0c: mov    QWORD PTR [rsp+0x10],rax
    0x265ac11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265ac16: movups XMMWORD PTR [rsp],xmm0
    0x265ac1a: call   1e7db00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::ContinentTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::ContinentTypes))::{lambda(GameCore::PlayerTypes, GameCore::ContinentTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::ContinentTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::ContinentTypes))::{lambda(GameCore::PlayerTypes, GameCore::ContinentTypes)#1})@plt>
    0x265ac1f: mov    rax,rbx
    0x265ac22: add    rsp,0x30
    0x265ac26: pop    rbx
    0x265ac27: ret
    */
    xp2::unimplemented(0x265abf0);
}

// XP2 pending 0x265ac90
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord">) {
    /* XP2 assembly
    0x265ac90: push   rbx
    0x265ac91: sub    rsp,0x30
    0x265ac95: mov    rbx,rdi
    0x265ac98: mov    QWORD PTR [rsp+0x18],rsi
    0x265ac9d: mov    QWORD PTR [rsp+0x20],rdx
    0x265aca2: mov    QWORD PTR [rsp+0x28],rcx
    0x265aca7: mov    rax,QWORD PTR [rsp+0x28]
    0x265acac: mov    QWORD PTR [rsp+0x10],rax
    0x265acb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265acb6: movups XMMWORD PTR [rsp],xmm0
    0x265acba: call   1f070f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord))::{lambda(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord))::{lambda(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)#1})@plt>
    0x265acbf: mov    rax,rbx
    0x265acc2: add    rsp,0x30
    0x265acc6: pop    rbx
    0x265acc7: ret
    */
    xp2::unimplemented(0x265ac90);
}

// XP2 pending 0x265ad30
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(const GameCore::Unit::Instance *, GameCore::ContinentTypes)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, const GameCore::Unit::Instance *, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x265ad30: push   rbx
    0x265ad31: sub    rsp,0x30
    0x265ad35: mov    rbx,rdi
    0x265ad38: mov    QWORD PTR [rsp+0x18],rsi
    0x265ad3d: mov    QWORD PTR [rsp+0x20],rdx
    0x265ad42: mov    QWORD PTR [rsp+0x28],rcx
    0x265ad47: mov    rax,QWORD PTR [rsp+0x28]
    0x265ad4c: mov    QWORD PTR [rsp+0x10],rax
    0x265ad51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265ad56: movups XMMWORD PTR [rsp],xmm0
    0x265ad5a: call   1e32da0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::ContinentTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::ContinentTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::ContinentTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::ContinentTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::ContinentTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::ContinentTypes)#1})@plt>
    0x265ad5f: mov    rax,rbx
    0x265ad62: add    rsp,0x30
    0x265ad66: pop    rbx
    0x265ad67: ret
    */
    xp2::unimplemented(0x265ad30);
}

// XP2 pending 0x265add0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)>"> Slot(GameCore::Game::HeroesManager * object, xp2::Type<"void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)"> method, xp2::Specialization<"GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8> ">) {
    /* XP2 assembly
    0x265add0: push   rbx
    0x265add1: sub    rsp,0x30
    0x265add5: mov    rbx,rdi
    0x265add8: mov    QWORD PTR [rsp+0x18],rsi
    0x265addd: mov    QWORD PTR [rsp+0x20],rdx
    0x265ade2: mov    QWORD PTR [rsp+0x28],rcx
    0x265ade7: mov    rax,QWORD PTR [rsp+0x28]
    0x265adec: mov    QWORD PTR [rsp+0x10],rax
    0x265adf1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x265adf6: movups XMMWORD PTR [rsp],xmm0
    0x265adfa: call   1f2f650 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::function<GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)#1}, void>(GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)#1})@plt>
    0x265adff: mov    rax,rbx
    0x265ae02: add    rsp,0x30
    0x265ae06: pop    rbx
    0x265ae07: ret
    */
    xp2::unimplemented(0x265add0);
}

// XP2 pending 0x2667780
xp2::Type<"std::__1::function<void (GameCore::Map::Instance *)>"> Slot(GameCore::Game::Instance * object, xp2::Type<"void (GameCore::Game::Instance::*)(GameCore::Map::Instance *)"> method, xp2::Specialization<"GameCore::Game::Instance, void, GameCore::Map::Instance *">) {
    /* XP2 assembly
    0x2667780: push   rbx
    0x2667781: sub    rsp,0x30
    0x2667785: mov    rbx,rdi
    0x2667788: mov    QWORD PTR [rsp+0x18],rsi
    0x266778d: mov    QWORD PTR [rsp+0x20],rdx
    0x2667792: mov    QWORD PTR [rsp+0x28],rcx
    0x2667797: mov    rax,QWORD PTR [rsp+0x28]
    0x266779c: mov    QWORD PTR [rsp+0x10],rax
    0x26677a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26677a6: movups XMMWORD PTR [rsp],xmm0
    0x26677aa: call   1f80c40 <std::__1::function<void (GameCore::Map::Instance*)>::function<GameCore::Message::Slot<GameCore::Game::Instance, void, GameCore::Map::Instance*>(GameCore::Game::Instance*, void (GameCore::Game::Instance::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Game::Instance, void, GameCore::Map::Instance*>(GameCore::Game::Instance*, void (GameCore::Game::Instance::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1})@plt>
    0x26677af: mov    rax,rbx
    0x26677b2: add    rsp,0x30
    0x26677b6: pop    rbx
    0x26677b7: ret
    */
    xp2::unimplemented(0x2667780);
}

// XP2 pending 0x269ef00
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> Slot(GameCore::Player::Heroes * object, xp2::Type<"void (GameCore::Player::Heroes::*)(GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::Heroes, void, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x269ef00: push   rbx
    0x269ef01: sub    rsp,0x30
    0x269ef05: mov    rbx,rdi
    0x269ef08: mov    QWORD PTR [rsp+0x18],rsi
    0x269ef0d: mov    QWORD PTR [rsp+0x20],rdx
    0x269ef12: mov    QWORD PTR [rsp+0x28],rcx
    0x269ef17: mov    rax,QWORD PTR [rsp+0x28]
    0x269ef1c: mov    QWORD PTR [rsp+0x10],rax
    0x269ef21: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x269ef26: movups XMMWORD PTR [rsp],xmm0
    0x269ef2a: call   1ede760 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::Player::Instance*>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::Player::Instance*>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1})@plt>
    0x269ef2f: mov    rax,rbx
    0x269ef32: add    rsp,0x30
    0x269ef36: pop    rbx
    0x269ef37: ret
    */
    xp2::unimplemented(0x269ef00);
}

// XP2 pending 0x269ef80
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, unsigned int, int)>"> Slot(GameCore::Player::Heroes * object, xp2::Type<"void (GameCore::Player::Heroes::*)(const GameCore::Player::Instance *, unsigned int, int)"> method, xp2::Specialization<"GameCore::Player::Heroes, void, const GameCore::Player::Instance *, unsigned int, int">) {
    /* XP2 assembly
    0x269ef80: push   rbx
    0x269ef81: sub    rsp,0x30
    0x269ef85: mov    rbx,rdi
    0x269ef88: mov    QWORD PTR [rsp+0x18],rsi
    0x269ef8d: mov    QWORD PTR [rsp+0x20],rdx
    0x269ef92: mov    QWORD PTR [rsp+0x28],rcx
    0x269ef97: mov    rax,QWORD PTR [rsp+0x28]
    0x269ef9c: mov    QWORD PTR [rsp+0x10],rax
    0x269efa1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x269efa6: movups XMMWORD PTR [rsp],xmm0
    0x269efaa: call   1edb9c0 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::function<GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::Player::Instance const*, unsigned int, int>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::Player::Instance const*, unsigned int, int))::{lambda(GameCore::Player::Instance const*, unsigned int, int)#1}, void>(GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::Player::Instance const*, unsigned int, int>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::Player::Instance const*, unsigned int, int))::{lambda(GameCore::Player::Instance const*, unsigned int, int)#1})@plt>
    0x269efaf: mov    rax,rbx
    0x269efb2: add    rsp,0x30
    0x269efb6: pop    rbx
    0x269efb7: ret
    */
    xp2::unimplemented(0x269ef80);
}

// XP2 pending 0x269f000
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, unsigned int, int)>"> Slot(GameCore::Player::Heroes * object, xp2::Type<"void (GameCore::Player::Heroes::*)(const GameCore::City::Instance *, unsigned int, int)"> method, xp2::Specialization<"GameCore::Player::Heroes, void, const GameCore::City::Instance *, unsigned int, int">) {
    /* XP2 assembly
    0x269f000: push   rbx
    0x269f001: sub    rsp,0x30
    0x269f005: mov    rbx,rdi
    0x269f008: mov    QWORD PTR [rsp+0x18],rsi
    0x269f00d: mov    QWORD PTR [rsp+0x20],rdx
    0x269f012: mov    QWORD PTR [rsp+0x28],rcx
    0x269f017: mov    rax,QWORD PTR [rsp+0x28]
    0x269f01c: mov    QWORD PTR [rsp+0x10],rax
    0x269f021: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x269f026: movups XMMWORD PTR [rsp],xmm0
    0x269f02a: call   1e306a0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::function<GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance const*, unsigned int, int>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance const*, unsigned int, int))::{lambda(GameCore::City::Instance const*, unsigned int, int)#1}, void>(GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance const*, unsigned int, int>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance const*, unsigned int, int))::{lambda(GameCore::City::Instance const*, unsigned int, int)#1})@plt>
    0x269f02f: mov    rax,rbx
    0x269f032: add    rsp,0x30
    0x269f036: pop    rbx
    0x269f037: ret
    */
    xp2::unimplemented(0x269f000);
}

// XP2 pending 0x269f040
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> Slot(GameCore::Player::Heroes * object, xp2::Type<"void (GameCore::Player::Heroes::*)(GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)"> method, xp2::Specialization<"GameCore::Player::Heroes, void, GameCore::City::Instance *, GameCore::BuildingTypes, int, bool">) {
    /* XP2 assembly
    0x269f040: push   rbx
    0x269f041: sub    rsp,0x30
    0x269f045: mov    rbx,rdi
    0x269f048: mov    QWORD PTR [rsp+0x18],rsi
    0x269f04d: mov    QWORD PTR [rsp+0x20],rdx
    0x269f052: mov    QWORD PTR [rsp+0x28],rcx
    0x269f057: mov    rax,QWORD PTR [rsp+0x28]
    0x269f05c: mov    QWORD PTR [rsp+0x10],rax
    0x269f061: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x269f066: movups XMMWORD PTR [rsp],xmm0
    0x269f06a: call   1e19220 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1})@plt>
    0x269f06f: mov    rax,rbx
    0x269f072: add    rsp,0x30
    0x269f076: pop    rbx
    0x269f077: ret
    */
    xp2::unimplemented(0x269f040);
}

// XP2 pending 0x26a8da0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>"> Slot(GameCore::Quests::Manager * object, xp2::Type<"void (GameCore::Quests::Manager::*)(GameCore::Player::Instance *, GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Quests::Manager, void, GameCore::Player::Instance *, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x26a8da0: push   rbx
    0x26a8da1: sub    rsp,0x30
    0x26a8da5: mov    rbx,rdi
    0x26a8da8: mov    QWORD PTR [rsp+0x18],rsi
    0x26a8dad: mov    QWORD PTR [rsp+0x20],rdx
    0x26a8db2: mov    QWORD PTR [rsp+0x28],rcx
    0x26a8db7: mov    rax,QWORD PTR [rsp+0x28]
    0x26a8dbc: mov    QWORD PTR [rsp+0x10],rax
    0x26a8dc1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26a8dc6: movups XMMWORD PTR [rsp],xmm0
    0x26a8dca: call   1ec9620 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1})@plt>
    0x26a8dcf: mov    rax,rbx
    0x26a8dd2: add    rsp,0x30
    0x26a8dd6: pop    rbx
    0x26a8dd7: ret
    */
    xp2::unimplemented(0x26a8da0);
}

// XP2 pending 0x26a8e50
xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Quests::Manager * object, xp2::Type<"void (GameCore::Quests::Manager::*)(GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Quests::Manager, void, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x26a8e50: push   rbx
    0x26a8e51: sub    rsp,0x30
    0x26a8e55: mov    rbx,rdi
    0x26a8e58: mov    QWORD PTR [rsp+0x18],rsi
    0x26a8e5d: mov    QWORD PTR [rsp+0x20],rdx
    0x26a8e62: mov    QWORD PTR [rsp+0x28],rcx
    0x26a8e67: mov    rax,QWORD PTR [rsp+0x28]
    0x26a8e6c: mov    QWORD PTR [rsp+0x10],rax
    0x26a8e71: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26a8e76: movups XMMWORD PTR [rsp],xmm0
    0x26a8e7a: call   1ef2c40 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x26a8e7f: mov    rax,rbx
    0x26a8e82: add    rsp,0x30
    0x26a8e86: pop    rbx
    0x26a8e87: ret
    */
    xp2::unimplemented(0x26a8e50);
}

// XP2 pending 0x26a8e90
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Quests::Manager * object, xp2::Type<"void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x26a8e90: push   rbx
    0x26a8e91: sub    rsp,0x30
    0x26a8e95: mov    rbx,rdi
    0x26a8e98: mov    QWORD PTR [rsp+0x18],rsi
    0x26a8e9d: mov    QWORD PTR [rsp+0x20],rdx
    0x26a8ea2: mov    QWORD PTR [rsp+0x28],rcx
    0x26a8ea7: mov    rax,QWORD PTR [rsp+0x28]
    0x26a8eac: mov    QWORD PTR [rsp+0x10],rax
    0x26a8eb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26a8eb6: movups XMMWORD PTR [rsp],xmm0
    0x26a8eba: call   1f041b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x26a8ebf: mov    rax,rbx
    0x26a8ec2: add    rsp,0x30
    0x26a8ec6: pop    rbx
    0x26a8ec7: ret
    */
    xp2::unimplemented(0x26a8e90);
}

// XP2 pending 0x26b8360
xp2::Type<"std::__1::function<xp2::Types::Vector<unsigned int, xp2::Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>"> Slot(GameCore::AI::BehaviorTree::BehaviorTree * object, xp2::Type<"xp2::Types::Vector<unsigned int, xp2::Types::LinearAlloc::Default<1, 0> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::BehaviorTree, xp2::Types::Vector<unsigned int, xp2::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int">) {
    /* XP2 assembly
    0x26b8360: push   rbx
    0x26b8361: sub    rsp,0x30
    0x26b8365: mov    rbx,rdi
    0x26b8368: mov    QWORD PTR [rsp+0x18],rsi
    0x26b836d: mov    QWORD PTR [rsp+0x20],rdx
    0x26b8372: mov    QWORD PTR [rsp+0x28],rcx
    0x26b8377: mov    rax,QWORD PTR [rsp+0x28]
    0x26b837c: mov    QWORD PTR [rsp+0x10],rax
    0x26b8381: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26b8386: movups XMMWORD PTR [rsp],xmm0
    0x26b838a: call   1ec00b0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1})@plt>
    0x26b838f: mov    rax,rbx
    0x26b8392: add    rsp,0x30
    0x26b8396: pop    rbx
    0x26b8397: ret
    */
    xp2::unimplemented(0x26b8360);
}

// XP2 pending 0x26e5ee0
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::AI::BehaviorTree::Manager * object, xp2::Type<"void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x26e5ee0: push   rbx
    0x26e5ee1: sub    rsp,0x30
    0x26e5ee5: mov    rbx,rdi
    0x26e5ee8: mov    QWORD PTR [rsp+0x18],rsi
    0x26e5eed: mov    QWORD PTR [rsp+0x20],rdx
    0x26e5ef2: mov    QWORD PTR [rsp+0x28],rcx
    0x26e5ef7: mov    rax,QWORD PTR [rsp+0x28]
    0x26e5efc: mov    QWORD PTR [rsp+0x10],rax
    0x26e5f01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26e5f06: movups XMMWORD PTR [rsp],xmm0
    0x26e5f0a: call   1f52410 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x26e5f0f: mov    rax,rbx
    0x26e5f12: add    rsp,0x30
    0x26e5f16: pop    rbx
    0x26e5f17: ret
    */
    xp2::unimplemented(0x26e5ee0);
}

// XP2 pending 0x26e5f20
xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> Slot(GameCore::AI::BehaviorTree::Manager * object, xp2::Type<"bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority">) {
    /* XP2 assembly
    0x26e5f20: push   rbx
    0x26e5f21: sub    rsp,0x30
    0x26e5f25: mov    rbx,rdi
    0x26e5f28: mov    QWORD PTR [rsp+0x18],rsi
    0x26e5f2d: mov    QWORD PTR [rsp+0x20],rdx
    0x26e5f32: mov    QWORD PTR [rsp+0x28],rcx
    0x26e5f37: mov    rax,QWORD PTR [rsp+0x28]
    0x26e5f3c: mov    QWORD PTR [rsp+0x10],rax
    0x26e5f41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26e5f46: movups XMMWORD PTR [rsp],xmm0
    0x26e5f4a: call   1f80880 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager*, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager*, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1})@plt>
    0x26e5f4f: mov    rax,rbx
    0x26e5f52: add    rsp,0x30
    0x26e5f56: pop    rbx
    0x26e5f57: ret
    */
    xp2::unimplemented(0x26e5f20);
}

// XP2 pending 0x26e5f60
xp2::Type<"std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>"> Slot(GameCore::AI::BehaviorTree::Manager * object, xp2::Type<"void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *">) {
    /* XP2 assembly
    0x26e5f60: push   rbx
    0x26e5f61: sub    rsp,0x30
    0x26e5f65: mov    rbx,rdi
    0x26e5f68: mov    QWORD PTR [rsp+0x18],rsi
    0x26e5f6d: mov    QWORD PTR [rsp+0x20],rdx
    0x26e5f72: mov    QWORD PTR [rsp+0x28],rcx
    0x26e5f77: mov    rax,QWORD PTR [rsp+0x28]
    0x26e5f7c: mov    QWORD PTR [rsp+0x10],rax
    0x26e5f81: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26e5f86: movups XMMWORD PTR [rsp],xmm0
    0x26e5f8a: call   1e487c0 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*))::{lambda(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*))::{lambda(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)#1})@plt>
    0x26e5f8f: mov    rax,rbx
    0x26e5f92: add    rsp,0x30
    0x26e5f96: pop    rbx
    0x26e5f97: ret
    */
    xp2::unimplemented(0x26e5f60);
}

// XP2 pending 0x26e5fa0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes)>"> Slot(GameCore::AI::BehaviorTree::Manager * object, xp2::Type<"void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::AI::BehaviorTree::Manager, void, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x26e5fa0: push   rbx
    0x26e5fa1: sub    rsp,0x30
    0x26e5fa5: mov    rbx,rdi
    0x26e5fa8: mov    QWORD PTR [rsp+0x18],rsi
    0x26e5fad: mov    QWORD PTR [rsp+0x20],rdx
    0x26e5fb2: mov    QWORD PTR [rsp+0x28],rcx
    0x26e5fb7: mov    rax,QWORD PTR [rsp+0x28]
    0x26e5fbc: mov    QWORD PTR [rsp+0x10],rax
    0x26e5fc1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x26e5fc6: movups XMMWORD PTR [rsp],xmm0
    0x26e5fca: call   1fae130 <std::__1::function<void (GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::PlayerTypes>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::PlayerTypes>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1})@plt>
    0x26e5fcf: mov    rax,rbx
    0x26e5fd2: add    rsp,0x30
    0x26e5fd6: pop    rbx
    0x26e5fd7: ret
    */
    xp2::unimplemented(0x26e5fa0);
}

// XP2 pending 0x2829610
xp2::Type<"std::__1::function<bool (const GameCore::AI::GameModifierAnalysis &)>"> Slot(GameCore::Barbarian::Instance * object, xp2::Type<"bool (GameCore::Barbarian::Instance::*)(const GameCore::AI::GameModifierAnalysis &)"> method, xp2::Specialization<"GameCore::Barbarian::Instance, bool, const GameCore::AI::GameModifierAnalysis &">) {
    /* XP2 assembly
    0x2829610: push   rbx
    0x2829611: sub    rsp,0x30
    0x2829615: mov    rbx,rdi
    0x2829618: mov    QWORD PTR [rsp+0x18],rsi
    0x282961d: mov    QWORD PTR [rsp+0x20],rdx
    0x2829622: mov    QWORD PTR [rsp+0x28],rcx
    0x2829627: mov    rax,QWORD PTR [rsp+0x28]
    0x282962c: mov    QWORD PTR [rsp+0x10],rax
    0x2829631: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2829636: movups XMMWORD PTR [rsp],xmm0
    0x282963a: call   1e5e4e0 <std::__1::function<bool (GameCore::AI::GameModifierAnalysis const&)>::function<GameCore::Message::Slot<GameCore::Barbarian::Instance, bool, GameCore::AI::GameModifierAnalysis const&>(GameCore::Barbarian::Instance*, bool (GameCore::Barbarian::Instance::*)(GameCore::AI::GameModifierAnalysis const&))::{lambda(GameCore::AI::GameModifierAnalysis const&)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Instance, bool, GameCore::AI::GameModifierAnalysis const&>(GameCore::Barbarian::Instance*, bool (GameCore::Barbarian::Instance::*)(GameCore::AI::GameModifierAnalysis const&))::{lambda(GameCore::AI::GameModifierAnalysis const&)#1})@plt>
    0x282963f: mov    rax,rbx
    0x2829642: add    rsp,0x30
    0x2829646: pop    rbx
    0x2829647: ret
    */
    xp2::unimplemented(0x2829610);
}

// XP2 pending 0x2832790
xp2::Type<"std::__1::function<void (unsigned int, int)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(unsigned int, int)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, unsigned int, int">) {
    /* XP2 assembly
    0x2832790: push   rbx
    0x2832791: sub    rsp,0x30
    0x2832795: mov    rbx,rdi
    0x2832798: mov    QWORD PTR [rsp+0x18],rsi
    0x283279d: mov    QWORD PTR [rsp+0x20],rdx
    0x28327a2: mov    QWORD PTR [rsp+0x28],rcx
    0x28327a7: mov    rax,QWORD PTR [rsp+0x28]
    0x28327ac: mov    QWORD PTR [rsp+0x10],rax
    0x28327b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x28327b6: movups XMMWORD PTR [rsp],xmm0
    0x28327ba: call   1efe8c0 <std::__1::function<void (unsigned int, int)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, unsigned int, int>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(unsigned int, int))::{lambda(unsigned int, int)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, unsigned int, int>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(unsigned int, int))::{lambda(unsigned int, int)#1})@plt>
    0x28327bf: mov    rax,rbx
    0x28327c2: add    rsp,0x30
    0x28327c6: pop    rbx
    0x28327c7: ret
    */
    xp2::unimplemented(0x2832790);
}

// XP2 pending 0x2832810
xp2::Type<"std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"GameCore::PlotCoord (GameCore::Barbarian::Manager::*)(GameCore::PlayerTypes, int)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, GameCore::PlotCoord, GameCore::PlayerTypes, int">) {
    /* XP2 assembly
    0x2832810: push   rbx
    0x2832811: sub    rsp,0x30
    0x2832815: mov    rbx,rdi
    0x2832818: mov    QWORD PTR [rsp+0x18],rsi
    0x283281d: mov    QWORD PTR [rsp+0x20],rdx
    0x2832822: mov    QWORD PTR [rsp+0x28],rcx
    0x2832827: mov    rax,QWORD PTR [rsp+0x28]
    0x283282c: mov    QWORD PTR [rsp+0x10],rax
    0x2832831: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2832836: movups XMMWORD PTR [rsp],xmm0
    0x283283a: call   1e548a0 <std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::PlotCoord, GameCore::PlayerTypes, int>(GameCore::Barbarian::Manager*, GameCore::PlotCoord (GameCore::Barbarian::Manager::*)(GameCore::PlayerTypes, int))::{lambda(GameCore::PlayerTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::PlotCoord, GameCore::PlayerTypes, int>(GameCore::Barbarian::Manager*, GameCore::PlotCoord (GameCore::Barbarian::Manager::*)(GameCore::PlayerTypes, int))::{lambda(GameCore::PlayerTypes, int)#1})@plt>
    0x283283f: mov    rax,rbx
    0x2832842: add    rsp,0x30
    0x2832846: pop    rbx
    0x2832847: ret
    */
    xp2::unimplemented(0x2832810);
}

// XP2 pending 0x2832850
xp2::Type<"std::__1::function<void (const GameCore::Combat::Results &)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(const GameCore::Combat::Results &)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, const GameCore::Combat::Results &">) {
    /* XP2 assembly
    0x2832850: push   rbx
    0x2832851: sub    rsp,0x30
    0x2832855: mov    rbx,rdi
    0x2832858: mov    QWORD PTR [rsp+0x18],rsi
    0x283285d: mov    QWORD PTR [rsp+0x20],rdx
    0x2832862: mov    QWORD PTR [rsp+0x28],rcx
    0x2832867: mov    rax,QWORD PTR [rsp+0x28]
    0x283286c: mov    QWORD PTR [rsp+0x10],rax
    0x2832871: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2832876: movups XMMWORD PTR [rsp],xmm0
    0x283287a: call   1ea8ce0 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Combat::Results const&>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Combat::Results const&>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1})@plt>
    0x283287f: mov    rax,rbx
    0x2832882: add    rsp,0x30
    0x2832886: pop    rbx
    0x2832887: ret
    */
    xp2::unimplemented(0x2832850);
}

// XP2 pending 0x2832890
xp2::Type<"std::__1::function<void ()>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)()"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void">) {
    /* XP2 assembly
    0x2832890: push   rbx
    0x2832891: sub    rsp,0x30
    0x2832895: mov    rbx,rdi
    0x2832898: mov    QWORD PTR [rsp+0x18],rsi
    0x283289d: mov    QWORD PTR [rsp+0x20],rdx
    0x28328a2: mov    QWORD PTR [rsp+0x28],rcx
    0x28328a7: mov    rax,QWORD PTR [rsp+0x28]
    0x28328ac: mov    QWORD PTR [rsp+0x10],rax
    0x28328b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x28328b6: movups XMMWORD PTR [rsp],xmm0
    0x28328ba: call   1f98e40 <std::__1::function<void ()>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)())::{lambda()#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)())::{lambda()#1})@plt>
    0x28328bf: mov    rax,rbx
    0x28328c2: add    rsp,0x30
    0x28328c6: pop    rbx
    0x28328c7: ret
    */
    xp2::unimplemented(0x2832890);
}

// XP2 pending 0x28328d0
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &">) {
    /* XP2 assembly
    0x28328d0: push   rbx
    0x28328d1: sub    rsp,0x30
    0x28328d5: mov    rbx,rdi
    0x28328d8: mov    QWORD PTR [rsp+0x18],rsi
    0x28328dd: mov    QWORD PTR [rsp+0x20],rdx
    0x28328e2: mov    QWORD PTR [rsp+0x28],rcx
    0x28328e7: mov    rax,QWORD PTR [rsp+0x28]
    0x28328ec: mov    QWORD PTR [rsp+0x10],rax
    0x28328f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x28328f6: movups XMMWORD PTR [rsp],xmm0
    0x28328fa: call   1f5b110 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1})@plt>
    0x28328ff: mov    rax,rbx
    0x2832902: add    rsp,0x30
    0x2832906: pop    rbx
    0x2832907: ret
    */
    xp2::unimplemented(0x28328d0);
}

// XP2 pending 0x2832910
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool">) {
    /* XP2 assembly
    0x2832910: push   rbx
    0x2832911: sub    rsp,0x30
    0x2832915: mov    rbx,rdi
    0x2832918: mov    QWORD PTR [rsp+0x18],rsi
    0x283291d: mov    QWORD PTR [rsp+0x20],rdx
    0x2832922: mov    QWORD PTR [rsp+0x28],rcx
    0x2832927: mov    rax,QWORD PTR [rsp+0x28]
    0x283292c: mov    QWORD PTR [rsp+0x10],rax
    0x2832931: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2832936: movups XMMWORD PTR [rsp],xmm0
    0x283293a: call   1ea8940 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1})@plt>
    0x283293f: mov    rax,rbx
    0x2832942: add    rsp,0x30
    0x2832946: pop    rbx
    0x2832947: ret
    */
    xp2::unimplemented(0x2832910);
}

// XP2 pending 0x2832950
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *">) {
    /* XP2 assembly
    0x2832950: push   rbx
    0x2832951: sub    rsp,0x30
    0x2832955: mov    rbx,rdi
    0x2832958: mov    QWORD PTR [rsp+0x18],rsi
    0x283295d: mov    QWORD PTR [rsp+0x20],rdx
    0x2832962: mov    QWORD PTR [rsp+0x28],rcx
    0x2832967: mov    rax,QWORD PTR [rsp+0x28]
    0x283296c: mov    QWORD PTR [rsp+0x10],rax
    0x2832971: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2832976: movups XMMWORD PTR [rsp],xmm0
    0x283297a: call   1eb37e0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*))::{lambda(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*))::{lambda(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)#1})@plt>
    0x283297f: mov    rax,rbx
    0x2832982: add    rsp,0x30
    0x2832986: pop    rbx
    0x2832987: ret
    */
    xp2::unimplemented(0x2832950);
}

// XP2 pending 0x28329d0
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int">) {
    /* XP2 assembly
    0x28329d0: push   rbx
    0x28329d1: sub    rsp,0x30
    0x28329d5: mov    rbx,rdi
    0x28329d8: mov    QWORD PTR [rsp+0x18],rsi
    0x28329dd: mov    QWORD PTR [rsp+0x20],rdx
    0x28329e2: mov    QWORD PTR [rsp+0x28],rcx
    0x28329e7: mov    rax,QWORD PTR [rsp+0x28]
    0x28329ec: mov    QWORD PTR [rsp+0x10],rax
    0x28329f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x28329f6: movups XMMWORD PTR [rsp],xmm0
    0x28329fa: call   1ee7860 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int))::{lambda(GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int))::{lambda(GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)#1})@plt>
    0x28329ff: mov    rax,rbx
    0x2832a02: add    rsp,0x30
    0x2832a06: pop    rbx
    0x2832a07: ret
    */
    xp2::unimplemented(0x28329d0);
}

// XP2 pending 0x2832a10
xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>"> Slot(GameCore::Barbarian::Manager * object, xp2::Type<"void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool)"> method, xp2::Specialization<"GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool">) {
    /* XP2 assembly
    0x2832a10: push   rbx
    0x2832a11: sub    rsp,0x30
    0x2832a15: mov    rbx,rdi
    0x2832a18: mov    QWORD PTR [rsp+0x18],rsi
    0x2832a1d: mov    QWORD PTR [rsp+0x20],rdx
    0x2832a22: mov    QWORD PTR [rsp+0x28],rcx
    0x2832a27: mov    rax,QWORD PTR [rsp+0x28]
    0x2832a2c: mov    QWORD PTR [rsp+0x10],rax
    0x2832a31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2832a36: movups XMMWORD PTR [rsp],xmm0
    0x2832a3a: call   1e80040 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function<GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1}, void>(GameCore::Message::Slot<GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager*, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))::{lambda(GameCore::AI::Control::ControlPriority, bool)#1})@plt>
    0x2832a3f: mov    rax,rbx
    0x2832a42: add    rsp,0x30
    0x2832a46: pop    rbx
    0x2832a47: ret
    */
    xp2::unimplemented(0x2832a10);
}

// XP2 pending 0x29068e0
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x29068e0: push   rbx
    0x29068e1: sub    rsp,0x30
    0x29068e5: mov    rbx,rdi
    0x29068e8: mov    QWORD PTR [rsp+0x18],rsi
    0x29068ed: mov    QWORD PTR [rsp+0x20],rdx
    0x29068f2: mov    QWORD PTR [rsp+0x28],rcx
    0x29068f7: mov    rax,QWORD PTR [rsp+0x28]
    0x29068fc: mov    QWORD PTR [rsp+0x10],rax
    0x2906901: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906906: movups XMMWORD PTR [rsp],xmm0
    0x290690a: call   1ecd870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1})@plt>
    0x290690f: mov    rax,rbx
    0x2906912: add    rsp,0x30
    0x2906916: pop    rbx
    0x2906917: ret
    */
    xp2::unimplemented(0x29068e0);
}

// XP2 pending 0x2906aa0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::PlayerTypes, GameCore::DefeatTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::PlayerTypes, GameCore::DefeatTypes">) {
    /* XP2 assembly
    0x2906aa0: push   rbx
    0x2906aa1: sub    rsp,0x30
    0x2906aa5: mov    rbx,rdi
    0x2906aa8: mov    QWORD PTR [rsp+0x18],rsi
    0x2906aad: mov    QWORD PTR [rsp+0x20],rdx
    0x2906ab2: mov    QWORD PTR [rsp+0x28],rcx
    0x2906ab7: mov    rax,QWORD PTR [rsp+0x28]
    0x2906abc: mov    QWORD PTR [rsp+0x10],rax
    0x2906ac1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906ac6: movups XMMWORD PTR [rsp],xmm0
    0x2906aca: call   1e08a50 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::PlayerTypes, GameCore::DefeatTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::PlayerTypes, GameCore::DefeatTypes))::{lambda(GameCore::PlayerTypes, GameCore::DefeatTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::PlayerTypes, GameCore::DefeatTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::PlayerTypes, GameCore::DefeatTypes))::{lambda(GameCore::PlayerTypes, GameCore::DefeatTypes)#1})@plt>
    0x2906acf: mov    rax,rbx
    0x2906ad2: add    rsp,0x30
    0x2906ad6: pop    rbx
    0x2906ad7: ret
    */
    xp2::unimplemented(0x2906aa0);
}

// XP2 pending 0x2906b20
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2906b20: push   rbx
    0x2906b21: sub    rsp,0x30
    0x2906b25: mov    rbx,rdi
    0x2906b28: mov    QWORD PTR [rsp+0x18],rsi
    0x2906b2d: mov    QWORD PTR [rsp+0x20],rdx
    0x2906b32: mov    QWORD PTR [rsp+0x28],rcx
    0x2906b37: mov    rax,QWORD PTR [rsp+0x28]
    0x2906b3c: mov    QWORD PTR [rsp+0x10],rax
    0x2906b41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906b46: movups XMMWORD PTR [rsp],xmm0
    0x2906b4a: call   1ecc390 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)#1})@plt>
    0x2906b4f: mov    rax,rbx
    0x2906b52: add    rsp,0x30
    0x2906b56: pop    rbx
    0x2906b57: ret
    */
    xp2::unimplemented(0x2906b20);
}

// XP2 pending 0x2906be0
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, const GameCore::Unit::Instance *, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2906be0: push   rbx
    0x2906be1: sub    rsp,0x30
    0x2906be5: mov    rbx,rdi
    0x2906be8: mov    QWORD PTR [rsp+0x18],rsi
    0x2906bed: mov    QWORD PTR [rsp+0x20],rdx
    0x2906bf2: mov    QWORD PTR [rsp+0x28],rcx
    0x2906bf7: mov    rax,QWORD PTR [rsp+0x28]
    0x2906bfc: mov    QWORD PTR [rsp+0x10],rax
    0x2906c01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906c06: movups XMMWORD PTR [rsp],xmm0
    0x2906c0a: call   1f0f790 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)#1})@plt>
    0x2906c0f: mov    rax,rbx
    0x2906c12: add    rsp,0x30
    0x2906c16: pop    rbx
    0x2906c17: ret
    */
    xp2::unimplemented(0x2906be0);
}

// XP2 pending 0x2906c60
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, int)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(const GameCore::Unit::Instance *, int)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, const GameCore::Unit::Instance *, int">) {
    /* XP2 assembly
    0x2906c60: push   rbx
    0x2906c61: sub    rsp,0x30
    0x2906c65: mov    rbx,rdi
    0x2906c68: mov    QWORD PTR [rsp+0x18],rsi
    0x2906c6d: mov    QWORD PTR [rsp+0x20],rdx
    0x2906c72: mov    QWORD PTR [rsp+0x28],rcx
    0x2906c77: mov    rax,QWORD PTR [rsp+0x28]
    0x2906c7c: mov    QWORD PTR [rsp+0x10],rax
    0x2906c81: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906c86: movups XMMWORD PTR [rsp],xmm0
    0x2906c8a: call   1ed1c90 <std::__1::function<void (GameCore::Unit::Instance const*, int)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance const*, int>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance const*, int))::{lambda(GameCore::Unit::Instance const*, int)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance const*, int>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance const*, int))::{lambda(GameCore::Unit::Instance const*, int)#1})@plt>
    0x2906c8f: mov    rax,rbx
    0x2906c92: add    rsp,0x30
    0x2906c96: pop    rbx
    0x2906c97: ret
    */
    xp2::unimplemented(0x2906c60);
}

// XP2 pending 0x2906ea0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance *, GameCore::HeroClassTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::Unit::Instance *, GameCore::HeroClassTypes">) {
    /* XP2 assembly
    0x2906ea0: push   rbx
    0x2906ea1: sub    rsp,0x30
    0x2906ea5: mov    rbx,rdi
    0x2906ea8: mov    QWORD PTR [rsp+0x18],rsi
    0x2906ead: mov    QWORD PTR [rsp+0x20],rdx
    0x2906eb2: mov    QWORD PTR [rsp+0x28],rcx
    0x2906eb7: mov    rax,QWORD PTR [rsp+0x28]
    0x2906ebc: mov    QWORD PTR [rsp+0x10],rax
    0x2906ec1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906ec6: movups XMMWORD PTR [rsp],xmm0
    0x2906eca: call   1e0b100 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance*, GameCore::HeroClassTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance*, GameCore::HeroClassTypes))::{lambda(GameCore::Unit::Instance*, GameCore::HeroClassTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance*, GameCore::HeroClassTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance*, GameCore::HeroClassTypes))::{lambda(GameCore::Unit::Instance*, GameCore::HeroClassTypes)#1})@plt>
    0x2906ecf: mov    rax,rbx
    0x2906ed2: add    rsp,0x30
    0x2906ed6: pop    rbx
    0x2906ed7: ret
    */
    xp2::unimplemented(0x2906ea0);
}

// XP2 pending 0x2906ee0
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance *, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::Barbarian::Instance *, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2906ee0: push   rbx
    0x2906ee1: sub    rsp,0x30
    0x2906ee5: mov    rbx,rdi
    0x2906ee8: mov    QWORD PTR [rsp+0x18],rsi
    0x2906eed: mov    QWORD PTR [rsp+0x20],rdx
    0x2906ef2: mov    QWORD PTR [rsp+0x28],rcx
    0x2906ef7: mov    rax,QWORD PTR [rsp+0x28]
    0x2906efc: mov    QWORD PTR [rsp+0x10],rax
    0x2906f01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906f06: movups XMMWORD PTR [rsp],xmm0
    0x2906f0a: call   1ecc260 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes)#1})@plt>
    0x2906f0f: mov    rax,rbx
    0x2906f12: add    rsp,0x30
    0x2906f16: pop    rbx
    0x2906f17: ret
    */
    xp2::unimplemented(0x2906ee0);
}

// XP2 pending 0x2906f20
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x2906f20: push   rbx
    0x2906f21: sub    rsp,0x30
    0x2906f25: mov    rbx,rdi
    0x2906f28: mov    QWORD PTR [rsp+0x18],rsi
    0x2906f2d: mov    QWORD PTR [rsp+0x20],rdx
    0x2906f32: mov    QWORD PTR [rsp+0x28],rcx
    0x2906f37: mov    rax,QWORD PTR [rsp+0x28]
    0x2906f3c: mov    QWORD PTR [rsp+0x10],rax
    0x2906f41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906f46: movups XMMWORD PTR [rsp],xmm0
    0x2906f4a: call   1e865a0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)#1})@plt>
    0x2906f4f: mov    rax,rbx
    0x2906f52: add    rsp,0x30
    0x2906f56: pop    rbx
    0x2906f57: ret
    */
    xp2::unimplemented(0x2906f20);
}

// XP2 pending 0x2906f60
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2906f60: push   rbx
    0x2906f61: sub    rsp,0x30
    0x2906f65: mov    rbx,rdi
    0x2906f68: mov    QWORD PTR [rsp+0x18],rsi
    0x2906f6d: mov    QWORD PTR [rsp+0x20],rdx
    0x2906f72: mov    QWORD PTR [rsp+0x28],rcx
    0x2906f77: mov    rax,QWORD PTR [rsp+0x28]
    0x2906f7c: mov    QWORD PTR [rsp+0x10],rax
    0x2906f81: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906f86: movups XMMWORD PTR [rsp],xmm0
    0x2906f8a: call   1f61270 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)#1})@plt>
    0x2906f8f: mov    rax,rbx
    0x2906f92: add    rsp,0x30
    0x2906f96: pop    rbx
    0x2906f97: ret
    */
    xp2::unimplemented(0x2906f60);
}

// XP2 pending 0x2906fa0
xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2906fa0: push   rbx
    0x2906fa1: sub    rsp,0x30
    0x2906fa5: mov    rbx,rdi
    0x2906fa8: mov    QWORD PTR [rsp+0x18],rsi
    0x2906fad: mov    QWORD PTR [rsp+0x20],rdx
    0x2906fb2: mov    QWORD PTR [rsp+0x28],rcx
    0x2906fb7: mov    rax,QWORD PTR [rsp+0x28]
    0x2906fbc: mov    QWORD PTR [rsp+0x10],rax
    0x2906fc1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2906fc6: movups XMMWORD PTR [rsp],xmm0
    0x2906fca: call   1ee5620 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)#1})@plt>
    0x2906fcf: mov    rax,rbx
    0x2906fd2: add    rsp,0x30
    0x2906fd6: pop    rbx
    0x2906fd7: ret
    */
    xp2::unimplemented(0x2906fa0);
}

// XP2 pending 0x2907020
xp2::Type<"std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(const GameCore::City::Instance &, GameCore::PlayerTypes, bool)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, const GameCore::City::Instance &, GameCore::PlayerTypes, bool">) {
    /* XP2 assembly
    0x2907020: push   rbx
    0x2907021: sub    rsp,0x30
    0x2907025: mov    rbx,rdi
    0x2907028: mov    QWORD PTR [rsp+0x18],rsi
    0x290702d: mov    QWORD PTR [rsp+0x20],rdx
    0x2907032: mov    QWORD PTR [rsp+0x28],rcx
    0x2907037: mov    rax,QWORD PTR [rsp+0x28]
    0x290703c: mov    QWORD PTR [rsp+0x10],rax
    0x2907041: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2907046: movups XMMWORD PTR [rsp],xmm0
    0x290704a: call   1fab200 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::City::Instance const&, GameCore::PlayerTypes, bool>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::City::Instance const&, GameCore::PlayerTypes, bool))::{lambda(GameCore::City::Instance const&, GameCore::PlayerTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::City::Instance const&, GameCore::PlayerTypes, bool>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::City::Instance const&, GameCore::PlayerTypes, bool))::{lambda(GameCore::City::Instance const&, GameCore::PlayerTypes, bool)#1})@plt>
    0x290704f: mov    rax,rbx
    0x2907052: add    rsp,0x30
    0x2907056: pop    rbx
    0x2907057: ret
    */
    xp2::unimplemented(0x2907020);
}

// XP2 pending 0x29070a0
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)>"> Slot(GameCore::Context::Achievements * object, xp2::Type<"void (GameCore::Context::Achievements::*)(const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)"> method, xp2::Specialization<"GameCore::Context::Achievements, void, const GameCore::Unit::Instance *, GameCore::PlayerTypes, int">) {
    /* XP2 assembly
    0x29070a0: push   rbx
    0x29070a1: sub    rsp,0x30
    0x29070a5: mov    rbx,rdi
    0x29070a8: mov    QWORD PTR [rsp+0x18],rsi
    0x29070ad: mov    QWORD PTR [rsp+0x20],rdx
    0x29070b2: mov    QWORD PTR [rsp+0x28],rcx
    0x29070b7: mov    rax,QWORD PTR [rsp+0x28]
    0x29070bc: mov    QWORD PTR [rsp+0x10],rax
    0x29070c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29070c6: movups XMMWORD PTR [rsp],xmm0
    0x29070ca: call   1f51330 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)>::function<GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance const*, GameCore::PlayerTypes, int>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int))::{lambda(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Context::Achievements, void, GameCore::Unit::Instance const*, GameCore::PlayerTypes, int>(GameCore::Context::Achievements*, void (GameCore::Context::Achievements::*)(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int))::{lambda(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)#1})@plt>
    0x29070cf: mov    rax,rbx
    0x29070d2: add    rsp,0x30
    0x29070d6: pop    rbx
    0x29070d7: ret
    */
    xp2::unimplemented(0x29070a0);
}

// XP2 pending 0x294ebd0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> Slot(GameCore::FreeCities::Manager * object, xp2::Type<"void (GameCore::FreeCities::Manager::*)(const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, void, const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes">) {
    /* XP2 assembly
    0x294ebd0: push   rbx
    0x294ebd1: sub    rsp,0x30
    0x294ebd5: mov    rbx,rdi
    0x294ebd8: mov    QWORD PTR [rsp+0x18],rsi
    0x294ebdd: mov    QWORD PTR [rsp+0x20],rdx
    0x294ebe2: mov    QWORD PTR [rsp+0x28],rcx
    0x294ebe7: mov    rax,QWORD PTR [rsp+0x28]
    0x294ebec: mov    QWORD PTR [rsp+0x10],rax
    0x294ebf1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x294ebf6: movups XMMWORD PTR [rsp],xmm0
    0x294ebfa: call   1e0fbf0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1})@plt>
    0x294ebff: mov    rax,rbx
    0x294ec02: add    rsp,0x30
    0x294ec06: pop    rbx
    0x294ec07: ret
    */
    xp2::unimplemented(0x294ebd0);
}

// XP2 pending 0x294ec10
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>"> Slot(GameCore::FreeCities::Manager * object, xp2::Type<"void (GameCore::FreeCities::Manager::*)(GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, void, GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x294ec10: push   rbx
    0x294ec11: sub    rsp,0x30
    0x294ec15: mov    rbx,rdi
    0x294ec18: mov    QWORD PTR [rsp+0x18],rsi
    0x294ec1d: mov    QWORD PTR [rsp+0x20],rdx
    0x294ec22: mov    QWORD PTR [rsp+0x28],rcx
    0x294ec27: mov    rax,QWORD PTR [rsp+0x28]
    0x294ec2c: mov    QWORD PTR [rsp+0x10],rax
    0x294ec31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x294ec36: movups XMMWORD PTR [rsp],xmm0
    0x294ec3a: call   1edd060 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1})@plt>
    0x294ec3f: mov    rax,rbx
    0x294ec42: add    rsp,0x30
    0x294ec46: pop    rbx
    0x294ec47: ret
    */
    xp2::unimplemented(0x294ec10);
}

// XP2 pending 0x294ec50
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>"> Slot(GameCore::FreeCities::Manager * object, xp2::Type<"void (GameCore::FreeCities::Manager::*)(const GameCore::City::Instance *, GameCore::BuildingTypes, bool)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, void, const GameCore::City::Instance *, GameCore::BuildingTypes, bool">) {
    /* XP2 assembly
    0x294ec50: push   rbx
    0x294ec51: sub    rsp,0x30
    0x294ec55: mov    rbx,rdi
    0x294ec58: mov    QWORD PTR [rsp+0x18],rsi
    0x294ec5d: mov    QWORD PTR [rsp+0x20],rdx
    0x294ec62: mov    QWORD PTR [rsp+0x28],rcx
    0x294ec67: mov    rax,QWORD PTR [rsp+0x28]
    0x294ec6c: mov    QWORD PTR [rsp+0x10],rax
    0x294ec71: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x294ec76: movups XMMWORD PTR [rsp],xmm0
    0x294ec7a: call   1f653b0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::City::Instance const*, GameCore::BuildingTypes, bool>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::City::Instance const*, GameCore::BuildingTypes, bool))::{lambda(GameCore::City::Instance const*, GameCore::BuildingTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::City::Instance const*, GameCore::BuildingTypes, bool>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::City::Instance const*, GameCore::BuildingTypes, bool))::{lambda(GameCore::City::Instance const*, GameCore::BuildingTypes, bool)#1})@plt>
    0x294ec7f: mov    rax,rbx
    0x294ec82: add    rsp,0x30
    0x294ec86: pop    rbx
    0x294ec87: ret
    */
    xp2::unimplemented(0x294ec50);
}

// XP2 pending 0x294ec90
xp2::Type<"std::__1::function<void (GameCore::District::Instance *)>"> Slot(GameCore::FreeCities::Manager * object, xp2::Type<"void (GameCore::FreeCities::Manager::*)(GameCore::District::Instance *)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, void, GameCore::District::Instance *">) {
    /* XP2 assembly
    0x294ec90: push   rbx
    0x294ec91: sub    rsp,0x30
    0x294ec95: mov    rbx,rdi
    0x294ec98: mov    QWORD PTR [rsp+0x18],rsi
    0x294ec9d: mov    QWORD PTR [rsp+0x20],rdx
    0x294eca2: mov    QWORD PTR [rsp+0x28],rcx
    0x294eca7: mov    rax,QWORD PTR [rsp+0x28]
    0x294ecac: mov    QWORD PTR [rsp+0x10],rax
    0x294ecb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x294ecb6: movups XMMWORD PTR [rsp],xmm0
    0x294ecba: call   1e62440 <std::__1::function<void (GameCore::District::Instance*)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::District::Instance*>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::District::Instance*))::{lambda(GameCore::District::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::District::Instance*>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::District::Instance*))::{lambda(GameCore::District::Instance*)#1})@plt>
    0x294ecbf: mov    rax,rbx
    0x294ecc2: add    rsp,0x30
    0x294ecc6: pop    rbx
    0x294ecc7: ret
    */
    xp2::unimplemented(0x294ec90);
}

// XP2 pending 0x294ecd0
xp2::Type<"std::__1::function<void (const GameCore::Combat::Results &)>"> Slot(GameCore::FreeCities::Manager * object, xp2::Type<"void (GameCore::FreeCities::Manager::*)(const GameCore::Combat::Results &)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, void, const GameCore::Combat::Results &">) {
    /* XP2 assembly
    0x294ecd0: push   rbx
    0x294ecd1: sub    rsp,0x30
    0x294ecd5: mov    rbx,rdi
    0x294ecd8: mov    QWORD PTR [rsp+0x18],rsi
    0x294ecdd: mov    QWORD PTR [rsp+0x20],rdx
    0x294ece2: mov    QWORD PTR [rsp+0x28],rcx
    0x294ece7: mov    rax,QWORD PTR [rsp+0x28]
    0x294ecec: mov    QWORD PTR [rsp+0x10],rax
    0x294ecf1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x294ecf6: movups XMMWORD PTR [rsp],xmm0
    0x294ecfa: call   1e60fe0 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::Combat::Results const&>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, void, GameCore::Combat::Results const&>(GameCore::FreeCities::Manager*, void (GameCore::FreeCities::Manager::*)(GameCore::Combat::Results const&))::{lambda(GameCore::Combat::Results const&)#1})@plt>
    0x294ecff: mov    rax,rbx
    0x294ed02: add    rsp,0x30
    0x294ed06: pop    rbx
    0x294ed07: ret
    */
    xp2::unimplemented(0x294ecd0);
}

// XP2 pending 0x294ed10
xp2::Type<"std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>"> Slot(GameCore::FreeCities::Manager * object, xp2::Type<"GameCore::PlotCoord (GameCore::FreeCities::Manager::*)(GameCore::PlayerTypes, int)"> method, xp2::Specialization<"GameCore::FreeCities::Manager, GameCore::PlotCoord, GameCore::PlayerTypes, int">) {
    /* XP2 assembly
    0x294ed10: push   rbx
    0x294ed11: sub    rsp,0x30
    0x294ed15: mov    rbx,rdi
    0x294ed18: mov    QWORD PTR [rsp+0x18],rsi
    0x294ed1d: mov    QWORD PTR [rsp+0x20],rdx
    0x294ed22: mov    QWORD PTR [rsp+0x28],rcx
    0x294ed27: mov    rax,QWORD PTR [rsp+0x28]
    0x294ed2c: mov    QWORD PTR [rsp+0x10],rax
    0x294ed31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x294ed36: movups XMMWORD PTR [rsp],xmm0
    0x294ed3a: call   1e009d0 <std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>::function<GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::PlotCoord, GameCore::PlayerTypes, int>(GameCore::FreeCities::Manager*, GameCore::PlotCoord (GameCore::FreeCities::Manager::*)(GameCore::PlayerTypes, int))::{lambda(GameCore::PlayerTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::PlotCoord, GameCore::PlayerTypes, int>(GameCore::FreeCities::Manager*, GameCore::PlotCoord (GameCore::FreeCities::Manager::*)(GameCore::PlayerTypes, int))::{lambda(GameCore::PlayerTypes, int)#1})@plt>
    0x294ed3f: mov    rax,rbx
    0x294ed42: add    rsp,0x30
    0x294ed46: pop    rbx
    0x294ed47: ret
    */
    xp2::unimplemented(0x294ed10);
}

// XP2 pending 0x2987f90
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>"> Slot(GameCore::Game::DiplomaticRelations * object, xp2::Type<"void (GameCore::Game::DiplomaticRelations::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)"> method, xp2::Specialization<"GameCore::Game::DiplomaticRelations, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int">) {
    /* XP2 assembly
    0x2987f90: push   rbx
    0x2987f91: sub    rsp,0x30
    0x2987f95: mov    rbx,rdi
    0x2987f98: mov    QWORD PTR [rsp+0x18],rsi
    0x2987f9d: mov    QWORD PTR [rsp+0x20],rdx
    0x2987fa2: mov    QWORD PTR [rsp+0x28],rcx
    0x2987fa7: mov    rax,QWORD PTR [rsp+0x28]
    0x2987fac: mov    QWORD PTR [rsp+0x10],rax
    0x2987fb1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2987fb6: movups XMMWORD PTR [rsp],xmm0
    0x2987fba: call   1ee5f20 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::function<GameCore::Message::Slot<GameCore::Game::DiplomaticRelations, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::Game::DiplomaticRelations*, void (GameCore::Game::DiplomaticRelations::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::Game::DiplomaticRelations, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::Game::DiplomaticRelations*, void (GameCore::Game::DiplomaticRelations::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)#1})@plt>
    0x2987fbf: mov    rax,rbx
    0x2987fc2: add    rsp,0x30
    0x2987fc6: pop    rbx
    0x2987fc7: ret
    */
    xp2::unimplemented(0x2987f90);
}

// XP2 pending 0x2988010
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)>"> Slot(GameCore::Game::DiplomaticRelations * object, xp2::Type<"void (GameCore::Game::DiplomaticRelations::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)"> method, xp2::Specialization<"GameCore::Game::DiplomaticRelations, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &">) {
    /* XP2 assembly
    0x2988010: push   rbx
    0x2988011: sub    rsp,0x30
    0x2988015: mov    rbx,rdi
    0x2988018: mov    QWORD PTR [rsp+0x18],rsi
    0x298801d: mov    QWORD PTR [rsp+0x20],rdx
    0x2988022: mov    QWORD PTR [rsp+0x28],rcx
    0x2988027: mov    rax,QWORD PTR [rsp+0x28]
    0x298802c: mov    QWORD PTR [rsp+0x10],rax
    0x2988031: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2988036: movups XMMWORD PTR [rsp],xmm0
    0x298803a: call   1e69a10 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)>::function<GameCore::Message::Slot<GameCore::Game::DiplomaticRelations, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&>(GameCore::Game::DiplomaticRelations*, void (GameCore::Game::DiplomaticRelations::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)#1}, void>(GameCore::Message::Slot<GameCore::Game::DiplomaticRelations, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&>(GameCore::Game::DiplomaticRelations*, void (GameCore::Game::DiplomaticRelations::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)#1})@plt>
    0x298803f: mov    rax,rbx
    0x2988042: add    rsp,0x30
    0x2988046: pop    rbx
    0x2988047: ret
    */
    xp2::unimplemented(0x2988010);
}

// XP2 pending 0x299e460
xp2::Type<"std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>"> Slot(GameCore::Game::Eras * object, xp2::Type<"void (GameCore::Game::Eras::*)(int, GameCore::MomentTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Game::Eras, void, int, GameCore::MomentTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x299e460: push   rbx
    0x299e461: sub    rsp,0x30
    0x299e465: mov    rbx,rdi
    0x299e468: mov    QWORD PTR [rsp+0x18],rsi
    0x299e46d: mov    QWORD PTR [rsp+0x20],rdx
    0x299e472: mov    QWORD PTR [rsp+0x28],rcx
    0x299e477: mov    rax,QWORD PTR [rsp+0x28]
    0x299e47c: mov    QWORD PTR [rsp+0x10],rax
    0x299e481: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x299e486: movups XMMWORD PTR [rsp],xmm0
    0x299e48a: call   1eba3e0 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Game::Eras, void, int, GameCore::MomentTypes, GameCore::PlayerTypes>(GameCore::Game::Eras*, void (GameCore::Game::Eras::*)(int, GameCore::MomentTypes, GameCore::PlayerTypes))::{lambda(int, GameCore::MomentTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::Eras, void, int, GameCore::MomentTypes, GameCore::PlayerTypes>(GameCore::Game::Eras*, void (GameCore::Game::Eras::*)(int, GameCore::MomentTypes, GameCore::PlayerTypes))::{lambda(int, GameCore::MomentTypes, GameCore::PlayerTypes)#1})@plt>
    0x299e48f: mov    rax,rbx
    0x299e492: add    rsp,0x30
    0x299e496: pop    rbx
    0x299e497: ret
    */
    xp2::unimplemented(0x299e460);
}

// XP2 pending 0x29aa970
xp2::Type<"std::__1::function<void (GameCore::Map::Instance *)>"> Slot(GameCore::Game::Fallout::Manager * object, xp2::Type<"void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance *)"> method, xp2::Specialization<"GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance *">) {
    /* XP2 assembly
    0x29aa970: push   rbx
    0x29aa971: sub    rsp,0x30
    0x29aa975: mov    rbx,rdi
    0x29aa978: mov    QWORD PTR [rsp+0x18],rsi
    0x29aa97d: mov    QWORD PTR [rsp+0x20],rdx
    0x29aa982: mov    QWORD PTR [rsp+0x28],rcx
    0x29aa987: mov    rax,QWORD PTR [rsp+0x28]
    0x29aa98c: mov    QWORD PTR [rsp+0x10],rax
    0x29aa991: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29aa996: movups XMMWORD PTR [rsp],xmm0
    0x29aa99a: call   1e082a0 <std::__1::function<void (GameCore::Map::Instance*)>::function<GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1})@plt>
    0x29aa99f: mov    rax,rbx
    0x29aa9a2: add    rsp,0x30
    0x29aa9a6: pop    rbx
    0x29aa9a7: ret
    */
    xp2::unimplemented(0x29aa970);
}

// XP2 pending 0x29d44b0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)>"> Slot(GameCore::Game::GreatPeople * object, xp2::Type<"void (GameCore::Game::GreatPeople::*)(GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)"> method, xp2::Specialization<"GameCore::Game::GreatPeople, void, GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8> ">) {
    /* XP2 assembly
    0x29d44b0: push   rbx
    0x29d44b1: sub    rsp,0x30
    0x29d44b5: mov    rbx,rdi
    0x29d44b8: mov    QWORD PTR [rsp+0x18],rsi
    0x29d44bd: mov    QWORD PTR [rsp+0x20],rdx
    0x29d44c2: mov    QWORD PTR [rsp+0x28],rcx
    0x29d44c7: mov    rax,QWORD PTR [rsp+0x28]
    0x29d44cc: mov    QWORD PTR [rsp+0x10],rax
    0x29d44d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29d44d6: movups XMMWORD PTR [rsp],xmm0
    0x29d44da: call   1f4c880 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)>::function<GameCore::Message::Slot<GameCore::Game::GreatPeople, void, GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::GreatPeople*, void (GameCore::Game::GreatPeople::*)(GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)#1}, void>(GameCore::Message::Slot<GameCore::Game::GreatPeople, void, GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::GreatPeople*, void (GameCore::Game::GreatPeople::*)(GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)#1})@plt>
    0x29d44df: mov    rax,rbx
    0x29d44e2: add    rsp,0x30
    0x29d44e6: pop    rbx
    0x29d44e7: ret
    */
    xp2::unimplemented(0x29d44b0);
}

// XP2 pending 0x29d44f0
xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Game::GreatPeople * object, xp2::Type<"void (GameCore::Game::GreatPeople::*)(GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Game::GreatPeople, void, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x29d44f0: push   rbx
    0x29d44f1: sub    rsp,0x30
    0x29d44f5: mov    rbx,rdi
    0x29d44f8: mov    QWORD PTR [rsp+0x18],rsi
    0x29d44fd: mov    QWORD PTR [rsp+0x20],rdx
    0x29d4502: mov    QWORD PTR [rsp+0x28],rcx
    0x29d4507: mov    rax,QWORD PTR [rsp+0x28]
    0x29d450c: mov    QWORD PTR [rsp+0x10],rax
    0x29d4511: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29d4516: movups XMMWORD PTR [rsp],xmm0
    0x29d451a: call   1f30f40 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Game::GreatPeople, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::GreatPeople*, void (GameCore::Game::GreatPeople::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::GreatPeople, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::GreatPeople*, void (GameCore::Game::GreatPeople::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x29d451f: mov    rax,rbx
    0x29d4522: add    rsp,0x30
    0x29d4526: pop    rbx
    0x29d4527: ret
    */
    xp2::unimplemented(0x29d44f0);
}

// XP2 pending 0x29d4530
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Game::GreatPeople * object, xp2::Type<"void (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Game::GreatPeople, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x29d4530: push   rbx
    0x29d4531: sub    rsp,0x30
    0x29d4535: mov    rbx,rdi
    0x29d4538: mov    QWORD PTR [rsp+0x18],rsi
    0x29d453d: mov    QWORD PTR [rsp+0x20],rdx
    0x29d4542: mov    QWORD PTR [rsp+0x28],rcx
    0x29d4547: mov    rax,QWORD PTR [rsp+0x28]
    0x29d454c: mov    QWORD PTR [rsp+0x10],rax
    0x29d4551: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29d4556: movups XMMWORD PTR [rsp],xmm0
    0x29d455a: call   1f39c00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Game::GreatPeople, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::GreatPeople*, void (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::GreatPeople, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::GreatPeople*, void (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x29d455f: mov    rax,rbx
    0x29d4562: add    rsp,0x30
    0x29d4566: pop    rbx
    0x29d4567: ret
    */
    xp2::unimplemented(0x29d4530);
}

// XP2 pending 0x29eb7f0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> Slot(GameCore::Game::History::HeroCreated * object, xp2::Type<"void (GameCore::Game::History::HeroCreated::*)(GameCore::Unit::Instance *, GameCore::HeroClassTypes)"> method, xp2::Specialization<"GameCore::Game::History::HeroCreated, void, GameCore::Unit::Instance *, GameCore::HeroClassTypes">) {
    /* XP2 assembly
    0x29eb7f0: push   rbx
    0x29eb7f1: sub    rsp,0x30
    0x29eb7f5: mov    rbx,rdi
    0x29eb7f8: mov    QWORD PTR [rsp+0x18],rsi
    0x29eb7fd: mov    QWORD PTR [rsp+0x20],rdx
    0x29eb802: mov    QWORD PTR [rsp+0x28],rcx
    0x29eb807: mov    rax,QWORD PTR [rsp+0x28]
    0x29eb80c: mov    QWORD PTR [rsp+0x10],rax
    0x29eb811: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29eb816: movups XMMWORD PTR [rsp],xmm0
    0x29eb81a: call   1f88350 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::HeroCreated, void, GameCore::Unit::Instance*, GameCore::HeroClassTypes>(GameCore::Game::History::HeroCreated*, void (GameCore::Game::History::HeroCreated::*)(GameCore::Unit::Instance*, GameCore::HeroClassTypes))::{lambda(GameCore::Unit::Instance*, GameCore::HeroClassTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::HeroCreated, void, GameCore::Unit::Instance*, GameCore::HeroClassTypes>(GameCore::Game::History::HeroCreated*, void (GameCore::Game::History::HeroCreated::*)(GameCore::Unit::Instance*, GameCore::HeroClassTypes))::{lambda(GameCore::Unit::Instance*, GameCore::HeroClassTypes)#1})@plt>
    0x29eb81f: mov    rax,rbx
    0x29eb822: add    rsp,0x30
    0x29eb826: pop    rbx
    0x29eb827: ret
    */
    xp2::unimplemented(0x29eb7f0);
}

// XP2 pending 0x29eb840
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> Slot(GameCore::Game::History::HeroExpired * object, xp2::Type<"void (GameCore::Game::History::HeroExpired::*)(GameCore::Unit::Instance *, GameCore::HeroClassTypes)"> method, xp2::Specialization<"GameCore::Game::History::HeroExpired, void, GameCore::Unit::Instance *, GameCore::HeroClassTypes">) {
    /* XP2 assembly
    0x29eb840: push   rbx
    0x29eb841: sub    rsp,0x30
    0x29eb845: mov    rbx,rdi
    0x29eb848: mov    QWORD PTR [rsp+0x18],rsi
    0x29eb84d: mov    QWORD PTR [rsp+0x20],rdx
    0x29eb852: mov    QWORD PTR [rsp+0x28],rcx
    0x29eb857: mov    rax,QWORD PTR [rsp+0x28]
    0x29eb85c: mov    QWORD PTR [rsp+0x10],rax
    0x29eb861: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29eb866: movups XMMWORD PTR [rsp],xmm0
    0x29eb86a: call   1e90680 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::HeroExpired, void, GameCore::Unit::Instance*, GameCore::HeroClassTypes>(GameCore::Game::History::HeroExpired*, void (GameCore::Game::History::HeroExpired::*)(GameCore::Unit::Instance*, GameCore::HeroClassTypes))::{lambda(GameCore::Unit::Instance*, GameCore::HeroClassTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::HeroExpired, void, GameCore::Unit::Instance*, GameCore::HeroClassTypes>(GameCore::Game::History::HeroExpired*, void (GameCore::Game::History::HeroExpired::*)(GameCore::Unit::Instance*, GameCore::HeroClassTypes))::{lambda(GameCore::Unit::Instance*, GameCore::HeroClassTypes)#1})@plt>
    0x29eb86f: mov    rax,rbx
    0x29eb872: add    rsp,0x30
    0x29eb876: pop    rbx
    0x29eb877: ret
    */
    xp2::unimplemented(0x29eb840);
}

// XP2 pending 0x29eb930
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>"> Slot(GameCore::Game::History::ResourceMonopolyGained * object, xp2::Type<"void (GameCore::Game::History::ResourceMonopolyGained::*)(GameCore::PlayerTypes, GameCore::ResourceTypes)"> method, xp2::Specialization<"GameCore::Game::History::ResourceMonopolyGained, void, GameCore::PlayerTypes, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x29eb930: push   rbx
    0x29eb931: sub    rsp,0x30
    0x29eb935: mov    rbx,rdi
    0x29eb938: mov    QWORD PTR [rsp+0x18],rsi
    0x29eb93d: mov    QWORD PTR [rsp+0x20],rdx
    0x29eb942: mov    QWORD PTR [rsp+0x28],rcx
    0x29eb947: mov    rax,QWORD PTR [rsp+0x28]
    0x29eb94c: mov    QWORD PTR [rsp+0x10],rax
    0x29eb951: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29eb956: movups XMMWORD PTR [rsp],xmm0
    0x29eb95a: call   1fa82d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::ResourceMonopolyGained, void, GameCore::PlayerTypes, GameCore::ResourceTypes>(GameCore::Game::History::ResourceMonopolyGained*, void (GameCore::Game::History::ResourceMonopolyGained::*)(GameCore::PlayerTypes, GameCore::ResourceTypes))::{lambda(GameCore::PlayerTypes, GameCore::ResourceTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::ResourceMonopolyGained, void, GameCore::PlayerTypes, GameCore::ResourceTypes>(GameCore::Game::History::ResourceMonopolyGained*, void (GameCore::Game::History::ResourceMonopolyGained::*)(GameCore::PlayerTypes, GameCore::ResourceTypes))::{lambda(GameCore::PlayerTypes, GameCore::ResourceTypes)#1})@plt>
    0x29eb95f: mov    rax,rbx
    0x29eb962: add    rsp,0x30
    0x29eb966: pop    rbx
    0x29eb967: ret
    */
    xp2::unimplemented(0x29eb930);
}

// XP2 pending 0x29eba50
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>"> Slot(GameCore::Game::History::ArtifactExtracted * object, xp2::Type<"void (GameCore::Game::History::ArtifactExtracted::*)(const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)"> method, xp2::Specialization<"GameCore::Game::History::ArtifactExtracted, void, const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes">) {
    /* XP2 assembly
    0x29eba50: push   rbx
    0x29eba51: sub    rsp,0x30
    0x29eba55: mov    rbx,rdi
    0x29eba58: mov    QWORD PTR [rsp+0x18],rsi
    0x29eba5d: mov    QWORD PTR [rsp+0x20],rdx
    0x29eba62: mov    QWORD PTR [rsp+0x28],rcx
    0x29eba67: mov    rax,QWORD PTR [rsp+0x28]
    0x29eba6c: mov    QWORD PTR [rsp+0x10],rax
    0x29eba71: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29eba76: movups XMMWORD PTR [rsp],xmm0
    0x29eba7a: call   1ea48f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::ArtifactExtracted, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes>(GameCore::Game::History::ArtifactExtracted*, void (GameCore::Game::History::ArtifactExtracted::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::ArtifactExtracted, void, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes>(GameCore::Game::History::ArtifactExtracted*, void (GameCore::Game::History::ArtifactExtracted::*)(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)#1})@plt>
    0x29eba7f: mov    rax,rbx
    0x29eba82: add    rsp,0x30
    0x29eba86: pop    rbx
    0x29eba87: ret
    */
    xp2::unimplemented(0x29eba50);
}

// XP2 pending 0x29ebb60
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> Slot(GameCore::Game::History::BeliefAddedToReligionMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::BeliefAddedToReligionMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)"> method, xp2::Specialization<"GameCore::Game::History::BeliefAddedToReligionMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x29ebb60: push   rbx
    0x29ebb61: sub    rsp,0x30
    0x29ebb65: mov    rbx,rdi
    0x29ebb68: mov    QWORD PTR [rsp+0x18],rsi
    0x29ebb6d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ebb72: mov    QWORD PTR [rsp+0x28],rcx
    0x29ebb77: mov    rax,QWORD PTR [rsp+0x28]
    0x29ebb7c: mov    QWORD PTR [rsp+0x10],rax
    0x29ebb81: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ebb86: movups XMMWORD PTR [rsp],xmm0
    0x29ebb8a: call   1ea7660 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::BeliefAddedToReligionMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes>(GameCore::Game::History::BeliefAddedToReligionMomentDispatcher*, void (GameCore::Game::History::BeliefAddedToReligionMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::BeliefAddedToReligionMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes>(GameCore::Game::History::BeliefAddedToReligionMomentDispatcher*, void (GameCore::Game::History::BeliefAddedToReligionMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)#1})@plt>
    0x29ebb8f: mov    rax,rbx
    0x29ebb92: add    rsp,0x30
    0x29ebb96: pop    rbx
    0x29ebb97: ret
    */
    xp2::unimplemented(0x29ebb60);
}

// XP2 pending 0x29ebcb0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, bool)>"> Slot(GameCore::Game::History::CityBuiltMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::CityBuiltMomentDispatcher::*)(const GameCore::City::Instance *, bool)"> method, xp2::Specialization<"GameCore::Game::History::CityBuiltMomentDispatcher, void, const GameCore::City::Instance *, bool">) {
    /* XP2 assembly
    0x29ebcb0: push   rbx
    0x29ebcb1: sub    rsp,0x30
    0x29ebcb5: mov    rbx,rdi
    0x29ebcb8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ebcbd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ebcc2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ebcc7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ebccc: mov    QWORD PTR [rsp+0x10],rax
    0x29ebcd1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ebcd6: movups XMMWORD PTR [rsp],xmm0
    0x29ebcda: call   1e74a30 <std::__1::function<void (GameCore::City::Instance const*, bool)>::function<GameCore::Message::Slot<GameCore::Game::History::CityBuiltMomentDispatcher, void, GameCore::City::Instance const*, bool>(GameCore::Game::History::CityBuiltMomentDispatcher*, void (GameCore::Game::History::CityBuiltMomentDispatcher::*)(GameCore::City::Instance const*, bool))::{lambda(GameCore::City::Instance const*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CityBuiltMomentDispatcher, void, GameCore::City::Instance const*, bool>(GameCore::Game::History::CityBuiltMomentDispatcher*, void (GameCore::Game::History::CityBuiltMomentDispatcher::*)(GameCore::City::Instance const*, bool))::{lambda(GameCore::City::Instance const*, bool)#1})@plt>
    0x29ebcdf: mov    rax,rbx
    0x29ebce2: add    rsp,0x30
    0x29ebce6: pop    rbx
    0x29ebce7: ret
    */
    xp2::unimplemented(0x29ebcb0);
}

// XP2 pending 0x29ebdd0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> Slot(GameCore::Game::History::CityChangesReligionMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::CityChangesReligionMomentDispatcher::*)(const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::Game::History::CityChangesReligionMomentDispatcher, void, const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x29ebdd0: push   rbx
    0x29ebdd1: sub    rsp,0x30
    0x29ebdd5: mov    rbx,rdi
    0x29ebdd8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ebddd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ebde2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ebde7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ebdec: mov    QWORD PTR [rsp+0x10],rax
    0x29ebdf1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ebdf6: movups XMMWORD PTR [rsp],xmm0
    0x29ebdfa: call   1ea4030 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::CityChangesReligionMomentDispatcher, void, GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::Game::History::CityChangesReligionMomentDispatcher*, void (GameCore::Game::History::CityChangesReligionMomentDispatcher::*)(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CityChangesReligionMomentDispatcher, void, GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::Game::History::CityChangesReligionMomentDispatcher*, void (GameCore::Game::History::CityChangesReligionMomentDispatcher::*)(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1})@plt>
    0x29ebdff: mov    rax,rbx
    0x29ebe02: add    rsp,0x30
    0x29ebe06: pop    rbx
    0x29ebe07: ret
    */
    xp2::unimplemented(0x29ebdd0);
}

// XP2 pending 0x29ebee0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, int)>"> Slot(GameCore::Game::History::CityPopulationChangedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::CityPopulationChangedMomentDispatcher::*)(const GameCore::City::Instance *, int)"> method, xp2::Specialization<"GameCore::Game::History::CityPopulationChangedMomentDispatcher, void, const GameCore::City::Instance *, int">) {
    /* XP2 assembly
    0x29ebee0: push   rbx
    0x29ebee1: sub    rsp,0x30
    0x29ebee5: mov    rbx,rdi
    0x29ebee8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ebeed: mov    QWORD PTR [rsp+0x20],rdx
    0x29ebef2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ebef7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ebefc: mov    QWORD PTR [rsp+0x10],rax
    0x29ebf01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ebf06: movups XMMWORD PTR [rsp],xmm0
    0x29ebf0a: call   1eb5a40 <std::__1::function<void (GameCore::City::Instance const*, int)>::function<GameCore::Message::Slot<GameCore::Game::History::CityPopulationChangedMomentDispatcher, void, GameCore::City::Instance const*, int>(GameCore::Game::History::CityPopulationChangedMomentDispatcher*, void (GameCore::Game::History::CityPopulationChangedMomentDispatcher::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CityPopulationChangedMomentDispatcher, void, GameCore::City::Instance const*, int>(GameCore::Game::History::CityPopulationChangedMomentDispatcher*, void (GameCore::Game::History::CityPopulationChangedMomentDispatcher::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1})@plt>
    0x29ebf0f: mov    rax,rbx
    0x29ebf12: add    rsp,0x30
    0x29ebf16: pop    rbx
    0x29ebf17: ret
    */
    xp2::unimplemented(0x29ebee0);
}

// XP2 pending 0x29ebfd0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>"> Slot(GameCore::Game::History::CityPowerGeneratedFromResource * object, xp2::Type<"void (GameCore::Game::History::CityPowerGeneratedFromResource::*)(const GameCore::City::Instance *, GameCore::ResourceTypes)"> method, xp2::Specialization<"GameCore::Game::History::CityPowerGeneratedFromResource, void, const GameCore::City::Instance *, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x29ebfd0: push   rbx
    0x29ebfd1: sub    rsp,0x30
    0x29ebfd5: mov    rbx,rdi
    0x29ebfd8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ebfdd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ebfe2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ebfe7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ebfec: mov    QWORD PTR [rsp+0x10],rax
    0x29ebff1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ebff6: movups XMMWORD PTR [rsp],xmm0
    0x29ebffa: call   1e6e740 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::CityPowerGeneratedFromResource, void, GameCore::City::Instance const*, GameCore::ResourceTypes>(GameCore::Game::History::CityPowerGeneratedFromResource*, void (GameCore::Game::History::CityPowerGeneratedFromResource::*)(GameCore::City::Instance const*, GameCore::ResourceTypes))::{lambda(GameCore::City::Instance const*, GameCore::ResourceTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CityPowerGeneratedFromResource, void, GameCore::City::Instance const*, GameCore::ResourceTypes>(GameCore::Game::History::CityPowerGeneratedFromResource*, void (GameCore::Game::History::CityPowerGeneratedFromResource::*)(GameCore::City::Instance const*, GameCore::ResourceTypes))::{lambda(GameCore::City::Instance const*, GameCore::ResourceTypes)#1})@plt>
    0x29ebfff: mov    rax,rbx
    0x29ec002: add    rsp,0x30
    0x29ec006: pop    rbx
    0x29ec007: ret
    */
    xp2::unimplemented(0x29ebfd0);
}

// XP2 pending 0x29ec0c0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> Slot(GameCore::Game::History::CityTransferredMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::CityTransferredMomentDispatcher::*)(const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)"> method, xp2::Specialization<"GameCore::Game::History::CityTransferredMomentDispatcher, void, const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes">) {
    /* XP2 assembly
    0x29ec0c0: push   rbx
    0x29ec0c1: sub    rsp,0x30
    0x29ec0c5: mov    rbx,rdi
    0x29ec0c8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec0cd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec0d2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec0d7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec0dc: mov    QWORD PTR [rsp+0x10],rax
    0x29ec0e1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec0e6: movups XMMWORD PTR [rsp],xmm0
    0x29ec0ea: call   1e6ccb0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::CityTransferredMomentDispatcher, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::Game::History::CityTransferredMomentDispatcher*, void (GameCore::Game::History::CityTransferredMomentDispatcher::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CityTransferredMomentDispatcher, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::Game::History::CityTransferredMomentDispatcher*, void (GameCore::Game::History::CityTransferredMomentDispatcher::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1})@plt>
    0x29ec0ef: mov    rax,rbx
    0x29ec0f2: add    rsp,0x30
    0x29ec0f6: pop    rbx
    0x29ec0f7: ret
    */
    xp2::unimplemented(0x29ec0c0);
}

// XP2 pending 0x29ec1b0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> Slot(GameCore::Game::History::CivicCompletedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::CivicCompletedMomentDispatcher::*)(GameCore::Player::Instance *, GameCore::CivicTypes)"> method, xp2::Specialization<"GameCore::Game::History::CivicCompletedMomentDispatcher, void, GameCore::Player::Instance *, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x29ec1b0: push   rbx
    0x29ec1b1: sub    rsp,0x30
    0x29ec1b5: mov    rbx,rdi
    0x29ec1b8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec1bd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec1c2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec1c7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec1cc: mov    QWORD PTR [rsp+0x10],rax
    0x29ec1d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec1d6: movups XMMWORD PTR [rsp],xmm0
    0x29ec1da: call   1e12600 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::CivicCompletedMomentDispatcher, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Game::History::CivicCompletedMomentDispatcher*, void (GameCore::Game::History::CivicCompletedMomentDispatcher::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CivicCompletedMomentDispatcher, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Game::History::CivicCompletedMomentDispatcher*, void (GameCore::Game::History::CivicCompletedMomentDispatcher::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1})@plt>
    0x29ec1df: mov    rax,rbx
    0x29ec1e2: add    rsp,0x30
    0x29ec1e6: pop    rbx
    0x29ec1e7: ret
    */
    xp2::unimplemented(0x29ec1b0);
}

// XP2 pending 0x29ec2a0
xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>"> Slot(GameCore::Game::History::CoastalFloodMitigated * object, xp2::Type<"void (GameCore::Game::History::CoastalFloodMitigated::*)(GameCore::Player::CityID, GameCore::CoastalLowlandTypes)"> method, xp2::Specialization<"GameCore::Game::History::CoastalFloodMitigated, void, GameCore::Player::CityID, GameCore::CoastalLowlandTypes">) {
    /* XP2 assembly
    0x29ec2a0: push   rbx
    0x29ec2a1: sub    rsp,0x30
    0x29ec2a5: mov    rbx,rdi
    0x29ec2a8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec2ad: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec2b2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec2b7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec2bc: mov    QWORD PTR [rsp+0x10],rax
    0x29ec2c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec2c6: movups XMMWORD PTR [rsp],xmm0
    0x29ec2ca: call   1e33010 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::CoastalFloodMitigated, void, GameCore::Player::CityID, GameCore::CoastalLowlandTypes>(GameCore::Game::History::CoastalFloodMitigated*, void (GameCore::Game::History::CoastalFloodMitigated::*)(GameCore::Player::CityID, GameCore::CoastalLowlandTypes))::{lambda(GameCore::Player::CityID, GameCore::CoastalLowlandTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::CoastalFloodMitigated, void, GameCore::Player::CityID, GameCore::CoastalLowlandTypes>(GameCore::Game::History::CoastalFloodMitigated*, void (GameCore::Game::History::CoastalFloodMitigated::*)(GameCore::Player::CityID, GameCore::CoastalLowlandTypes))::{lambda(GameCore::Player::CityID, GameCore::CoastalLowlandTypes)#1})@plt>
    0x29ec2cf: mov    rax,rbx
    0x29ec2d2: add    rsp,0x30
    0x29ec2d6: pop    rbx
    0x29ec2d7: ret
    */
    xp2::unimplemented(0x29ec2a0);
}

// XP2 pending 0x29ec3a0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, bool)>"> Slot(GameCore::Game::History::DiplomaticVPChanged * object, xp2::Type<"void (GameCore::Game::History::DiplomaticVPChanged::*)(GameCore::PlayerTypes, int, bool)"> method, xp2::Specialization<"GameCore::Game::History::DiplomaticVPChanged, void, GameCore::PlayerTypes, int, bool">) {
    /* XP2 assembly
    0x29ec3a0: push   rbx
    0x29ec3a1: sub    rsp,0x30
    0x29ec3a5: mov    rbx,rdi
    0x29ec3a8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec3ad: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec3b2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec3b7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec3bc: mov    QWORD PTR [rsp+0x10],rax
    0x29ec3c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec3c6: movups XMMWORD PTR [rsp],xmm0
    0x29ec3ca: call   1e0e5d0 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::function<GameCore::Message::Slot<GameCore::Game::History::DiplomaticVPChanged, void, GameCore::PlayerTypes, int, bool>(GameCore::Game::History::DiplomaticVPChanged*, void (GameCore::Game::History::DiplomaticVPChanged::*)(GameCore::PlayerTypes, int, bool))::{lambda(GameCore::PlayerTypes, int, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::DiplomaticVPChanged, void, GameCore::PlayerTypes, int, bool>(GameCore::Game::History::DiplomaticVPChanged*, void (GameCore::Game::History::DiplomaticVPChanged::*)(GameCore::PlayerTypes, int, bool))::{lambda(GameCore::PlayerTypes, int, bool)#1})@plt>
    0x29ec3cf: mov    rax,rbx
    0x29ec3d2: add    rsp,0x30
    0x29ec3d6: pop    rbx
    0x29ec3d7: ret
    */
    xp2::unimplemented(0x29ec3a0);
}

// XP2 pending 0x29ec490
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::Game::History::DisloyalCityKeptMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::DisloyalCityKeptMomentDispatcher::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Game::History::DisloyalCityKeptMomentDispatcher, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x29ec490: push   rbx
    0x29ec491: sub    rsp,0x30
    0x29ec495: mov    rbx,rdi
    0x29ec498: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec49d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec4a2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec4a7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec4ac: mov    QWORD PTR [rsp+0x10],rax
    0x29ec4b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec4b6: movups XMMWORD PTR [rsp],xmm0
    0x29ec4ba: call   1e3e500 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::History::DisloyalCityKeptMomentDispatcher, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Game::History::DisloyalCityKeptMomentDispatcher*, void (GameCore::Game::History::DisloyalCityKeptMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::DisloyalCityKeptMomentDispatcher, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Game::History::DisloyalCityKeptMomentDispatcher*, void (GameCore::Game::History::DisloyalCityKeptMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x29ec4bf: mov    rax,rbx
    0x29ec4c2: add    rsp,0x30
    0x29ec4c6: pop    rbx
    0x29ec4c7: ret
    */
    xp2::unimplemented(0x29ec490);
}

// XP2 pending 0x29ec590
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> Slot(GameCore::Game::History::EmergencyEndedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::EmergencyEndedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)"> method, xp2::Specialization<"GameCore::Game::History::EmergencyEndedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int">) {
    /* XP2 assembly
    0x29ec590: push   rbx
    0x29ec591: sub    rsp,0x30
    0x29ec595: mov    rbx,rdi
    0x29ec598: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec59d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec5a2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec5a7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec5ac: mov    QWORD PTR [rsp+0x10],rax
    0x29ec5b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec5b6: movups XMMWORD PTR [rsp],xmm0
    0x29ec5ba: call   1f8faf0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::function<GameCore::Message::Slot<GameCore::Game::History::EmergencyEndedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::Game::History::EmergencyEndedMomentDispatcher*, void (GameCore::Game::History::EmergencyEndedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))::{lambda(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::EmergencyEndedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::Game::History::EmergencyEndedMomentDispatcher*, void (GameCore::Game::History::EmergencyEndedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))::{lambda(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)#1})@plt>
    0x29ec5bf: mov    rax,rbx
    0x29ec5c2: add    rsp,0x30
    0x29ec5c6: pop    rbx
    0x29ec5c7: ret
    */
    xp2::unimplemented(0x29ec590);
}

// XP2 pending 0x29ec680
xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Game::History::GameEraChangedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::GameEraChangedMomentDispatcher::*)(GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Game::History::GameEraChangedMomentDispatcher, void, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x29ec680: push   rbx
    0x29ec681: sub    rsp,0x30
    0x29ec685: mov    rbx,rdi
    0x29ec688: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec68d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec692: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec697: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec69c: mov    QWORD PTR [rsp+0x10],rax
    0x29ec6a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec6a6: movups XMMWORD PTR [rsp],xmm0
    0x29ec6aa: call   1e14b60 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::GameEraChangedMomentDispatcher, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::History::GameEraChangedMomentDispatcher*, void (GameCore::Game::History::GameEraChangedMomentDispatcher::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::GameEraChangedMomentDispatcher, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::History::GameEraChangedMomentDispatcher*, void (GameCore::Game::History::GameEraChangedMomentDispatcher::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x29ec6af: mov    rax,rbx
    0x29ec6b2: add    rsp,0x30
    0x29ec6b6: pop    rbx
    0x29ec6b7: ret
    */
    xp2::unimplemented(0x29ec680);
}

// XP2 pending 0x29ec780
xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>"> Slot(GameCore::Game::History::GovernorPromotedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::GovernorPromotedMomentDispatcher::*)(const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)"> method, xp2::Specialization<"GameCore::Game::History::GovernorPromotedMomentDispatcher, void, const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes">) {
    /* XP2 assembly
    0x29ec780: push   rbx
    0x29ec781: sub    rsp,0x30
    0x29ec785: mov    rbx,rdi
    0x29ec788: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec78d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec792: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec797: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec79c: mov    QWORD PTR [rsp+0x10],rax
    0x29ec7a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec7a6: movups XMMWORD PTR [rsp],xmm0
    0x29ec7aa: call   1f9a050 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::GovernorPromotedMomentDispatcher, void, GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes>(GameCore::Game::History::GovernorPromotedMomentDispatcher*, void (GameCore::Game::History::GovernorPromotedMomentDispatcher::*)(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes))::{lambda(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::GovernorPromotedMomentDispatcher, void, GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes>(GameCore::Game::History::GovernorPromotedMomentDispatcher*, void (GameCore::Game::History::GovernorPromotedMomentDispatcher::*)(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes))::{lambda(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)#1})@plt>
    0x29ec7af: mov    rax,rbx
    0x29ec7b2: add    rsp,0x30
    0x29ec7b6: pop    rbx
    0x29ec7b7: ret
    */
    xp2::unimplemented(0x29ec780);
}

// XP2 pending 0x29ec870
xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *)>"> Slot(GameCore::Game::History::GovernorAppointedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::GovernorAppointedMomentDispatcher::*)(const GameCore::Governor::Instance *)"> method, xp2::Specialization<"GameCore::Game::History::GovernorAppointedMomentDispatcher, void, const GameCore::Governor::Instance *">) {
    /* XP2 assembly
    0x29ec870: push   rbx
    0x29ec871: sub    rsp,0x30
    0x29ec875: mov    rbx,rdi
    0x29ec878: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec87d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec882: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec887: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec88c: mov    QWORD PTR [rsp+0x10],rax
    0x29ec891: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec896: movups XMMWORD PTR [rsp],xmm0
    0x29ec89a: call   1f3dd60 <std::__1::function<void (GameCore::Governor::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::History::GovernorAppointedMomentDispatcher, void, GameCore::Governor::Instance const*>(GameCore::Game::History::GovernorAppointedMomentDispatcher*, void (GameCore::Game::History::GovernorAppointedMomentDispatcher::*)(GameCore::Governor::Instance const*))::{lambda(GameCore::Governor::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::GovernorAppointedMomentDispatcher, void, GameCore::Governor::Instance const*>(GameCore::Game::History::GovernorAppointedMomentDispatcher*, void (GameCore::Game::History::GovernorAppointedMomentDispatcher::*)(GameCore::Governor::Instance const*))::{lambda(GameCore::Governor::Instance const*)#1})@plt>
    0x29ec89f: mov    rax,rbx
    0x29ec8a2: add    rsp,0x30
    0x29ec8a6: pop    rbx
    0x29ec8a7: ret
    */
    xp2::unimplemented(0x29ec870);
}

// XP2 pending 0x29ec990
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> Slot(GameCore::Game::History::InquisitionLaunchedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::InquisitionLaunchedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::Game::History::InquisitionLaunchedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x29ec990: push   rbx
    0x29ec991: sub    rsp,0x30
    0x29ec995: mov    rbx,rdi
    0x29ec998: mov    QWORD PTR [rsp+0x18],rsi
    0x29ec99d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ec9a2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ec9a7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ec9ac: mov    QWORD PTR [rsp+0x10],rax
    0x29ec9b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ec9b6: movups XMMWORD PTR [rsp],xmm0
    0x29ec9ba: call   1e0e890 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::InquisitionLaunchedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::Game::History::InquisitionLaunchedMomentDispatcher*, void (GameCore::Game::History::InquisitionLaunchedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::InquisitionLaunchedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::Game::History::InquisitionLaunchedMomentDispatcher*, void (GameCore::Game::History::InquisitionLaunchedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes)#1})@plt>
    0x29ec9bf: mov    rax,rbx
    0x29ec9c2: add    rsp,0x30
    0x29ec9c6: pop    rbx
    0x29ec9c7: ret
    */
    xp2::unimplemented(0x29ec990);
}

// XP2 pending 0x29eca80
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>"> Slot(GameCore::Game::History::NationalParkCreatedDispatcher * object, xp2::Type<"void (GameCore::Game::History::NationalParkCreatedDispatcher::*)(GameCore::PlayerTypes, GameCore::PlotCoord)"> method, xp2::Specialization<"GameCore::Game::History::NationalParkCreatedDispatcher, void, GameCore::PlayerTypes, GameCore::PlotCoord">) {
    /* XP2 assembly
    0x29eca80: push   rbx
    0x29eca81: sub    rsp,0x30
    0x29eca85: mov    rbx,rdi
    0x29eca88: mov    QWORD PTR [rsp+0x18],rsi
    0x29eca8d: mov    QWORD PTR [rsp+0x20],rdx
    0x29eca92: mov    QWORD PTR [rsp+0x28],rcx
    0x29eca97: mov    rax,QWORD PTR [rsp+0x28]
    0x29eca9c: mov    QWORD PTR [rsp+0x10],rax
    0x29ecaa1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ecaa6: movups XMMWORD PTR [rsp],xmm0
    0x29ecaaa: call   1ed8740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::function<GameCore::Message::Slot<GameCore::Game::History::NationalParkCreatedDispatcher, void, GameCore::PlayerTypes, GameCore::PlotCoord>(GameCore::Game::History::NationalParkCreatedDispatcher*, void (GameCore::Game::History::NationalParkCreatedDispatcher::*)(GameCore::PlayerTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::PlotCoord)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::NationalParkCreatedDispatcher, void, GameCore::PlayerTypes, GameCore::PlotCoord>(GameCore::Game::History::NationalParkCreatedDispatcher*, void (GameCore::Game::History::NationalParkCreatedDispatcher::*)(GameCore::PlayerTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::PlotCoord)#1})@plt>
    0x29ecaaf: mov    rax,rbx
    0x29ecab2: add    rsp,0x30
    0x29ecab6: pop    rbx
    0x29ecab7: ret
    */
    xp2::unimplemented(0x29eca80);
}

// XP2 pending 0x29ecba0
xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes)>"> Slot(GameCore::Game::History::RandomEventSeaLevelDispatcher * object, xp2::Type<"void (GameCore::Game::History::RandomEventSeaLevelDispatcher::*)(GameCore::RandomEventTypes)"> method, xp2::Specialization<"GameCore::Game::History::RandomEventSeaLevelDispatcher, void, GameCore::RandomEventTypes">) {
    /* XP2 assembly
    0x29ecba0: push   rbx
    0x29ecba1: sub    rsp,0x30
    0x29ecba5: mov    rbx,rdi
    0x29ecba8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ecbad: mov    QWORD PTR [rsp+0x20],rdx
    0x29ecbb2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ecbb7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ecbbc: mov    QWORD PTR [rsp+0x10],rax
    0x29ecbc1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ecbc6: movups XMMWORD PTR [rsp],xmm0
    0x29ecbca: call   1ebcb10 <std::__1::function<void (GameCore::RandomEventTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::RandomEventSeaLevelDispatcher, void, GameCore::RandomEventTypes>(GameCore::Game::History::RandomEventSeaLevelDispatcher*, void (GameCore::Game::History::RandomEventSeaLevelDispatcher::*)(GameCore::RandomEventTypes))::{lambda(GameCore::RandomEventTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::RandomEventSeaLevelDispatcher, void, GameCore::RandomEventTypes>(GameCore::Game::History::RandomEventSeaLevelDispatcher*, void (GameCore::Game::History::RandomEventSeaLevelDispatcher::*)(GameCore::RandomEventTypes))::{lambda(GameCore::RandomEventTypes)#1})@plt>
    0x29ecbcf: mov    rax,rbx
    0x29ecbd2: add    rsp,0x30
    0x29ecbd6: pop    rbx
    0x29ecbd7: ret
    */
    xp2::unimplemented(0x29ecba0);
}

// XP2 pending 0x29ecbf0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> Slot(GameCore::Game::History::ReligionFoundedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::ReligionFoundedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::Game::History::ReligionFoundedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x29ecbf0: push   rbx
    0x29ecbf1: sub    rsp,0x30
    0x29ecbf5: mov    rbx,rdi
    0x29ecbf8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ecbfd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ecc02: mov    QWORD PTR [rsp+0x28],rcx
    0x29ecc07: mov    rax,QWORD PTR [rsp+0x28]
    0x29ecc0c: mov    QWORD PTR [rsp+0x10],rax
    0x29ecc11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ecc16: movups XMMWORD PTR [rsp],xmm0
    0x29ecc1a: call   1e67cb0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::ReligionFoundedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::Game::History::ReligionFoundedMomentDispatcher*, void (GameCore::Game::History::ReligionFoundedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::ReligionFoundedMomentDispatcher, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::Game::History::ReligionFoundedMomentDispatcher*, void (GameCore::Game::History::ReligionFoundedMomentDispatcher::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes)#1})@plt>
    0x29ecc1f: mov    rax,rbx
    0x29ecc22: add    rsp,0x30
    0x29ecc26: pop    rbx
    0x29ecc27: ret
    */
    xp2::unimplemented(0x29ecbf0);
}

// XP2 pending 0x29eccf0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>"> Slot(GameCore::Game::History::RiverFloodMitigated * object, xp2::Type<"void (GameCore::Game::History::RiverFloodMitigated::*)(GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)"> method, xp2::Specialization<"GameCore::Game::History::RiverFloodMitigated, void, GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes">) {
    /* XP2 assembly
    0x29eccf0: push   rbx
    0x29eccf1: sub    rsp,0x30
    0x29eccf5: mov    rbx,rdi
    0x29eccf8: mov    QWORD PTR [rsp+0x18],rsi
    0x29eccfd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ecd02: mov    QWORD PTR [rsp+0x28],rcx
    0x29ecd07: mov    rax,QWORD PTR [rsp+0x28]
    0x29ecd0c: mov    QWORD PTR [rsp+0x10],rax
    0x29ecd11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ecd16: movups XMMWORD PTR [rsp],xmm0
    0x29ecd1a: call   1f5dbd0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::RiverFloodMitigated, void, GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes>(GameCore::Game::History::RiverFloodMitigated*, void (GameCore::Game::History::RiverFloodMitigated::*)(GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes))::{lambda(GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::RiverFloodMitigated, void, GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes>(GameCore::Game::History::RiverFloodMitigated*, void (GameCore::Game::History::RiverFloodMitigated::*)(GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes))::{lambda(GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)#1})@plt>
    0x29ecd1f: mov    rax,rbx
    0x29ecd22: add    rsp,0x30
    0x29ecd26: pop    rbx
    0x29ecd27: ret
    */
    xp2::unimplemented(0x29eccf0);
}

// XP2 pending 0x29ecdf0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Game::History::TechCompletedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::TechCompletedMomentDispatcher::*)(GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Game::History::TechCompletedMomentDispatcher, void, GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x29ecdf0: push   rbx
    0x29ecdf1: sub    rsp,0x30
    0x29ecdf5: mov    rbx,rdi
    0x29ecdf8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ecdfd: mov    QWORD PTR [rsp+0x20],rdx
    0x29ece02: mov    QWORD PTR [rsp+0x28],rcx
    0x29ece07: mov    rax,QWORD PTR [rsp+0x28]
    0x29ece0c: mov    QWORD PTR [rsp+0x10],rax
    0x29ece11: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ece16: movups XMMWORD PTR [rsp],xmm0
    0x29ece1a: call   1f127a0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::TechCompletedMomentDispatcher, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::History::TechCompletedMomentDispatcher*, void (GameCore::Game::History::TechCompletedMomentDispatcher::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::TechCompletedMomentDispatcher, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::History::TechCompletedMomentDispatcher*, void (GameCore::Game::History::TechCompletedMomentDispatcher::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1})@plt>
    0x29ece1f: mov    rax,rbx
    0x29ece22: add    rsp,0x30
    0x29ece26: pop    rbx
    0x29ece27: ret
    */
    xp2::unimplemented(0x29ecdf0);
}

// XP2 pending 0x29ecee0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>"> Slot(GameCore::Game::History::TradingPostChangedDispatcher * object, xp2::Type<"void (GameCore::Game::History::TradingPostChangedDispatcher::*)(const GameCore::City::Instance &, GameCore::PlayerTypes, bool)"> method, xp2::Specialization<"GameCore::Game::History::TradingPostChangedDispatcher, void, const GameCore::City::Instance &, GameCore::PlayerTypes, bool">) {
    /* XP2 assembly
    0x29ecee0: push   rbx
    0x29ecee1: sub    rsp,0x30
    0x29ecee5: mov    rbx,rdi
    0x29ecee8: mov    QWORD PTR [rsp+0x18],rsi
    0x29eceed: mov    QWORD PTR [rsp+0x20],rdx
    0x29ecef2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ecef7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ecefc: mov    QWORD PTR [rsp+0x10],rax
    0x29ecf01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ecf06: movups XMMWORD PTR [rsp],xmm0
    0x29ecf0a: call   1e28340 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::function<GameCore::Message::Slot<GameCore::Game::History::TradingPostChangedDispatcher, void, GameCore::City::Instance const&, GameCore::PlayerTypes, bool>(GameCore::Game::History::TradingPostChangedDispatcher*, void (GameCore::Game::History::TradingPostChangedDispatcher::*)(GameCore::City::Instance const&, GameCore::PlayerTypes, bool))::{lambda(GameCore::City::Instance const&, GameCore::PlayerTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::TradingPostChangedDispatcher, void, GameCore::City::Instance const&, GameCore::PlayerTypes, bool>(GameCore::Game::History::TradingPostChangedDispatcher*, void (GameCore::Game::History::TradingPostChangedDispatcher::*)(GameCore::City::Instance const&, GameCore::PlayerTypes, bool))::{lambda(GameCore::City::Instance const&, GameCore::PlayerTypes, bool)#1})@plt>
    0x29ecf0f: mov    rax,rbx
    0x29ecf12: add    rsp,0x30
    0x29ecf16: pop    rbx
    0x29ecf17: ret
    */
    xp2::unimplemented(0x29ecee0);
}

// XP2 pending 0x29ecfe0
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *)>"> Slot(GameCore::Game::History::UnitArmyFormedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::UnitArmyFormedMomentDispatcher::*)(const GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Game::History::UnitArmyFormedMomentDispatcher, void, const GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x29ecfe0: push   rbx
    0x29ecfe1: sub    rsp,0x30
    0x29ecfe5: mov    rbx,rdi
    0x29ecfe8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ecfed: mov    QWORD PTR [rsp+0x20],rdx
    0x29ecff2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ecff7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ecffc: mov    QWORD PTR [rsp+0x10],rax
    0x29ed001: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ed006: movups XMMWORD PTR [rsp],xmm0
    0x29ed00a: call   1ef0e30 <std::__1::function<void (GameCore::Unit::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::History::UnitArmyFormedMomentDispatcher, void, GameCore::Unit::Instance const*>(GameCore::Game::History::UnitArmyFormedMomentDispatcher*, void (GameCore::Game::History::UnitArmyFormedMomentDispatcher::*)(GameCore::Unit::Instance const*))::{lambda(GameCore::Unit::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::UnitArmyFormedMomentDispatcher, void, GameCore::Unit::Instance const*>(GameCore::Game::History::UnitArmyFormedMomentDispatcher*, void (GameCore::Game::History::UnitArmyFormedMomentDispatcher::*)(GameCore::Unit::Instance const*))::{lambda(GameCore::Unit::Instance const*)#1})@plt>
    0x29ed00f: mov    rax,rbx
    0x29ed012: add    rsp,0x30
    0x29ed016: pop    rbx
    0x29ed017: ret
    */
    xp2::unimplemented(0x29ecfe0);
}

// XP2 pending 0x29ed030
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *)>"> Slot(GameCore::Game::History::UnitCorpsFormedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::UnitCorpsFormedMomentDispatcher::*)(const GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Game::History::UnitCorpsFormedMomentDispatcher, void, const GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x29ed030: push   rbx
    0x29ed031: sub    rsp,0x30
    0x29ed035: mov    rbx,rdi
    0x29ed038: mov    QWORD PTR [rsp+0x18],rsi
    0x29ed03d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ed042: mov    QWORD PTR [rsp+0x28],rcx
    0x29ed047: mov    rax,QWORD PTR [rsp+0x28]
    0x29ed04c: mov    QWORD PTR [rsp+0x10],rax
    0x29ed051: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ed056: movups XMMWORD PTR [rsp],xmm0
    0x29ed05a: call   1f34d00 <std::__1::function<void (GameCore::Unit::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::History::UnitCorpsFormedMomentDispatcher, void, GameCore::Unit::Instance const*>(GameCore::Game::History::UnitCorpsFormedMomentDispatcher*, void (GameCore::Game::History::UnitCorpsFormedMomentDispatcher::*)(GameCore::Unit::Instance const*))::{lambda(GameCore::Unit::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::UnitCorpsFormedMomentDispatcher, void, GameCore::Unit::Instance const*>(GameCore::Game::History::UnitCorpsFormedMomentDispatcher*, void (GameCore::Game::History::UnitCorpsFormedMomentDispatcher::*)(GameCore::Unit::Instance const*))::{lambda(GameCore::Unit::Instance const*)#1})@plt>
    0x29ed05f: mov    rax,rbx
    0x29ed062: add    rsp,0x30
    0x29ed066: pop    rbx
    0x29ed067: ret
    */
    xp2::unimplemented(0x29ed030);
}

// XP2 pending 0x29ed150
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> Slot(GameCore::Game::History::UnitCreatedMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::UnitCreatedMomentDispatcher::*)(const GameCore::Unit::Instance *, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Game::History::UnitCreatedMomentDispatcher, void, const GameCore::Unit::Instance *, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x29ed150: push   rbx
    0x29ed151: sub    rsp,0x30
    0x29ed155: mov    rbx,rdi
    0x29ed158: mov    QWORD PTR [rsp+0x18],rsi
    0x29ed15d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ed162: mov    QWORD PTR [rsp+0x28],rcx
    0x29ed167: mov    rax,QWORD PTR [rsp+0x28]
    0x29ed16c: mov    QWORD PTR [rsp+0x10],rax
    0x29ed171: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ed176: movups XMMWORD PTR [rsp],xmm0
    0x29ed17a: call   1f25930 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::History::UnitCreatedMomentDispatcher, void, GameCore::Unit::Instance const*, GameCore::City::Instance const*>(GameCore::Game::History::UnitCreatedMomentDispatcher*, void (GameCore::Game::History::UnitCreatedMomentDispatcher::*)(GameCore::Unit::Instance const*, GameCore::City::Instance const*))::{lambda(GameCore::Unit::Instance const*, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::UnitCreatedMomentDispatcher, void, GameCore::Unit::Instance const*, GameCore::City::Instance const*>(GameCore::Game::History::UnitCreatedMomentDispatcher*, void (GameCore::Game::History::UnitCreatedMomentDispatcher::*)(GameCore::Unit::Instance const*, GameCore::City::Instance const*))::{lambda(GameCore::Unit::Instance const*, GameCore::City::Instance const*)#1})@plt>
    0x29ed17f: mov    rax,rbx
    0x29ed182: add    rsp,0x30
    0x29ed186: pop    rbx
    0x29ed187: ret
    */
    xp2::unimplemented(0x29ed150);
}

// XP2 pending 0x29ed290
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>"> Slot(GameCore::Game::History::UnitTourismBombMomentDispatcher * object, xp2::Type<"void (GameCore::Game::History::UnitTourismBombMomentDispatcher::*)(const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)"> method, xp2::Specialization<"GameCore::Game::History::UnitTourismBombMomentDispatcher, void, const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes">) {
    /* XP2 assembly
    0x29ed290: push   rbx
    0x29ed291: sub    rsp,0x30
    0x29ed295: mov    rbx,rdi
    0x29ed298: mov    QWORD PTR [rsp+0x18],rsi
    0x29ed29d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ed2a2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ed2a7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ed2ac: mov    QWORD PTR [rsp+0x10],rax
    0x29ed2b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ed2b6: movups XMMWORD PTR [rsp],xmm0
    0x29ed2ba: call   1ec4d20 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::UnitTourismBombMomentDispatcher, void, GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes>(GameCore::Game::History::UnitTourismBombMomentDispatcher*, void (GameCore::Game::History::UnitTourismBombMomentDispatcher::*)(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::UnitTourismBombMomentDispatcher, void, GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes>(GameCore::Game::History::UnitTourismBombMomentDispatcher*, void (GameCore::Game::History::UnitTourismBombMomentDispatcher::*)(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)#1})@plt>
    0x29ed2bf: mov    rax,rbx
    0x29ed2c2: add    rsp,0x30
    0x29ed2c6: pop    rbx
    0x29ed2c7: ret
    */
    xp2::unimplemented(0x29ed290);
}

// XP2 pending 0x29ed3a0
xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>"> Slot(GameCore::Game::History::WorldCongressResolutionBidSuccessful * object, xp2::Type<"void (GameCore::Game::History::WorldCongressResolutionBidSuccessful::*)(GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Game::History::WorldCongressResolutionBidSuccessful, void, GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x29ed3a0: push   rbx
    0x29ed3a1: sub    rsp,0x30
    0x29ed3a5: mov    rbx,rdi
    0x29ed3a8: mov    QWORD PTR [rsp+0x18],rsi
    0x29ed3ad: mov    QWORD PTR [rsp+0x20],rdx
    0x29ed3b2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ed3b7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ed3bc: mov    QWORD PTR [rsp+0x10],rax
    0x29ed3c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ed3c6: movups XMMWORD PTR [rsp],xmm0
    0x29ed3ca: call   1f24de0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Game::History::WorldCongressResolutionBidSuccessful, void, GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes>(GameCore::Game::History::WorldCongressResolutionBidSuccessful*, void (GameCore::Game::History::WorldCongressResolutionBidSuccessful::*)(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes))::{lambda(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::WorldCongressResolutionBidSuccessful, void, GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes>(GameCore::Game::History::WorldCongressResolutionBidSuccessful*, void (GameCore::Game::History::WorldCongressResolutionBidSuccessful::*)(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes))::{lambda(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)#1})@plt>
    0x29ed3cf: mov    rax,rbx
    0x29ed3d2: add    rsp,0x30
    0x29ed3d6: pop    rbx
    0x29ed3d7: ret
    */
    xp2::unimplemented(0x29ed3a0);
}

// XP2 pending 0x29ed490
xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>"> Slot(GameCore::Game::History::WorldCongressResolutionVoteSuccessful * object, xp2::Type<"void (GameCore::Game::History::WorldCongressResolutionVoteSuccessful::*)(GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)"> method, xp2::Specialization<"GameCore::Game::History::WorldCongressResolutionVoteSuccessful, void, GameCore::Congress::Manager &, const GameCore::Congress::Resolution &">) {
    /* XP2 assembly
    0x29ed490: push   rbx
    0x29ed491: sub    rsp,0x30
    0x29ed495: mov    rbx,rdi
    0x29ed498: mov    QWORD PTR [rsp+0x18],rsi
    0x29ed49d: mov    QWORD PTR [rsp+0x20],rdx
    0x29ed4a2: mov    QWORD PTR [rsp+0x28],rcx
    0x29ed4a7: mov    rax,QWORD PTR [rsp+0x28]
    0x29ed4ac: mov    QWORD PTR [rsp+0x10],rax
    0x29ed4b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x29ed4b6: movups XMMWORD PTR [rsp],xmm0
    0x29ed4ba: call   1f64b60 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::function<GameCore::Message::Slot<GameCore::Game::History::WorldCongressResolutionVoteSuccessful, void, GameCore::Congress::Manager&, GameCore::Congress::Resolution const&>(GameCore::Game::History::WorldCongressResolutionVoteSuccessful*, void (GameCore::Game::History::WorldCongressResolutionVoteSuccessful::*)(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&))::{lambda(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)#1}, void>(GameCore::Message::Slot<GameCore::Game::History::WorldCongressResolutionVoteSuccessful, void, GameCore::Congress::Manager&, GameCore::Congress::Resolution const&>(GameCore::Game::History::WorldCongressResolutionVoteSuccessful*, void (GameCore::Game::History::WorldCongressResolutionVoteSuccessful::*)(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&))::{lambda(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)#1})@plt>
    0x29ed4bf: mov    rax,rbx
    0x29ed4c2: add    rsp,0x30
    0x29ed4c6: pop    rbx
    0x29ed4c7: ret
    */
    xp2::unimplemented(0x29ed490);
}

// XP2 pending 0x2a1c4e0
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> Slot(GameCore::Game::Stats * object, xp2::Type<"void (GameCore::Game::Stats::*)(GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)"> method, xp2::Specialization<"GameCore::Game::Stats, void, GameCore::City::Instance *, GameCore::BuildingTypes, int, bool">) {
    /* XP2 assembly
    0x2a1c4e0: push   rbx
    0x2a1c4e1: sub    rsp,0x30
    0x2a1c4e5: mov    rbx,rdi
    0x2a1c4e8: mov    QWORD PTR [rsp+0x18],rsi
    0x2a1c4ed: mov    QWORD PTR [rsp+0x20],rdx
    0x2a1c4f2: mov    QWORD PTR [rsp+0x28],rcx
    0x2a1c4f7: mov    rax,QWORD PTR [rsp+0x28]
    0x2a1c4fc: mov    QWORD PTR [rsp+0x10],rax
    0x2a1c501: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2a1c506: movups XMMWORD PTR [rsp],xmm0
    0x2a1c50a: call   1e23630 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::Message::Slot<GameCore::Game::Stats, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Game::Stats*, void (GameCore::Game::Stats::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::Stats, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Game::Stats*, void (GameCore::Game::Stats::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1})@plt>
    0x2a1c50f: mov    rax,rbx
    0x2a1c512: add    rsp,0x30
    0x2a1c516: pop    rbx
    0x2a1c517: ret
    */
    xp2::unimplemented(0x2a1c4e0);
}

// XP2 pending 0x2a5c600
xp2::Type<"std::__1::function<void (bool)>"> Slot(GameCore::Player::Cities * object, xp2::Type<"void (GameCore::Player::Cities::*)(bool)"> method, xp2::Specialization<"GameCore::Player::Cities, void, bool">) {
    /* XP2 assembly
    0x2a5c600: push   rbx
    0x2a5c601: sub    rsp,0x30
    0x2a5c605: mov    rbx,rdi
    0x2a5c608: mov    QWORD PTR [rsp+0x18],rsi
    0x2a5c60d: mov    QWORD PTR [rsp+0x20],rdx
    0x2a5c612: mov    QWORD PTR [rsp+0x28],rcx
    0x2a5c617: mov    rax,QWORD PTR [rsp+0x28]
    0x2a5c61c: mov    QWORD PTR [rsp+0x10],rax
    0x2a5c621: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2a5c626: movups XMMWORD PTR [rsp],xmm0
    0x2a5c62a: call   1e7c030 <std::__1::function<void (bool)>::function<GameCore::Message::Slot<GameCore::Player::Cities, void, bool>(GameCore::Player::Cities*, void (GameCore::Player::Cities::*)(bool))::{lambda(bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Cities, void, bool>(GameCore::Player::Cities*, void (GameCore::Player::Cities::*)(bool))::{lambda(bool)#1})@plt>
    0x2a5c62f: mov    rax,rbx
    0x2a5c632: add    rsp,0x30
    0x2a5c636: pop    rbx
    0x2a5c637: ret
    */
    xp2::unimplemented(0x2a5c600);
}

// XP2 pending 0x2ab63d0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance *, GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, GameCore::Player::Instance *, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2ab63d0: push   rbx
    0x2ab63d1: sub    rsp,0x30
    0x2ab63d5: mov    rbx,rdi
    0x2ab63d8: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab63dd: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab63e2: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab63e7: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab63ec: mov    QWORD PTR [rsp+0x10],rax
    0x2ab63f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab63f6: movups XMMWORD PTR [rsp],xmm0
    0x2ab63fa: call   1f80ae0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1})@plt>
    0x2ab63ff: mov    rax,rbx
    0x2ab6402: add    rsp,0x30
    0x2ab6406: pop    rbx
    0x2ab6407: ret
    */
    xp2::unimplemented(0x2ab63d0);
}

// XP2 pending 0x2ab6410
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2ab6410: push   rbx
    0x2ab6411: sub    rsp,0x30
    0x2ab6415: mov    rbx,rdi
    0x2ab6418: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab641d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6422: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6427: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab642c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6431: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6436: movups XMMWORD PTR [rsp],xmm0
    0x2ab643a: call   1ec9010 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1})@plt>
    0x2ab643f: mov    rax,rbx
    0x2ab6442: add    rsp,0x30
    0x2ab6446: pop    rbx
    0x2ab6447: ret
    */
    xp2::unimplemented(0x2ab6410);
}

// XP2 pending 0x2ab6450
xp2::Type<"std::__1::function<void (const GameCore::Player::CityID &, const GameCore::Player::CityID &)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::Player::CityID &, const GameCore::Player::CityID &)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::Player::CityID &, const GameCore::Player::CityID &">) {
    /* XP2 assembly
    0x2ab6450: push   rbx
    0x2ab6451: sub    rsp,0x30
    0x2ab6455: mov    rbx,rdi
    0x2ab6458: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab645d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6462: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6467: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab646c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6471: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6476: movups XMMWORD PTR [rsp],xmm0
    0x2ab647a: call   1e3dc30 <std::__1::function<void (GameCore::Player::CityID const&, GameCore::Player::CityID const&)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::CityID const&, GameCore::Player::CityID const&>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::CityID const&, GameCore::Player::CityID const&))::{lambda(GameCore::Player::CityID const&, GameCore::Player::CityID const&)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::CityID const&, GameCore::Player::CityID const&>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::CityID const&, GameCore::Player::CityID const&))::{lambda(GameCore::Player::CityID const&, GameCore::Player::CityID const&)#1})@plt>
    0x2ab647f: mov    rax,rbx
    0x2ab6482: add    rsp,0x30
    0x2ab6486: pop    rbx
    0x2ab6487: ret
    */
    xp2::unimplemented(0x2ab6450);
}

// XP2 pending 0x2ab6500
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool">) {
    /* XP2 assembly
    0x2ab6500: push   rbx
    0x2ab6501: sub    rsp,0x30
    0x2ab6505: mov    rbx,rdi
    0x2ab6508: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab650d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6512: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6517: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab651c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6521: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6526: movups XMMWORD PTR [rsp],xmm0
    0x2ab652a: call   1f12e30 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Player::CityID, GameCore::Player::CityID, bool)#1})@plt>
    0x2ab652f: mov    rax,rbx
    0x2ab6532: add    rsp,0x30
    0x2ab6536: pop    rbx
    0x2ab6537: ret
    */
    xp2::unimplemented(0x2ab6500);
}

// XP2 pending 0x2ab65b0
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2ab65b0: push   rbx
    0x2ab65b1: sub    rsp,0x30
    0x2ab65b5: mov    rbx,rdi
    0x2ab65b8: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab65bd: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab65c2: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab65c7: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab65cc: mov    QWORD PTR [rsp+0x10],rax
    0x2ab65d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab65d6: movups XMMWORD PTR [rsp],xmm0
    0x2ab65da: call   1e6de40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::TechTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance const*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::TechTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance const*, GameCore::TechTypes)#1})@plt>
    0x2ab65df: mov    rax,rbx
    0x2ab65e2: add    rsp,0x30
    0x2ab65e6: pop    rbx
    0x2ab65e7: ret
    */
    xp2::unimplemented(0x2ab65b0);
}

// XP2 pending 0x2ab65f0
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::CivicTypes)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::Player::Instance *, GameCore::CivicTypes)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::Player::Instance *, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2ab65f0: push   rbx
    0x2ab65f1: sub    rsp,0x30
    0x2ab65f5: mov    rbx,rdi
    0x2ab65f8: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab65fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6602: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6607: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab660c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6611: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6616: movups XMMWORD PTR [rsp],xmm0
    0x2ab661a: call   1f648e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::CivicTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance const*, GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::CivicTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance const*, GameCore::CivicTypes)#1})@plt>
    0x2ab661f: mov    rax,rbx
    0x2ab6622: add    rsp,0x30
    0x2ab6626: pop    rbx
    0x2ab6627: ret
    */
    xp2::unimplemented(0x2ab65f0);
}

// XP2 pending 0x2ab6630
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2ab6630: push   rbx
    0x2ab6631: sub    rsp,0x30
    0x2ab6635: mov    rbx,rdi
    0x2ab6638: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab663d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6642: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6647: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab664c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6651: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6656: movups XMMWORD PTR [rsp],xmm0
    0x2ab665a: call   1f39cf0 <std::__1::function<void (GameCore::Player::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1})@plt>
    0x2ab665f: mov    rax,rbx
    0x2ab6662: add    rsp,0x30
    0x2ab6666: pop    rbx
    0x2ab6667: ret
    */
    xp2::unimplemented(0x2ab6630);
}

// XP2 pending 0x2ab6670
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, bool)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::City::Instance *, bool)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::City::Instance *, bool">) {
    /* XP2 assembly
    0x2ab6670: push   rbx
    0x2ab6671: sub    rsp,0x30
    0x2ab6675: mov    rbx,rdi
    0x2ab6678: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab667d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6682: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6687: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab668c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6691: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6696: movups XMMWORD PTR [rsp],xmm0
    0x2ab669a: call   1fa5660 <std::__1::function<void (GameCore::City::Instance const*, bool)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::City::Instance const*, bool>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::City::Instance const*, bool))::{lambda(GameCore::City::Instance const*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::City::Instance const*, bool>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::City::Instance const*, bool))::{lambda(GameCore::City::Instance const*, bool)#1})@plt>
    0x2ab669f: mov    rax,rbx
    0x2ab66a2: add    rsp,0x30
    0x2ab66a6: pop    rbx
    0x2ab66a7: ret
    */
    xp2::unimplemented(0x2ab6670);
}

// XP2 pending 0x2ab66b0
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes">) {
    /* XP2 assembly
    0x2ab66b0: push   rbx
    0x2ab66b1: sub    rsp,0x30
    0x2ab66b5: mov    rbx,rdi
    0x2ab66b8: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab66bd: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab66c2: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab66c7: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab66cc: mov    QWORD PTR [rsp+0x10],rax
    0x2ab66d1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab66d6: movups XMMWORD PTR [rsp],xmm0
    0x2ab66da: call   1ec04f0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes))::{lambda(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)#1})@plt>
    0x2ab66df: mov    rax,rbx
    0x2ab66e2: add    rsp,0x30
    0x2ab66e6: pop    rbx
    0x2ab66e7: ret
    */
    xp2::unimplemented(0x2ab66b0);
}

// XP2 pending 0x2ab66f0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2ab66f0: push   rbx
    0x2ab66f1: sub    rsp,0x30
    0x2ab66f5: mov    rbx,rdi
    0x2ab66f8: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab66fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6702: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6707: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab670c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6711: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6716: movups XMMWORD PTR [rsp],xmm0
    0x2ab671a: call   1ecab10 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x2ab671f: mov    rax,rbx
    0x2ab6722: add    rsp,0x30
    0x2ab6726: pop    rbx
    0x2ab6727: ret
    */
    xp2::unimplemented(0x2ab66f0);
}

// XP2 pending 0x2ab6730
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, GameCore::PlayerTypes, GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2ab6730: push   rbx
    0x2ab6731: sub    rsp,0x30
    0x2ab6735: mov    rbx,rdi
    0x2ab6738: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab673d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6742: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6747: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab674c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6751: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6756: movups XMMWORD PTR [rsp],xmm0
    0x2ab675a: call   1e86120 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::PlayerTypes, GameCore::City::Instance*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::City::Instance*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::PlayerTypes, GameCore::City::Instance*>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::City::Instance*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance*)#1})@plt>
    0x2ab675f: mov    rax,rbx
    0x2ab6762: add    rsp,0x30
    0x2ab6766: pop    rbx
    0x2ab6767: ret
    */
    xp2::unimplemented(0x2ab6730);
}

// XP2 pending 0x2ab6770
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes)>"> Slot(GameCore::Player::Diplomacy * object, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Player::Diplomacy, void, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2ab6770: push   rbx
    0x2ab6771: sub    rsp,0x30
    0x2ab6775: mov    rbx,rdi
    0x2ab6778: mov    QWORD PTR [rsp+0x18],rsi
    0x2ab677d: mov    QWORD PTR [rsp+0x20],rdx
    0x2ab6782: mov    QWORD PTR [rsp+0x28],rcx
    0x2ab6787: mov    rax,QWORD PTR [rsp+0x28]
    0x2ab678c: mov    QWORD PTR [rsp+0x10],rax
    0x2ab6791: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2ab6796: movups XMMWORD PTR [rsp],xmm0
    0x2ab679a: call   1e48c10 <std::__1::function<void (GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::PlayerTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Diplomacy, void, GameCore::PlayerTypes>(GameCore::Player::Diplomacy*, void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1})@plt>
    0x2ab679f: mov    rax,rbx
    0x2ab67a2: add    rsp,0x30
    0x2ab67a6: pop    rbx
    0x2ab67a7: ret
    */
    xp2::unimplemented(0x2ab6770);
}

// XP2 pending 0x2af4700
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::Player::Espionage * object, xp2::Type<"void (GameCore::Player::Espionage::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Player::Espionage, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2af4700: push   rbx
    0x2af4701: sub    rsp,0x30
    0x2af4705: mov    rbx,rdi
    0x2af4708: mov    QWORD PTR [rsp+0x18],rsi
    0x2af470d: mov    QWORD PTR [rsp+0x20],rdx
    0x2af4712: mov    QWORD PTR [rsp+0x28],rcx
    0x2af4717: mov    rax,QWORD PTR [rsp+0x28]
    0x2af471c: mov    QWORD PTR [rsp+0x10],rax
    0x2af4721: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2af4726: movups XMMWORD PTR [rsp],xmm0
    0x2af472a: call   1e149e0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::Espionage, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::Espionage*, void (GameCore::Player::Espionage::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Espionage, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::Espionage*, void (GameCore::Player::Espionage::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x2af472f: mov    rax,rbx
    0x2af4732: add    rsp,0x30
    0x2af4736: pop    rbx
    0x2af4737: ret
    */
    xp2::unimplemented(0x2af4700);
}

// XP2 pending 0x2af4740
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> Slot(GameCore::Player::Espionage * object, xp2::Type<"void (GameCore::Player::Espionage::*)(GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::Espionage, void, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2af4740: push   rbx
    0x2af4741: sub    rsp,0x30
    0x2af4745: mov    rbx,rdi
    0x2af4748: mov    QWORD PTR [rsp+0x18],rsi
    0x2af474d: mov    QWORD PTR [rsp+0x20],rdx
    0x2af4752: mov    QWORD PTR [rsp+0x28],rcx
    0x2af4757: mov    rax,QWORD PTR [rsp+0x28]
    0x2af475c: mov    QWORD PTR [rsp+0x10],rax
    0x2af4761: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2af4766: movups XMMWORD PTR [rsp],xmm0
    0x2af476a: call   1e23690 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::Espionage, void, GameCore::Player::Instance*>(GameCore::Player::Espionage*, void (GameCore::Player::Espionage::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Espionage, void, GameCore::Player::Instance*>(GameCore::Player::Espionage*, void (GameCore::Player::Espionage::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1})@plt>
    0x2af476f: mov    rax,rbx
    0x2af4772: add    rsp,0x30
    0x2af4776: pop    rbx
    0x2af4777: ret
    */
    xp2::unimplemented(0x2af4740);
}

// XP2 pending 0x2af4780
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)>"> Slot(GameCore::Player::Espionage * object, xp2::Type<"void (GameCore::Player::Espionage::*)(GameCore::PlayerTypes, GameCore::City::Instance *, bool)"> method, xp2::Specialization<"GameCore::Player::Espionage, void, GameCore::PlayerTypes, GameCore::City::Instance *, bool">) {
    /* XP2 assembly
    0x2af4780: push   rbx
    0x2af4781: sub    rsp,0x30
    0x2af4785: mov    rbx,rdi
    0x2af4788: mov    QWORD PTR [rsp+0x18],rsi
    0x2af478d: mov    QWORD PTR [rsp+0x20],rdx
    0x2af4792: mov    QWORD PTR [rsp+0x28],rcx
    0x2af4797: mov    rax,QWORD PTR [rsp+0x28]
    0x2af479c: mov    QWORD PTR [rsp+0x10],rax
    0x2af47a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2af47a6: movups XMMWORD PTR [rsp],xmm0
    0x2af47aa: call   1eab290 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::Message::Slot<GameCore::Player::Espionage, void, GameCore::PlayerTypes, GameCore::City::Instance*, bool>(GameCore::Player::Espionage*, void (GameCore::Player::Espionage::*)(GameCore::PlayerTypes, GameCore::City::Instance*, bool))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Espionage, void, GameCore::PlayerTypes, GameCore::City::Instance*, bool>(GameCore::Player::Espionage*, void (GameCore::Player::Espionage::*)(GameCore::PlayerTypes, GameCore::City::Instance*, bool))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance*, bool)#1})@plt>
    0x2af47af: mov    rax,rbx
    0x2af47b2: add    rsp,0x30
    0x2af47b6: pop    rbx
    0x2af47b7: ret
    */
    xp2::unimplemented(0x2af4780);
}

// XP2 pending 0x2b01fa0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::GovernmentTypes)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::GovernmentTypes)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2b01fa0: push   rbx
    0x2b01fa1: sub    rsp,0x30
    0x2b01fa5: mov    rbx,rdi
    0x2b01fa8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b01fad: mov    QWORD PTR [rsp+0x20],rdx
    0x2b01fb2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b01fb7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b01fbc: mov    QWORD PTR [rsp+0x10],rax
    0x2b01fc1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b01fc6: movups XMMWORD PTR [rsp],xmm0
    0x2b01fca: call   1ec6cd0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::GovernmentTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::GovernmentTypes))::{lambda(GameCore::Player::Instance*, GameCore::GovernmentTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::GovernmentTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::GovernmentTypes))::{lambda(GameCore::Player::Instance*, GameCore::GovernmentTypes)#1})@plt>
    0x2b01fcf: mov    rax,rbx
    0x2b01fd2: add    rsp,0x30
    0x2b01fd6: pop    rbx
    0x2b01fd7: ret
    */
    xp2::unimplemented(0x2b01fa0);
}

// XP2 pending 0x2b02020
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::EraTypes)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::EraTypes">) {
    /* XP2 assembly
    0x2b02020: push   rbx
    0x2b02021: sub    rsp,0x30
    0x2b02025: mov    rbx,rdi
    0x2b02028: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0202d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02032: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02037: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0203c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02041: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02046: movups XMMWORD PTR [rsp],xmm0
    0x2b0204a: call   1e69290 <std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::EraTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::EraTypes))::{lambda(GameCore::Player::Instance*, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::EraTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::EraTypes))::{lambda(GameCore::Player::Instance*, GameCore::EraTypes)#1})@plt>
    0x2b0204f: mov    rax,rbx
    0x2b02052: add    rsp,0x30
    0x2b02056: pop    rbx
    0x2b02057: ret
    */
    xp2::unimplemented(0x2b02020);
}

// XP2 pending 0x2b02060
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2b02060: push   rbx
    0x2b02061: sub    rsp,0x30
    0x2b02065: mov    rbx,rdi
    0x2b02068: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0206d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02072: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02077: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0207c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02081: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02086: movups XMMWORD PTR [rsp],xmm0
    0x2b0208a: call   1e06330 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1})@plt>
    0x2b0208f: mov    rax,rbx
    0x2b02092: add    rsp,0x30
    0x2b02096: pop    rbx
    0x2b02097: ret
    */
    xp2::unimplemented(0x2b02060);
}

// XP2 pending 0x2b020a0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::CivicTypes)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2b020a0: push   rbx
    0x2b020a1: sub    rsp,0x30
    0x2b020a5: mov    rbx,rdi
    0x2b020a8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b020ad: mov    QWORD PTR [rsp+0x20],rdx
    0x2b020b2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b020b7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b020bc: mov    QWORD PTR [rsp+0x10],rax
    0x2b020c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b020c6: movups XMMWORD PTR [rsp],xmm0
    0x2b020ca: call   1f12170 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1})@plt>
    0x2b020cf: mov    rax,rbx
    0x2b020d2: add    rsp,0x30
    0x2b020d6: pop    rbx
    0x2b020d7: ret
    */
    xp2::unimplemented(0x2b020a0);
}

// XP2 pending 0x2b020e0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2b020e0: push   rbx
    0x2b020e1: sub    rsp,0x30
    0x2b020e5: mov    rbx,rdi
    0x2b020e8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b020ed: mov    QWORD PTR [rsp+0x20],rdx
    0x2b020f2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b020f7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b020fc: mov    QWORD PTR [rsp+0x10],rax
    0x2b02101: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02106: movups XMMWORD PTR [rsp],xmm0
    0x2b0210a: call   1f01e00 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1})@plt>
    0x2b0210f: mov    rax,rbx
    0x2b02112: add    rsp,0x30
    0x2b02116: pop    rbx
    0x2b02117: ret
    */
    xp2::unimplemented(0x2b020e0);
}

// XP2 pending 0x2b02120
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2b02120: push   rbx
    0x2b02121: sub    rsp,0x30
    0x2b02125: mov    rbx,rdi
    0x2b02128: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0212d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02132: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02137: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0213c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02141: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02146: movups XMMWORD PTR [rsp],xmm0
    0x2b0214a: call   1fa87f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x2b0214f: mov    rax,rbx
    0x2b02152: add    rsp,0x30
    0x2b02156: pop    rbx
    0x2b02157: ret
    */
    xp2::unimplemented(0x2b02120);
}

// XP2 pending 0x2b02160
xp2::Type<"std::__1::function<void (GameCore::District::Instance *, bool)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::District::Instance *, bool)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::District::Instance *, bool">) {
    /* XP2 assembly
    0x2b02160: push   rbx
    0x2b02161: sub    rsp,0x30
    0x2b02165: mov    rbx,rdi
    0x2b02168: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0216d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02172: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02177: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0217c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02181: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02186: movups XMMWORD PTR [rsp],xmm0
    0x2b0218a: call   1e0ded0 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::District::Instance*, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::District::Instance*, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1})@plt>
    0x2b0218f: mov    rax,rbx
    0x2b02192: add    rsp,0x30
    0x2b02196: pop    rbx
    0x2b02197: ret
    */
    xp2::unimplemented(0x2b02160);
}

// XP2 pending 0x2b021a0
xp2::Type<"std::__1::function<void (const GameCore::District::Instance *)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(const GameCore::District::Instance *)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, const GameCore::District::Instance *">) {
    /* XP2 assembly
    0x2b021a0: push   rbx
    0x2b021a1: sub    rsp,0x30
    0x2b021a5: mov    rbx,rdi
    0x2b021a8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b021ad: mov    QWORD PTR [rsp+0x20],rdx
    0x2b021b2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b021b7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b021bc: mov    QWORD PTR [rsp+0x10],rax
    0x2b021c1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b021c6: movups XMMWORD PTR [rsp],xmm0
    0x2b021ca: call   1f991b0 <std::__1::function<void (GameCore::District::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::District::Instance const*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::District::Instance const*))::{lambda(GameCore::District::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::District::Instance const*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::District::Instance const*))::{lambda(GameCore::District::Instance const*)#1})@plt>
    0x2b021cf: mov    rax,rbx
    0x2b021d2: add    rsp,0x30
    0x2b021d6: pop    rbx
    0x2b021d7: ret
    */
    xp2::unimplemented(0x2b021a0);
}

// XP2 pending 0x2b02250
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::City::Instance *, GameCore::BuildingTypes, int, bool">) {
    /* XP2 assembly
    0x2b02250: push   rbx
    0x2b02251: sub    rsp,0x30
    0x2b02255: mov    rbx,rdi
    0x2b02258: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0225d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02262: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02267: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0226c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02271: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02276: movups XMMWORD PTR [rsp],xmm0
    0x2b0227a: call   1f888e0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1})@plt>
    0x2b0227f: mov    rax,rbx
    0x2b02282: add    rsp,0x30
    0x2b02286: pop    rbx
    0x2b02287: ret
    */
    xp2::unimplemented(0x2b02250);
}

// XP2 pending 0x2b022d0
xp2::Type<"std::__1::function<void (GameCore::ProjectTypes, unsigned int)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::ProjectTypes, unsigned int)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::ProjectTypes, unsigned int">) {
    /* XP2 assembly
    0x2b022d0: push   rbx
    0x2b022d1: sub    rsp,0x30
    0x2b022d5: mov    rbx,rdi
    0x2b022d8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b022dd: mov    QWORD PTR [rsp+0x20],rdx
    0x2b022e2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b022e7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b022ec: mov    QWORD PTR [rsp+0x10],rax
    0x2b022f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b022f6: movups XMMWORD PTR [rsp],xmm0
    0x2b022fa: call   1f39df0 <std::__1::function<void (GameCore::ProjectTypes, unsigned int)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::ProjectTypes, unsigned int>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::ProjectTypes, unsigned int))::{lambda(GameCore::ProjectTypes, unsigned int)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::ProjectTypes, unsigned int>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::ProjectTypes, unsigned int))::{lambda(GameCore::ProjectTypes, unsigned int)#1})@plt>
    0x2b022ff: mov    rax,rbx
    0x2b02302: add    rsp,0x30
    0x2b02306: pop    rbx
    0x2b02307: ret
    */
    xp2::unimplemented(0x2b022d0);
}

// XP2 pending 0x2b02310
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, bool)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::City::Instance *, bool)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::City::Instance *, bool">) {
    /* XP2 assembly
    0x2b02310: push   rbx
    0x2b02311: sub    rsp,0x30
    0x2b02315: mov    rbx,rdi
    0x2b02318: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0231d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02322: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02327: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0232c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02331: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02336: movups XMMWORD PTR [rsp],xmm0
    0x2b0233a: call   1f0c080 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::City::Instance*, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::City::Instance*, bool))::{lambda(GameCore::City::Instance*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::City::Instance*, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::City::Instance*, bool))::{lambda(GameCore::City::Instance*, bool)#1})@plt>
    0x2b0233f: mov    rax,rbx
    0x2b02342: add    rsp,0x30
    0x2b02346: pop    rbx
    0x2b02347: ret
    */
    xp2::unimplemented(0x2b02310);
}

// XP2 pending 0x2b02350
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int">) {
    /* XP2 assembly
    0x2b02350: push   rbx
    0x2b02351: sub    rsp,0x30
    0x2b02355: mov    rbx,rdi
    0x2b02358: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0235d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02362: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02367: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0236c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02371: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02376: movups XMMWORD PTR [rsp],xmm0
    0x2b0237a: call   1e91380 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int))::{lambda(GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int))::{lambda(GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)#1})@plt>
    0x2b0237f: mov    rax,rbx
    0x2b02382: add    rsp,0x30
    0x2b02386: pop    rbx
    0x2b02387: ret
    */
    xp2::unimplemented(0x2b02350);
}

// XP2 pending 0x2b02390
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &">) {
    /* XP2 assembly
    0x2b02390: push   rbx
    0x2b02391: sub    rsp,0x30
    0x2b02395: mov    rbx,rdi
    0x2b02398: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0239d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b023a2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b023a7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b023ac: mov    QWORD PTR [rsp+0x10],rax
    0x2b023b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b023b6: movups XMMWORD PTR [rsp],xmm0
    0x2b023ba: call   1fa19f0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1})@plt>
    0x2b023bf: mov    rax,rbx
    0x2b023c2: add    rsp,0x30
    0x2b023c6: pop    rbx
    0x2b023c7: ret
    */
    xp2::unimplemented(0x2b02390);
}

// XP2 pending 0x2b023d0
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x2b023d0: push   rbx
    0x2b023d1: sub    rsp,0x30
    0x2b023d5: mov    rbx,rdi
    0x2b023d8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b023dd: mov    QWORD PTR [rsp+0x20],rdx
    0x2b023e2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b023e7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b023ec: mov    QWORD PTR [rsp+0x10],rax
    0x2b023f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b023f6: movups XMMWORD PTR [rsp],xmm0
    0x2b023fa: call   1e1ea60 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)#1})@plt>
    0x2b023ff: mov    rax,rbx
    0x2b02402: add    rsp,0x30
    0x2b02406: pop    rbx
    0x2b02407: ret
    */
    xp2::unimplemented(0x2b023d0);
}

// XP2 pending 0x2b02410
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool">) {
    /* XP2 assembly
    0x2b02410: push   rbx
    0x2b02411: sub    rsp,0x30
    0x2b02415: mov    rbx,rdi
    0x2b02418: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0241d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02422: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02427: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0242c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02431: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02436: movups XMMWORD PTR [rsp],xmm0
    0x2b0243a: call   1e11bb0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool))::{lambda(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)#1})@plt>
    0x2b0243f: mov    rax,rbx
    0x2b02442: add    rsp,0x30
    0x2b02446: pop    rbx
    0x2b02447: ret
    */
    xp2::unimplemented(0x2b02410);
}

// XP2 pending 0x2b02450
xp2::Type<"std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::ImprovementTypes, const GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::ImprovementTypes, const GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x2b02450: push   rbx
    0x2b02451: sub    rsp,0x30
    0x2b02455: mov    rbx,rdi
    0x2b02458: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0245d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02462: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02467: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0246c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02471: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02476: movups XMMWORD PTR [rsp],xmm0
    0x2b0247a: call   1fb8140 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1})@plt>
    0x2b0247f: mov    rax,rbx
    0x2b02482: add    rsp,0x30
    0x2b02486: pop    rbx
    0x2b02487: ret
    */
    xp2::unimplemented(0x2b02450);
}

// XP2 pending 0x2b02490
xp2::Type<"std::__1::function<void (GameCore::ResourceTypes, const GameCore::Player::CityID &, const GameCore::Player::CityID &)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::ResourceTypes, const GameCore::Player::CityID &, const GameCore::Player::CityID &)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::ResourceTypes, const GameCore::Player::CityID &, const GameCore::Player::CityID &">) {
    /* XP2 assembly
    0x2b02490: push   rbx
    0x2b02491: sub    rsp,0x30
    0x2b02495: mov    rbx,rdi
    0x2b02498: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0249d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b024a2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b024a7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b024ac: mov    QWORD PTR [rsp+0x10],rax
    0x2b024b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b024b6: movups XMMWORD PTR [rsp],xmm0
    0x2b024ba: call   1e1b690 <std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&))::{lambda(GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&))::{lambda(GameCore::ResourceTypes, GameCore::Player::CityID const&, GameCore::Player::CityID const&)#1})@plt>
    0x2b024bf: mov    rax,rbx
    0x2b024c2: add    rsp,0x30
    0x2b024c6: pop    rbx
    0x2b024c7: ret
    */
    xp2::unimplemented(0x2b02490);
}

// XP2 pending 0x2b02580
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::Player::Instance &)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::City::Instance *, GameCore::Player::Instance &)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::City::Instance *, GameCore::Player::Instance &">) {
    /* XP2 assembly
    0x2b02580: push   rbx
    0x2b02581: sub    rsp,0x30
    0x2b02585: mov    rbx,rdi
    0x2b02588: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0258d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02592: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02597: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0259c: mov    QWORD PTR [rsp+0x10],rax
    0x2b025a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b025a6: movups XMMWORD PTR [rsp],xmm0
    0x2b025aa: call   1eb0420 <std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::City::Instance*, GameCore::Player::Instance&>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::City::Instance*, GameCore::Player::Instance&))::{lambda(GameCore::City::Instance*, GameCore::Player::Instance&)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::City::Instance*, GameCore::Player::Instance&>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::City::Instance*, GameCore::Player::Instance&))::{lambda(GameCore::City::Instance*, GameCore::Player::Instance&)#1})@plt>
    0x2b025af: mov    rax,rbx
    0x2b025b2: add    rsp,0x30
    0x2b025b6: pop    rbx
    0x2b025b7: ret
    */
    xp2::unimplemented(0x2b02580);
}

// XP2 pending 0x2b025c0
xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::CityID, GameCore::Player::CityID)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::CityID, GameCore::Player::CityID">) {
    /* XP2 assembly
    0x2b025c0: push   rbx
    0x2b025c1: sub    rsp,0x30
    0x2b025c5: mov    rbx,rdi
    0x2b025c8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b025cd: mov    QWORD PTR [rsp+0x20],rdx
    0x2b025d2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b025d7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b025dc: mov    QWORD PTR [rsp+0x10],rax
    0x2b025e1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b025e6: movups XMMWORD PTR [rsp],xmm0
    0x2b025ea: call   1ef0550 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::CityID, GameCore::Player::CityID>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::CityID, GameCore::Player::CityID))::{lambda(GameCore::Player::CityID, GameCore::Player::CityID)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::CityID, GameCore::Player::CityID>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::CityID, GameCore::Player::CityID))::{lambda(GameCore::Player::CityID, GameCore::Player::CityID)#1})@plt>
    0x2b025ef: mov    rax,rbx
    0x2b025f2: add    rsp,0x30
    0x2b025f6: pop    rbx
    0x2b025f7: ret
    */
    xp2::unimplemented(0x2b025c0);
}

// XP2 pending 0x2b02600
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2b02600: push   rbx
    0x2b02601: sub    rsp,0x30
    0x2b02605: mov    rbx,rdi
    0x2b02608: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0260d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02612: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02617: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0261c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02621: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02626: movups XMMWORD PTR [rsp],xmm0
    0x2b0262a: call   1ed2400 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*)#1})@plt>
    0x2b0262f: mov    rax,rbx
    0x2b02632: add    rsp,0x30
    0x2b02636: pop    rbx
    0x2b02637: ret
    */
    xp2::unimplemented(0x2b02600);
}

// XP2 pending 0x2b02640
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool">) {
    /* XP2 assembly
    0x2b02640: push   rbx
    0x2b02641: sub    rsp,0x30
    0x2b02645: mov    rbx,rdi
    0x2b02648: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0264d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02652: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02657: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0265c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02661: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02666: movups XMMWORD PTR [rsp],xmm0
    0x2b0266a: call   1e89d80 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1})@plt>
    0x2b0266f: mov    rax,rbx
    0x2b02672: add    rsp,0x30
    0x2b02676: pop    rbx
    0x2b02677: ret
    */
    xp2::unimplemented(0x2b02640);
}

// XP2 pending 0x2b02680
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance *, GameCore::FeatureTypes">) {
    /* XP2 assembly
    0x2b02680: push   rbx
    0x2b02681: sub    rsp,0x30
    0x2b02685: mov    rbx,rdi
    0x2b02688: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0268d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02692: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02697: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0269c: mov    QWORD PTR [rsp+0x10],rax
    0x2b026a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b026a6: movups XMMWORD PTR [rsp],xmm0
    0x2b026aa: call   1f27600 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::FeatureTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Map::Plot::Instance*, GameCore::FeatureTypes>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes))::{lambda(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)#1})@plt>
    0x2b026af: mov    rax,rbx
    0x2b026b2: add    rsp,0x30
    0x2b026b6: pop    rbx
    0x2b026b7: ret
    */
    xp2::unimplemented(0x2b02680);
}

// XP2 pending 0x2b026c0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::PlayerTypes, GameCore::PlotCoord)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::PlayerTypes, GameCore::PlotCoord">) {
    /* XP2 assembly
    0x2b026c0: push   rbx
    0x2b026c1: sub    rsp,0x30
    0x2b026c5: mov    rbx,rdi
    0x2b026c8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b026cd: mov    QWORD PTR [rsp+0x20],rdx
    0x2b026d2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b026d7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b026dc: mov    QWORD PTR [rsp+0x10],rax
    0x2b026e1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b026e6: movups XMMWORD PTR [rsp],xmm0
    0x2b026ea: call   1fae7b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::PlayerTypes, GameCore::PlotCoord>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::PlayerTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::PlotCoord)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::PlayerTypes, GameCore::PlotCoord>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::PlayerTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::PlotCoord)#1})@plt>
    0x2b026ef: mov    rax,rbx
    0x2b026f2: add    rsp,0x30
    0x2b026f6: pop    rbx
    0x2b026f7: ret
    */
    xp2::unimplemented(0x2b026c0);
}

// XP2 pending 0x2b02700
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>"> Slot(GameCore::Player::EventManager * object, xp2::Type<"void (GameCore::Player::EventManager::*)(GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)"> method, xp2::Specialization<"GameCore::Player::EventManager, void, GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int">) {
    /* XP2 assembly
    0x2b02700: push   rbx
    0x2b02701: sub    rsp,0x30
    0x2b02705: mov    rbx,rdi
    0x2b02708: mov    QWORD PTR [rsp+0x18],rsi
    0x2b0270d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b02712: mov    QWORD PTR [rsp+0x28],rcx
    0x2b02717: mov    rax,QWORD PTR [rsp+0x28]
    0x2b0271c: mov    QWORD PTR [rsp+0x10],rax
    0x2b02721: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b02726: movups XMMWORD PTR [rsp],xmm0
    0x2b0272a: call   1ee0300 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Player::EventManager, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameCore::Player::EventManager*, void (GameCore::Player::EventManager::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1})@plt>
    0x2b0272f: mov    rax,rbx
    0x2b02732: add    rsp,0x30
    0x2b02736: pop    rbx
    0x2b02737: ret
    */
    xp2::unimplemented(0x2b02700);
}

// XP2 pending 0x2b34e30
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Player::Instance, void, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2b34e30: push   rbx
    0x2b34e31: sub    rsp,0x30
    0x2b34e35: mov    rbx,rdi
    0x2b34e38: mov    QWORD PTR [rsp+0x18],rsi
    0x2b34e3d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b34e42: mov    QWORD PTR [rsp+0x28],rcx
    0x2b34e47: mov    rax,QWORD PTR [rsp+0x28]
    0x2b34e4c: mov    QWORD PTR [rsp+0x10],rax
    0x2b34e51: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b34e56: movups XMMWORD PTR [rsp],xmm0
    0x2b34e5a: call   1f09030 <std::__1::function<void (GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::City::Instance const*>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::City::Instance const*))::{lambda(GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::City::Instance const*>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::City::Instance const*))::{lambda(GameCore::City::Instance const*)#1})@plt>
    0x2b34e5f: mov    rax,rbx
    0x2b34e62: add    rsp,0x30
    0x2b34e66: pop    rbx
    0x2b34e67: ret
    */
    xp2::unimplemented(0x2b34e30);
}

// XP2 pending 0x2b34ec0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::PlayerTypes, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2b34ec0: push   rbx
    0x2b34ec1: sub    rsp,0x30
    0x2b34ec5: mov    rbx,rdi
    0x2b34ec8: mov    QWORD PTR [rsp+0x18],rsi
    0x2b34ecd: mov    QWORD PTR [rsp+0x20],rdx
    0x2b34ed2: mov    QWORD PTR [rsp+0x28],rcx
    0x2b34ed7: mov    rax,QWORD PTR [rsp+0x28]
    0x2b34edc: mov    QWORD PTR [rsp+0x10],rax
    0x2b34ee1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b34ee6: movups XMMWORD PTR [rsp],xmm0
    0x2b34eea: call   1f13220 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))::{lambda(GameCore::PlayerTypes, GameCore::City::Instance const*)#1})@plt>
    0x2b34eef: mov    rax,rbx
    0x2b34ef2: add    rsp,0x30
    0x2b34ef6: pop    rbx
    0x2b34ef7: ret
    */
    xp2::unimplemented(0x2b34ec0);
}

// XP2 pending 0x2b34f00
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::DefeatTypes)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::DefeatTypes">) {
    /* XP2 assembly
    0x2b34f00: push   rbx
    0x2b34f01: sub    rsp,0x30
    0x2b34f05: mov    rbx,rdi
    0x2b34f08: mov    QWORD PTR [rsp+0x18],rsi
    0x2b34f0d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b34f12: mov    QWORD PTR [rsp+0x28],rcx
    0x2b34f17: mov    rax,QWORD PTR [rsp+0x28]
    0x2b34f1c: mov    QWORD PTR [rsp+0x10],rax
    0x2b34f21: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b34f26: movups XMMWORD PTR [rsp],xmm0
    0x2b34f2a: call   1e9d710 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::DefeatTypes>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::DefeatTypes))::{lambda(GameCore::PlayerTypes, GameCore::DefeatTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::DefeatTypes>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::DefeatTypes))::{lambda(GameCore::PlayerTypes, GameCore::DefeatTypes)#1})@plt>
    0x2b34f2f: mov    rax,rbx
    0x2b34f32: add    rsp,0x30
    0x2b34f36: pop    rbx
    0x2b34f37: ret
    */
    xp2::unimplemented(0x2b34f00);
}

// XP2 pending 0x2b34f40
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::PlayerTypes)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2b34f40: push   rbx
    0x2b34f41: sub    rsp,0x30
    0x2b34f45: mov    rbx,rdi
    0x2b34f48: mov    QWORD PTR [rsp+0x18],rsi
    0x2b34f4d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b34f52: mov    QWORD PTR [rsp+0x28],rcx
    0x2b34f57: mov    rax,QWORD PTR [rsp+0x28]
    0x2b34f5c: mov    QWORD PTR [rsp+0x10],rax
    0x2b34f61: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b34f66: movups XMMWORD PTR [rsp],xmm0
    0x2b34f6a: call   1ed4790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes, GameCore::PlayerTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, GameCore::PlayerTypes>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes, GameCore::PlayerTypes)#1})@plt>
    0x2b34f6f: mov    rax,rbx
    0x2b34f72: add    rsp,0x30
    0x2b34f76: pop    rbx
    0x2b34f77: ret
    */
    xp2::unimplemented(0x2b34f40);
}

// XP2 pending 0x2b34f80
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, bool)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, bool)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::PlayerTypes, bool">) {
    /* XP2 assembly
    0x2b34f80: push   rbx
    0x2b34f81: sub    rsp,0x30
    0x2b34f85: mov    rbx,rdi
    0x2b34f88: mov    QWORD PTR [rsp+0x18],rsi
    0x2b34f8d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b34f92: mov    QWORD PTR [rsp+0x28],rcx
    0x2b34f97: mov    rax,QWORD PTR [rsp+0x28]
    0x2b34f9c: mov    QWORD PTR [rsp+0x10],rax
    0x2b34fa1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b34fa6: movups XMMWORD PTR [rsp],xmm0
    0x2b34faa: call   1f81ff0 <std::__1::function<void (GameCore::PlayerTypes, bool)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, bool>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, bool))::{lambda(GameCore::PlayerTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::PlayerTypes, bool>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::PlayerTypes, bool))::{lambda(GameCore::PlayerTypes, bool)#1})@plt>
    0x2b34faf: mov    rax,rbx
    0x2b34fb2: add    rsp,0x30
    0x2b34fb6: pop    rbx
    0x2b34fb7: ret
    */
    xp2::unimplemented(0x2b34f80);
}

// XP2 pending 0x2b35000
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ContinentTypes)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::City::Instance *, GameCore::ContinentTypes)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::City::Instance *, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x2b35000: push   rbx
    0x2b35001: sub    rsp,0x30
    0x2b35005: mov    rbx,rdi
    0x2b35008: mov    QWORD PTR [rsp+0x18],rsi
    0x2b3500d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b35012: mov    QWORD PTR [rsp+0x28],rcx
    0x2b35017: mov    rax,QWORD PTR [rsp+0x28]
    0x2b3501c: mov    QWORD PTR [rsp+0x10],rax
    0x2b35021: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b35026: movups XMMWORD PTR [rsp],xmm0
    0x2b3502a: call   1e13f20 <std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::City::Instance*, GameCore::ContinentTypes>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::City::Instance*, GameCore::ContinentTypes))::{lambda(GameCore::City::Instance*, GameCore::ContinentTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::City::Instance*, GameCore::ContinentTypes>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::City::Instance*, GameCore::ContinentTypes))::{lambda(GameCore::City::Instance*, GameCore::ContinentTypes)#1})@plt>
    0x2b3502f: mov    rax,rbx
    0x2b35032: add    rsp,0x30
    0x2b35036: pop    rbx
    0x2b35037: ret
    */
    xp2::unimplemented(0x2b35000);
}

// XP2 pending 0x2b35040
xp2::Type<"std::__1::function<void (GameCore::District::Instance *, bool)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::District::Instance *, bool)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::District::Instance *, bool">) {
    /* XP2 assembly
    0x2b35040: push   rbx
    0x2b35041: sub    rsp,0x30
    0x2b35045: mov    rbx,rdi
    0x2b35048: mov    QWORD PTR [rsp+0x18],rsi
    0x2b3504d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b35052: mov    QWORD PTR [rsp+0x28],rcx
    0x2b35057: mov    rax,QWORD PTR [rsp+0x28]
    0x2b3505c: mov    QWORD PTR [rsp+0x10],rax
    0x2b35061: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b35066: movups XMMWORD PTR [rsp],xmm0
    0x2b3506a: call   1f40e30 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::District::Instance*, bool>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::District::Instance*, bool>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1})@plt>
    0x2b3506f: mov    rax,rbx
    0x2b35072: add    rsp,0x30
    0x2b35076: pop    rbx
    0x2b35077: ret
    */
    xp2::unimplemented(0x2b35040);
}

// XP2 pending 0x2b35080
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>"> Slot(GameCore::Player::Instance * object, xp2::Type<"void (GameCore::Player::Instance::*)(GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)"> method, xp2::Specialization<"GameCore::Player::Instance, void, GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int">) {
    /* XP2 assembly
    0x2b35080: push   rbx
    0x2b35081: sub    rsp,0x30
    0x2b35085: mov    rbx,rdi
    0x2b35088: mov    QWORD PTR [rsp+0x18],rsi
    0x2b3508d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b35092: mov    QWORD PTR [rsp+0x28],rcx
    0x2b35097: mov    rax,QWORD PTR [rsp+0x28]
    0x2b3509c: mov    QWORD PTR [rsp+0x10],rax
    0x2b350a1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b350a6: movups XMMWORD PTR [rsp],xmm0
    0x2b350aa: call   1e9e380 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Player::Instance, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameCore::Player::Instance*, void (GameCore::Player::Instance::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1})@plt>
    0x2b350af: mov    rax,rbx
    0x2b350b2: add    rsp,0x30
    0x2b350b6: pop    rbx
    0x2b350b7: ret
    */
    xp2::unimplemented(0x2b35080);
}

// XP2 pending 0x2b62300
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>"> Slot(GameCore::Player::Religion * object, xp2::Type<"void (GameCore::Player::Religion::*)(GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)"> method, xp2::Specialization<"GameCore::Player::Religion, void, GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2b62300: push   rbx
    0x2b62301: sub    rsp,0x30
    0x2b62305: mov    rbx,rdi
    0x2b62308: mov    QWORD PTR [rsp+0x18],rsi
    0x2b6230d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b62312: mov    QWORD PTR [rsp+0x28],rcx
    0x2b62317: mov    rax,QWORD PTR [rsp+0x28]
    0x2b6231c: mov    QWORD PTR [rsp+0x10],rax
    0x2b62321: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b62326: movups XMMWORD PTR [rsp],xmm0
    0x2b6232a: call   1e2c630 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::function<GameCore::Message::Slot<GameCore::Player::Religion, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes>(GameCore::Player::Religion*, void (GameCore::Player::Religion::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Religion, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes>(GameCore::Player::Religion*, void (GameCore::Player::Religion::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)#1})@plt>
    0x2b6232f: mov    rax,rbx
    0x2b62332: add    rsp,0x30
    0x2b62336: pop    rbx
    0x2b62337: ret
    */
    xp2::unimplemented(0x2b62300);
}

// XP2 pending 0x2b85330
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> Slot(GameCore::Player::Stats * object, xp2::Type<"void (GameCore::Player::Stats::*)(const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)"> method, xp2::Specialization<"GameCore::Player::Stats, void, const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes">) {
    /* XP2 assembly
    0x2b85330: push   rbx
    0x2b85331: sub    rsp,0x30
    0x2b85335: mov    rbx,rdi
    0x2b85338: mov    QWORD PTR [rsp+0x18],rsi
    0x2b8533d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b85342: mov    QWORD PTR [rsp+0x28],rcx
    0x2b85347: mov    rax,QWORD PTR [rsp+0x28]
    0x2b8534c: mov    QWORD PTR [rsp+0x10],rax
    0x2b85351: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b85356: movups XMMWORD PTR [rsp],xmm0
    0x2b8535a: call   1ef4590 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function<GameCore::Message::Slot<GameCore::Player::Stats, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::Player::Stats*, void (GameCore::Player::Stats::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1}, void>(GameCore::Message::Slot<GameCore::Player::Stats, void, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes>(GameCore::Player::Stats*, void (GameCore::Player::Stats::*)(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes))::{lambda(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)#1})@plt>
    0x2b8535f: mov    rax,rbx
    0x2b85362: add    rsp,0x30
    0x2b85366: pop    rbx
    0x2b85367: ret
    */
    xp2::unimplemented(0x2b85330);
}

// XP2 pending 0x2b85370
xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)>"> Slot(GameCore::Player::Stats * object, xp2::Type<"void (GameCore::Player::Stats::*)(GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)"> method, xp2::Specialization<"GameCore::Player::Stats, void, GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &">) {
    /* XP2 assembly
    0x2b85370: push   rbx
    0x2b85371: sub    rsp,0x30
    0x2b85375: mov    rbx,rdi
    0x2b85378: mov    QWORD PTR [rsp+0x18],rsi
    0x2b8537d: mov    QWORD PTR [rsp+0x20],rdx
    0x2b85382: mov    QWORD PTR [rsp+0x28],rcx
    0x2b85387: mov    rax,QWORD PTR [rsp+0x28]
    0x2b8538c: mov    QWORD PTR [rsp+0x10],rax
    0x2b85391: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2b85396: movups XMMWORD PTR [rsp],xmm0
    0x2b8539a: call   1fa3320 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)>::function<GameCore::Message::Slot<GameCore::Player::Stats, void, GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&>(GameCore::Player::Stats*, void (GameCore::Player::Stats::*)(GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&))::{lambda(GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)#1}, void>(GameCore::Message::Slot<GameCore::Player::Stats, void, GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&>(GameCore::Player::Stats*, void (GameCore::Player::Stats::*)(GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&))::{lambda(GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)#1})@plt>
    0x2b8539f: mov    rax,rbx
    0x2b853a2: add    rsp,0x30
    0x2b853a6: pop    rbx
    0x2b853a7: ret
    */
    xp2::unimplemented(0x2b85370);
}

// XP2 pending 0x2bd7960
xp2::Type<"std::__1::function<void (const GameCore::PlotCoord &, GameCore::Player::CityID, GameCore::Player::CityID)>"> Slot(GameCore::Rules::Cities::Instance * object, xp2::Type<"void (GameCore::Rules::Cities::Instance::*)(const GameCore::PlotCoord &, GameCore::Player::CityID, GameCore::Player::CityID)"> method, xp2::Specialization<"GameCore::Rules::Cities::Instance, void, const GameCore::PlotCoord &, GameCore::Player::CityID, GameCore::Player::CityID">) {
    /* XP2 assembly
    0x2bd7960: push   rbx
    0x2bd7961: sub    rsp,0x30
    0x2bd7965: mov    rbx,rdi
    0x2bd7968: mov    QWORD PTR [rsp+0x18],rsi
    0x2bd796d: mov    QWORD PTR [rsp+0x20],rdx
    0x2bd7972: mov    QWORD PTR [rsp+0x28],rcx
    0x2bd7977: mov    rax,QWORD PTR [rsp+0x28]
    0x2bd797c: mov    QWORD PTR [rsp+0x10],rax
    0x2bd7981: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2bd7986: movups XMMWORD PTR [rsp],xmm0
    0x2bd798a: call   1f72c50 <std::__1::function<void (GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID)>::function<GameCore::Message::Slot<GameCore::Rules::Cities::Instance, void, GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID>(GameCore::Rules::Cities::Instance*, void (GameCore::Rules::Cities::Instance::*)(GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID))::{lambda(GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID)#1}, void>(GameCore::Message::Slot<GameCore::Rules::Cities::Instance, void, GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID>(GameCore::Rules::Cities::Instance*, void (GameCore::Rules::Cities::Instance::*)(GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID))::{lambda(GameCore::PlotCoord const&, GameCore::Player::CityID, GameCore::Player::CityID)#1})@plt>
    0x2bd798f: mov    rax,rbx
    0x2bd7992: add    rsp,0x30
    0x2bd7996: pop    rbx
    0x2bd7997: ret
    */
    xp2::unimplemented(0x2bd7960);
}

// XP2 pending 0x2bd7a10
xp2::Type<"std::__1::function<void (const GameCore::PlotCoord &, bool)>"> Slot(GameCore::Rules::Cities::Instance * object, xp2::Type<"void (GameCore::Rules::Cities::Instance::*)(const GameCore::PlotCoord &, bool)"> method, xp2::Specialization<"GameCore::Rules::Cities::Instance, void, const GameCore::PlotCoord &, bool">) {
    /* XP2 assembly
    0x2bd7a10: push   rbx
    0x2bd7a11: sub    rsp,0x30
    0x2bd7a15: mov    rbx,rdi
    0x2bd7a18: mov    QWORD PTR [rsp+0x18],rsi
    0x2bd7a1d: mov    QWORD PTR [rsp+0x20],rdx
    0x2bd7a22: mov    QWORD PTR [rsp+0x28],rcx
    0x2bd7a27: mov    rax,QWORD PTR [rsp+0x28]
    0x2bd7a2c: mov    QWORD PTR [rsp+0x10],rax
    0x2bd7a31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2bd7a36: movups XMMWORD PTR [rsp],xmm0
    0x2bd7a3a: call   1ec9520 <std::__1::function<void (GameCore::PlotCoord const&, bool)>::function<GameCore::Message::Slot<GameCore::Rules::Cities::Instance, void, GameCore::PlotCoord const&, bool>(GameCore::Rules::Cities::Instance*, void (GameCore::Rules::Cities::Instance::*)(GameCore::PlotCoord const&, bool))::{lambda(GameCore::PlotCoord const&, bool)#1}, void>(GameCore::Message::Slot<GameCore::Rules::Cities::Instance, void, GameCore::PlotCoord const&, bool>(GameCore::Rules::Cities::Instance*, void (GameCore::Rules::Cities::Instance::*)(GameCore::PlotCoord const&, bool))::{lambda(GameCore::PlotCoord const&, bool)#1})@plt>
    0x2bd7a3f: mov    rax,rbx
    0x2bd7a42: add    rsp,0x30
    0x2bd7a46: pop    rbx
    0x2bd7a47: ret
    */
    xp2::unimplemented(0x2bd7a10);
}

// XP2 pending 0x2c0d9e0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *)>"> Slot(GameCore::Trade::Manager * object, xp2::Type<"void (GameCore::Trade::Manager::*)(GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Trade::Manager, void, GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x2c0d9e0: push   rbx
    0x2c0d9e1: sub    rsp,0x30
    0x2c0d9e5: mov    rbx,rdi
    0x2c0d9e8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c0d9ed: mov    QWORD PTR [rsp+0x20],rdx
    0x2c0d9f2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c0d9f7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c0d9fc: mov    QWORD PTR [rsp+0x10],rax
    0x2c0da01: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c0da06: movups XMMWORD PTR [rsp],xmm0
    0x2c0da0a: call   1f2b8f0 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::Unit::Instance*>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::Unit::Instance*))::{lambda(GameCore::Unit::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::Unit::Instance*>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::Unit::Instance*))::{lambda(GameCore::Unit::Instance*)#1})@plt>
    0x2c0da0f: mov    rax,rbx
    0x2c0da12: add    rsp,0x30
    0x2c0da16: pop    rbx
    0x2c0da17: ret
    */
    xp2::unimplemented(0x2c0d9e0);
}

// XP2 pending 0x2c0da20
xp2::Type<"std::__1::function<void (GameCore::City::Instance *)>"> Slot(GameCore::Trade::Manager * object, xp2::Type<"void (GameCore::Trade::Manager::*)(GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Trade::Manager, void, GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2c0da20: push   rbx
    0x2c0da21: sub    rsp,0x30
    0x2c0da25: mov    rbx,rdi
    0x2c0da28: mov    QWORD PTR [rsp+0x18],rsi
    0x2c0da2d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c0da32: mov    QWORD PTR [rsp+0x28],rcx
    0x2c0da37: mov    rax,QWORD PTR [rsp+0x28]
    0x2c0da3c: mov    QWORD PTR [rsp+0x10],rax
    0x2c0da41: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c0da46: movups XMMWORD PTR [rsp],xmm0
    0x2c0da4a: call   1ea04a0 <std::__1::function<void (GameCore::City::Instance*)>::function<GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::City::Instance*>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::City::Instance*))::{lambda(GameCore::City::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::City::Instance*>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::City::Instance*))::{lambda(GameCore::City::Instance*)#1})@plt>
    0x2c0da4f: mov    rax,rbx
    0x2c0da52: add    rsp,0x30
    0x2c0da56: pop    rbx
    0x2c0da57: ret
    */
    xp2::unimplemented(0x2c0da20);
}

// XP2 pending 0x2c0da60
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> Slot(GameCore::Trade::Manager * object, xp2::Type<"void (GameCore::Trade::Manager::*)(GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Trade::Manager, void, GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2c0da60: push   rbx
    0x2c0da61: sub    rsp,0x30
    0x2c0da65: mov    rbx,rdi
    0x2c0da68: mov    QWORD PTR [rsp+0x18],rsi
    0x2c0da6d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c0da72: mov    QWORD PTR [rsp+0x28],rcx
    0x2c0da77: mov    rax,QWORD PTR [rsp+0x28]
    0x2c0da7c: mov    QWORD PTR [rsp+0x10],rax
    0x2c0da81: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c0da86: movups XMMWORD PTR [rsp],xmm0
    0x2c0da8a: call   1f0e000 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::Player::Instance*>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1}, void>(GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::Player::Instance*>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::Player::Instance*))::{lambda(GameCore::Player::Instance*)#1})@plt>
    0x2c0da8f: mov    rax,rbx
    0x2c0da92: add    rsp,0x30
    0x2c0da96: pop    rbx
    0x2c0da97: ret
    */
    xp2::unimplemented(0x2c0da60);
}

// XP2 pending 0x2c0daa0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> Slot(GameCore::Trade::Manager * object, xp2::Type<"void (GameCore::Trade::Manager::*)(GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)"> method, xp2::Specialization<"GameCore::Trade::Manager, void, GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool">) {
    /* XP2 assembly
    0x2c0daa0: push   rbx
    0x2c0daa1: sub    rsp,0x30
    0x2c0daa5: mov    rbx,rdi
    0x2c0daa8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c0daad: mov    QWORD PTR [rsp+0x20],rdx
    0x2c0dab2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c0dab7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c0dabc: mov    QWORD PTR [rsp+0x10],rax
    0x2c0dac1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c0dac6: movups XMMWORD PTR [rsp],xmm0
    0x2c0daca: call   1e8c360 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Trade::Manager, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::Trade::Manager*, void (GameCore::Trade::Manager::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)#1})@plt>
    0x2c0dacf: mov    rax,rbx
    0x2c0dad2: add    rsp,0x30
    0x2c0dad6: pop    rbx
    0x2c0dad7: ret
    */
    xp2::unimplemented(0x2c0daa0);
}

// XP2 pending 0x2c126f0
xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> Slot(GameCore::Unit::Archaeology * object, xp2::Type<"void (GameCore::Unit::Archaeology::*)(GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)"> method, xp2::Specialization<"GameCore::Unit::Archaeology, void, GameCore::City::Instance *, GameCore::BuildingTypes, int, bool">) {
    /* XP2 assembly
    0x2c126f0: push   rbx
    0x2c126f1: sub    rsp,0x30
    0x2c126f5: mov    rbx,rdi
    0x2c126f8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c126fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2c12702: mov    QWORD PTR [rsp+0x28],rcx
    0x2c12707: mov    rax,QWORD PTR [rsp+0x28]
    0x2c1270c: mov    QWORD PTR [rsp+0x10],rax
    0x2c12711: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c12716: movups XMMWORD PTR [rsp],xmm0
    0x2c1271a: call   1f6a560 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::Message::Slot<GameCore::Unit::Archaeology, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Unit::Archaeology*, void (GameCore::Unit::Archaeology::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1}, void>(GameCore::Message::Slot<GameCore::Unit::Archaeology, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Unit::Archaeology*, void (GameCore::Unit::Archaeology::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))::{lambda(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)#1})@plt>
    0x2c1271f: mov    rax,rbx
    0x2c12722: add    rsp,0x30
    0x2c12726: pop    rbx
    0x2c12727: ret
    */
    xp2::unimplemented(0x2c126f0);
}

// XP2 pending 0x2c957c0
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> Slot(GameCore::Quests::Logic::BaseQuest * object, xp2::Type<"void (GameCore::Quests::Logic::BaseQuest::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::WarTypes, bool)"> method, xp2::Specialization<"GameCore::Quests::Logic::BaseQuest, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::WarTypes, bool">) {
    /* XP2 assembly
    0x2c957c0: push   rbx
    0x2c957c1: sub    rsp,0x30
    0x2c957c5: mov    rbx,rdi
    0x2c957c8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c957cd: mov    QWORD PTR [rsp+0x20],rdx
    0x2c957d2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c957d7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c957dc: mov    QWORD PTR [rsp+0x10],rax
    0x2c957e1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c957e6: movups XMMWORD PTR [rsp],xmm0
    0x2c957ea: call   1e165b0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::BaseQuest, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool>(GameCore::Quests::Logic::BaseQuest*, void (GameCore::Quests::Logic::BaseQuest::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::BaseQuest, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool>(GameCore::Quests::Logic::BaseQuest*, void (GameCore::Quests::Logic::BaseQuest::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool)#1})@plt>
    0x2c957ef: mov    rax,rbx
    0x2c957f2: add    rsp,0x30
    0x2c957f6: pop    rbx
    0x2c957f7: ret
    */
    xp2::unimplemented(0x2c957c0);
}

// XP2 pending 0x2c95870
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *)>"> Slot(GameCore::Quests::Logic::BaseQuest * object, xp2::Type<"void (GameCore::Quests::Logic::BaseQuest::*)(const GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Quests::Logic::BaseQuest, void, const GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2c95870: push   rbx
    0x2c95871: sub    rsp,0x30
    0x2c95875: mov    rbx,rdi
    0x2c95878: mov    QWORD PTR [rsp+0x18],rsi
    0x2c9587d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c95882: mov    QWORD PTR [rsp+0x28],rcx
    0x2c95887: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9588c: mov    QWORD PTR [rsp+0x10],rax
    0x2c95891: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c95896: movups XMMWORD PTR [rsp],xmm0
    0x2c9589a: call   1f95cd0 <std::__1::function<void (GameCore::Player::Instance const*)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::BaseQuest, void, GameCore::Player::Instance const*>(GameCore::Quests::Logic::BaseQuest*, void (GameCore::Quests::Logic::BaseQuest::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::BaseQuest, void, GameCore::Player::Instance const*>(GameCore::Quests::Logic::BaseQuest*, void (GameCore::Quests::Logic::BaseQuest::*)(GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*)#1})@plt>
    0x2c9589f: mov    rax,rbx
    0x2c958a2: add    rsp,0x30
    0x2c958a6: pop    rbx
    0x2c958a7: ret
    */
    xp2::unimplemented(0x2c95870);
}

// XP2 pending 0x2c96310
xp2::Type<"std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>"> Slot(GameCore::Quests::Logic::ClearBarbarianCamp * object, xp2::Type<"void (GameCore::Quests::Logic::ClearBarbarianCamp::*)(GameCore::ImprovementTypes, const GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Quests::Logic::ClearBarbarianCamp, void, GameCore::ImprovementTypes, const GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x2c96310: push   rbx
    0x2c96311: sub    rsp,0x30
    0x2c96315: mov    rbx,rdi
    0x2c96318: mov    QWORD PTR [rsp+0x18],rsi
    0x2c9631d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c96322: mov    QWORD PTR [rsp+0x28],rcx
    0x2c96327: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9632c: mov    QWORD PTR [rsp+0x10],rax
    0x2c96331: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c96336: movups XMMWORD PTR [rsp],xmm0
    0x2c9633a: call   1eff2e0 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::ClearBarbarianCamp, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Quests::Logic::ClearBarbarianCamp*, void (GameCore::Quests::Logic::ClearBarbarianCamp::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::ClearBarbarianCamp, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Quests::Logic::ClearBarbarianCamp*, void (GameCore::Quests::Logic::ClearBarbarianCamp::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1})@plt>
    0x2c9633f: mov    rax,rbx
    0x2c96342: add    rsp,0x30
    0x2c96346: pop    rbx
    0x2c96347: ret
    */
    xp2::unimplemented(0x2c96310);
}

// XP2 pending 0x2c967d0
xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> Slot(GameCore::Quests::Logic::ConvertCapitalToReligion * object, xp2::Type<"void (GameCore::Quests::Logic::ConvertCapitalToReligion::*)(const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)"> method, xp2::Specialization<"GameCore::Quests::Logic::ConvertCapitalToReligion, void, const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2c967d0: push   rbx
    0x2c967d1: sub    rsp,0x30
    0x2c967d5: mov    rbx,rdi
    0x2c967d8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c967dd: mov    QWORD PTR [rsp+0x20],rdx
    0x2c967e2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c967e7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c967ec: mov    QWORD PTR [rsp+0x10],rax
    0x2c967f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c967f6: movups XMMWORD PTR [rsp],xmm0
    0x2c967fa: call   1ea4e00 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::ConvertCapitalToReligion, void, GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::Quests::Logic::ConvertCapitalToReligion*, void (GameCore::Quests::Logic::ConvertCapitalToReligion::*)(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::ConvertCapitalToReligion, void, GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::Quests::Logic::ConvertCapitalToReligion*, void (GameCore::Quests::Logic::ConvertCapitalToReligion::*)(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes))::{lambda(GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)#1})@plt>
    0x2c967ff: mov    rax,rbx
    0x2c96802: add    rsp,0x30
    0x2c96806: pop    rbx
    0x2c96807: ret
    */
    xp2::unimplemented(0x2c967d0);
}

// XP2 pending 0x2c970e0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>"> Slot(GameCore::Quests::Logic::RecruitGreatPersonClass * object, xp2::Type<"void (GameCore::Quests::Logic::RecruitGreatPersonClass::*)(GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)"> method, xp2::Specialization<"GameCore::Quests::Logic::RecruitGreatPersonClass, void, GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int">) {
    /* XP2 assembly
    0x2c970e0: push   rbx
    0x2c970e1: sub    rsp,0x30
    0x2c970e5: mov    rbx,rdi
    0x2c970e8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c970ed: mov    QWORD PTR [rsp+0x20],rdx
    0x2c970f2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c970f7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c970fc: mov    QWORD PTR [rsp+0x10],rax
    0x2c97101: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c97106: movups XMMWORD PTR [rsp],xmm0
    0x2c9710a: call   1f1fd10 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::RecruitGreatPersonClass, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameCore::Quests::Logic::RecruitGreatPersonClass*, void (GameCore::Quests::Logic::RecruitGreatPersonClass::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::RecruitGreatPersonClass, void, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int>(GameCore::Quests::Logic::RecruitGreatPersonClass*, void (GameCore::Quests::Logic::RecruitGreatPersonClass::*)(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int))::{lambda(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)#1})@plt>
    0x2c9710f: mov    rax,rbx
    0x2c97112: add    rsp,0x30
    0x2c97116: pop    rbx
    0x2c97117: ret
    */
    xp2::unimplemented(0x2c970e0);
}

// XP2 pending 0x2c97aa0
xp2::Type<"std::__1::function<void (const GameCore::Player::CityID &, const GameCore::Player::CityID &)>"> Slot(GameCore::Quests::Logic::SendTradeRoute * object, xp2::Type<"void (GameCore::Quests::Logic::SendTradeRoute::*)(const GameCore::Player::CityID &, const GameCore::Player::CityID &)"> method, xp2::Specialization<"GameCore::Quests::Logic::SendTradeRoute, void, const GameCore::Player::CityID &, const GameCore::Player::CityID &">) {
    /* XP2 assembly
    0x2c97aa0: push   rbx
    0x2c97aa1: sub    rsp,0x30
    0x2c97aa5: mov    rbx,rdi
    0x2c97aa8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c97aad: mov    QWORD PTR [rsp+0x20],rdx
    0x2c97ab2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c97ab7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c97abc: mov    QWORD PTR [rsp+0x10],rax
    0x2c97ac1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c97ac6: movups XMMWORD PTR [rsp],xmm0
    0x2c97aca: call   1f20110 <std::__1::function<void (GameCore::Player::CityID const&, GameCore::Player::CityID const&)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::SendTradeRoute, void, GameCore::Player::CityID const&, GameCore::Player::CityID const&>(GameCore::Quests::Logic::SendTradeRoute*, void (GameCore::Quests::Logic::SendTradeRoute::*)(GameCore::Player::CityID const&, GameCore::Player::CityID const&))::{lambda(GameCore::Player::CityID const&, GameCore::Player::CityID const&)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::SendTradeRoute, void, GameCore::Player::CityID const&, GameCore::Player::CityID const&>(GameCore::Quests::Logic::SendTradeRoute*, void (GameCore::Quests::Logic::SendTradeRoute::*)(GameCore::Player::CityID const&, GameCore::Player::CityID const&))::{lambda(GameCore::Player::CityID const&, GameCore::Player::CityID const&)#1})@plt>
    0x2c97acf: mov    rax,rbx
    0x2c97ad2: add    rsp,0x30
    0x2c97ad6: pop    rbx
    0x2c97ad7: ret
    */
    xp2::unimplemented(0x2c97aa0);
}

// XP2 pending 0x2c986f0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> Slot(GameCore::Quests::Logic::TrainUnitType * object, xp2::Type<"void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Unit::Instance *, const GameCore::City::Instance *)"> method, xp2::Specialization<"GameCore::Quests::Logic::TrainUnitType, void, GameCore::Unit::Instance *, const GameCore::City::Instance *">) {
    /* XP2 assembly
    0x2c986f0: push   rbx
    0x2c986f1: sub    rsp,0x30
    0x2c986f5: mov    rbx,rdi
    0x2c986f8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c986fd: mov    QWORD PTR [rsp+0x20],rdx
    0x2c98702: mov    QWORD PTR [rsp+0x28],rcx
    0x2c98707: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9870c: mov    QWORD PTR [rsp+0x10],rax
    0x2c98711: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c98716: movups XMMWORD PTR [rsp],xmm0
    0x2c9871a: call   1e3a7d0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::TrainUnitType, void, GameCore::Unit::Instance*, GameCore::City::Instance const*>(GameCore::Quests::Logic::TrainUnitType*, void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Unit::Instance*, GameCore::City::Instance const*))::{lambda(GameCore::Unit::Instance*, GameCore::City::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::TrainUnitType, void, GameCore::Unit::Instance*, GameCore::City::Instance const*>(GameCore::Quests::Logic::TrainUnitType*, void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Unit::Instance*, GameCore::City::Instance const*))::{lambda(GameCore::Unit::Instance*, GameCore::City::Instance const*)#1})@plt>
    0x2c9871f: mov    rax,rbx
    0x2c98722: add    rsp,0x30
    0x2c98726: pop    rbx
    0x2c98727: ret
    */
    xp2::unimplemented(0x2c986f0);
}

// XP2 pending 0x2c98730
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Quests::Logic::TrainUnitType * object, xp2::Type<"void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Quests::Logic::TrainUnitType, void, GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2c98730: push   rbx
    0x2c98731: sub    rsp,0x30
    0x2c98735: mov    rbx,rdi
    0x2c98738: mov    QWORD PTR [rsp+0x18],rsi
    0x2c9873d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c98742: mov    QWORD PTR [rsp+0x28],rcx
    0x2c98747: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9874c: mov    QWORD PTR [rsp+0x10],rax
    0x2c98751: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c98756: movups XMMWORD PTR [rsp],xmm0
    0x2c9875a: call   1f4c420 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::TrainUnitType, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Quests::Logic::TrainUnitType*, void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::TrainUnitType, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Quests::Logic::TrainUnitType*, void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1})@plt>
    0x2c9875f: mov    rax,rbx
    0x2c98762: add    rsp,0x30
    0x2c98766: pop    rbx
    0x2c98767: ret
    */
    xp2::unimplemented(0x2c98730);
}

// XP2 pending 0x2c98770
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> Slot(GameCore::Quests::Logic::TrainUnitType * object, xp2::Type<"void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Player::Instance *, GameCore::CivicTypes)"> method, xp2::Specialization<"GameCore::Quests::Logic::TrainUnitType, void, GameCore::Player::Instance *, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2c98770: push   rbx
    0x2c98771: sub    rsp,0x30
    0x2c98775: mov    rbx,rdi
    0x2c98778: mov    QWORD PTR [rsp+0x18],rsi
    0x2c9877d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c98782: mov    QWORD PTR [rsp+0x28],rcx
    0x2c98787: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9878c: mov    QWORD PTR [rsp+0x10],rax
    0x2c98791: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c98796: movups XMMWORD PTR [rsp],xmm0
    0x2c9879a: call   1f4e410 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::TrainUnitType, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Quests::Logic::TrainUnitType*, void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::TrainUnitType, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Quests::Logic::TrainUnitType*, void (GameCore::Quests::Logic::TrainUnitType::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1})@plt>
    0x2c9879f: mov    rax,rbx
    0x2c987a2: add    rsp,0x30
    0x2c987a6: pop    rbx
    0x2c987a7: ret
    */
    xp2::unimplemented(0x2c98770);
}

// XP2 pending 0x2c99450
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> Slot(GameCore::Quests::Logic::TriggerCivicBoost * object, xp2::Type<"void (GameCore::Quests::Logic::TriggerCivicBoost::*)(GameCore::Player::Instance *, GameCore::CivicTypes)"> method, xp2::Specialization<"GameCore::Quests::Logic::TriggerCivicBoost, void, GameCore::Player::Instance *, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2c99450: push   rbx
    0x2c99451: sub    rsp,0x30
    0x2c99455: mov    rbx,rdi
    0x2c99458: mov    QWORD PTR [rsp+0x18],rsi
    0x2c9945d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c99462: mov    QWORD PTR [rsp+0x28],rcx
    0x2c99467: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9946c: mov    QWORD PTR [rsp+0x10],rax
    0x2c99471: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c99476: movups XMMWORD PTR [rsp],xmm0
    0x2c9947a: call   1e406d0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::TriggerCivicBoost, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Quests::Logic::TriggerCivicBoost*, void (GameCore::Quests::Logic::TriggerCivicBoost::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::TriggerCivicBoost, void, GameCore::Player::Instance*, GameCore::CivicTypes>(GameCore::Quests::Logic::TriggerCivicBoost*, void (GameCore::Quests::Logic::TriggerCivicBoost::*)(GameCore::Player::Instance*, GameCore::CivicTypes))::{lambda(GameCore::Player::Instance*, GameCore::CivicTypes)#1})@plt>
    0x2c9947f: mov    rax,rbx
    0x2c99482: add    rsp,0x30
    0x2c99486: pop    rbx
    0x2c99487: ret
    */
    xp2::unimplemented(0x2c99450);
}

// XP2 pending 0x2c99db0
xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> Slot(GameCore::Quests::Logic::TriggerTechBoost * object, xp2::Type<"void (GameCore::Quests::Logic::TriggerTechBoost::*)(GameCore::Player::Instance *, GameCore::TechTypes)"> method, xp2::Specialization<"GameCore::Quests::Logic::TriggerTechBoost, void, GameCore::Player::Instance *, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2c99db0: push   rbx
    0x2c99db1: sub    rsp,0x30
    0x2c99db5: mov    rbx,rdi
    0x2c99db8: mov    QWORD PTR [rsp+0x18],rsi
    0x2c99dbd: mov    QWORD PTR [rsp+0x20],rdx
    0x2c99dc2: mov    QWORD PTR [rsp+0x28],rcx
    0x2c99dc7: mov    rax,QWORD PTR [rsp+0x28]
    0x2c99dcc: mov    QWORD PTR [rsp+0x10],rax
    0x2c99dd1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c99dd6: movups XMMWORD PTR [rsp],xmm0
    0x2c99dda: call   1e03970 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::TriggerTechBoost, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Quests::Logic::TriggerTechBoost*, void (GameCore::Quests::Logic::TriggerTechBoost::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::TriggerTechBoost, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Quests::Logic::TriggerTechBoost*, void (GameCore::Quests::Logic::TriggerTechBoost::*)(GameCore::Player::Instance*, GameCore::TechTypes))::{lambda(GameCore::Player::Instance*, GameCore::TechTypes)#1})@plt>
    0x2c99ddf: mov    rax,rbx
    0x2c99de2: add    rsp,0x30
    0x2c99de6: pop    rbx
    0x2c99de7: ret
    */
    xp2::unimplemented(0x2c99db0);
}

// XP2 pending 0x2c9a650
xp2::Type<"std::__1::function<void (GameCore::District::Instance *, bool)>"> Slot(GameCore::Quests::Logic::ZoneDistrictType * object, xp2::Type<"void (GameCore::Quests::Logic::ZoneDistrictType::*)(GameCore::District::Instance *, bool)"> method, xp2::Specialization<"GameCore::Quests::Logic::ZoneDistrictType, void, GameCore::District::Instance *, bool">) {
    /* XP2 assembly
    0x2c9a650: push   rbx
    0x2c9a651: sub    rsp,0x30
    0x2c9a655: mov    rbx,rdi
    0x2c9a658: mov    QWORD PTR [rsp+0x18],rsi
    0x2c9a65d: mov    QWORD PTR [rsp+0x20],rdx
    0x2c9a662: mov    QWORD PTR [rsp+0x28],rcx
    0x2c9a667: mov    rax,QWORD PTR [rsp+0x28]
    0x2c9a66c: mov    QWORD PTR [rsp+0x10],rax
    0x2c9a671: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2c9a676: movups XMMWORD PTR [rsp],xmm0
    0x2c9a67a: call   1f8f6b0 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::Message::Slot<GameCore::Quests::Logic::ZoneDistrictType, void, GameCore::District::Instance*, bool>(GameCore::Quests::Logic::ZoneDistrictType*, void (GameCore::Quests::Logic::ZoneDistrictType::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1}, void>(GameCore::Message::Slot<GameCore::Quests::Logic::ZoneDistrictType, void, GameCore::District::Instance*, bool>(GameCore::Quests::Logic::ZoneDistrictType*, void (GameCore::Quests::Logic::ZoneDistrictType::*)(GameCore::District::Instance*, bool))::{lambda(GameCore::District::Instance*, bool)#1})@plt>
    0x2c9a67f: mov    rax,rbx
    0x2c9a682: add    rsp,0x30
    0x2c9a686: pop    rbx
    0x2c9a687: ret
    */
    xp2::unimplemented(0x2c9a650);
}

// XP2 pending 0x2d1bf80
xp2::Type<"std::__1::function<void (GameCore::Configuration::MapSourceTypes)>"> Slot(GameCore::Map::Territory::Builder * object, xp2::Type<"void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes)"> method, xp2::Specialization<"GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes">) {
    /* XP2 assembly
    0x2d1bf80: push   rbx
    0x2d1bf81: sub    rsp,0x30
    0x2d1bf85: mov    rbx,rdi
    0x2d1bf88: mov    QWORD PTR [rsp+0x18],rsi
    0x2d1bf8d: mov    QWORD PTR [rsp+0x20],rdx
    0x2d1bf92: mov    QWORD PTR [rsp+0x28],rcx
    0x2d1bf97: mov    rax,QWORD PTR [rsp+0x28]
    0x2d1bf9c: mov    QWORD PTR [rsp+0x10],rax
    0x2d1bfa1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2d1bfa6: movups XMMWORD PTR [rsp],xmm0
    0x2d1bfaa: call   1ec2810 <std::__1::function<void (GameCore::Configuration::MapSourceTypes)>::function<GameCore::Message::Slot<GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes>(GameCore::Map::Territory::Builder*, void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes))::{lambda(GameCore::Configuration::MapSourceTypes)#1}, void>(GameCore::Message::Slot<GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes>(GameCore::Map::Territory::Builder*, void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes))::{lambda(GameCore::Configuration::MapSourceTypes)#1})@plt>
    0x2d1bfaf: mov    rax,rbx
    0x2d1bfb2: add    rsp,0x30
    0x2d1bfb6: pop    rbx
    0x2d1bfb7: ret
    */
    xp2::unimplemented(0x2d1bf80);
}

// XP2 pending 0x2dce950
xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(const GameCore::Governor::Instance *)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, const GameCore::Governor::Instance *">) {
    /* XP2 assembly
    0x2dce950: push   rbx
    0x2dce951: sub    rsp,0x30
    0x2dce955: mov    rbx,rdi
    0x2dce958: mov    QWORD PTR [rsp+0x18],rsi
    0x2dce95d: mov    QWORD PTR [rsp+0x20],rdx
    0x2dce962: mov    QWORD PTR [rsp+0x28],rcx
    0x2dce967: mov    rax,QWORD PTR [rsp+0x28]
    0x2dce96c: mov    QWORD PTR [rsp+0x10],rax
    0x2dce971: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dce976: movups XMMWORD PTR [rsp],xmm0
    0x2dce97a: call   1f95280 <std::__1::function<void (GameCore::Governor::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Governor::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Governor::Instance const*))::{lambda(GameCore::Governor::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Governor::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Governor::Instance const*))::{lambda(GameCore::Governor::Instance const*)#1})@plt>
    0x2dce97f: mov    rax,rbx
    0x2dce982: add    rsp,0x30
    0x2dce986: pop    rbx
    0x2dce987: ret
    */
    xp2::unimplemented(0x2dce950);
}

// XP2 pending 0x2dce990
xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(GameCore::EraTypes, GameCore::EraTypes)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, GameCore::EraTypes, GameCore::EraTypes">) {
    /* XP2 assembly
    0x2dce990: push   rbx
    0x2dce991: sub    rsp,0x30
    0x2dce995: mov    rbx,rdi
    0x2dce998: mov    QWORD PTR [rsp+0x18],rsi
    0x2dce99d: mov    QWORD PTR [rsp+0x20],rdx
    0x2dce9a2: mov    QWORD PTR [rsp+0x28],rcx
    0x2dce9a7: mov    rax,QWORD PTR [rsp+0x28]
    0x2dce9ac: mov    QWORD PTR [rsp+0x10],rax
    0x2dce9b1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dce9b6: movups XMMWORD PTR [rsp],xmm0
    0x2dce9ba: call   1e26c40 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::EraTypes, GameCore::EraTypes)#1})@plt>
    0x2dce9bf: mov    rax,rbx
    0x2dce9c2: add    rsp,0x30
    0x2dce9c6: pop    rbx
    0x2dce9c7: ret
    */
    xp2::unimplemented(0x2dce990);
}

// XP2 pending 0x2dce9d0
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord">) {
    /* XP2 assembly
    0x2dce9d0: push   rbx
    0x2dce9d1: sub    rsp,0x30
    0x2dce9d5: mov    rbx,rdi
    0x2dce9d8: mov    QWORD PTR [rsp+0x18],rsi
    0x2dce9dd: mov    QWORD PTR [rsp+0x20],rdx
    0x2dce9e2: mov    QWORD PTR [rsp+0x28],rcx
    0x2dce9e7: mov    rax,QWORD PTR [rsp+0x28]
    0x2dce9ec: mov    QWORD PTR [rsp+0x10],rax
    0x2dce9f1: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dce9f6: movups XMMWORD PTR [rsp],xmm0
    0x2dce9fa: call   1e97350 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord))::{lambda(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)#1})@plt>
    0x2dce9ff: mov    rax,rbx
    0x2dcea02: add    rsp,0x30
    0x2dcea06: pop    rbx
    0x2dcea07: ret
    */
    xp2::unimplemented(0x2dce9d0);
}

// XP2 pending 0x2dcea10
xp2::Type<"std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(GameCore::ImprovementTypes, const GameCore::Unit::Instance *)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, GameCore::ImprovementTypes, const GameCore::Unit::Instance *">) {
    /* XP2 assembly
    0x2dcea10: push   rbx
    0x2dcea11: sub    rsp,0x30
    0x2dcea15: mov    rbx,rdi
    0x2dcea18: mov    QWORD PTR [rsp+0x18],rsi
    0x2dcea1d: mov    QWORD PTR [rsp+0x20],rdx
    0x2dcea22: mov    QWORD PTR [rsp+0x28],rcx
    0x2dcea27: mov    rax,QWORD PTR [rsp+0x28]
    0x2dcea2c: mov    QWORD PTR [rsp+0x10],rax
    0x2dcea31: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dcea36: movups XMMWORD PTR [rsp],xmm0
    0x2dcea3a: call   1e3fe30 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::ImprovementTypes, GameCore::Unit::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::ImprovementTypes, GameCore::Unit::Instance const*))::{lambda(GameCore::ImprovementTypes, GameCore::Unit::Instance const*)#1})@plt>
    0x2dcea3f: mov    rax,rbx
    0x2dcea42: add    rsp,0x30
    0x2dcea46: pop    rbx
    0x2dcea47: ret
    */
    xp2::unimplemented(0x2dcea10);
}

// XP2 pending 0x2dcea50
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool">) {
    /* XP2 assembly
    0x2dcea50: push   rbx
    0x2dcea51: sub    rsp,0x30
    0x2dcea55: mov    rbx,rdi
    0x2dcea58: mov    QWORD PTR [rsp+0x18],rsi
    0x2dcea5d: mov    QWORD PTR [rsp+0x20],rdx
    0x2dcea62: mov    QWORD PTR [rsp+0x28],rcx
    0x2dcea67: mov    rax,QWORD PTR [rsp+0x28]
    0x2dcea6c: mov    QWORD PTR [rsp+0x10],rax
    0x2dcea71: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dcea76: movups XMMWORD PTR [rsp],xmm0
    0x2dcea7a: call   1e295a0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, int, GameCore::PlayerTypes, bool)#1})@plt>
    0x2dcea7f: mov    rax,rbx
    0x2dcea82: add    rsp,0x30
    0x2dcea86: pop    rbx
    0x2dcea87: ret
    */
    xp2::unimplemented(0x2dcea50);
}

// XP2 pending 0x2dceb00
xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(const GameCore::Unit::Instance *, GameCore::GoodyHutTypes)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, const GameCore::Unit::Instance *, GameCore::GoodyHutTypes">) {
    /* XP2 assembly
    0x2dceb00: push   rbx
    0x2dceb01: sub    rsp,0x30
    0x2dceb05: mov    rbx,rdi
    0x2dceb08: mov    QWORD PTR [rsp+0x18],rsi
    0x2dceb0d: mov    QWORD PTR [rsp+0x20],rdx
    0x2dceb12: mov    QWORD PTR [rsp+0x28],rcx
    0x2dceb17: mov    rax,QWORD PTR [rsp+0x28]
    0x2dceb1c: mov    QWORD PTR [rsp+0x10],rax
    0x2dceb21: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dceb26: movups XMMWORD PTR [rsp],xmm0
    0x2dceb2a: call   1f31680 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Unit::Instance const*, GameCore::GoodyHutTypes>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Unit::Instance const*, GameCore::GoodyHutTypes>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes))::{lambda(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)#1})@plt>
    0x2dceb2f: mov    rax,rbx
    0x2dceb32: add    rsp,0x30
    0x2dceb36: pop    rbx
    0x2dceb37: ret
    */
    xp2::unimplemented(0x2dceb00);
}

// XP2 pending 0x2dceb40
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>"> Slot(GameCore::Game::SecretSocietyManager * object, xp2::Type<"void (GameCore::Game::SecretSocietyManager::*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *)"> method, xp2::Specialization<"GameCore::Game::SecretSocietyManager, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *">) {
    /* XP2 assembly
    0x2dceb40: push   rbx
    0x2dceb41: sub    rsp,0x30
    0x2dceb45: mov    rbx,rdi
    0x2dceb48: mov    QWORD PTR [rsp+0x18],rsi
    0x2dceb4d: mov    QWORD PTR [rsp+0x20],rdx
    0x2dceb52: mov    QWORD PTR [rsp+0x28],rcx
    0x2dceb57: mov    rax,QWORD PTR [rsp+0x28]
    0x2dceb5c: mov    QWORD PTR [rsp+0x10],rax
    0x2dceb61: movups xmm0,XMMWORD PTR [rsp+0x18]
    0x2dceb66: movups XMMWORD PTR [rsp],xmm0
    0x2dceb6a: call   1f671c0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::function<GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*)#1}, void>(GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*)#1})@plt>
    0x2dceb6f: mov    rax,rbx
    0x2dceb72: add    rsp,0x30
    0x2dceb76: pop    rbx
    0x2dceb77: ret
    */
    xp2::unimplemented(0x2dceb40);
}

} // namespace xp2::GameCore::Message

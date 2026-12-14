#include "xp2/GameCore/Game/Climate/Manager.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x296b120
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x296b120: push   rbp
    0x296b121: push   r15
    0x296b123: push   r14
    0x296b125: push   r13
    0x296b127: push   r12
    0x296b129: push   rbx
    0x296b12a: sub    rsp,0xa8
    0x296b131: mov    r14,rdi
    0x296b134: cmp    esi,0x1
    0x296b137: jne    296b41a
    0x296b13d: add    r14,0xb0
    0x296b144: mov    rdi,r14
    0x296b147: call   1e61150 <GameCore::Game::Climate::ClimateDataHandler::EditValues()@plt>
    0x296b14c: mov    rbp,rax
    0x296b14f: add    rbp,0x2a0
    0x296b156: mov    rdi,rbp
    0x296b159: call   1e5c160 <eastl::vector<GameCore::StormID, eastl::allocator>::begin()@plt>
    0x296b15e: mov    rbx,rax
    0x296b161: mov    rdi,rbp
    0x296b164: call   1f4ac10 <eastl::vector<GameCore::StormID, eastl::allocator>::end()@plt>
    0x296b169: mov    r15,rax
    0x296b16c: cmp    rbx,r15
    0x296b16f: je     296b2b0
    0x296b175: lea    r12,[rsp+0x18]
    0x296b17a: lea    r13,[rsp+0xa0]
    0x296b182: mov    QWORD PTR [rsp+0x20],r14
    0x296b187: mov    QWORD PTR [rsp+0x8],r15
    0x296b18c: nop    DWORD PTR [rax+0x0]
    0x296b190: mov    rdi,r12
    0x296b193: mov    rsi,rbx
    0x296b196: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x296b19b: mov    rax,QWORD PTR [r14]
    0x296b19e: mov    rbp,QWORD PTR [rax-0x38]
    0x296b1a2: add    rbp,r14
    0x296b1a5: mov    rdi,r13
    0x296b1a8: mov    rsi,r12
    0x296b1ab: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x296b1b0: mov    rdi,rbp
    0x296b1b3: mov    rsi,r13
    0x296b1b6: call   1e26e70 <GameCore::Game::Climate::StormModel::GetStormByID(GameCore::StormID) const@plt>
    0x296b1bb: mov    rbp,rax
    0x296b1be: test   rbp,rbp
    0x296b1c1: je     296b2a3
    0x296b1c7: mov    esi,0x13b135e4
    0x296b1cc: lea    rdi,[rsp+0x30]
    0x296b1d1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x296b1d6: mov    rdi,r12
    0x296b1d9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x296b1de: mov    esi,0x57c6ed
    0x296b1e3: lea    rdi,[rsp+0x78]
    0x296b1e8: mov    edx,eax
    0x296b1ea: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x296b1ef: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x296b1f4: mov    edx,DWORD PTR [rbp+0xc]
    0x296b1f7: lea    rdi,[rsp+0x10]
    0x296b1fc: mov    rsi,rax
    0x296b1ff: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x296b204: mov    esi,0x8c468e3c
    0x296b209: lea    rdi,[rsp+0x58]
    0x296b20e: lea    rdx,[rsp+0x10]
    0x296b213: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x296b218: mov    r15,r12
    0x296b21b: mov    r12,r13
    0x296b21e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x296b223: mov    rdi,rax
    0x296b226: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x296b22b: mov    r13,rax
    0x296b22e: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x296b233: mov    rdi,r13
    0x296b236: mov    esi,eax
    0x296b238: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x296b23d: mov    esi,DWORD PTR [rbp+0xc]
    0x296b240: mov    rdi,rax
    0x296b243: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x296b248: mov    esi,0xd6fcf3e4
    0x296b24d: lea    rdi,[rsp+0x38]
    0x296b252: mov    edx,eax
    0x296b254: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x296b259: mov    rdi,QWORD PTR [rsp+0x30]
    0x296b25e: lea    r13,[rsp+0x78]
    0x296b263: mov    rsi,r13
    0x296b266: lea    rbp,[rsp+0x58]
    0x296b26b: mov    rdx,rbp
    0x296b26e: lea    r14,[rsp+0x38]
    0x296b273: mov    rcx,r14
    0x296b276: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x296b27b: mov    rdi,r14
    0x296b27e: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b283: mov    rdi,rbp
    0x296b286: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b28b: mov    rdi,r13
    0x296b28e: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b293: mov    r13,r12
    0x296b296: mov    r12,r15
    0x296b299: mov    r15,QWORD PTR [rsp+0x8]
    0x296b29e: mov    r14,QWORD PTR [rsp+0x20]
    0x296b2a3: add    rbx,0x8
    0x296b2a7: cmp    r15,rbx
    0x296b2aa: jne    296b190
    0x296b2b0: mov    rdi,r14
    0x296b2b3: call   1e61150 <GameCore::Game::Climate::ClimateDataHandler::EditValues()@plt>
    0x296b2b8: mov    rbp,rax
    0x296b2bb: add    rbp,0x2f0
    0x296b2c2: mov    rdi,rbp
    0x296b2c5: call   1f77ff0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::begin()@plt>
    0x296b2ca: mov    rbx,rax
    0x296b2cd: mov    rdi,rbp
    0x296b2d0: call   1e580f0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::end()@plt>
    0x296b2d5: mov    r15,rax
    0x296b2d8: cmp    rbx,r15
    0x296b2db: je     296b41a
    0x296b2e1: lea    r12,[rsp+0x18]
    0x296b2e6: lea    r13,[rsp+0x98]
    0x296b2ee: mov    QWORD PTR [rsp+0x8],r15
    0x296b2f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x296b300: mov    rdi,r12
    0x296b303: mov    rsi,rbx
    0x296b306: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296b30b: mov    rax,QWORD PTR [r14]
    0x296b30e: mov    rbp,QWORD PTR [rax-0x40]
    0x296b312: add    rbp,r14
    0x296b315: mov    rdi,r13
    0x296b318: mov    rsi,r12
    0x296b31b: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296b320: mov    rdi,rbp
    0x296b323: mov    rsi,r13
    0x296b326: call   1f87be0 <GameCore::Game::Climate::DroughtModel::GetDroughtByID(GameCore::DroughtID) const@plt>
    0x296b32b: mov    rbp,rax
    0x296b32e: test   rbp,rbp
    0x296b331: je     296b40d
    0x296b337: mov    esi,0x7f2abd3
    0x296b33c: lea    rdi,[rsp+0x28]
    0x296b341: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x296b346: mov    rdi,r12
    0x296b349: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x296b34e: mov    esi,0x57c6ed
    0x296b353: lea    rdi,[rsp+0x78]
    0x296b358: mov    edx,eax
    0x296b35a: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x296b35f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x296b364: mov    edx,DWORD PTR [rbp+0x10]
    0x296b367: lea    rdi,[rsp+0x10]
    0x296b36c: mov    rsi,rax
    0x296b36f: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x296b374: mov    esi,0x8c468e3c
    0x296b379: lea    rdi,[rsp+0x58]
    0x296b37e: lea    rdx,[rsp+0x10]
    0x296b383: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x296b388: mov    r12,r13
    0x296b38b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x296b390: mov    rdi,rax
    0x296b393: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x296b398: mov    r13,rax
    0x296b39b: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x296b3a0: mov    rdi,r13
    0x296b3a3: mov    esi,eax
    0x296b3a5: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x296b3aa: mov    esi,DWORD PTR [rbp+0x10]
    0x296b3ad: mov    rdi,rax
    0x296b3b0: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x296b3b5: mov    esi,0xd6fcf3e4
    0x296b3ba: lea    rdi,[rsp+0x38]
    0x296b3bf: mov    edx,eax
    0x296b3c1: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x296b3c6: mov    rdi,QWORD PTR [rsp+0x28]
    0x296b3cb: lea    r13,[rsp+0x78]
    0x296b3d0: mov    rsi,r13
    0x296b3d3: lea    rbp,[rsp+0x58]
    0x296b3d8: mov    rdx,rbp
    0x296b3db: lea    r15,[rsp+0x38]
    0x296b3e0: mov    rcx,r15
    0x296b3e3: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x296b3e8: mov    rdi,r15
    0x296b3eb: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b3f0: mov    rdi,rbp
    0x296b3f3: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b3f8: mov    rdi,r13
    0x296b3fb: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b400: mov    r13,r12
    0x296b403: lea    r12,[rsp+0x18]
    0x296b408: mov    r15,QWORD PTR [rsp+0x8]
    0x296b40d: add    rbx,0x8
    0x296b411: cmp    r15,rbx
    0x296b414: jne    296b300
    0x296b41a: mov    al,0x1
    0x296b41c: add    rsp,0xa8
    0x296b423: pop    rbx
    0x296b424: pop    r12
    0x296b426: pop    r13
    0x296b428: pop    r14
    0x296b42a: pop    r15
    0x296b42c: pop    rbp
    0x296b42d: ret
    0x296b42e: jmp    296b430
    0x296b430: mov    rbx,rax
    0x296b433: lea    rdi,[rsp+0x38]
    0x296b438: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b43d: jmp    296b44e
    0x296b43f: mov    rbx,rax
    0x296b442: jmp    296b458
    0x296b444: jmp    296b44b
    0x296b446: mov    rbx,rax
    0x296b449: jmp    296b458
    0x296b44b: mov    rbx,rax
    0x296b44e: lea    rdi,[rsp+0x58]
    0x296b453: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b458: lea    rdi,[rsp+0x78]
    0x296b45d: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b462: mov    rdi,rbx
    0x296b465: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x296b120);
}

// XP2 pending 0x29718e0
bool Manager::IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const {
    /* XP2 assembly
    0x29718e0: mov    esi,DWORD PTR [rsi]
    0x29718e2: jmp    1ee74b0 <GameCore::Game::Climate::Manager::IsFeatureValid(GameCore::RandomEventTypes, GameCore::FeatureTypes) const@plt>
    */
    xp2::unimplemented(0x29718e0);
}

// XP2 pending 0x29719e0
String::Basic Manager::GetDirectionString(GameCore::DirectionTypes eDirection) {
    /* XP2 assembly
    0x29719e0: push   rbx
    0x29719e1: mov    rbx,rdi
    0x29719e4: cmp    edx,0x5
    0x29719e7: ja     2971a04
    0x29719e9: mov    eax,edx
    0x29719eb: lea    rcx,[rip+0x5c45ae]        # 2f35fa0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x130>
    0x29719f2: movsxd rax,DWORD PTR [rcx+rax*4]
    0x29719f6: add    rax,rcx
    0x29719f9: jmp    rax
    0x29719fb: lea    rsi,[rip+0x5c53ec]        # 2f36dee <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5ae>
    0x2971a02: jmp    2971a38
    0x2971a04: lea    rsi,[rip+0x48b347]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2971a0b: jmp    2971a38
    0x2971a0d: lea    rsi,[rip+0x5c53f3]        # 2f36e07 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5c7>
    0x2971a14: jmp    2971a38
    0x2971a16: lea    rsi,[rip+0x5c53fd]        # 2f36e1a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5da>
    0x2971a1d: jmp    2971a38
    0x2971a1f: lea    rsi,[rip+0x5c540d]        # 2f36e33 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5f3>
    0x2971a26: jmp    2971a38
    0x2971a28: lea    rsi,[rip+0x5c541d]        # 2f36e4c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x60c>
    0x2971a2f: jmp    2971a38
    0x2971a31: lea    rsi,[rip+0x5c5427]        # 2f36e5f <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x61f>
    0x2971a38: mov    rdi,rbx
    0x2971a3b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2971a40: mov    rax,rbx
    0x2971a43: pop    rbx
    0x2971a44: ret
    */
    xp2::unimplemented(0x29719e0);
}

} // namespace xp2::GameCore::Game::Climate

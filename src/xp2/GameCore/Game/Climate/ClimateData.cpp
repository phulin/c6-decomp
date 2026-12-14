#include "xp2/GameCore/Game/Climate/ClimateData.hpp"
#include "xp2/GameCore/DroughtID.hpp"
#include "xp2/GameCore/OneOffID.hpp"
#include "xp2/GameCore/StormID.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2967d70
ClimateData::ClimateData(xp2::Type<"FAutoArchive"> & kParentArchive) {
    /* XP2 assembly
    0x2967d70: push   rbp
    0x2967d71: push   r15
    0x2967d73: push   r14
    0x2967d75: push   r13
    0x2967d77: push   r12
    0x2967d79: push   rbx
    0x2967d7a: sub    rsp,0xd8
    0x2967d81: mov    r15,rsi
    0x2967d84: mov    rbx,rdi
    0x2967d87: lea    rsi,[rip+0x5ceb4b]        # 2f368d9 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x99>
    0x2967d8e: lea    rbp,[rsp+0x10]
    0x2967d93: mov    rdi,rbp
    0x2967d96: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967d9b: mov    rdi,rbx
    0x2967d9e: mov    rsi,rbp
    0x2967da1: mov    rdx,r15
    0x2967da4: call   1eb9c50 <FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967da9: lea    rdi,[rsp+0x10]
    0x2967dae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967db3: lea    rsi,[rip+0x5ceb34]        # 2f368ee <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xae>
    0x2967dba: lea    rdi,[rsp+0x10]
    0x2967dbf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967dc4: lea    r14,[rbx+0x30]
    0x2967dc8: lea    rsi,[rsp+0x10]
    0x2967dcd: mov    rdi,r14
    0x2967dd0: mov    rdx,r15
    0x2967dd3: call   1f09330 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967dd8: lea    rdi,[rsp+0x10]
    0x2967ddd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967de2: lea    rsi,[rip+0x5ceb17]        # 2f36900 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xc0>
    0x2967de9: lea    rdi,[rsp+0x10]
    0x2967dee: mov    QWORD PTR [rsp+0xd0],r14
    0x2967df6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967dfb: lea    r12,[rbx+0x60]
    0x2967dff: lea    rsi,[rsp+0x10]
    0x2967e04: mov    rdi,r12
    0x2967e07: mov    rdx,r15
    0x2967e0a: call   1e05d50 <FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967e0f: lea    rdi,[rsp+0x10]
    0x2967e14: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967e19: lea    rsi,[rip+0x5ceaf5]        # 2f36915 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xd5>
    0x2967e20: lea    rdi,[rsp+0x10]
    0x2967e25: mov    QWORD PTR [rsp+0xc8],r12
    0x2967e2d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967e32: lea    r13,[rbx+0x90]
    0x2967e39: lea    rsi,[rsp+0x10]
    0x2967e3e: mov    rdi,r13
    0x2967e41: mov    rdx,r15
    0x2967e44: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967e49: lea    rdi,[rsp+0x10]
    0x2967e4e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967e53: lea    rsi,[rip+0x5ceae0]        # 2f3693a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xfa>
    0x2967e5a: lea    rdi,[rsp+0x10]
    0x2967e5f: mov    QWORD PTR [rsp+0xc0],r13
    0x2967e67: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967e6c: lea    rbp,[rbx+0xa8]
    0x2967e73: lea    rsi,[rsp+0x10]
    0x2967e78: mov    rdi,rbp
    0x2967e7b: mov    rdx,r15
    0x2967e7e: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967e83: lea    rdi,[rsp+0x10]
    0x2967e88: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967e8d: lea    rsi,[rip+0x5ceac6]        # 2f3695a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x11a>
    0x2967e94: lea    rdi,[rsp+0x10]
    0x2967e99: mov    QWORD PTR [rsp+0xb8],rbp
    0x2967ea1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967ea6: lea    rdi,[rbx+0xc0]
    0x2967ead: lea    rsi,[rsp+0x10]
    0x2967eb2: mov    QWORD PTR [rsp+0xb0],rdi
    0x2967eba: mov    rdx,r15
    0x2967ebd: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967ec2: lea    rdi,[rsp+0x10]
    0x2967ec7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967ecc: lea    rsi,[rip+0x5cea97]        # 2f3696a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x12a>
    0x2967ed3: lea    rdi,[rsp+0x10]
    0x2967ed8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967edd: lea    rdi,[rbx+0xd8]
    0x2967ee4: lea    rsi,[rsp+0x10]
    0x2967ee9: mov    QWORD PTR [rsp+0xa8],rdi
    0x2967ef1: mov    rdx,r15
    0x2967ef4: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967ef9: lea    rdi,[rsp+0x10]
    0x2967efe: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967f03: lea    rsi,[rip+0x5cea72]        # 2f3697c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x13c>
    0x2967f0a: lea    rdi,[rsp+0x10]
    0x2967f0f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967f14: lea    rdi,[rbx+0xf0]
    0x2967f1b: lea    rsi,[rsp+0x10]
    0x2967f20: mov    QWORD PTR [rsp+0xa0],rdi
    0x2967f28: mov    rdx,r15
    0x2967f2b: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967f30: lea    rdi,[rsp+0x10]
    0x2967f35: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967f3a: lea    rsi,[rip+0x5cea51]        # 2f36992 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x152>
    0x2967f41: lea    rdi,[rsp+0x10]
    0x2967f46: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967f4b: lea    rdi,[rbx+0x108]
    0x2967f52: lea    rsi,[rsp+0x10]
    0x2967f57: mov    QWORD PTR [rsp+0x98],rdi
    0x2967f5f: mov    rdx,r15
    0x2967f62: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967f67: lea    rdi,[rsp+0x10]
    0x2967f6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967f71: lea    rsi,[rip+0x5cea37]        # 2f369af <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x16f>
    0x2967f78: lea    rdi,[rsp+0x10]
    0x2967f7d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967f82: lea    rdi,[rbx+0x120]
    0x2967f89: lea    rsi,[rsp+0x10]
    0x2967f8e: mov    QWORD PTR [rsp+0x90],rdi
    0x2967f96: mov    rdx,r15
    0x2967f99: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967f9e: lea    rdi,[rsp+0x10]
    0x2967fa3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967fa8: lea    rsi,[rip+0x5cea21]        # 2f369d0 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x190>
    0x2967faf: lea    rdi,[rsp+0x10]
    0x2967fb4: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967fb9: lea    rdi,[rbx+0x138]
    0x2967fc0: lea    rsi,[rsp+0x10]
    0x2967fc5: mov    QWORD PTR [rsp+0x88],rdi
    0x2967fcd: mov    rdx,r15
    0x2967fd0: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967fd5: lea    rdi,[rsp+0x10]
    0x2967fda: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967fdf: lea    rsi,[rip+0x5cea02]        # 2f369e8 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1a8>
    0x2967fe6: lea    rdi,[rsp+0x10]
    0x2967feb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967ff0: lea    rdi,[rbx+0x150]
    0x2967ff7: lea    rsi,[rsp+0x10]
    0x2967ffc: mov    QWORD PTR [rsp+0x80],rdi
    0x2968004: mov    rdx,r15
    0x2968007: call   1e44f20 <FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x296800c: lea    rdi,[rsp+0x10]
    0x2968011: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968016: lea    rsi,[rip+0x5ce9e0]        # 2f369fd <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1bd>
    0x296801d: lea    rdi,[rsp+0x10]
    0x2968022: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2968027: lea    rdi,[rbx+0x168]
    0x296802e: lea    rsi,[rsp+0x10]
    0x2968033: mov    QWORD PTR [rsp+0x78],rdi
    0x2968038: mov    rdx,r15
    0x296803b: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968040: lea    rdi,[rsp+0x10]
    0x2968045: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296804a: lea    rsi,[rip+0x5ce9c0]        # 2f36a11 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1d1>
    0x2968051: lea    rdi,[rsp+0x10]
    0x2968056: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296805b: lea    rdi,[rbx+0x180]
    0x2968062: lea    rsi,[rsp+0x10]
    0x2968067: mov    QWORD PTR [rsp+0x70],rdi
    0x296806c: mov    rdx,r15
    0x296806f: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968074: lea    rdi,[rsp+0x10]
    0x2968079: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296807e: lea    rsi,[rip+0x5ce9a5]        # 2f36a2a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1ea>
    0x2968085: lea    rdi,[rsp+0x10]
    0x296808a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296808f: lea    rdi,[rbx+0x198]
    0x2968096: lea    rsi,[rsp+0x10]
    0x296809b: mov    QWORD PTR [rsp+0x68],rdi
    0x29680a0: mov    rdx,r15
    0x29680a3: call   1e8ebe0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29680a8: lea    rdi,[rsp+0x10]
    0x29680ad: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29680b2: lea    rsi,[rip+0x5ce987]        # 2f36a40 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x200>
    0x29680b9: lea    rdi,[rsp+0x10]
    0x29680be: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29680c3: lea    rdi,[rbx+0x1b0]
    0x29680ca: lea    rsi,[rsp+0x10]
    0x29680cf: mov    QWORD PTR [rsp+0x60],rdi
    0x29680d4: mov    rdx,r15
    0x29680d7: call   1e8ebe0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29680dc: lea    rdi,[rsp+0x10]
    0x29680e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29680e6: lea    rsi,[rip+0x5ce969]        # 2f36a56 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x216>
    0x29680ed: lea    rdi,[rsp+0x10]
    0x29680f2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29680f7: lea    rdi,[rbx+0x1c8]
    0x29680fe: lea    rsi,[rsp+0x10]
    0x2968103: mov    QWORD PTR [rsp+0x58],rdi
    0x2968108: mov    rdx,r15
    0x296810b: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968110: lea    rdi,[rsp+0x10]
    0x2968115: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296811a: lea    rsi,[rip+0x5ce94f]        # 2f36a70 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x230>
    0x2968121: lea    rdi,[rsp+0x10]
    0x2968126: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296812b: lea    rdi,[rbx+0x1e0]
    0x2968132: lea    rsi,[rsp+0x10]
    0x2968137: mov    QWORD PTR [rsp+0x50],rdi
    0x296813c: mov    rdx,r15
    0x296813f: call   1f09330 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968144: lea    rdi,[rsp+0x10]
    0x2968149: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296814e: lea    rsi,[rip+0x5ce933]        # 2f36a88 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x248>
    0x2968155: lea    rdi,[rsp+0x10]
    0x296815a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296815f: lea    rdi,[rbx+0x210]
    0x2968166: lea    rsi,[rsp+0x10]
    0x296816b: mov    QWORD PTR [rsp+0x48],rdi
    0x2968170: mov    rdx,r15
    0x2968173: call   1f09330 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968178: lea    rdi,[rsp+0x10]
    0x296817d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968182: lea    rsi,[rip+0x5ce917]        # 2f36aa0 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x260>
    0x2968189: lea    rdi,[rsp+0x10]
    0x296818e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2968193: lea    rdi,[rbx+0x240]
    0x296819a: lea    rsi,[rsp+0x10]
    0x296819f: mov    QWORD PTR [rsp+0x40],rdi
    0x29681a4: mov    rdx,r15
    0x29681a7: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29681ac: lea    rdi,[rsp+0x10]
    0x29681b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29681b6: lea    rsi,[rip+0x5ce900]        # 2f36abd <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x27d>
    0x29681bd: lea    rdi,[rsp+0x10]
    0x29681c2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29681c7: lea    rdi,[rbx+0x258]
    0x29681ce: lea    rsi,[rsp+0x10]
    0x29681d3: mov    QWORD PTR [rsp+0x38],rdi
    0x29681d8: mov    rdx,r15
    0x29681db: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29681e0: lea    rdi,[rsp+0x10]
    0x29681e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29681ea: lea    rsi,[rip+0x5ce8eb]        # 2f36adc <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x29c>
    0x29681f1: lea    rdi,[rsp+0x10]
    0x29681f6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29681fb: lea    rdi,[rbx+0x270]
    0x2968202: lea    rsi,[rsp+0x10]
    0x2968207: mov    QWORD PTR [rsp+0x30],rdi
    0x296820c: mov    rdx,r15
    0x296820f: call   1e67cf0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968214: lea    rdi,[rsp+0x10]
    0x2968219: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296821e: lea    rbp,[rbx+0x2a0]
    0x2968225: mov    rdi,rbp
    0x2968228: call   1f08bf0 <eastl::vector<GameCore::StormID, eastl::allocator>::vector()@plt>
    0x296822d: lea    rsi,[rip+0x5ce8b2]        # 2f36ae6 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x2a6>
    0x2968234: lea    rdi,[rsp+0x10]
    0x2968239: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296823e: lea    r14,[rbx+0x2c0]
    0x2968245: lea    rsi,[rsp+0x10]
    0x296824a: mov    rdi,r14
    0x296824d: mov    rdx,r15
    0x2968250: call   1fa70f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968255: lea    rdi,[rsp+0x10]
    0x296825a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296825f: lea    r12,[rbx+0x2f0]
    0x2968266: mov    rdi,r12
    0x2968269: call   1f1a460 <eastl::vector<GameCore::DroughtID, eastl::allocator>::vector()@plt>
    0x296826e: lea    rsi,[rip+0x5ce87d]        # 2f36af2 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x2b2>
    0x2968275: lea    rdi,[rsp+0x10]
    0x296827a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296827f: lea    r13,[rbx+0x310]
    0x2968286: lea    rsi,[rsp+0x10]
    0x296828b: mov    rdi,r13
    0x296828e: mov    rdx,r15
    0x2968291: call   1f6d720 <FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968296: lea    rdi,[rsp+0x10]
    0x296829b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29682a0: lea    r15,[rbx+0x340]
    0x29682a7: mov    rdi,r15
    0x29682aa: call   1faeb40 <eastl::vector<GameCore::OneOffID, eastl::allocator>::vector()@plt>
    0x29682af: lea    rdi,[rbx+0x360]
    0x29682b6: call   1e40a00 <Types::Vector<GameCore::Game::Climate::NotificationData, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x29682bb: add    rsp,0xd8
    0x29682c2: pop    rbx
    0x29682c3: pop    r12
    0x29682c5: pop    r13
    0x29682c7: pop    r14
    0x29682c9: pop    r15
    0x29682cb: pop    rbp
    0x29682cc: ret
    0x29682cd: mov    QWORD PTR [rsp+0x8],rax
    0x29682d2: mov    rdi,r15
    0x29682d5: call   1fabb10 <eastl::vector<GameCore::OneOffID, eastl::allocator>::~vector()@plt>
    0x29682da: jmp    29682e1
    0x29682dc: mov    QWORD PTR [rsp+0x8],rax
    0x29682e1: mov    rdi,r13
    0x29682e4: call   1e82010 <FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29682e9: jmp    2968301
    0x29682eb: mov    QWORD PTR [rsp+0x8],rax
    0x29682f0: lea    rdi,[rsp+0x10]
    0x29682f5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29682fa: jmp    2968301
    0x29682fc: mov    QWORD PTR [rsp+0x8],rax
    0x2968301: mov    rdi,r12
    0x2968304: call   1e51470 <eastl::vector<GameCore::DroughtID, eastl::allocator>::~vector()@plt>
    0x2968309: jmp    2968310
    0x296830b: mov    QWORD PTR [rsp+0x8],rax
    0x2968310: mov    rdi,r14
    0x2968313: call   1f7e310 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968318: mov    rdi,rbp
    0x296831b: call   1eb0010 <eastl::vector<GameCore::StormID, eastl::allocator>::~vector()@plt>
    0x2968320: mov    rdi,QWORD PTR [rsp+0x30]
    0x2968325: call   1f8a290 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296832a: mov    rdi,QWORD PTR [rsp+0x38]
    0x296832f: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968334: mov    rdi,QWORD PTR [rsp+0x40]
    0x2968339: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296833e: mov    rdi,QWORD PTR [rsp+0x48]
    0x2968343: call   1ef3250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968348: mov    rdi,QWORD PTR [rsp+0x50]
    0x296834d: call   1ef3250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968352: mov    rdi,QWORD PTR [rsp+0x58]
    0x2968357: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296835c: mov    rdi,QWORD PTR [rsp+0x60]
    0x2968361: call   1f673f0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968366: mov    rdi,QWORD PTR [rsp+0x68]
    0x296836b: call   1f673f0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968370: mov    rdi,QWORD PTR [rsp+0x70]
    0x2968375: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296837a: mov    rdi,QWORD PTR [rsp+0x78]
    0x296837f: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968384: mov    rdi,QWORD PTR [rsp+0x80]
    0x296838c: call   1e10ee0 <FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968391: mov    rdi,QWORD PTR [rsp+0x88]
    0x2968399: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296839e: mov    rdi,QWORD PTR [rsp+0x90]
    0x29683a6: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683ab: mov    rdi,QWORD PTR [rsp+0x98]
    0x29683b3: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683b8: mov    rdi,QWORD PTR [rsp+0xa0]
    0x29683c0: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683c5: mov    rdi,QWORD PTR [rsp+0xa8]
    0x29683cd: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683d2: mov    rdi,QWORD PTR [rsp+0xb0]
    0x29683da: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683df: mov    rdi,QWORD PTR [rsp+0xb8]
    0x29683e7: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683ec: mov    rdi,QWORD PTR [rsp+0xc0]
    0x29683f4: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683f9: mov    rdi,QWORD PTR [rsp+0xc8]
    0x2968401: call   1fa5fd0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968406: mov    rdi,QWORD PTR [rsp+0xd0]
    0x296840e: call   1ef3250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968413: mov    rdi,rbx
    0x2968416: call   1eb8150 <FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296841b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2968420: call   1f76d40 <_Unwind_Resume@plt>
    0x2968425: mov    QWORD PTR [rsp+0x8],rax
    0x296842a: lea    rdi,[rsp+0x10]
    0x296842f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968434: jmp    2968318
    0x2968439: mov    QWORD PTR [rsp+0x8],rax
    0x296843e: jmp    2968318
    0x2968443: mov    QWORD PTR [rsp+0x8],rax
    0x2968448: jmp    2968320
    0x296844d: mov    QWORD PTR [rsp+0x8],rax
    0x2968452: lea    rdi,[rsp+0x10]
    0x2968457: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296845c: jmp    296832a
    0x2968461: mov    QWORD PTR [rsp+0x8],rax
    0x2968466: jmp    296832a
    0x296846b: mov    QWORD PTR [rsp+0x8],rax
    0x2968470: lea    rdi,[rsp+0x10]
    0x2968475: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296847a: jmp    2968334
    0x296847f: mov    QWORD PTR [rsp+0x8],rax
    0x2968484: jmp    2968334
    0x2968489: mov    QWORD PTR [rsp+0x8],rax
    0x296848e: lea    rdi,[rsp+0x10]
    0x2968493: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968498: jmp    296833e
    0x296849d: mov    QWORD PTR [rsp+0x8],rax
    0x29684a2: jmp    296833e
    0x29684a7: mov    QWORD PTR [rsp+0x8],rax
    0x29684ac: lea    rdi,[rsp+0x10]
    0x29684b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29684b6: jmp    2968348
    0x29684bb: mov    QWORD PTR [rsp+0x8],rax
    0x29684c0: jmp    2968348
    0x29684c5: mov    QWORD PTR [rsp+0x8],rax
    0x29684ca: lea    rdi,[rsp+0x10]
    0x29684cf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29684d4: jmp    2968352
    0x29684d9: mov    QWORD PTR [rsp+0x8],rax
    0x29684de: jmp    2968352
    0x29684e3: mov    QWORD PTR [rsp+0x8],rax
    0x29684e8: lea    rdi,[rsp+0x10]
    0x29684ed: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29684f2: jmp    296835c
    0x29684f7: mov    QWORD PTR [rsp+0x8],rax
    0x29684fc: jmp    296835c
    0x2968501: mov    QWORD PTR [rsp+0x8],rax
    0x2968506: lea    rdi,[rsp+0x10]
    0x296850b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968510: jmp    2968366
    0x2968515: mov    QWORD PTR [rsp+0x8],rax
    0x296851a: jmp    2968366
    0x296851f: mov    QWORD PTR [rsp+0x8],rax
    0x2968524: lea    rdi,[rsp+0x10]
    0x2968529: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296852e: jmp    2968370
    0x2968533: mov    QWORD PTR [rsp+0x8],rax
    0x2968538: jmp    2968370
    0x296853d: mov    QWORD PTR [rsp+0x8],rax
    0x2968542: lea    rdi,[rsp+0x10]
    0x2968547: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296854c: jmp    296837a
    0x2968551: mov    QWORD PTR [rsp+0x8],rax
    0x2968556: jmp    296837a
    0x296855b: mov    QWORD PTR [rsp+0x8],rax
    0x2968560: lea    rdi,[rsp+0x10]
    0x2968565: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296856a: jmp    2968384
    0x296856f: mov    QWORD PTR [rsp+0x8],rax
    0x2968574: jmp    2968384
    0x2968579: mov    QWORD PTR [rsp+0x8],rax
    0x296857e: lea    rdi,[rsp+0x10]
    0x2968583: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968588: jmp    2968391
    0x296858d: mov    QWORD PTR [rsp+0x8],rax
    0x2968592: jmp    2968391
    0x2968597: mov    QWORD PTR [rsp+0x8],rax
    0x296859c: lea    rdi,[rsp+0x10]
    0x29685a1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29685a6: jmp    296839e
    0x29685ab: mov    QWORD PTR [rsp+0x8],rax
    0x29685b0: jmp    296839e
    0x29685b5: mov    QWORD PTR [rsp+0x8],rax
    0x29685ba: lea    rdi,[rsp+0x10]
    0x29685bf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29685c4: jmp    29683ab
    0x29685c9: mov    QWORD PTR [rsp+0x8],rax
    0x29685ce: jmp    29683ab
    0x29685d3: mov    QWORD PTR [rsp+0x8],rax
    0x29685d8: lea    rdi,[rsp+0x10]
    0x29685dd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29685e2: jmp    29683b8
    0x29685e7: mov    QWORD PTR [rsp+0x8],rax
    0x29685ec: jmp    29683b8
    0x29685f1: mov    QWORD PTR [rsp+0x8],rax
    0x29685f6: lea    rdi,[rsp+0x10]
    0x29685fb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968600: jmp    29683c5
    0x2968605: mov    QWORD PTR [rsp+0x8],rax
    0x296860a: jmp    29683c5
    0x296860f: mov    QWORD PTR [rsp+0x8],rax
    0x2968614: lea    rdi,[rsp+0x10]
    0x2968619: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296861e: jmp    29683d2
    0x2968623: mov    QWORD PTR [rsp+0x8],rax
    0x2968628: jmp    29683d2
    0x296862d: mov    QWORD PTR [rsp+0x8],rax
    0x2968632: lea    rdi,[rsp+0x10]
    0x2968637: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296863c: jmp    29683df
    0x2968641: mov    QWORD PTR [rsp+0x8],rax
    0x2968646: jmp    29683df
    0x296864b: mov    QWORD PTR [rsp+0x8],rax
    0x2968650: lea    rdi,[rsp+0x10]
    0x2968655: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296865a: jmp    29683ec
    0x296865f: mov    QWORD PTR [rsp+0x8],rax
    0x2968664: jmp    29683ec
    0x2968669: mov    QWORD PTR [rsp+0x8],rax
    0x296866e: lea    rdi,[rsp+0x10]
    0x2968673: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968678: jmp    29683f9
    0x296867d: mov    QWORD PTR [rsp+0x8],rax
    0x2968682: jmp    29683f9
    0x2968687: mov    QWORD PTR [rsp+0x8],rax
    0x296868c: lea    rdi,[rsp+0x10]
    0x2968691: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968696: jmp    2968406
    0x296869b: mov    QWORD PTR [rsp+0x8],rax
    0x29686a0: jmp    2968406
    0x29686a5: mov    QWORD PTR [rsp+0x8],rax
    0x29686aa: lea    rdi,[rsp+0x10]
    0x29686af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29686b4: jmp    2968413
    0x29686b9: mov    QWORD PTR [rsp+0x8],rax
    0x29686be: jmp    2968413
    0x29686c3: mov    QWORD PTR [rsp+0x8],rax
    0x29686c8: lea    rdi,[rsp+0x10]
    0x29686cd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29686d2: mov    rdi,QWORD PTR [rsp+0x8]
    0x29686d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2967d70);
}

// XP2 pending 0x2968d10
GameCore::FixedPoint ClimateData::GetCurrentAverageTemperature() const {
    /* XP2 assembly
    0x2968d10: push   r15
    0x2968d12: push   r14
    0x2968d14: push   r12
    0x2968d16: push   rbx
    0x2968d17: sub    rsp,0x18
    0x2968d1b: mov    r14,rsi
    0x2968d1e: mov    r12,rdi
    0x2968d21: lea    rdi,[rsp+0x8]
    0x2968d26: movss  xmm0,DWORD PTR [rip+0x5cd25a]        # 2f35f88 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x118>
    0x2968d2e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2968d33: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2968d38: mov    rdi,rax
    0x2968d3b: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2968d40: mov    rdi,rax
    0x2968d43: call   1f5b880 <GameCore::Configuration::Map::Instance::GetValues() const@plt>
    0x2968d48: mov    rbx,rax
    0x2968d4b: mov    rax,QWORD PTR [rbx]
    0x2968d4e: mov    rcx,QWORD PTR [rip+0x11b12eb]        # 3b1a040 <GameCore::Configuration::Map::Key_StartingTemperatureAverageValue-0xe9c74>
    0x2968d55: mov    esi,DWORD PTR [rcx]
    0x2968d57: mov    rdi,rbx
    0x2968d5a: call   QWORD PTR [rax+0x60]
    0x2968d5d: test   rax,rax
    0x2968d60: je     2968da8
    0x2968d62: mov    rdi,rax
    0x2968d65: call   1e66160 <Data::TypedVariant::operator float() const@plt>
    0x2968d6a: lea    rdi,[rsp+0x8]
    0x2968d6f: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2968d74: mov    rdi,r14
    0x2968d77: call   1f044a0 <GameCore::Game::Climate::ClimateData::GetTemperatureChange() const@plt>
    0x2968d7c: lea    rbx,[rsp+0x10]
    0x2968d81: mov    rdi,rbx
    0x2968d84: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2968d89: lea    rsi,[rsp+0x8]
    0x2968d8e: mov    rdi,r12
    0x2968d91: mov    rdx,rbx
    0x2968d94: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2968d99: mov    rax,r12
    0x2968d9c: add    rsp,0x18
    0x2968da0: pop    rbx
    0x2968da1: pop    r12
    0x2968da3: pop    r14
    0x2968da5: pop    r15
    0x2968da7: ret
    0x2968da8: mov    rax,QWORD PTR [rbx]
    0x2968dab: mov    rcx,QWORD PTR [rip+0x11a1f66]        # 3b0ad18 <GameCore::Configuration::Map::Key_MapTemperatureType-0xf8f98>
    0x2968db2: mov    esi,DWORD PTR [rcx]
    0x2968db4: mov    rdi,rbx
    0x2968db7: call   QWORD PTR [rax+0x60]
    0x2968dba: test   rax,rax
    0x2968dbd: je     2968d74
    0x2968dbf: mov    rdi,rax
    0x2968dc2: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2968dc7: mov    ebx,eax
    0x2968dc9: call   1ea4bc0 <GameCore::Definitions::GetMapTemperatureDefinitions()@plt>
    0x2968dce: mov    rdi,rax
    0x2968dd1: mov    esi,ebx
    0x2968dd3: call   1e3a140 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(unsigned int) const@plt>
    0x2968dd8: mov    r15,rax
    0x2968ddb: test   r15,r15
    0x2968dde: je     2968d74
    0x2968de0: lea    rbx,[rsp+0x10]
    0x2968de5: mov    rdi,rbx
    0x2968de8: mov    rsi,r15
    0x2968deb: call   1f8bfc0 <GameCore::Definition::MapTemperature::GetAverageStartingTemperature() const@plt>
    0x2968df0: mov    rdi,rbx
    0x2968df3: call   1e84330 <GameCore::Optional<float>::IsValid() const@plt>
    0x2968df8: test   al,al
    0x2968dfa: je     2968d74
    0x2968e00: lea    rbx,[rsp+0x10]
    0x2968e05: mov    rdi,rbx
    0x2968e08: mov    rsi,r15
    0x2968e0b: call   1f8bfc0 <GameCore::Definition::MapTemperature::GetAverageStartingTemperature() const@plt>
    0x2968e10: mov    rdi,rbx
    0x2968e13: call   1f1b6c0 <GameCore::Optional<float>::Get()@plt>
    0x2968e18: movss  xmm0,DWORD PTR [rax]
    0x2968e1c: jmp    2968d6a
    */
    xp2::unimplemented(0x2968d10);
}

// XP2 pending 0x2969be0
bool ClimateData::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2969be0: push   rbp
    0x2969be1: push   r15
    0x2969be3: push   r14
    0x2969be5: push   rbx
    0x2969be6: sub    rsp,0x28
    0x2969bea: mov    rbp,rsi
    0x2969bed: mov    rbx,rdi
    0x2969bf0: mov    edi,edx
    0x2969bf2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2969bf7: mov    r14,rax
    0x2969bfa: lea    rdi,[rsp+0x8]
    0x2969bff: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2969c04: mov    rdi,rsp
    0x2969c07: mov    rsi,rbp
    0x2969c0a: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2969c0f: mov    rsi,rsp
    0x2969c12: lea    rdx,[rsp+0x8]
    0x2969c17: mov    rdi,rbx
    0x2969c1a: call   1e1ec70 <GameCore::Game::Climate::ClimateData::GetStormPlots(GameCore::StormID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2969c1f: lea    rbp,[rsp+0x8]
    0x2969c24: mov    rdi,rbp
    0x2969c27: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2969c2c: mov    rbx,rax
    0x2969c2f: mov    rdi,rbp
    0x2969c32: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2969c37: mov    r15,rax
    0x2969c3a: cmp    rbx,r15
    0x2969c3d: je     2969c7a
    0x2969c3f: add    rbx,0x4
    0x2969c43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2969c50: mov    ebp,DWORD PTR [rbx-0x4]
    0x2969c53: mov    rdi,r14
    0x2969c56: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2969c5b: mov    rdi,rax
    0x2969c5e: mov    esi,ebp
    0x2969c60: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2969c65: mov    ebp,eax
    0x2969c67: cmp    r15,rbx
    0x2969c6a: sete   al
    0x2969c6d: or     al,bpl
    0x2969c70: add    rbx,0x4
    0x2969c74: test   al,al
    0x2969c76: je     2969c50
    0x2969c78: jmp    2969c7c
    0x2969c7a: xor    ebp,ebp
    0x2969c7c: lea    rdi,[rsp+0x8]
    0x2969c81: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2969c86: mov    eax,ebp
    0x2969c88: add    rsp,0x28
    0x2969c8c: pop    rbx
    0x2969c8d: pop    r14
    0x2969c8f: pop    r15
    0x2969c91: pop    rbp
    0x2969c92: ret
    0x2969c93: jmp    2969c95
    0x2969c95: mov    rbx,rax
    0x2969c98: lea    rdi,[rsp+0x8]
    0x2969c9d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2969ca2: mov    rdi,rbx
    0x2969ca5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2969be0);
}

// XP2 pending 0x296a5f0
bool ClimateData::IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x296a5f0: push   rbp
    0x296a5f1: push   r15
    0x296a5f3: push   r14
    0x296a5f5: push   r12
    0x296a5f7: push   rbx
    0x296a5f8: sub    rsp,0x30
    0x296a5fc: mov    r14d,edx
    0x296a5ff: mov    rbx,rsi
    0x296a602: mov    r15,rdi
    0x296a605: lea    rbp,[rsp+0x28]
    0x296a60a: mov    rdi,rbp
    0x296a60d: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296a612: mov    rdi,r15
    0x296a615: mov    rsi,rbp
    0x296a618: call   1f0eb60 <GameCore::Game::Climate::ClimateData::IsDroughtActive(GameCore::DroughtID) const@plt>
    0x296a61d: test   al,al
    0x296a61f: je     296a6a5
    0x296a625: mov    edi,r14d
    0x296a628: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x296a62d: mov    r14,rax
    0x296a630: lea    r12,[rsp+0x8]
    0x296a635: mov    rdi,r12
    0x296a638: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x296a63d: mov    rbp,rsp
    0x296a640: mov    rdi,rbp
    0x296a643: mov    rsi,rbx
    0x296a646: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296a64b: mov    rdi,r15
    0x296a64e: mov    rsi,rbp
    0x296a651: mov    rdx,r12
    0x296a654: call   1f4b740 <GameCore::Game::Climate::ClimateData::GetDroughtPlots(GameCore::DroughtID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x296a659: lea    rbp,[rsp+0x8]
    0x296a65e: mov    rdi,rbp
    0x296a661: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x296a666: mov    rbx,rax
    0x296a669: mov    rdi,rbp
    0x296a66c: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x296a671: mov    r15,rax
    0x296a674: cmp    rbx,r15
    0x296a677: je     296a6a1
    0x296a679: nop    DWORD PTR [rax+0x0]
    0x296a680: mov    ebp,DWORD PTR [rbx]
    0x296a682: mov    rdi,r14
    0x296a685: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x296a68a: mov    rdi,rax
    0x296a68d: mov    esi,ebp
    0x296a68f: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x296a694: test   al,al
    0x296a696: jne    296a6a9
    0x296a698: add    rbx,0x4
    0x296a69c: cmp    r15,rbx
    0x296a69f: jne    296a680
    0x296a6a1: xor    ebx,ebx
    0x296a6a3: jmp    296a6ab
    0x296a6a5: xor    ebx,ebx
    0x296a6a7: jmp    296a6b5
    0x296a6a9: mov    bl,0x1
    0x296a6ab: lea    rdi,[rsp+0x8]
    0x296a6b0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a6b5: mov    eax,ebx
    0x296a6b7: add    rsp,0x30
    0x296a6bb: pop    rbx
    0x296a6bc: pop    r12
    0x296a6be: pop    r14
    0x296a6c0: pop    r15
    0x296a6c2: pop    rbp
    0x296a6c3: ret
    0x296a6c4: jmp    296a6c6
    0x296a6c6: mov    rbx,rax
    0x296a6c9: lea    rdi,[rsp+0x8]
    0x296a6ce: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a6d3: mov    rdi,rbx
    0x296a6d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x296a5f0);
}

// XP2 pending 0x296a8a0
bool ClimateData::IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x296a8a0: push   rbp
    0x296a8a1: push   r14
    0x296a8a3: push   rbx
    0x296a8a4: sub    rsp,0x10
    0x296a8a8: mov    r14d,edx
    0x296a8ab: mov    rbx,rdi
    0x296a8ae: lea    rbp,[rsp+0x8]
    0x296a8b3: mov    rdi,rbp
    0x296a8b6: call   1ece510 <GameCore::OneOffID::OneOffID(GameCore::OneOffID const&)@plt>
    0x296a8bb: mov    rdi,rbx
    0x296a8be: mov    rsi,rbp
    0x296a8c1: call   1faa110 <GameCore::Game::Climate::ClimateData::GetOneOffByID(GameCore::OneOffID) const@plt>
    0x296a8c6: test   rax,rax
    0x296a8c9: je     296a8d8
    0x296a8cb: mov    rsi,rax
    0x296a8ce: mov    edx,r14d
    0x296a8d1: call   1ef35e0 <GameCore::Game::Climate::ClimateData::IsOneOffRevealed(GameCore::Game::Climate::OneOff const&, GameCore::PlayerTypes) const@plt>
    0x296a8d6: jmp    296a8da
    0x296a8d8: xor    eax,eax
    0x296a8da: add    rsp,0x10
    0x296a8de: pop    rbx
    0x296a8df: pop    r14
    0x296a8e1: pop    rbp
    0x296a8e2: ret
    */
    xp2::unimplemented(0x296a8a0);
}

// XP2 pending 0x296a8f0
bool ClimateData::IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x296a8f0: push   rbp
    0x296a8f1: push   r15
    0x296a8f3: push   r14
    0x296a8f5: push   rbx
    0x296a8f6: sub    rsp,0x28
    0x296a8fa: mov    rbx,rsi
    0x296a8fd: mov    edi,edx
    0x296a8ff: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x296a904: mov    r14,rax
    0x296a907: lea    rbp,[rsp+0x8]
    0x296a90c: mov    rdi,rbp
    0x296a90f: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x296a914: mov    rsi,rbx
    0x296a917: mov    rdx,rbp
    0x296a91a: call   1f0ef30 <GameCore::Game::Climate::ClimateData::GetOneOffPlots(GameCore::Game::Climate::OneOff const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x296a91f: lea    rbp,[rsp+0x8]
    0x296a924: mov    rdi,rbp
    0x296a927: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x296a92c: mov    rbx,rax
    0x296a92f: mov    rdi,rbp
    0x296a932: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x296a937: mov    r15,rax
    0x296a93a: cmp    rbx,r15
    0x296a93d: je     296a961
    0x296a93f: nop
    0x296a940: mov    ebp,DWORD PTR [rbx]
    0x296a942: mov    rdi,r14
    0x296a945: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x296a94a: mov    rdi,rax
    0x296a94d: mov    esi,ebp
    0x296a94f: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x296a954: test   al,al
    0x296a956: jne    296a965
    0x296a958: add    rbx,0x4
    0x296a95c: cmp    r15,rbx
    0x296a95f: jne    296a940
    0x296a961: xor    ebx,ebx
    0x296a963: jmp    296a967
    0x296a965: mov    bl,0x1
    0x296a967: lea    rdi,[rsp+0x8]
    0x296a96c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a971: mov    eax,ebx
    0x296a973: add    rsp,0x28
    0x296a977: pop    rbx
    0x296a978: pop    r14
    0x296a97a: pop    r15
    0x296a97c: pop    rbp
    0x296a97d: ret
    0x296a97e: jmp    296a980
    0x296a980: mov    rbx,rax
    0x296a983: lea    rdi,[rsp+0x8]
    0x296a988: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a98d: mov    rdi,rbx
    0x296a990: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x296a8f0);
}

// XP2 pending 0x2c87e50
int ClimateData::GetCumulativeDeforestationPoints() const {
    /* XP2 assembly
    0x2c87e50: mov    eax,DWORD PTR [rdi+0x130]
    0x2c87e56: ret
    */
    xp2::unimplemented(0x2c87e50);
}

// XP2 pending 0x2c87e60
GameCore::DeforestationTypes ClimateData::GetDeforestationType() const {
    /* XP2 assembly
    0x2c87e60: mov    eax,DWORD PTR [rdi+0x160]
    0x2c87e66: ret
    */
    xp2::unimplemented(0x2c87e60);
}

// XP2 pending 0x2c87e70
int ClimateData::GetNextIceLossTurns() const {
    /* XP2 assembly
    0x2c87e70: mov    eax,DWORD PTR [rdi+0x178]
    0x2c87e76: ret
    */
    xp2::unimplemented(0x2c87e70);
}

// XP2 pending 0x2c87e80
int ClimateData::GetNextSeaLevelRiseTurns() const {
    /* XP2 assembly
    0x2c87e80: mov    eax,DWORD PTR [rdi+0x190]
    0x2c87e86: ret
    */
    xp2::unimplemented(0x2c87e80);
}

} // namespace xp2::GameCore::Game::Climate

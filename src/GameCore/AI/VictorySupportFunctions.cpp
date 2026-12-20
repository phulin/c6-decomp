#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI {

namespace {

const Game::DiplomaticRelations* victoryRelations(const Player::Instance& player) {
    if (!player.game) return nullptr;
    const auto& game = *player.game;
    const auto* state = game.player_lifecycle.diplomacy;
    return state ? &state->contacts.relations :
        game.components ? Game::DiplomaticRelations::Get(*game.components) : nullptr;
}

const Game::Religion* victoryReligion(const Player::Instance& player) {
    if (const auto* upkeep = player.active_upkeep(); upkeep && upkeep->faith) return &upkeep->faith->game;
    return player.roster ? &player.roster->player.world.cities.religions : nullptr;
}

const Player::Scoring* victoryScoring(const Player::Instance& player) {
    const auto* upkeep = player.active_upkeep();
    return upkeep ? upkeep->scoring : nullptr;
}

int victoryCutoff(int count, float proportion) {
    const float rounded = float(count) * proportion + 0.5f;
    // CVTTSS2SI returns the indefinite integer on overflow.
    return rounded >= 2147483648.f || rounded < -2147483648.f ? INT32_MIN : int(rounded);
}

} // namespace

// Linux XP2 RVA 0x21018a0
VictorySupportFunctions::~VictorySupportFunctions() = default;

// Linux XP2 RVA 0x21d9db0
bool VictorySupportFunctions::MeetsCondition(unsigned int conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    auto found = m_victoryConditionFunctions.find(conditionHash);
    return found != m_victoryConditionFunctions.end() && found->second(player, threshold, stringVal);
}

// Linux XP2 RVA 0x21d9ee0
VictorySupportFunctions::VictorySupportFunctions() = default;

// Linux XP2 RVA 0x21d9f10
void VictorySupportFunctions::Initialize() {
    /* XP2 assembly
    0x21d9f10: push   r14
    0x21d9f12: push   rbx
    0x21d9f13: sub    rsp,0x48
    0x21d9f17: mov    rbx,rdi
    0x21d9f1a: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9f1f: lea    rdi,[rip+0xc59fed]        # 2e33f13 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x133>
    0x21d9f26: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9f2b: mov    DWORD PTR [rsp+0xc],eax
    0x21d9f2f: lea    rsi,[rsp+0xc]
    0x21d9f34: mov    rdi,rbx
    0x21d9f37: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9f3c: lea    rsi,[rsp+0x10]
    0x21d9f41: mov    rdi,rax
    0x21d9f44: call   21daa70 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_0, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_0&&)>
    0x21d9f49: mov    rdx,QWORD PTR [rip+0x193c798]        # 3b166e8 <GameCore::AI::VictorySupportFunctions::FoundedReligion(GameCore::Player::Instance const&, int, char const*)+0x193bc38>
    0x21d9f50: lea    rdi,[rsp+0x10]
    0x21d9f55: xor    ecx,ecx
    0x21d9f57: mov    rsi,rbx
    0x21d9f5a: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21d9f5f: lea    rdi,[rip+0xc59fbd]        # 2e33f23 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x143>
    0x21d9f66: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9f6b: mov    DWORD PTR [rsp+0xc],eax
    0x21d9f6f: lea    rsi,[rsp+0xc]
    0x21d9f74: mov    rdi,rbx
    0x21d9f77: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9f7c: lea    r14,[rsp+0x10]
    0x21d9f81: mov    rdi,rax
    0x21d9f84: mov    rsi,r14
    0x21d9f87: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21d9f8c: mov    rdi,r14
    0x21d9f8f: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21d9f94: mov    rdx,QWORD PTR [rip+0x193ea25]        # 3b189c0 <GameCore::AI::VictorySupportFunctions::UnconvertedCities(GameCore::Player::Instance const&, int, char const*)+0x193def0>
    0x21d9f9b: lea    rdi,[rsp+0x10]
    0x21d9fa0: xor    ecx,ecx
    0x21d9fa2: mov    rsi,rbx
    0x21d9fa5: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21d9faa: lea    rdi,[rip+0xc59f83]        # 2e33f34 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x154>
    0x21d9fb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9fb6: mov    DWORD PTR [rsp+0xc],eax
    0x21d9fba: lea    rsi,[rsp+0xc]
    0x21d9fbf: mov    rdi,rbx
    0x21d9fc2: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9fc7: lea    r14,[rsp+0x10]
    0x21d9fcc: mov    rdi,rax
    0x21d9fcf: mov    rsi,r14
    0x21d9fd2: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21d9fd7: mov    rdi,r14
    0x21d9fda: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21d9fdf: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9fe4: lea    rdi,[rip+0xc59f5c]        # 2e33f47 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x167>
    0x21d9feb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9ff0: mov    DWORD PTR [rsp+0xc],eax
    0x21d9ff4: lea    rsi,[rsp+0xc]
    0x21d9ff9: mov    rdi,rbx
    0x21d9ffc: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da001: lea    rsi,[rsp+0x10]
    0x21da006: mov    rdi,rax
    0x21da009: call   21dab50 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_1, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_1&&)>
    0x21da00e: mov    QWORD PTR [rsp+0x10],rbx
    0x21da013: lea    rdi,[rip+0xc59f3f]        # 2e33f59 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x179>
    0x21da01a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da01f: mov    DWORD PTR [rsp+0xc],eax
    0x21da023: lea    rsi,[rsp+0xc]
    0x21da028: mov    rdi,rbx
    0x21da02b: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da030: lea    rsi,[rsp+0x10]
    0x21da035: mov    rdi,rax
    0x21da038: call   21dab90 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_2, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_2&&)>
    0x21da03d: mov    QWORD PTR [rsp+0x10],rbx
    0x21da042: lea    rdi,[rip+0xc59f1d]        # 2e33f66 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x186>
    0x21da049: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da04e: mov    DWORD PTR [rsp+0xc],eax
    0x21da052: lea    rsi,[rsp+0xc]
    0x21da057: mov    rdi,rbx
    0x21da05a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da05f: lea    rsi,[rsp+0x10]
    0x21da064: mov    rdi,rax
    0x21da067: call   21dabd0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_3, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_3&&)>
    0x21da06c: mov    QWORD PTR [rsp+0x10],rbx
    0x21da071: lea    rdi,[rip+0xc59eff]        # 2e33f77 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x197>
    0x21da078: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da07d: mov    DWORD PTR [rsp+0xc],eax
    0x21da081: lea    rsi,[rsp+0xc]
    0x21da086: mov    rdi,rbx
    0x21da089: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da08e: lea    rsi,[rsp+0x10]
    0x21da093: mov    rdi,rax
    0x21da096: call   21dac10 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_4, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_4&&)>
    0x21da09b: mov    QWORD PTR [rsp+0x10],rbx
    0x21da0a0: lea    rdi,[rip+0xc59ee1]        # 2e33f88 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1a8>
    0x21da0a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da0ac: mov    DWORD PTR [rsp+0xc],eax
    0x21da0b0: lea    rsi,[rsp+0xc]
    0x21da0b5: mov    rdi,rbx
    0x21da0b8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da0bd: lea    rsi,[rsp+0x10]
    0x21da0c2: mov    rdi,rax
    0x21da0c5: call   21dac50 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_5, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_5&&)>
    0x21da0ca: mov    rdx,QWORD PTR [rip+0x1937017]        # 3b110e8 <GameCore::AI::VictorySupportFunctions::HasGreatWorks(GameCore::Player::Instance const&, int, char const*)+0x1936458>
    0x21da0d1: lea    rdi,[rsp+0x10]
    0x21da0d6: xor    ecx,ecx
    0x21da0d8: mov    rsi,rbx
    0x21da0db: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da0e0: lea    rdi,[rip+0xc59eb4]        # 2e33f9b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1bb>
    0x21da0e7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da0ec: mov    DWORD PTR [rsp+0xc],eax
    0x21da0f0: lea    rsi,[rsp+0xc]
    0x21da0f5: mov    rdi,rbx
    0x21da0f8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da0fd: lea    r14,[rsp+0x10]
    0x21da102: mov    rdi,rax
    0x21da105: mov    rsi,r14
    0x21da108: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da10d: mov    rdi,r14
    0x21da110: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da115: mov    rdx,QWORD PTR [rip+0x192c434]        # 3b06550 <GameCore::AI::VictorySupportFunctions::TouristsTaken(GameCore::Player::Instance const&, int, char const*)+0x192b840>
    0x21da11c: lea    rdi,[rsp+0x10]
    0x21da121: xor    ecx,ecx
    0x21da123: mov    rsi,rbx
    0x21da126: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da12b: lea    rdi,[rip+0xc59e79]        # 2e33fab <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1cb>
    0x21da132: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da137: mov    DWORD PTR [rsp+0xc],eax
    0x21da13b: lea    rsi,[rsp+0xc]
    0x21da140: mov    rdi,rbx
    0x21da143: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da148: lea    r14,[rsp+0x10]
    0x21da14d: mov    rdi,rax
    0x21da150: mov    rsi,r14
    0x21da153: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da158: mov    rdi,r14
    0x21da15b: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da160: mov    rdx,QWORD PTR [rip+0x193c4a1]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da167: lea    rdi,[rsp+0x10]
    0x21da16c: xor    ecx,ecx
    0x21da16e: mov    rsi,rbx
    0x21da171: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da176: lea    rdi,[rip+0xc59e3d]        # 2e33fba <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1da>
    0x21da17d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da182: mov    DWORD PTR [rsp+0xc],eax
    0x21da186: lea    rsi,[rsp+0xc]
    0x21da18b: mov    rdi,rbx
    0x21da18e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da193: lea    r14,[rsp+0x10]
    0x21da198: mov    rdi,rax
    0x21da19b: mov    rsi,r14
    0x21da19e: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da1a3: mov    rdi,r14
    0x21da1a6: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da1ab: mov    rdx,QWORD PTR [rip+0x19343d6]        # 3b0e588 <GameCore::AI::VictorySupportFunctions::HasOpponents(GameCore::Player::Instance const&, int, char const*)+0x19336f8>
    0x21da1b2: lea    rdi,[rsp+0x10]
    0x21da1b7: xor    ecx,ecx
    0x21da1b9: mov    rsi,rbx
    0x21da1bc: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da1c1: lea    rdi,[rip+0xc59e04]        # 2e33fcc <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1ec>
    0x21da1c8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da1cd: mov    DWORD PTR [rsp+0xc],eax
    0x21da1d1: lea    rsi,[rsp+0xc]
    0x21da1d6: mov    rdi,rbx
    0x21da1d9: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da1de: lea    r14,[rsp+0x10]
    0x21da1e3: mov    rdi,rax
    0x21da1e6: mov    rsi,r14
    0x21da1e9: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da1ee: mov    rdi,r14
    0x21da1f1: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da1f6: mov    rdx,QWORD PTR [rip+0x192ca73]        # 3b06c70 <GameCore::AI::VictorySupportFunctions::AheadInMilitary(GameCore::Player::Instance const&, int, char const*)+0x192bd40>
    0x21da1fd: lea    rdi,[rsp+0x10]
    0x21da202: xor    ecx,ecx
    0x21da204: mov    rsi,rbx
    0x21da207: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da20c: lea    rdi,[rip+0xc59dc7]        # 2e33fda <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1fa>
    0x21da213: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da218: mov    DWORD PTR [rsp+0xc],eax
    0x21da21c: lea    rsi,[rsp+0xc]
    0x21da221: mov    rdi,rbx
    0x21da224: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da229: lea    r14,[rsp+0x10]
    0x21da22e: mov    rdi,rax
    0x21da231: mov    rsi,r14
    0x21da234: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da239: mov    rdi,r14
    0x21da23c: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da241: mov    rdx,QWORD PTR [rip+0x193dbc0]        # 3b17e08 <GameCore::AI::VictorySupportFunctions::AheadInScore(GameCore::Player::Instance const&, int, char const*)+0x193ce08>
    0x21da248: lea    rdi,[rsp+0x10]
    0x21da24d: xor    ecx,ecx
    0x21da24f: mov    rsi,rbx
    0x21da252: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da257: lea    rdi,[rip+0xc59d8b]        # 2e33fe9 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x209>
    0x21da25e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da263: mov    DWORD PTR [rsp+0xc],eax
    0x21da267: lea    rsi,[rsp+0xc]
    0x21da26c: mov    rdi,rbx
    0x21da26f: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da274: lea    r14,[rsp+0x10]
    0x21da279: mov    rdi,rax
    0x21da27c: mov    rsi,r14
    0x21da27f: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da284: mov    rdi,r14
    0x21da287: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da28c: mov    rdx,QWORD PTR [rip+0x1941f9d]        # 3b1c230 <GameCore::AI::VictorySupportFunctions::LeadsNextPlaceInScore(GameCore::Player::Instance const&, int, char const*)+0x1941180>
    0x21da293: lea    rdi,[rsp+0x10]
    0x21da298: xor    ecx,ecx
    0x21da29a: mov    rsi,rbx
    0x21da29d: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da2a2: lea    rdi,[rip+0xc59d4c]        # 2e33ff5 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x215>
    0x21da2a9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da2ae: mov    DWORD PTR [rsp+0xc],eax
    0x21da2b2: lea    rsi,[rsp+0xc]
    0x21da2b7: mov    rdi,rbx
    0x21da2ba: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da2bf: lea    r14,[rsp+0x10]
    0x21da2c4: mov    rdi,rax
    0x21da2c7: mov    rsi,r14
    0x21da2ca: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da2cf: mov    rdi,r14
    0x21da2d2: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da2d7: mov    QWORD PTR [rsp+0x10],rbx
    0x21da2dc: lea    rdi,[rip+0xc59d23]        # 2e34006 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x226>
    0x21da2e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da2e8: mov    DWORD PTR [rsp+0xc],eax
    0x21da2ec: lea    rsi,[rsp+0xc]
    0x21da2f1: mov    rdi,rbx
    0x21da2f4: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da2f9: lea    rsi,[rsp+0x10]
    0x21da2fe: mov    rdi,rax
    0x21da301: call   21db150 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_6, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_6&&)>
    0x21da306: mov    QWORD PTR [rsp+0x10],rbx
    0x21da30b: lea    rdi,[rip+0xc59d03]        # 2e34015 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x235>
    0x21da312: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da317: mov    DWORD PTR [rsp+0xc],eax
    0x21da31b: lea    rsi,[rsp+0xc]
    0x21da320: mov    rdi,rbx
    0x21da323: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da328: lea    rsi,[rsp+0x10]
    0x21da32d: mov    rdi,rax
    0x21da330: call   21db190 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_7, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_7&&)>
    0x21da335: mov    QWORD PTR [rsp+0x10],rbx
    0x21da33a: lea    rdi,[rip+0xc59cdf]        # 2e34020 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x240>
    0x21da341: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da346: mov    DWORD PTR [rsp+0xc],eax
    0x21da34a: lea    rsi,[rsp+0xc]
    0x21da34f: mov    rdi,rbx
    0x21da352: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da357: lea    rsi,[rsp+0x10]
    0x21da35c: mov    rdi,rax
    0x21da35f: call   21db1d0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_8, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_8&&)>
    0x21da364: mov    QWORD PTR [rsp+0x10],rbx
    0x21da369: lea    rdi,[rip+0xc59cbd]        # 2e3402d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x24d>
    0x21da370: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da375: mov    DWORD PTR [rsp+0xc],eax
    0x21da379: lea    rsi,[rsp+0xc]
    0x21da37e: mov    rdi,rbx
    0x21da381: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da386: lea    rsi,[rsp+0x10]
    0x21da38b: mov    rdi,rax
    0x21da38e: call   21db210 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_9, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_9&&)>
    0x21da393: mov    QWORD PTR [rsp+0x10],rbx
    0x21da398: lea    rdi,[rip+0xc59c9a]        # 2e34039 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x259>
    0x21da39f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da3a4: mov    DWORD PTR [rsp+0xc],eax
    0x21da3a8: lea    rsi,[rsp+0xc]
    0x21da3ad: mov    rdi,rbx
    0x21da3b0: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da3b5: lea    rsi,[rsp+0x10]
    0x21da3ba: mov    rdi,rax
    0x21da3bd: call   21db250 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_10, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_10&&)>
    0x21da3c2: mov    QWORD PTR [rsp+0x10],rbx
    0x21da3c7: lea    rdi,[rip+0xc59c7a]        # 2e34048 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x268>
    0x21da3ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da3d3: mov    DWORD PTR [rsp+0xc],eax
    0x21da3d7: lea    rsi,[rsp+0xc]
    0x21da3dc: mov    rdi,rbx
    0x21da3df: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da3e4: lea    rsi,[rsp+0x10]
    0x21da3e9: mov    rdi,rax
    0x21da3ec: call   21db290 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_11, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_11&&)>
    0x21da3f1: mov    QWORD PTR [rsp+0x10],rbx
    0x21da3f6: lea    rdi,[rip+0xc59c59]        # 2e34056 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x276>
    0x21da3fd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da402: mov    DWORD PTR [rsp+0xc],eax
    0x21da406: lea    rsi,[rsp+0xc]
    0x21da40b: mov    rdi,rbx
    0x21da40e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da413: lea    rsi,[rsp+0x10]
    0x21da418: mov    rdi,rax
    0x21da41b: call   21db2d0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_12, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_12&&)>
    0x21da420: mov    QWORD PTR [rsp+0x10],rbx
    0x21da425: lea    rdi,[rip+0xc59c34]        # 2e34060 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x280>
    0x21da42c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da431: mov    DWORD PTR [rsp+0xc],eax
    0x21da435: lea    rsi,[rsp+0xc]
    0x21da43a: mov    rdi,rbx
    0x21da43d: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da442: lea    rsi,[rsp+0x10]
    0x21da447: mov    rdi,rax
    0x21da44a: call   21db310 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_13, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_13&&)>
    0x21da44f: mov    QWORD PTR [rsp+0x10],rbx
    0x21da454: lea    rdi,[rip+0xc59c0f]        # 2e3406a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x28a>
    0x21da45b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da460: mov    DWORD PTR [rsp+0xc],eax
    0x21da464: lea    rsi,[rsp+0xc]
    0x21da469: mov    rdi,rbx
    0x21da46c: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da471: lea    rsi,[rsp+0x10]
    0x21da476: mov    rdi,rax
    0x21da479: call   21db350 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_14, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_14&&)>
    0x21da47e: mov    rdx,QWORD PTR [rip+0x1947b03]        # 3b21f88 <GameCore::AI::VictorySupportFunctions::HasScientificWonder(GameCore::Player::Instance const&, int, char const*)+0x1946bf8>
    0x21da485: lea    rdi,[rsp+0x10]
    0x21da48a: xor    ecx,ecx
    0x21da48c: mov    rsi,rbx
    0x21da48f: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da494: lea    rdi,[rip+0xc59bde]        # 2e34079 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x299>
    0x21da49b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da4a0: mov    DWORD PTR [rsp+0xc],eax
    0x21da4a4: lea    rsi,[rsp+0xc]
    0x21da4a9: mov    rdi,rbx
    0x21da4ac: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da4b1: lea    r14,[rsp+0x10]
    0x21da4b6: mov    rdi,rax
    0x21da4b9: mov    rsi,r14
    0x21da4bc: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da4c1: mov    rdi,r14
    0x21da4c4: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da4c9: mov    rdx,QWORD PTR [rip+0x1947468]        # 3b21938 <GameCore::AI::VictorySupportFunctions::HasTechLead(GameCore::Player::Instance const&, int, char const*)+0x1946418>
    0x21da4d0: lea    rdi,[rsp+0x10]
    0x21da4d5: xor    ecx,ecx
    0x21da4d7: mov    rsi,rbx
    0x21da4da: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da4df: lea    rdi,[rip+0xc59ba7]        # 2e3408d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2ad>
    0x21da4e6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da4eb: mov    DWORD PTR [rsp+0xc],eax
    0x21da4ef: lea    rsi,[rsp+0xc]
    0x21da4f4: mov    rdi,rbx
    0x21da4f7: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da4fc: lea    r14,[rsp+0x10]
    0x21da501: mov    rdi,rax
    0x21da504: mov    rsi,r14
    0x21da507: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da50c: mov    rdi,r14
    0x21da50f: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da514: mov    rdx,QWORD PTR [rip+0x1946b25]        # 3b21040 <GameCore::AI::VictorySupportFunctions::FinishedSpaceProject(GameCore::Player::Instance const&, int, char const*)+0x1945a50>
    0x21da51b: lea    rdi,[rsp+0x10]
    0x21da520: xor    ecx,ecx
    0x21da522: mov    rsi,rbx
    0x21da525: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da52a: lea    rdi,[rip+0xc59b6a]        # 2e3409b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2bb>
    0x21da531: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da536: mov    DWORD PTR [rsp+0xc],eax
    0x21da53a: lea    rsi,[rsp+0xc]
    0x21da53f: mov    rdi,rbx
    0x21da542: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da547: lea    r14,[rsp+0x10]
    0x21da54c: mov    rdi,rax
    0x21da54f: mov    rsi,r14
    0x21da552: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da557: mov    rdi,r14
    0x21da55a: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da55f: mov    rdx,QWORD PTR [rip+0x1947802]        # 3b21d68 <GameCore::AI::VictorySupportFunctions::BehindInMilitary(GameCore::Player::Instance const&, int, char const*)+0x19466e8>
    0x21da566: lea    rdi,[rsp+0x10]
    0x21da56b: xor    ecx,ecx
    0x21da56d: mov    rsi,rbx
    0x21da570: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da575: lea    rdi,[rip+0xc59b36]        # 2e340b2 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2d2>
    0x21da57c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da581: mov    DWORD PTR [rsp+0xc],eax
    0x21da585: lea    rsi,[rsp+0xc]
    0x21da58a: mov    rdi,rbx
    0x21da58d: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da592: lea    r14,[rsp+0x10]
    0x21da597: mov    rdi,rax
    0x21da59a: mov    rsi,r14
    0x21da59d: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da5a2: mov    rdi,r14
    0x21da5a5: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da5aa: mov    rdx,QWORD PTR [rip+0x193c057]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da5b1: lea    rdi,[rsp+0x10]
    0x21da5b6: xor    ecx,ecx
    0x21da5b8: mov    rsi,rbx
    0x21da5bb: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da5c0: lea    rdi,[rip+0xc59af9]        # 2e340c0 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2e0>
    0x21da5c7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da5cc: mov    DWORD PTR [rsp+0xc],eax
    0x21da5d0: lea    rsi,[rsp+0xc]
    0x21da5d5: mov    rdi,rbx
    0x21da5d8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da5dd: lea    r14,[rsp+0x10]
    0x21da5e2: mov    rdi,rax
    0x21da5e5: mov    rsi,r14
    0x21da5e8: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da5ed: mov    rdi,r14
    0x21da5f0: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da5f5: mov    rdx,QWORD PTR [rip+0x193c00c]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da5fc: lea    rdi,[rsp+0x10]
    0x21da601: xor    ecx,ecx
    0x21da603: mov    rsi,rbx
    0x21da606: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da60b: lea    rdi,[rip+0xc59acc]        # 2e340de <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2fe>
    0x21da612: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da617: mov    DWORD PTR [rsp+0xc],eax
    0x21da61b: lea    rsi,[rsp+0xc]
    0x21da620: mov    rdi,rbx
    0x21da623: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da628: lea    r14,[rsp+0x10]
    0x21da62d: mov    rdi,rax
    0x21da630: mov    rsi,r14
    0x21da633: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da638: mov    rdi,r14
    0x21da63b: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da640: mov    rdx,QWORD PTR [rip+0x193bfc1]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da647: lea    rdi,[rsp+0x10]
    0x21da64c: xor    ecx,ecx
    0x21da64e: mov    rsi,rbx
    0x21da651: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da656: lea    rdi,[rip+0xc59aa1]        # 2e340fe <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x31e>
    0x21da65d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da662: mov    DWORD PTR [rsp+0xc],eax
    0x21da666: lea    rsi,[rsp+0xc]
    0x21da66b: mov    rdi,rbx
    0x21da66e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da673: lea    r14,[rsp+0x10]
    0x21da678: mov    rdi,rax
    0x21da67b: mov    rsi,r14
    0x21da67e: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da683: mov    rdi,r14
    0x21da686: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da68b: mov    rdx,QWORD PTR [rip+0x192ed36]        # 3b093c8 <GameCore::AI::VictorySupportFunctions::HasAgenda(GameCore::Player::Instance const&, int, char const*)+0x192dc58>
    0x21da692: lea    rdi,[rsp+0x10]
    0x21da697: xor    ecx,ecx
    0x21da699: mov    rsi,rbx
    0x21da69c: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da6a1: lea    rdi,[rip+0xc59a7b]        # 2e34123 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x343>
    0x21da6a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da6ad: mov    DWORD PTR [rsp+0xc],eax
    0x21da6b1: lea    rsi,[rsp+0xc]
    0x21da6b6: mov    rdi,rbx
    0x21da6b9: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da6be: lea    r14,[rsp+0x10]
    0x21da6c3: mov    rdi,rax
    0x21da6c6: mov    rsi,r14
    0x21da6c9: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da6ce: mov    rdi,r14
    0x21da6d1: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da6d6: mov    rdx,QWORD PTR [rip+0x192da0b]        # 3b080e8 <GameCore::AI::VictorySupportFunctions::CanSeeSettleSpot(GameCore::Player::Instance const&, int, char const*)+0x192c8f8>
    0x21da6dd: lea    rdi,[rsp+0x10]
    0x21da6e2: xor    ecx,ecx
    0x21da6e4: mov    rsi,rbx
    0x21da6e7: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da6ec: lea    rdi,[rip+0xc59a3b]        # 2e3412e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x34e>
    0x21da6f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da6f8: mov    DWORD PTR [rsp+0xc],eax
    0x21da6fc: lea    rsi,[rsp+0xc]
    0x21da701: mov    rdi,rbx
    0x21da704: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da709: lea    r14,[rsp+0x10]
    0x21da70e: mov    rdi,rax
    0x21da711: mov    rsi,r14
    0x21da714: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da719: mov    rdi,r14
    0x21da71c: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da721: mov    rdx,QWORD PTR [rip+0x19411c8]        # 3b1b8f0 <GameCore::AI::VictorySupportFunctions::FewCities(GameCore::Player::Instance const&, int, char const*)+0x19400a0>
    0x21da728: lea    rdi,[rsp+0x10]
    0x21da72d: xor    ecx,ecx
    0x21da72f: mov    rsi,rbx
    0x21da732: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da737: lea    rdi,[rip+0xc59a00]        # 2e3413e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x35e>
    0x21da73e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da743: mov    DWORD PTR [rsp+0xc],eax
    0x21da747: lea    rsi,[rsp+0xc]
    0x21da74c: mov    rdi,rbx
    0x21da74f: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da754: lea    r14,[rsp+0x10]
    0x21da759: mov    rdi,rax
    0x21da75c: mov    rsi,r14
    0x21da75f: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da764: mov    rdi,r14
    0x21da767: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da76c: mov    rdx,QWORD PTR [rip+0x193ddc5]        # 3b18538 <GameCore::AI::VictorySupportFunctions::FewCityUnderThreat(GameCore::Player::Instance const&, int, char const*)+0x193ccc8>
    0x21da773: lea    rdi,[rsp+0x10]
    0x21da778: xor    ecx,ecx
    0x21da77a: mov    rsi,rbx
    0x21da77d: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da782: lea    rdi,[rip+0xc599c2]        # 2e3414b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x36b>
    0x21da789: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da78e: mov    DWORD PTR [rsp+0xc],eax
    0x21da792: lea    rsi,[rsp+0xc]
    0x21da797: mov    rdi,rbx
    0x21da79a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da79f: lea    r14,[rsp+0x10]
    0x21da7a4: mov    rdi,rax
    0x21da7a7: mov    rsi,r14
    0x21da7aa: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da7af: mov    rdi,r14
    0x21da7b2: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da7b7: mov    rdx,QWORD PTR [rip+0x1930e5a]        # 3b0b618 <GameCore::AI::VictorySupportFunctions::FewMajorWars(GameCore::Player::Instance const&, int, char const*)+0x192fcf8>
    0x21da7be: lea    rdi,[rsp+0x10]
    0x21da7c3: xor    ecx,ecx
    0x21da7c5: mov    rsi,rbx
    0x21da7c8: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da7cd: lea    rdi,[rip+0xc5998b]        # 2e3415f <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x37f>
    0x21da7d4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da7d9: mov    DWORD PTR [rsp+0xc],eax
    0x21da7dd: lea    rsi,[rsp+0xc]
    0x21da7e2: mov    rdi,rbx
    0x21da7e5: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da7ea: lea    r14,[rsp+0x10]
    0x21da7ef: mov    rdi,rax
    0x21da7f2: mov    rsi,r14
    0x21da7f5: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da7fa: mov    rdi,r14
    0x21da7fd: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da802: mov    rdx,QWORD PTR [rip+0x192d04f]        # 3b07858 <GameCore::AI::VictorySupportFunctions::IsInDarkAge(GameCore::Player::Instance const&, int, char const*)+0x192bf18>
    0x21da809: lea    rdi,[rsp+0x10]
    0x21da80e: xor    ecx,ecx
    0x21da810: mov    rsi,rbx
    0x21da813: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da818: lea    rdi,[rip+0xc5994f]        # 2e3416e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x38e>
    0x21da81f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da824: mov    DWORD PTR [rsp+0xc],eax
    0x21da828: lea    rsi,[rsp+0xc]
    0x21da82d: mov    rdi,rbx
    0x21da830: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da835: lea    r14,[rsp+0x10]
    0x21da83a: mov    rdi,rax
    0x21da83d: mov    rsi,r14
    0x21da840: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da845: mov    rdi,r14
    0x21da848: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da84d: mov    rdx,QWORD PTR [rip+0x1932264]        # 3b0cab8 <GameCore::AI::VictorySupportFunctions::CallLuaFunction(GameCore::Player::Instance const&, int, char const*)+0x1931148>
    0x21da854: lea    rdi,[rsp+0x10]
    0x21da859: xor    ecx,ecx
    0x21da85b: mov    rsi,rbx
    0x21da85e: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da863: lea    rdi,[rip+0xc59913]        # 2e3417d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x39d>
    0x21da86a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da86f: mov    DWORD PTR [rsp+0xc],eax
    0x21da873: lea    rsi,[rsp+0xc]
    0x21da878: mov    rdi,rbx
    0x21da87b: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da880: lea    r14,[rsp+0x10]
    0x21da885: mov    rdi,rax
    0x21da888: mov    rsi,r14
    0x21da88b: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da890: mov    rdi,r14
    0x21da893: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da898: mov    rdx,QWORD PTR [rip+0x193fd71]        # 3b1a610 <GameCore::AI::VictorySupportFunctions::IsOnIsland(GameCore::Player::Instance const&, int, char const*)+0x193ebc0>
    0x21da89f: lea    rdi,[rsp+0x10]
    0x21da8a4: xor    ecx,ecx
    0x21da8a6: mov    rsi,rbx
    0x21da8a9: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da8ae: lea    rdi,[rip+0xc598da]        # 2e3418f <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3af>
    0x21da8b5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da8ba: mov    DWORD PTR [rsp+0xc],eax
    0x21da8be: lea    rsi,[rsp+0xc]
    0x21da8c3: mov    rdi,rbx
    0x21da8c6: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da8cb: lea    r14,[rsp+0x10]
    0x21da8d0: mov    rdi,rax
    0x21da8d3: mov    rsi,r14
    0x21da8d6: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da8db: mov    rdi,r14
    0x21da8de: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da8e3: mov    rdx,QWORD PTR [rip+0x192f35e]        # 3b09c48 <GameCore::AI::VictorySupportFunctions::CannotFoundReligion(GameCore::Player::Instance const&, int, char const*)+0x192e1d8>
    0x21da8ea: lea    rdi,[rsp+0x10]
    0x21da8ef: xor    ecx,ecx
    0x21da8f1: mov    rsi,rbx
    0x21da8f4: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da8f9: lea    rdi,[rip+0xc5989c]        # 2e3419c <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3bc>
    0x21da900: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da905: mov    DWORD PTR [rsp+0xc],eax
    0x21da909: lea    rsi,[rsp+0xc]
    0x21da90e: mov    rdi,rbx
    0x21da911: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da916: lea    r14,[rsp+0x10]
    0x21da91b: mov    rdi,rax
    0x21da91e: mov    rsi,r14
    0x21da921: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da926: mov    rdi,r14
    0x21da929: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da92e: mov    rdx,QWORD PTR [rip+0x192fa6b]        # 3b0a3a0 <GameCore::AI::VictorySupportFunctions::HandicapBelow(GameCore::Player::Instance const&, int, char const*)+0x192e850>
    0x21da935: lea    rdi,[rsp+0x10]
    0x21da93a: xor    ecx,ecx
    0x21da93c: mov    rsi,rbx
    0x21da93f: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da944: lea    rdi,[rip+0xc59867]        # 2e341b2 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3d2>
    0x21da94b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da950: mov    DWORD PTR [rsp+0xc],eax
    0x21da954: lea    rsi,[rsp+0xc]
    0x21da959: mov    rdi,rbx
    0x21da95c: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da961: lea    r14,[rsp+0x10]
    0x21da966: mov    rdi,rax
    0x21da969: mov    rsi,r14
    0x21da96c: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da971: mov    rdi,r14
    0x21da974: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da979: mov    rdx,QWORD PTR [rip+0x19392a8]        # 3b13c28 <GameCore::AI::VictorySupportFunctions::ReligionDestroyed(GameCore::Player::Instance const&, int, char const*)+0x19380b8>
    0x21da980: lea    rdi,[rsp+0x10]
    0x21da985: xor    ecx,ecx
    0x21da987: mov    rsi,rbx
    0x21da98a: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da98f: lea    rdi,[rip+0xc59831]        # 2e341c7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3e7>
    0x21da996: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da99b: mov    DWORD PTR [rsp+0xc],eax
    0x21da99f: lea    rsi,[rsp+0xc]
    0x21da9a4: mov    rdi,rbx
    0x21da9a7: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da9ac: lea    r14,[rsp+0x10]
    0x21da9b1: mov    rdi,rax
    0x21da9b4: mov    rsi,r14
    0x21da9b7: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da9bc: mov    rdi,r14
    0x21da9bf: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da9c4: mov    rdx,QWORD PTR [rip+0x193212d]        # 3b0caf8 <GameCore::AI::VictorySupportFunctions::IsNotMajorCiv(GameCore::Player::Instance const&, int, char const*)+0x1930e68>
    0x21da9cb: lea    rdi,[rsp+0x10]
    0x21da9d0: xor    ecx,ecx
    0x21da9d2: mov    rsi,rbx
    0x21da9d5: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da9da: lea    rdi,[rip+0xc597f9]        # 2e341da <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3fa>
    0x21da9e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da9e6: mov    DWORD PTR [rsp+0xc],eax
    0x21da9ea: lea    rsi,[rsp+0xc]
    0x21da9ef: mov    rdi,rbx
    0x21da9f2: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da9f7: lea    rbx,[rsp+0x10]
    0x21da9fc: mov    rdi,rax
    0x21da9ff: mov    rsi,rbx
    0x21daa02: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21daa07: mov    rdi,rbx
    0x21daa0a: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21daa0f: add    rsp,0x48
    0x21daa13: pop    rbx
    0x21daa14: pop    r14
    0x21daa16: ret
    0x21daa17: jmp    21daa4d
    0x21daa19: jmp    21daa4d
    0x21daa1b: jmp    21daa4d
    0x21daa1d: jmp    21daa4d
    0x21daa1f: jmp    21daa4d
    0x21daa21: jmp    21daa4d
    0x21daa23: jmp    21daa4d
    0x21daa25: jmp    21daa4d
    0x21daa27: jmp    21daa4d
    0x21daa29: jmp    21daa4d
    0x21daa2b: jmp    21daa4d
    0x21daa2d: jmp    21daa4d
    0x21daa2f: jmp    21daa4d
    0x21daa31: jmp    21daa4d
    0x21daa33: jmp    21daa4d
    0x21daa35: jmp    21daa4d
    0x21daa37: jmp    21daa4d
    0x21daa39: jmp    21daa4d
    0x21daa3b: jmp    21daa4d
    0x21daa3d: jmp    21daa4d
    0x21daa3f: jmp    21daa4d
    0x21daa41: jmp    21daa4d
    0x21daa43: jmp    21daa4d
    0x21daa45: jmp    21daa4d
    0x21daa47: jmp    21daa4d
    0x21daa49: jmp    21daa4d
    0x21daa4b: jmp    21daa4d
    0x21daa4d: mov    rbx,rax
    0x21daa50: lea    rdi,[rsp+0x10]
    0x21daa55: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21daa5a: mov    rdi,rbx
    0x21daa5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto add = [this](const char* name, auto method) {
        m_victoryConditionFunctions[Utilities::MakeHash(name)] = Message::Slot(this, method);
    };
    m_victoryConditionFunctions[Utilities::MakeHash("Good Faith City")] =
        // Linux XP2 RVA 0x21dc250
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldCity(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_FAITH")});
        };
    add("Founded Religion", &VictorySupportFunctions::FoundedReligion);
    add("Unconverted Cities", &VictorySupportFunctions::UnconvertedCities);
    m_victoryConditionFunctions[Utilities::MakeHash("Good Culture City")] =
        // Linux XP2 RVA 0x21dc350
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldCity(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE")});
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Good Culture")] =
        // Linux XP2 RVA 0x21dc450
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldEmpire(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE")});
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Has Great Writer")] =
        // Linux XP2 RVA 0x21dc550
        [this](const Player::Instance& player, int threshold, const char*) {
            return HasGreatPerson(player, threshold, Definitions::GetGreatPersonClassDefinitions().Find(
                Utilities::MakeHash("GREAT_PERSON_CLASS_WRITER")));
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Has Great Artist")] =
        // Linux XP2 RVA 0x21dc680
        [this](const Player::Instance& player, int threshold, const char*) {
            return HasGreatPerson(player, threshold, Definitions::GetGreatPersonClassDefinitions().Find(
                Utilities::MakeHash("GREAT_PERSON_CLASS_ARTIST")));
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Has Great Musician")] =
        // Linux XP2 RVA 0x21dc7b0
        [this](const Player::Instance& player, int threshold, const char*) {
            return HasGreatPerson(player, threshold, Definitions::GetGreatPersonClassDefinitions().Find(
                Utilities::MakeHash("GREAT_PERSON_CLASS_MUSICIAN")));
        };
    add("Has Great Works", &VictorySupportFunctions::HasGreatWorks);
    add("Has Taken Capital", &VictorySupportFunctions::HasTakenCapital);
    add("Has Opponents", &VictorySupportFunctions::HasOpponents);
    add("Leads Military", &VictorySupportFunctions::AheadInMilitary);
    add("Leads Score", &VictorySupportFunctions::AheadInScore);
    add("Next Lower Score", &VictorySupportFunctions::LeadsNextPlaceInScore);
    m_victoryConditionFunctions[Utilities::MakeHash("Good Tech City")] =
        // Linux XP2 RVA 0x21dc8e0
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldCity(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE")});
        };
    // Linux XP2 RVA 0x21dc9e0 0x21dcaf0 0x21dcc00 0x21dcd10 0x21dce20 0x21dcf30 0x21dd040 0x21dd150
    const auto era = [this](const char* name, const char* type) {
        m_victoryConditionFunctions[Utilities::MakeHash(name)] =
            [this, type](const Player::Instance& player, int threshold, const char*) {
                return IsInEra(player, threshold, Utilities::MakeHash(type));
            };
    };
    era("Is Ancient", "ERA_ANCIENT");
    era("Is Classical", "ERA_CLASSICAL");
    era("Is Medieval", "ERA_MEDIEVAL");
    era("Is Renaissance", "ERA_RENAISSANCE");
    era("Is Industrial", "ERA_INDUSTRIAL");
    era("Is Modern", "ERA_MODERN");
    era("Is Atomic", "ERA_ATOMIC");
    era("Is Information", "ERA_INFORMATION");
    add("Has Science Wonders", &VictorySupportFunctions::HasScientificWonder);
    add("Has Tech Lead", &VictorySupportFunctions::HasTechLead);
    add("Finished Space Project", &VictorySupportFunctions::FinishedSpaceProject);
    add("Lags Military", &VictorySupportFunctions::BehindInMilitary);
    // XP2 binds these three names to HasTakenCapital too (same GOT entry at 0x3b16608).
    add("Has Diplomatic Victory Points", &VictorySupportFunctions::HasTakenCapital);
    add("Leads Diplomatic Victory Points", &VictorySupportFunctions::HasTakenCapital);
    add("Percentage Diplomatic Victory Points", &VictorySupportFunctions::HasTakenCapital);
    add("Has Agenda", &VictorySupportFunctions::HasAgenda);
    add("Has Settle Spot", &VictorySupportFunctions::CanSeeSettleSpot);
    add("Fewer Cities", &VictorySupportFunctions::FewCities);
    add("Cities Under Threat", &VictorySupportFunctions::FewCityUnderThreat);
    add("Major Civ Wars", &VictorySupportFunctions::FewMajorWars);
    add("Is On Island", &VictorySupportFunctions::IsOnIsland);
    add("Cannot Found Religion", &VictorySupportFunctions::CannotFoundReligion);
    add("Handicap at or below", &VictorySupportFunctions::HandicapBelow);
    add("Religion Destroyed", &VictorySupportFunctions::ReligionDestroyed);
    add("Is Not Major", &VictorySupportFunctions::IsNotMajorCiv);
}

// Linux XP2 RVA 0x21daab0
bool VictorySupportFunctions::FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* faith = player.GetReligion();
    const auto* game = victoryReligion(player);
    return faith && game && faith->HasCreatedReligion(*game);
}

// Linux XP2 RVA 0x21daad0
bool VictorySupportFunctions::UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    if (!player.external_targets) return false;
    int count = 0;
    for (const auto& city : player.GetTargets().GetKnowledgeBase().GetKnownCities())
        if (int(city.GetReligion()) <= 0) ++count;
    return count >= threshold;
}

// Linux XP2 RVA 0x21dac90
bool VictorySupportFunctions::HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* collection = civicRules(player).works;
    int count = 0;
    if (collection)
        for (const auto& work : collection->works)
            if (work.player == player.GetID()) ++count;
    return count >= threshold;
}

// XP2 pending 0x21dad10
bool VictorySupportFunctions::TouristsTaken(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dad10: push   rbp
    0x21dad11: push   r15
    0x21dad13: push   r14
    0x21dad15: push   r13
    0x21dad17: push   r12
    0x21dad19: push   rbx
    0x21dad1a: push   rax
    0x21dad1b: mov    r14d,edx
    0x21dad1e: mov    r15,rsi
    0x21dad21: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dad26: mov    rdi,rax
    0x21dad29: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dad2e: mov    rbp,rax
    0x21dad31: mov    rdi,rbp
    0x21dad34: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dad39: mov    rbx,rax
    0x21dad3c: mov    rdi,rbp
    0x21dad3f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dad44: mov    r12,rax
    0x21dad47: xor    r13d,r13d
    0x21dad4a: cmp    rbx,r12
    0x21dad4d: je     21dadbb
    0x21dad4f: nop
    0x21dad50: mov    rdi,QWORD PTR [rbx]
    0x21dad53: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dad58: mov    ebp,eax
    0x21dad5a: mov    rdi,r15
    0x21dad5d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dad62: cmp    ebp,eax
    0x21dad64: je     21dad7d
    0x21dad66: mov    rdi,QWORD PTR [rbx]
    0x21dad69: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21dad6e: mov    rdi,rax
    0x21dad71: call   1e03a10 <GameCore::Player::Culture::GetStaycationers() const@plt>
    0x21dad76: cmp    r13d,eax
    0x21dad79: cmovl  r13d,eax
    0x21dad7d: add    rbx,0x8
    0x21dad81: cmp    r12,rbx
    0x21dad84: jne    21dad50
    0x21dad86: test   r13d,r13d
    0x21dad89: jle    21dadb8
    0x21dad8b: mov    rdi,r15
    0x21dad8e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21dad93: mov    rdi,rax
    0x21dad96: call   1e893e0 <GameCore::Player::Culture::GetTouristsTo() const@plt>
    0x21dad9b: imul   r13d,r14d
    0x21dad9f: cvtsi2ss xmm0,r13d
    0x21dada4: mulss  xmm0,DWORD PTR [rip+0xc22dd8]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21dadac: cvttss2si ecx,xmm0
    0x21dadb0: cmp    eax,ecx
    0x21dadb2: setge  r13b
    0x21dadb6: jmp    21dadbb
    0x21dadb8: xor    r13d,r13d
    0x21dadbb: mov    eax,r13d
    0x21dadbe: add    rsp,0x8
    0x21dadc2: pop    rbx
    0x21dadc3: pop    r12
    0x21dadc5: pop    r13
    0x21dadc7: pop    r14
    0x21dadc9: pop    r15
    0x21dadcb: pop    rbp
    0x21dadcc: ret
    */
    xp2::unimplemented(0x21dad10);
}

// Linux XP2 RVA 0x21dadd0
bool VictorySupportFunctions::HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *) {
    int taken = 0;
    if (const auto* cities = player.GetCities()) {
        for (const auto& [id, city] : cities->GetList())
            if (Simulation::CityTransfer::IsOriginalCapital(city) &&
                Simulation::CityTransfer::GetOriginalOwner(city) != player.GetID()) ++taken;
    }
    return taken >= threshold;
}

// Linux XP2 RVA 0x21dae90
bool VictorySupportFunctions::HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* diplomacy = player.GetDiplomacy();
    const auto* relations = victoryRelations(player);
    if (!diplomacy || !relations) return false;
    int count = 0;
    for (int id : player.game->GetAliveMajorIDs()) {
        if (diplomacy->HasDenounced(id) || diplomacy->HasBeenDenouncedBy(id, *relations) ||
            relations->IsAtWar(player.GetID(), id)) ++count;
    }
    return count >= threshold;
}

// Linux XP2 RVA 0x21daf30
bool VictorySupportFunctions::AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats) return false;
    int rank = int(player.game->GetAliveMajorsCount());
    const auto strength = stats->GetMilitaryStrength(-1, true);
    const int cutoff = victoryCutoff(rank, float(threshold) * 0.01f);
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = player.game->players.at(id).GetStats();
        if (!rival) return false;
        if (rival->GetMilitaryStrength(-1, true) > strength && --rank <= cutoff) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db000
bool VictorySupportFunctions::AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* scoring = victoryScoring(player);
    if (!player.game || !scoring) return false;
    int rank = int(player.game->GetAliveMajorsCount());
    const int turn = player.game->GetCurrentGameTurn();
    const int score = scoring->GetScore(turn);
    const int cutoff = victoryCutoff(rank, float(threshold) * 0.01f);
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = victoryScoring(player.game->players.at(id));
        if (!rival) return false;
        if (rival->GetScore(turn) > score && --rank <= cutoff) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db0b0
bool VictorySupportFunctions::LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* scoring = victoryScoring(player);
    if (!player.game || !scoring) return false;
    const int turn = player.game->GetCurrentGameTurn();
    const int score = scoring->GetScore(turn);
    int next = -1;
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = victoryScoring(player.game->players.at(id));
        if (!rival) return false;
        const int other = rival->GetScore(turn);
        if (other < score && (next < 0 || other >= next)) next = other;
    }
    return int(unsigned(next) + unsigned(threshold)) < score;
}

// Linux XP2 RVA 0x21db390
bool VictorySupportFunctions::HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto science = Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE");
    int count = 0;
    for (const auto& building : Definitions::GetBuildingDefinitions()) {
        if (!building->IsIsWonder()) continue;
        for (const auto* change : building->GetYieldChanges()) {
            if (!change || !change->GetYieldReference() ||
                int(change->GetYieldReference()->GetCollectionIndex()) != science) continue;
            if (const auto* cities = player.GetCities()) {
                for (const auto& [id, city] : cities->GetList()) {
                    if (city.GetBuildings().HasBuilding(int(building->GetCollectionIndex()))) {
                        ++count;
                        break;
                    }
                }
            }
            break;
        }
    }
    return count >= threshold;
}

// Linux XP2 RVA 0x21db520
bool VictorySupportFunctions::HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats) return false;
    const int count = int(player.game->GetAliveMajorsCount());
    const int techs = stats->GetNumTechsResearched();
    const int cutoff = victoryCutoff(count, float(threshold) * 0.01f);
    int ahead = 0;
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = player.game->players.at(id).GetStats();
        if (!rival) return false;
        if (rival->GetNumTechsResearched() > techs && ahead++ >= cutoff) return false;
    }
    return true;
}

// Linux XP2 RVA 0x21db5f0
bool VictorySupportFunctions::FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    int finished = 0;
    for (const auto& project : Definitions::GetProjectDefinitions()) {
        if (project->IsSpaceRace() && stats &&
            stats->projects.GetNumProjectsAdvanced(project->GetCollectionIndex()) > 0) ++finished;
    }
    return finished >= threshold;
}

// Linux XP2 RVA 0x21db680
bool VictorySupportFunctions::BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats) return false;
    const int count = int(player.game->GetAliveMajorsCount());
    const auto strength = stats->GetMilitaryStrength(-1, true);
    const int cutoff = victoryCutoff(count, 1.0f - float(threshold) * 0.01f);
    int rank = 1;
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = player.game->players.at(id).GetStats();
        if (!rival) return false;
        if (rival->GetMilitaryStrength(-1, true) > strength && ++rank >= cutoff) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db770
bool VictorySupportFunctions::HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName) {
    const auto* agenda = agendaName ? Definitions::GetAgendaDefinitions().Find(agendaName) : nullptr;
    const int index = agenda ? static_cast<int>(agenda->GetCollectionIndex()) : -1;
    const auto& agendas = player.GetAgendas();
    return std::find(agendas.begin(), agendas.end(), index) != agendas.end();
}

// Linux XP2 RVA 0x21db7f0
bool VictorySupportFunctions::CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *) {
    auto location = PlotCoord::Default();
    return player.grand_strategic_ai &&
        player.GetGrandStrategicAI().GetBestSettleLocation(location, PlotCoord::Default()) >= threshold;
}

// Linux XP2 RVA 0x21db850
bool VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetCities() && static_cast<int>(player.GetCities()->Size()) <= threshold;
}

// Linux XP2 RVA 0x21db870
bool VictorySupportFunctions::FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* cities = player.GetCities();
    if (!cities) return false;
    int threatened = 0;
    for (const auto& [id, city] : cities->GetList())
        if (city.HasCityBuildAI() && city.GetCityBuildAI().IsUnderThreat() && threatened++ >= threshold)
            return false;
    return true;
}

// Linux XP2 RVA 0x21db920
bool VictorySupportFunctions::FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* diplomacy = player.GetDiplomacy();
    const auto* relations = victoryRelations(player);
    return diplomacy && relations && diplomacy->NumMajorCivWars(*relations) <= threshold;
}

// XP2 pending 0x21db940
bool VictorySupportFunctions::IsInDarkAge(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db940: push   r14
    0x21db942: push   rbx
    0x21db943: push   rax
    0x21db944: mov    rbx,rsi
    0x21db947: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21db94c: mov    r14,rax
    0x21db94f: mov    rdi,rbx
    0x21db952: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db957: mov    rdi,r14
    0x21db95a: mov    esi,eax
    0x21db95c: add    rsp,0x8
    0x21db960: pop    rbx
    0x21db961: pop    r14
    0x21db963: jmp    1efa460 <GameCore::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x21db940);
}

// XP2 pending 0x21db970
bool VictorySupportFunctions::CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName) {
    /* XP2 assembly
    0x21db970: push   rbp
    0x21db971: push   r15
    0x21db973: push   r14
    0x21db975: push   r13
    0x21db977: push   r12
    0x21db979: push   rbx
    0x21db97a: sub    rsp,0x18
    0x21db97e: mov    r12,rcx
    0x21db981: mov    r15d,edx
    0x21db984: mov    rbp,rsi
    0x21db987: test   r12,r12
    0x21db98a: je     21dba18
    0x21db990: lea    rbx,[rsp+0x10]
    0x21db995: mov    rdi,rbx
    0x21db998: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x21db99d: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x21db9a2: mov    r14,rax
    0x21db9a5: mov    rdi,rbx
    0x21db9a8: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9ad: mov    rbx,rax
    0x21db9b0: mov    rax,QWORD PTR [rbx]
    0x21db9b3: mov    r13,QWORD PTR [rax+0x20]
    0x21db9b7: mov    rdi,rbp
    0x21db9ba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db9bf: mov    rdi,rbx
    0x21db9c2: mov    esi,eax
    0x21db9c4: call   r13
    0x21db9c7: lea    rdi,[rsp+0x10]
    0x21db9cc: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9d1: mov    rcx,QWORD PTR [rax]
    0x21db9d4: mov    rdi,rax
    0x21db9d7: mov    esi,r15d
    0x21db9da: call   QWORD PTR [rcx+0x20]
    0x21db9dd: mov    BYTE PTR [rsp+0xf],0x0
    0x21db9e2: lea    rdi,[rsp+0x10]
    0x21db9e7: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x21db9ec: lea    rcx,[rsp+0xf]
    0x21db9f1: mov    rdi,r14
    0x21db9f4: mov    rsi,r12
    0x21db9f7: mov    rdx,rax
    0x21db9fa: call   1e970e0 <GameCore::Lua::Utility::CallHook(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, bool&)@plt>
    0x21db9ff: mov    ebp,eax
    0x21dba01: cmp    BYTE PTR [rsp+0xf],0x0
    0x21dba06: setne  bl
    0x21dba09: lea    rdi,[rsp+0x10]
    0x21dba0e: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba13: test   bpl,bpl
    0x21dba16: jne    21dba1a
    0x21dba18: xor    ebx,ebx
    0x21dba1a: mov    eax,ebx
    0x21dba1c: add    rsp,0x18
    0x21dba20: pop    rbx
    0x21dba21: pop    r12
    0x21dba23: pop    r13
    0x21dba25: pop    r14
    0x21dba27: pop    r15
    0x21dba29: pop    rbp
    0x21dba2a: ret
    0x21dba2b: jmp    21dba2d
    0x21dba2d: mov    rbx,rax
    0x21dba30: lea    rdi,[rsp+0x10]
    0x21dba35: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba3a: mov    rdi,rbx
    0x21dba3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21db970);
}

// Linux XP2 RVA 0x21dba50
bool VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetGrandStrategicAI().IsOnIsland();
}

// Linux XP2 RVA 0x21dba70
bool VictorySupportFunctions::CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    if (FoundedReligion(player, threshold, nullptr)) return false;
    const auto prophet = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_GPP_PROPHET");
    for (const auto& type : Definitions::GetGreatPersonClassDefinitions()) {
        const auto* yield = type->GetPseudoYieldReference();
        if (!yield || int(yield->GetCollectionIndex()) != prophet) continue;
        if (!player.game || !player.game->components) return false;
        const auto* people = Game::GreatPeople::Get(*player.game->components);
        const int index = int(type->GetCollectionIndex());
        return people && !people->IsClassAvailable(GreatPersonClassTypes{index}) &&
            !people->past.CountPeopleReceivedByPlayer(index, player.GetID());
    }
    return true;
}

// Linux XP2 RVA 0x21dbb50
bool VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.difficulty <= threshold;
}

// Linux XP2 RVA 0x21dbb70
bool VictorySupportFunctions::ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *) {
    if (!player.game || !FoundedReligion(player, threshold, nullptr)) return false;
    const auto created = player.GetReligion()->GetReligionTypeCreated(*victoryReligion(player));
    if (created == -1) return false;
    for (int id : player.game->GetAlive()) {
        const auto* cities = player.game->players.at(id).GetCities();
        if (!cities) continue;
        for (const auto& [cityId, city] : cities->GetList())
            if (city.GetReligion().GetMajorityReligion() == created) return false;
    }
    return true;
}

// Linux XP2 RVA 0x21dbc90
bool VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetLevel(player.game->config) != Simulation::Initialization::major;
}

// Linux XP2 RVA 0x21dbca0
void VictorySupportFunctions::Uninitialize() {
    m_victoryConditionFunctions.clear();
}

// Linux XP2 RVA 0x21dbcb0
bool VictorySupportFunctions::GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    const auto* cities = player.GetCities();
    if (!cities || yield == YieldTypes{-1}) return false;
    for (const auto& [id, city] : cities->GetList()) {
        if (city.HasCityBuildAI() && city.GetCityBuildAI().YieldAdvantage(yield, false) >= FixedPoint{threshold})
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dbd90
bool VictorySupportFunctions::GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats || yield == YieldTypes{-1}) return false;
    const auto own = stats->GetYield(int(yield), true);
    const auto* diplomacy = player.GetDiplomacy();
    const auto& game = *player.game;
    const auto* relations = victoryRelations(player);
    int known = 0, atOrBelow = 0;
    for (int id : game.GetAliveMajors()) {
        const auto& other = game.players.at(id);
        if (other.GetID() == player.GetID()) {
            ++known;
            ++atOrBelow;
        } else if (diplomacy && relations && diplomacy->HasMet(other.GetID(), *relations)) {
            ++known;
            const auto* rival = other.GetStats();
            if (!rival) return false;
            if (rival->GetYield(int(yield), true) <= own) ++atOrBelow;
        }
    }
    return atOrBelow >= int(unsigned(known) * unsigned(threshold)) / 100;
}

// Linux XP2 RVA 0x21dbee0
bool VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType) {
    if (!gpType || !player.game || !player.game->components) return false;
    const auto index = gpType->GetCollectionIndex();
    const auto* people = Game::GreatPeople::Get(*player.game->components);
    return people && people->past.CountPeopleReceivedByPlayer(int(index), player.GetID()) >= threshold;
}

// Linux XP2 RVA 0x21dbf30
bool VictorySupportFunctions::IsInEra(const GameCore::Player::Instance & player, int, unsigned int eraHash) {
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* target = eras.Find(eraHash);
    if (!target || player.GetEra() == -1) return false;
    const auto* era = eras.At(player.GetEra());
    return era && era->GetChronologyIndex() >= target->GetChronologyIndex();
}

// XP2 pending 0x21dbfb0
bool VictorySupportFunctions::HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbfb0: push   rbp
    0x21dbfb1: push   rbx
    0x21dbfb2: push   rax
    0x21dbfb3: mov    ebp,edx
    0x21dbfb5: mov    rdi,rsi
    0x21dbfb8: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbfbd: mov    rdi,rax
    0x21dbfc0: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dbfc5: mov    rbx,rsp
    0x21dbfc8: mov    rdi,rbx
    0x21dbfcb: mov    rsi,rax
    0x21dbfce: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dbfd3: mov    rdi,rbx
    0x21dbfd6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dbfdb: cmp    eax,ebp
    0x21dbfdd: setge  al
    0x21dbfe0: add    rsp,0x8
    0x21dbfe4: pop    rbx
    0x21dbfe5: pop    rbp
    0x21dbfe6: ret
    */
    xp2::unimplemented(0x21dbfb0);
}

// XP2 pending 0x21dbff0
bool VictorySupportFunctions::LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbff0: push   rbp
    0x21dbff1: push   r15
    0x21dbff3: push   r14
    0x21dbff5: push   r13
    0x21dbff7: push   r12
    0x21dbff9: push   rbx
    0x21dbffa: sub    rsp,0x28
    0x21dbffe: mov    DWORD PTR [rsp+0x8],edx
    0x21dc002: mov    QWORD PTR [rsp+0x10],rsi
    0x21dc007: mov    rdi,rsi
    0x21dc00a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc00f: mov    rdi,rax
    0x21dc012: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc017: lea    rbx,[rsp+0x20]
    0x21dc01c: mov    rdi,rbx
    0x21dc01f: mov    rsi,rax
    0x21dc022: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc027: mov    rdi,rbx
    0x21dc02a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc02f: mov    DWORD PTR [rsp+0xc],eax
    0x21dc033: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dc038: mov    rdi,rax
    0x21dc03b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dc040: mov    rbx,rax
    0x21dc043: mov    rdi,rbx
    0x21dc046: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dc04b: mov    rbp,rax
    0x21dc04e: mov    rdi,rbx
    0x21dc051: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dc056: mov    r12,rax
    0x21dc059: mov    r13d,0x1
    0x21dc05f: cmp    rbp,r12
    0x21dc062: je     21dc0cb
    0x21dc064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dc070: mov    r14,QWORD PTR [rbp+0x0]
    0x21dc074: mov    rdi,r14
    0x21dc077: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc07c: mov    r15d,eax
    0x21dc07f: mov    rdi,QWORD PTR [rsp+0x10]
    0x21dc084: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc089: cmp    r15d,eax
    0x21dc08c: je     21dc0c2
    0x21dc08e: mov    rdi,r14
    0x21dc091: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc096: mov    rdi,rax
    0x21dc099: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc09e: lea    rbx,[rsp+0x18]
    0x21dc0a3: mov    rdi,rbx
    0x21dc0a6: mov    rsi,rax
    0x21dc0a9: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc0ae: mov    rdi,rbx
    0x21dc0b1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc0b6: xor    ecx,ecx
    0x21dc0b8: cmp    eax,DWORD PTR [rsp+0xc]
    0x21dc0bc: setg   cl
    0x21dc0bf: add    r13d,ecx
    0x21dc0c2: add    rbp,0x8
    0x21dc0c6: cmp    r12,rbp
    0x21dc0c9: jne    21dc070
    0x21dc0cb: cmp    r13d,DWORD PTR [rsp+0x8]
    0x21dc0d0: setl   al
    0x21dc0d3: add    rsp,0x28
    0x21dc0d7: pop    rbx
    0x21dc0d8: pop    r12
    0x21dc0da: pop    r13
    0x21dc0dc: pop    r14
    0x21dc0de: pop    r15
    0x21dc0e0: pop    rbp
    0x21dc0e1: ret
    */
    xp2::unimplemented(0x21dbff0);
}

// XP2 pending 0x21dc0f0
bool VictorySupportFunctions::PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dc0f0: push   rbp
    0x21dc0f1: push   r14
    0x21dc0f3: push   rbx
    0x21dc0f4: sub    rsp,0x10
    0x21dc0f8: mov    r14d,edx
    0x21dc0fb: mov    rbx,rsi
    0x21dc0fe: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21dc103: mov    rdi,rax
    0x21dc106: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x21dc10b: mov    rdi,rax
    0x21dc10e: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x21dc113: mov    ebp,eax
    0x21dc115: mov    rdi,rbx
    0x21dc118: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc11d: mov    rdi,rax
    0x21dc120: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc125: lea    rbx,[rsp+0x8]
    0x21dc12a: mov    rdi,rbx
    0x21dc12d: mov    rsi,rax
    0x21dc130: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc135: mov    rdi,rbx
    0x21dc138: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc13d: imul   eax,eax,0x64
    0x21dc140: imul   ebp,r14d
    0x21dc144: cmp    eax,ebp
    0x21dc146: setge  al
    0x21dc149: add    rsp,0x10
    0x21dc14d: pop    rbx
    0x21dc14e: pop    r14
    0x21dc150: pop    rbp
    0x21dc151: ret
    */
    xp2::unimplemented(0x21dc0f0);
}

} // namespace GameCore::AI

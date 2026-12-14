#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc84a0
void InitializeIndices() {
    auto& indices = Context::Globals::GetGame()->GetGlobalAi().indices;
    const auto resolve = []<class T>(T& index, const char* name) {
        index = Types::GetIndex(static_cast<T>(Utilities::MakeHash(name)));
    };

    resolve(indices.PSEUDOYIELD_CLEAR_BANDIT_CAMPS, "PSEUDOYIELD_CLEAR_BANDIT_CAMPS");
    resolve(indices.PSEUDOYIELD_CITY_BASE, "PSEUDOYIELD_CITY_BASE");
    resolve(indices.PSEUDOYIELD_CITY_DEFENSES, "PSEUDOYIELD_CITY_DEFENSES");
    resolve(indices.PSEUDOYIELD_CITY_DEFENDING_UNITS, "PSEUDOYIELD_CITY_DEFENDING_UNITS");
    resolve(indices.PSEUDOYIELD_CITY_ORIGINAL_CAPITAL, "PSEUDOYIELD_CITY_ORIGINAL_CAPITAL");
    resolve(indices.PSEUDOYIELD_CITY_POPULATION, "PSEUDOYIELD_CITY_POPULATION");
    resolve(indices.PSEUDOYIELD_DIPLOMATIC_FAVOR, "PSEUDOYIELD_DIPLOMATIC_FAVOR");
    resolve(indices.PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, "PSEUDOYIELD_DIPLOMATIC_GRIEVANCE");
    resolve(indices.PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT, "PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT");
    resolve(indices.PSEUDOYIELD_GOLDENAGE_POINT, "PSEUDOYIELD_GOLDENAGE_POINT");
    resolve(indices.PSEUDOYIELD_GOVERNOR, "PSEUDOYIELD_GOVERNOR");
    resolve(indices.PSEUDOYIELD_GPP_GENERAL, "PSEUDOYIELD_GPP_GENERAL");
    resolve(indices.PSEUDOYIELD_GPP_ADMIRAL, "PSEUDOYIELD_GPP_ADMIRAL");
    resolve(indices.PSEUDOYIELD_GPP_ENGINEER, "PSEUDOYIELD_GPP_ENGINEER");
    resolve(indices.PSEUDOYIELD_GPP_MERCHANT, "PSEUDOYIELD_GPP_MERCHANT");
    resolve(indices.PSEUDOYIELD_GPP_PROPHET, "PSEUDOYIELD_GPP_PROPHET");
    resolve(indices.PSEUDOYIELD_GPP_SCIENTIST, "PSEUDOYIELD_GPP_SCIENTIST");
    resolve(indices.PSEUDOYIELD_GPP_WRITER, "PSEUDOYIELD_GPP_WRITER");
    resolve(indices.PSEUDOYIELD_GPP_ARTIST, "PSEUDOYIELD_GPP_ARTIST");
    resolve(indices.PSEUDOYIELD_GPP_MUSICIAN, "PSEUDOYIELD_GPP_MUSICIAN");
    resolve(indices.PSEUDOYIELD_HAPPINESS, "PSEUDOYIELD_HAPPINESS");
    resolve(indices.PSEUDOYIELD_INFLUENCE, "PSEUDOYIELD_INFLUENCE");
    resolve(indices.PSEUDOYIELD_IMPROVEMENT, "PSEUDOYIELD_IMPROVEMENT");
    resolve(indices.PSEUDOYIELD_ENVIRONMENT, "PSEUDOYIELD_ENVIRONMENT");
    resolve(indices.PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE, "PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE");
    resolve(indices.PSEUDOYIELD_UNIT_ARCHAEOLOGIST, "PSEUDOYIELD_UNIT_ARCHAEOLOGIST");
    resolve(indices.PSEUDOYIELD_UNIT_COMBAT, "PSEUDOYIELD_UNIT_COMBAT");
    resolve(indices.PSEUDOYIELD_UNIT_NAVAL_COMBAT, "PSEUDOYIELD_UNIT_NAVAL_COMBAT");
    resolve(indices.PSEUDOYIELD_UNIT_AIR_COMBAT, "PSEUDOYIELD_UNIT_AIR_COMBAT");
    resolve(indices.PSEUDOYIELD_UNIT_EXPLORER, "PSEUDOYIELD_UNIT_EXPLORER");
    resolve(indices.PSEUDOYIELD_UNIT_SETTLER, "PSEUDOYIELD_UNIT_SETTLER");
    resolve(indices.PSEUDOYIELD_UNIT_RELIGIOUS, "PSEUDOYIELD_UNIT_RELIGIOUS");
    resolve(indices.PSEUDOYIELD_UNIT_TRADE, "PSEUDOYIELD_UNIT_TRADE");
    resolve(indices.PSEUDOYIELD_UNIT_SPY, "PSEUDOYIELD_UNIT_SPY");
    resolve(indices.PSEUDOYIELD_DISTRICT, "PSEUDOYIELD_DISTRICT");
    resolve(indices.PSEUDOYIELD_WONDER, "PSEUDOYIELD_WONDER");
    resolve(indices.PSEUDOYIELD_GREATWORK_SCULPTURE, "PSEUDOYIELD_GREATWORK_SCULPTURE");
    resolve(indices.PSEUDOYIELD_GREATWORK_PORTRAIT, "PSEUDOYIELD_GREATWORK_PORTRAIT");
    resolve(indices.PSEUDOYIELD_GREATWORK_LANDSCAPE, "PSEUDOYIELD_GREATWORK_LANDSCAPE");
    resolve(indices.PSEUDOYIELD_GREATWORK_RELIGIOUS, "PSEUDOYIELD_GREATWORK_RELIGIOUS");
    resolve(indices.PSEUDOYIELD_GREATWORK_ARTIFACT, "PSEUDOYIELD_GREATWORK_ARTIFACT");
    resolve(indices.PSEUDOYIELD_GREATWORK_WRITING, "PSEUDOYIELD_GREATWORK_WRITING");
    resolve(indices.PSEUDOYIELD_GREATWORK_MUSIC, "PSEUDOYIELD_GREATWORK_MUSIC");
    resolve(indices.PSEUDOYIELD_GREATWORK_RELIC, "PSEUDOYIELD_GREATWORK_RELIC");
    resolve(indices.PSEUDOYIELD_DIPLOMATIC_BONUS, "PSEUDOYIELD_DIPLOMATIC_BONUS");
    resolve(indices.PSEUDOYIELD_NUCLEAR_WEAPON, "PSEUDOYIELD_NUCLEAR_WEAPON");
    resolve(indices.PSEUDOYIELD_RESOURCE_LUXURY, "PSEUDOYIELD_RESOURCE_LUXURY");
    resolve(indices.PSEUDOYIELD_CIVIC, "PSEUDOYIELD_CIVIC");
    resolve(indices.PSEUDOYIELD_SPACE_RACE, "PSEUDOYIELD_SPACE_RACE");
    resolve(indices.PSEUDOYIELD_STANDING_ARMY_NUMBER, "PSEUDOYIELD_STANDING_ARMY_NUMBER");
    resolve(indices.PSEUDOYIELD_STANDING_ARMY_VALUE, "PSEUDOYIELD_STANDING_ARMY_VALUE");
    resolve(indices.PSEUDOYIELD_TECHNOLOGY, "PSEUDOYIELD_TECHNOLOGY");
    resolve(indices.PSEUDOYIELD_TOURISM, "PSEUDOYIELD_TOURISM");

    resolve(indices.UNIT_BUILDER, "UNIT_BUILDER");

    resolve(indices.AI_EVENT_GAIN_TECH, "AI_EVENT_GAIN_TECH");
    resolve(indices.AI_EVENT_GAIN_CIVIC, "AI_EVENT_GAIN_civic");
    resolve(indices.AI_EVENT_UNIT_CAPTURED, "AI_EVENT_UNIT_CAPTURED");
    resolve(indices.AI_EVENT_DESIRE_SETTLE, "AI_EVENT_DESIRE_SETTLE");
    resolve(indices.AI_EVENT_MANAGE_GREAT_PERSON, "AI_EVENT_GREAT_PERSON_GAINED");
    resolve(indices.AI_EVENT_MANAGE_SPY, "AI_EVENT_MANAGE_SPY");
    resolve(indices.AI_EVENT_MANAGE_ARCHAEOLOGIST, "AI_EVENT_MANAGE_ARCHAEOLOGIST");
    resolve(indices.AI_EVENT_NEEDS_RAILROAD, "AI_EVENT_NEEDS_RAILROAD");
    resolve(indices.AI_EVENT_RELIGIOUS_CITY_CONVERTED, "AI_EVENT_RELIGIOUS_CITY_CONVERTED");
    resolve(indices.AI_EVENT_FOUNDED_RELIGION, "AI_EVENT_FOUNDED_RELIGION");

    resolve(indices.NEAREST_ENEMY_CITY, "Nearest Enemy City");
    resolve(indices.NEAREST_FRIENDLY_CITY, "Nearest Friendly City");
    resolve(indices.NEW_RESOURCES, "New Resources");
    resolve(indices.YIELD_INNER, "Inner Ring Yield");
    resolve(indices.YIELD_TOTAL, "Total Yield");
    resolve(indices.COAST, "Coastal");
    resolve(indices.FRESH_WATER, "Fresh Water");
    resolve(indices.SPECIFIC_RESOURCE, "Specific Resource");
    resolve(indices.SPECIFIC_FEATURE, "Specific Feature");
    resolve(indices.RESOURCE_CLASS, "Resource Class");
    resolve(indices.FOREIGN_CONTINENT, "Foreign Continent");
    resolve(indices.CULTURAL_PRESSURE, "Cultural Pressure");

    resolve(indices.SETTLEMENT_MIN_VALUE_NEEDED, "SETTLEMENT_MIN_VALUE_NEEDED");
    resolve(indices.SETTLEMENT_ADDITIONAL_VALUE_PER_CITY, "SETTLEMENT_ADDITIONAL_VALUE_PER_CITY");
    resolve(indices.SETTLEMENT_DECAY_TURNS, "SETTLEMENT_DECAY_TURNS");
    resolve(indices.SETTLEMENT_DECAY_AMOUNT, "SETTLEMENT_DECAY_AMOUNT");
    resolve(indices.SETTLEMENT_CITY_MINIMUM_VALUE, "SETTLEMENT_CITY_MINIMUM_VALUE");
    resolve(indices.SETTLEMENT_CITY_VALUE_MULTIPLIER, "SETTLEMENT_CITY_VALUE_MULTIPLIER");

    resolve(indices.MOVE_FIRST_TURN_SETTLER, "First Turn Settler");
    resolve(indices.MOVE_TO_SAFETY, "Move to Safety");
    resolve(indices.MOVE_EXPLORE, "Explore Land");
    resolve(indices.MOVE_END_TURN, "End Turn");
    resolve(indices.MOVE_ATTACK_HIGH_PRIORITY, "Attack High Priority");
    resolve(indices.MOVE_ATTACK_MEDIUM_PRIORITY, "Attack Medium Priority");
    resolve(indices.MOVE_ATTACK_LOW_PRIORITY, "Attack Low Priority");
    resolve(indices.MOVE_ATTACK_CIVILIANS, "Attack Civilians");
    resolve(indices.MOVE_ATTACK_ENEMY_DISTRICT, "Attack District");
    resolve(indices.MOVE_ATTACK_LEADER_FORMATION, "Leader Formation");
    resolve(indices.MOVE_ATTACK_SUPPORT_FORMATION, "Support Formation");
    resolve(indices.MOVE_BUILDER_OUTSIDE_RING, "Builder Outside Ring");
    resolve(indices.MOVE_DEFEND_CAMP, "Defend Camps");
    resolve(indices.MOVE_ATTACK_CAMP, "Attack Camps");
    resolve(indices.MOVE_HEAL, "Heal");
    resolve(indices.MOVE_MAKE_MILITARY_FORMATION, "Make Military Formation");
    resolve(indices.MOVE_CHASE_TARGET, "Chase Target");
    resolve(indices.MOVE_WANDER, "Wander");
    resolve(indices.MOVE_PILLAGE_IMPROVEMENT, "Pillage Improvement");
    resolve(indices.MOVE_PILLAGE_DISTRICT, "Pillage District");
    resolve(indices.MOVE_PLUNDER_TRADER, "Plunder Trader");
    resolve(indices.MOVE_GATHER_GOODY_HUT, "Gather Goody Hut");
    resolve(indices.MOVE_GREAT_PERSON, "Great Person Move");
    resolve(indices.MOVE_PROMOTE_UNIT, "Promotion");
    resolve(indices.MOVE_ROCKBAND, "Rock Band Move");
    resolve(indices.MOVE_MISSIONARIES, "Missionary Move");
    resolve(indices.MOVE_WANDER_NEAR_CAMP, "Wander Near Camp");
    resolve(indices.MOVE_RELIGIOUS_COMBAT, "Religious Combat");
    resolve(indices.MOVE_RELIGIOUS_HEAL, "Charge Heal");
    resolve(indices.MOVE_WANDER_NEAR_CITY, "Wander Near City");
    resolve(indices.MOVE_COASTAL_RAID, "Coastal Raid");
    resolve(indices.MOVE_FOUND_NATIONAL_PARK, "Found Park");
    resolve(indices.MOVE_AIR_DEPLOY, "Air Deploy");
    resolve(indices.MOVE_AIR_ASSAULT, "Air Assault");
    resolve(indices.MOVE_AIR_REBASE, "Air Rebase");
    resolve(indices.MOVE_BARBARIAN_RAMPAGE, "Barbarian Rampage");
    resolve(indices.MOVE_ZOMBIE_HORDE, "Zombie Horde Attack");

    resolve(indices.DEFAULT_LAND_SCOUTS, "DEFAULT_LAND_SCOUTS");
    resolve(indices.DEFAULT_NAVAL_SCOUTS, "DEFAULT_NAVAL_SCOUTS");
    resolve(indices.LAND_SCOUTS_PER_PRIMARY_REGION, "LAND_SCOUTS_PER_PRIMARY_REGION");
    resolve(indices.LAND_SCOUTS_PER_SECONDARY_REGION, "LAND_SCOUTS_PER_SECONDARY_REGION");
    resolve(indices.NAVAL_SCOUTS_FOR_WORLD_EXPLORATION, "NAVAL_SCOUTS_FOR_WORLD_EXPLORATION");

    resolve(indices.TARGET_MY_CITY, "TARGET_FRIENDLY_CITY");
    resolve(indices.TARGET_ENEMY_COMBAT_DISTRICT, "TARGET_ENEMY_COMBAT_DISTRICT");
    resolve(indices.TARGET_ENEMY_PASSIVE_DISTRICT, "TARGET_ENEMY_PASSIVE_DISTRICT");
    resolve(indices.TARGET_NEUTRAL_CITY, "TARGET_NEUTRAL_CITY");
    resolve(indices.TARGET_BARBARIAN_CAMP, "TARGET_BARBARIAN_CAMP");
    resolve(indices.TARGET_NEUTRAL_CIVILIAN, "TARGET_NEUTRAL_CIVILIAN_UNIT");
    resolve(indices.TARGET_RELIGIOUS_UNIT, "TARGET_RELIGIOUS_CIVILIAN");
    resolve(indices.TARGET_TRADER, "TARGET_TRADER");
    resolve(indices.TARGET_CIVILIAN, "TARGET_CIVILIAN_UNIT");
    resolve(indices.TARGET_LOW_PRIORITY_UNIT, "TARGET_LOW_PRIORITY_UNIT");
    resolve(indices.TARGET_MEDIUM_PRIORITY_UNIT, "TARGET_MEDIUM_PRIORITY_UNIT");
    resolve(indices.TARGET_HIGH_PRIORITY_UNIT, "TARGET_HIGH_PRIORITY_UNIT");
    resolve(indices.TARGET_ENEMY_IMPROVEMENT, "TARGET_ENEMY_IMPROVEMENT");
    resolve(indices.TARGET_SETTLE_LOCATION, "TARGET_SETTLE_LOCATION");
    resolve(indices.TARGET_GOODY_HUT, "TARGET_GOODY_HUT");
    resolve(indices.TARGET_ALLY_SUPPORT, "TARGET_ALLY_SUPPORT");
    resolve(indices.TARGET_AIR_UNIT, "TARGET_AIR_UNIT");
    resolve(indices.TARGET_NAVAL_SUPERIORITY, "TARGET_NAVAL_SUPERIORITY");
    resolve(indices.TARGET_SCRIPT_SUPPLIED, "TARGET_SCRIPT_SUPPLIED");
    resolve(indices.TARGET_DISASTER_CAPABLE, "TARGET_DISASTER_CAPABLE");

    resolve(indices.ROUTE_RAILROAD, "ROUTE_RAILROAD");
}

// XP2 pending 0x1fc9480
bool IsActive() {
    /* XP2 assembly
    0x1fc9480: push   rax
    0x1fc9481: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x1fc9486: mov    rdi,rax
    0x1fc9489: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x1fc948e: xor    al,0x1
    0x1fc9490: pop    rcx
    0x1fc9491: ret
    */
    xp2::unimplemented(0x1fc9480);
}

// XP2 pending 0x2037b10
template<> bool TryToSubmitChoiceAndOption<GameCore::DistrictTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::DistrictTypes preferredChoice) {
    /* XP2 assembly
    0x2037b10: push   rbp
    0x2037b11: push   r15
    0x2037b13: push   r14
    0x2037b15: push   r13
    0x2037b17: push   r12
    0x2037b19: push   rbx
    0x2037b1a: sub    rsp,0x28
    0x2037b1e: mov    r14d,ecx
    0x2037b21: mov    r15d,edx
    0x2037b24: mov    r12d,esi
    0x2037b27: mov    r13,rdi
    0x2037b2a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037b2f: lea    rbx,[rsp+0x10]
    0x2037b34: mov    rdi,rbx
    0x2037b37: call   1f46780 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037b3c: mov    rdi,r13
    0x2037b3f: mov    esi,r12d
    0x2037b42: mov    edx,r15d
    0x2037b45: mov    rcx,rbx
    0x2037b48: call   1edef80 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037b4d: lea    rbp,[rsp+0x10]
    0x2037b52: mov    rdi,rbp
    0x2037b55: call   1e5b750 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037b5a: mov    rbx,rax
    0x2037b5d: mov    rdi,rbp
    0x2037b60: call   1f550f0 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037b65: cmp    rbx,rax
    0x2037b68: je     2037b7d
    0x2037b6a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037b6e: xchg   ax,ax
    0x2037b70: cmp    DWORD PTR [rbx],ecx
    0x2037b72: je     2037b7d
    0x2037b74: add    rbx,0x4
    0x2037b78: cmp    rax,rbx
    0x2037b7b: jne    2037b70
    0x2037b7d: lea    rdi,[rsp+0x10]
    0x2037b82: call   1f550f0 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037b87: cmp    rbx,rax
    0x2037b8a: je     2037ba6
    0x2037b8c: mov    bl,0x1
    0x2037b8e: lea    rcx,[rsp+0x8]
    0x2037b93: mov    rdi,r13
    0x2037b96: mov    esi,r12d
    0x2037b99: mov    edx,r15d
    0x2037b9c: mov    r8d,r14d
    0x2037b9f: call   1e38260 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)@plt>
    0x2037ba4: jmp    2037be9
    0x2037ba6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037bab: mov    rbx,rax
    0x2037bae: lea    rdi,[rsp+0x10]
    0x2037bb3: call   1efcf10 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037bb8: movzx  esi,ax
    0x2037bbb: lea    rdx,[rip+0xdca103]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037bc2: mov    rdi,rbx
    0x2037bc5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037bca: movzx  eax,ax
    0x2037bcd: mov    DWORD PTR [rsp+0xc],eax
    0x2037bd1: lea    rcx,[rsp+0xc]
    0x2037bd6: mov    rdi,r13
    0x2037bd9: mov    esi,r12d
    0x2037bdc: mov    edx,r15d
    0x2037bdf: mov    r8d,r14d
    0x2037be2: call   1f7a940 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)@plt>
    0x2037be7: xor    ebx,ebx
    0x2037be9: lea    rdi,[rsp+0x10]
    0x2037bee: call   1fb8cb8 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037bf3: mov    eax,ebx
    0x2037bf5: add    rsp,0x28
    0x2037bf9: pop    rbx
    0x2037bfa: pop    r12
    0x2037bfc: pop    r13
    0x2037bfe: pop    r14
    0x2037c00: pop    r15
    0x2037c02: pop    rbp
    0x2037c03: ret
    0x2037c04: jmp    2037c08
    0x2037c06: jmp    2037c08
    0x2037c08: mov    rbx,rax
    0x2037c0b: lea    rdi,[rsp+0x10]
    0x2037c10: call   1fb8cb8 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037c15: mov    rdi,rbx
    0x2037c18: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037b10);
}

// XP2 pending 0x2037c20
template<> bool TryToSubmitChoiceAndOption<GameCore::FeatureTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::FeatureTypes preferredChoice) {
    /* XP2 assembly
    0x2037c20: push   rbp
    0x2037c21: push   r15
    0x2037c23: push   r14
    0x2037c25: push   r13
    0x2037c27: push   r12
    0x2037c29: push   rbx
    0x2037c2a: sub    rsp,0x28
    0x2037c2e: mov    r14d,ecx
    0x2037c31: mov    r15d,edx
    0x2037c34: mov    r12d,esi
    0x2037c37: mov    r13,rdi
    0x2037c3a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037c3f: lea    rbx,[rsp+0x10]
    0x2037c44: mov    rdi,rbx
    0x2037c47: call   1f82c10 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037c4c: mov    rdi,r13
    0x2037c4f: mov    esi,r12d
    0x2037c52: mov    edx,r15d
    0x2037c55: mov    rcx,rbx
    0x2037c58: call   1e90d50 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037c5d: lea    rbp,[rsp+0x10]
    0x2037c62: mov    rdi,rbp
    0x2037c65: call   1e85440 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037c6a: mov    rbx,rax
    0x2037c6d: mov    rdi,rbp
    0x2037c70: call   1eef8f0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037c75: cmp    rbx,rax
    0x2037c78: je     2037c8d
    0x2037c7a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037c7e: xchg   ax,ax
    0x2037c80: cmp    DWORD PTR [rbx],ecx
    0x2037c82: je     2037c8d
    0x2037c84: add    rbx,0x4
    0x2037c88: cmp    rax,rbx
    0x2037c8b: jne    2037c80
    0x2037c8d: lea    rdi,[rsp+0x10]
    0x2037c92: call   1eef8f0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037c97: cmp    rbx,rax
    0x2037c9a: je     2037cb6
    0x2037c9c: mov    bl,0x1
    0x2037c9e: lea    rcx,[rsp+0x8]
    0x2037ca3: mov    rdi,r13
    0x2037ca6: mov    esi,r12d
    0x2037ca9: mov    edx,r15d
    0x2037cac: mov    r8d,r14d
    0x2037caf: call   1e76680 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)@plt>
    0x2037cb4: jmp    2037cf9
    0x2037cb6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037cbb: mov    rbx,rax
    0x2037cbe: lea    rdi,[rsp+0x10]
    0x2037cc3: call   1f786f0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037cc8: movzx  esi,ax
    0x2037ccb: lea    rdx,[rip+0xdc9ff3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037cd2: mov    rdi,rbx
    0x2037cd5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037cda: movzx  eax,ax
    0x2037cdd: mov    DWORD PTR [rsp+0xc],eax
    0x2037ce1: lea    rcx,[rsp+0xc]
    0x2037ce6: mov    rdi,r13
    0x2037ce9: mov    esi,r12d
    0x2037cec: mov    edx,r15d
    0x2037cef: mov    r8d,r14d
    0x2037cf2: call   1e46ea0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)@plt>
    0x2037cf7: xor    ebx,ebx
    0x2037cf9: lea    rdi,[rsp+0x10]
    0x2037cfe: call   1fb9788 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037d03: mov    eax,ebx
    0x2037d05: add    rsp,0x28
    0x2037d09: pop    rbx
    0x2037d0a: pop    r12
    0x2037d0c: pop    r13
    0x2037d0e: pop    r14
    0x2037d10: pop    r15
    0x2037d12: pop    rbp
    0x2037d13: ret
    0x2037d14: jmp    2037d18
    0x2037d16: jmp    2037d18
    0x2037d18: mov    rbx,rax
    0x2037d1b: lea    rdi,[rsp+0x10]
    0x2037d20: call   1fb9788 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037d25: mov    rdi,rbx
    0x2037d28: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037c20);
}

// XP2 pending 0x2037d30
template<> bool TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernmentTypes preferredChoice) {
    /* XP2 assembly
    0x2037d30: push   rbp
    0x2037d31: push   r15
    0x2037d33: push   r14
    0x2037d35: push   r13
    0x2037d37: push   r12
    0x2037d39: push   rbx
    0x2037d3a: sub    rsp,0x28
    0x2037d3e: mov    r14d,ecx
    0x2037d41: mov    r15d,edx
    0x2037d44: mov    r12d,esi
    0x2037d47: mov    r13,rdi
    0x2037d4a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037d4f: lea    rbx,[rsp+0x10]
    0x2037d54: mov    rdi,rbx
    0x2037d57: call   1ef8cd0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037d5c: mov    rdi,r13
    0x2037d5f: mov    esi,r12d
    0x2037d62: mov    edx,r15d
    0x2037d65: mov    rcx,rbx
    0x2037d68: call   1e2bd10 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037d6d: lea    rbp,[rsp+0x10]
    0x2037d72: mov    rdi,rbp
    0x2037d75: call   1e78a40 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037d7a: mov    rbx,rax
    0x2037d7d: mov    rdi,rbp
    0x2037d80: call   1e17840 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037d85: cmp    rbx,rax
    0x2037d88: je     2037d9d
    0x2037d8a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037d8e: xchg   ax,ax
    0x2037d90: cmp    DWORD PTR [rbx],ecx
    0x2037d92: je     2037d9d
    0x2037d94: add    rbx,0x4
    0x2037d98: cmp    rax,rbx
    0x2037d9b: jne    2037d90
    0x2037d9d: lea    rdi,[rsp+0x10]
    0x2037da2: call   1e17840 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037da7: cmp    rbx,rax
    0x2037daa: je     2037dc6
    0x2037dac: mov    bl,0x1
    0x2037dae: lea    rcx,[rsp+0x8]
    0x2037db3: mov    rdi,r13
    0x2037db6: mov    esi,r12d
    0x2037db9: mov    edx,r15d
    0x2037dbc: mov    r8d,r14d
    0x2037dbf: call   1f40ca0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernmentTypes const&, int)@plt>
    0x2037dc4: jmp    2037e09
    0x2037dc6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037dcb: mov    rbx,rax
    0x2037dce: lea    rdi,[rsp+0x10]
    0x2037dd3: call   1f5e5e0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037dd8: movzx  esi,ax
    0x2037ddb: lea    rdx,[rip+0xdc9ee3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037de2: mov    rdi,rbx
    0x2037de5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037dea: movzx  eax,ax
    0x2037ded: mov    DWORD PTR [rsp+0xc],eax
    0x2037df1: lea    rcx,[rsp+0xc]
    0x2037df6: mov    rdi,r13
    0x2037df9: mov    esi,r12d
    0x2037dfc: mov    edx,r15d
    0x2037dff: mov    r8d,r14d
    0x2037e02: call   1e38640 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernmentTypes const&, int)@plt>
    0x2037e07: xor    ebx,ebx
    0x2037e09: lea    rdi,[rsp+0x10]
    0x2037e0e: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037e13: mov    eax,ebx
    0x2037e15: add    rsp,0x28
    0x2037e19: pop    rbx
    0x2037e1a: pop    r12
    0x2037e1c: pop    r13
    0x2037e1e: pop    r14
    0x2037e20: pop    r15
    0x2037e22: pop    rbp
    0x2037e23: ret
    0x2037e24: jmp    2037e28
    0x2037e26: jmp    2037e28
    0x2037e28: mov    rbx,rax
    0x2037e2b: lea    rdi,[rsp+0x10]
    0x2037e30: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037e35: mov    rdi,rbx
    0x2037e38: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037d30);
}

// XP2 pending 0x2037e40
template<> bool TryToSubmitChoiceAndOption<GameCore::GreatPersonClassTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatPersonClassTypes preferredChoice) {
    /* XP2 assembly
    0x2037e40: push   rbp
    0x2037e41: push   r15
    0x2037e43: push   r14
    0x2037e45: push   r13
    0x2037e47: push   r12
    0x2037e49: push   rbx
    0x2037e4a: sub    rsp,0x28
    0x2037e4e: mov    r14d,ecx
    0x2037e51: mov    r15d,edx
    0x2037e54: mov    r12d,esi
    0x2037e57: mov    r13,rdi
    0x2037e5a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037e5f: lea    rbx,[rsp+0x10]
    0x2037e64: mov    rdi,rbx
    0x2037e67: call   1ed8e80 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037e6c: mov    rdi,r13
    0x2037e6f: mov    esi,r12d
    0x2037e72: mov    edx,r15d
    0x2037e75: mov    rcx,rbx
    0x2037e78: call   1e02f70 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037e7d: lea    rbp,[rsp+0x10]
    0x2037e82: mov    rdi,rbp
    0x2037e85: call   1e02350 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037e8a: mov    rbx,rax
    0x2037e8d: mov    rdi,rbp
    0x2037e90: call   1f97850 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037e95: cmp    rbx,rax
    0x2037e98: je     2037ead
    0x2037e9a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037e9e: xchg   ax,ax
    0x2037ea0: cmp    DWORD PTR [rbx],ecx
    0x2037ea2: je     2037ead
    0x2037ea4: add    rbx,0x4
    0x2037ea8: cmp    rax,rbx
    0x2037eab: jne    2037ea0
    0x2037ead: lea    rdi,[rsp+0x10]
    0x2037eb2: call   1f97850 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037eb7: cmp    rbx,rax
    0x2037eba: je     2037ed6
    0x2037ebc: mov    bl,0x1
    0x2037ebe: lea    rcx,[rsp+0x8]
    0x2037ec3: mov    rdi,r13
    0x2037ec6: mov    esi,r12d
    0x2037ec9: mov    edx,r15d
    0x2037ecc: mov    r8d,r14d
    0x2037ecf: call   1f56780 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)@plt>
    0x2037ed4: jmp    2037f19
    0x2037ed6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037edb: mov    rbx,rax
    0x2037ede: lea    rdi,[rsp+0x10]
    0x2037ee3: call   1e548f0 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037ee8: movzx  esi,ax
    0x2037eeb: lea    rdx,[rip+0xdc9dd3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037ef2: mov    rdi,rbx
    0x2037ef5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037efa: movzx  eax,ax
    0x2037efd: mov    DWORD PTR [rsp+0xc],eax
    0x2037f01: lea    rcx,[rsp+0xc]
    0x2037f06: mov    rdi,r13
    0x2037f09: mov    esi,r12d
    0x2037f0c: mov    edx,r15d
    0x2037f0f: mov    r8d,r14d
    0x2037f12: call   1e6ec70 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)@plt>
    0x2037f17: xor    ebx,ebx
    0x2037f19: lea    rdi,[rsp+0x10]
    0x2037f1e: call   1fb9598 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037f23: mov    eax,ebx
    0x2037f25: add    rsp,0x28
    0x2037f29: pop    rbx
    0x2037f2a: pop    r12
    0x2037f2c: pop    r13
    0x2037f2e: pop    r14
    0x2037f30: pop    r15
    0x2037f32: pop    rbp
    0x2037f33: ret
    0x2037f34: jmp    2037f38
    0x2037f36: jmp    2037f38
    0x2037f38: mov    rbx,rax
    0x2037f3b: lea    rdi,[rsp+0x10]
    0x2037f40: call   1fb9598 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037f45: mov    rdi,rbx
    0x2037f48: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037e40);
}

// XP2 pending 0x2037f50
template<> bool TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatWorkObjectTypes preferredChoice) {
    /* XP2 assembly
    0x2037f50: push   rbp
    0x2037f51: push   r15
    0x2037f53: push   r14
    0x2037f55: push   r13
    0x2037f57: push   r12
    0x2037f59: push   rbx
    0x2037f5a: sub    rsp,0x28
    0x2037f5e: mov    r14d,ecx
    0x2037f61: mov    r15d,edx
    0x2037f64: mov    r12d,esi
    0x2037f67: mov    r13,rdi
    0x2037f6a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037f6f: lea    rbx,[rsp+0x10]
    0x2037f74: mov    rdi,rbx
    0x2037f77: call   1e641f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037f7c: mov    rdi,r13
    0x2037f7f: mov    esi,r12d
    0x2037f82: mov    edx,r15d
    0x2037f85: mov    rcx,rbx
    0x2037f88: call   1e2f580 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037f8d: lea    rbp,[rsp+0x10]
    0x2037f92: mov    rdi,rbp
    0x2037f95: call   1e899d0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037f9a: mov    rbx,rax
    0x2037f9d: mov    rdi,rbp
    0x2037fa0: call   1ee5790 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037fa5: cmp    rbx,rax
    0x2037fa8: je     2037fbd
    0x2037faa: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037fae: xchg   ax,ax
    0x2037fb0: cmp    DWORD PTR [rbx],ecx
    0x2037fb2: je     2037fbd
    0x2037fb4: add    rbx,0x4
    0x2037fb8: cmp    rax,rbx
    0x2037fbb: jne    2037fb0
    0x2037fbd: lea    rdi,[rsp+0x10]
    0x2037fc2: call   1ee5790 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037fc7: cmp    rbx,rax
    0x2037fca: je     2037fe6
    0x2037fcc: mov    bl,0x1
    0x2037fce: lea    rcx,[rsp+0x8]
    0x2037fd3: mov    rdi,r13
    0x2037fd6: mov    esi,r12d
    0x2037fd9: mov    edx,r15d
    0x2037fdc: mov    r8d,r14d
    0x2037fdf: call   1eaad90 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)@plt>
    0x2037fe4: jmp    2038029
    0x2037fe6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037feb: mov    rbx,rax
    0x2037fee: lea    rdi,[rsp+0x10]
    0x2037ff3: call   1f6c680 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037ff8: movzx  esi,ax
    0x2037ffb: lea    rdx,[rip+0xdc9cc3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038002: mov    rdi,rbx
    0x2038005: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203800a: movzx  eax,ax
    0x203800d: mov    DWORD PTR [rsp+0xc],eax
    0x2038011: lea    rcx,[rsp+0xc]
    0x2038016: mov    rdi,r13
    0x2038019: mov    esi,r12d
    0x203801c: mov    edx,r15d
    0x203801f: mov    r8d,r14d
    0x2038022: call   1eba790 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)@plt>
    0x2038027: xor    ebx,ebx
    0x2038029: lea    rdi,[rsp+0x10]
    0x203802e: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038033: mov    eax,ebx
    0x2038035: add    rsp,0x28
    0x2038039: pop    rbx
    0x203803a: pop    r12
    0x203803c: pop    r13
    0x203803e: pop    r14
    0x2038040: pop    r15
    0x2038042: pop    rbp
    0x2038043: ret
    0x2038044: jmp    2038048
    0x2038046: jmp    2038048
    0x2038048: mov    rbx,rax
    0x203804b: lea    rdi,[rsp+0x10]
    0x2038050: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038055: mov    rdi,rbx
    0x2038058: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037f50);
}

// XP2 pending 0x2038060
template<> bool TryToSubmitChoiceAndOption<GameCore::MinorCivBonusTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::MinorCivBonusTypes preferredChoice) {
    /* XP2 assembly
    0x2038060: push   rbp
    0x2038061: push   r15
    0x2038063: push   r14
    0x2038065: push   r13
    0x2038067: push   r12
    0x2038069: push   rbx
    0x203806a: sub    rsp,0x28
    0x203806e: mov    r14d,ecx
    0x2038071: mov    r15d,edx
    0x2038074: mov    r12d,esi
    0x2038077: mov    r13,rdi
    0x203807a: mov    DWORD PTR [rsp+0x8],r8d
    0x203807f: lea    rbx,[rsp+0x10]
    0x2038084: mov    rdi,rbx
    0x2038087: call   1ebe4b0 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x203808c: mov    rdi,r13
    0x203808f: mov    esi,r12d
    0x2038092: mov    edx,r15d
    0x2038095: mov    rcx,rbx
    0x2038098: call   1ec3670 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203809d: lea    rbp,[rsp+0x10]
    0x20380a2: mov    rdi,rbp
    0x20380a5: call   1e2c560 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20380aa: mov    rbx,rax
    0x20380ad: mov    rdi,rbp
    0x20380b0: call   1e16370 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20380b5: cmp    rbx,rax
    0x20380b8: je     20380cd
    0x20380ba: mov    ecx,DWORD PTR [rsp+0x8]
    0x20380be: xchg   ax,ax
    0x20380c0: cmp    DWORD PTR [rbx],ecx
    0x20380c2: je     20380cd
    0x20380c4: add    rbx,0x4
    0x20380c8: cmp    rax,rbx
    0x20380cb: jne    20380c0
    0x20380cd: lea    rdi,[rsp+0x10]
    0x20380d2: call   1e16370 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20380d7: cmp    rbx,rax
    0x20380da: je     20380f6
    0x20380dc: mov    bl,0x1
    0x20380de: lea    rcx,[rsp+0x8]
    0x20380e3: mov    rdi,r13
    0x20380e6: mov    esi,r12d
    0x20380e9: mov    edx,r15d
    0x20380ec: mov    r8d,r14d
    0x20380ef: call   1eec1a0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)@plt>
    0x20380f4: jmp    2038139
    0x20380f6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20380fb: mov    rbx,rax
    0x20380fe: lea    rdi,[rsp+0x10]
    0x2038103: call   1f33130 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038108: movzx  esi,ax
    0x203810b: lea    rdx,[rip+0xdc9bb3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038112: mov    rdi,rbx
    0x2038115: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203811a: movzx  eax,ax
    0x203811d: mov    DWORD PTR [rsp+0xc],eax
    0x2038121: lea    rcx,[rsp+0xc]
    0x2038126: mov    rdi,r13
    0x2038129: mov    esi,r12d
    0x203812c: mov    edx,r15d
    0x203812f: mov    r8d,r14d
    0x2038132: call   1ed7570 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)@plt>
    0x2038137: xor    ebx,ebx
    0x2038139: lea    rdi,[rsp+0x10]
    0x203813e: call   1fb9390 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038143: mov    eax,ebx
    0x2038145: add    rsp,0x28
    0x2038149: pop    rbx
    0x203814a: pop    r12
    0x203814c: pop    r13
    0x203814e: pop    r14
    0x2038150: pop    r15
    0x2038152: pop    rbp
    0x2038153: ret
    0x2038154: jmp    2038158
    0x2038156: jmp    2038158
    0x2038158: mov    rbx,rax
    0x203815b: lea    rdi,[rsp+0x10]
    0x2038160: call   1fb9390 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038165: mov    rdi,rbx
    0x2038168: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038060);
}

// XP2 pending 0x2038170
template<> bool TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PlayerTypes preferredChoice) {
    /* XP2 assembly
    0x2038170: push   rbp
    0x2038171: push   r15
    0x2038173: push   r14
    0x2038175: push   r13
    0x2038177: push   r12
    0x2038179: push   rbx
    0x203817a: sub    rsp,0x28
    0x203817e: mov    r14d,ecx
    0x2038181: mov    r15d,edx
    0x2038184: mov    r12d,esi
    0x2038187: mov    r13,rdi
    0x203818a: mov    DWORD PTR [rsp+0x8],r8d
    0x203818f: lea    rbx,[rsp+0x10]
    0x2038194: mov    rdi,rbx
    0x2038197: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x203819c: mov    rdi,r13
    0x203819f: mov    esi,r12d
    0x20381a2: mov    edx,r15d
    0x20381a5: mov    rcx,rbx
    0x20381a8: call   1ebb320 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20381ad: lea    rbp,[rsp+0x10]
    0x20381b2: mov    rdi,rbp
    0x20381b5: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20381ba: mov    rbx,rax
    0x20381bd: mov    rdi,rbp
    0x20381c0: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20381c5: cmp    rbx,rax
    0x20381c8: je     20381dd
    0x20381ca: mov    ecx,DWORD PTR [rsp+0x8]
    0x20381ce: xchg   ax,ax
    0x20381d0: cmp    DWORD PTR [rbx],ecx
    0x20381d2: je     20381dd
    0x20381d4: add    rbx,0x4
    0x20381d8: cmp    rax,rbx
    0x20381db: jne    20381d0
    0x20381dd: lea    rdi,[rsp+0x10]
    0x20381e2: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20381e7: cmp    rbx,rax
    0x20381ea: je     2038206
    0x20381ec: mov    bl,0x1
    0x20381ee: lea    rcx,[rsp+0x8]
    0x20381f3: mov    rdi,r13
    0x20381f6: mov    esi,r12d
    0x20381f9: mov    edx,r15d
    0x20381fc: mov    r8d,r14d
    0x20381ff: call   1f80580 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)@plt>
    0x2038204: jmp    2038249
    0x2038206: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203820b: mov    rbx,rax
    0x203820e: lea    rdi,[rsp+0x10]
    0x2038213: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038218: movzx  esi,ax
    0x203821b: lea    rdx,[rip+0xdc9aa3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038222: mov    rdi,rbx
    0x2038225: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203822a: movzx  eax,ax
    0x203822d: mov    DWORD PTR [rsp+0xc],eax
    0x2038231: lea    rcx,[rsp+0xc]
    0x2038236: mov    rdi,r13
    0x2038239: mov    esi,r12d
    0x203823c: mov    edx,r15d
    0x203823f: mov    r8d,r14d
    0x2038242: call   1e25060 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)@plt>
    0x2038247: xor    ebx,ebx
    0x2038249: lea    rdi,[rsp+0x10]
    0x203824e: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038253: mov    eax,ebx
    0x2038255: add    rsp,0x28
    0x2038259: pop    rbx
    0x203825a: pop    r12
    0x203825c: pop    r13
    0x203825e: pop    r14
    0x2038260: pop    r15
    0x2038262: pop    rbp
    0x2038263: ret
    0x2038264: jmp    2038268
    0x2038266: jmp    2038268
    0x2038268: mov    rbx,rax
    0x203826b: lea    rdi,[rsp+0x10]
    0x2038270: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038275: mov    rdi,rbx
    0x2038278: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038170);
}

// XP2 pending 0x2038280
template<> bool TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PolicyTypes preferredChoice) {
    /* XP2 assembly
    0x2038280: push   rbp
    0x2038281: push   r15
    0x2038283: push   r14
    0x2038285: push   r13
    0x2038287: push   r12
    0x2038289: push   rbx
    0x203828a: sub    rsp,0x28
    0x203828e: mov    r14d,ecx
    0x2038291: mov    r15d,edx
    0x2038294: mov    r12d,esi
    0x2038297: mov    r13,rdi
    0x203829a: mov    DWORD PTR [rsp+0x8],r8d
    0x203829f: lea    rbx,[rsp+0x10]
    0x20382a4: mov    rdi,rbx
    0x20382a7: call   1f3f8a0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20382ac: mov    rdi,r13
    0x20382af: mov    esi,r12d
    0x20382b2: mov    edx,r15d
    0x20382b5: mov    rcx,rbx
    0x20382b8: call   1f34f00 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20382bd: lea    rbp,[rsp+0x10]
    0x20382c2: mov    rdi,rbp
    0x20382c5: call   1e2bee0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20382ca: mov    rbx,rax
    0x20382cd: mov    rdi,rbp
    0x20382d0: call   1e6adc0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20382d5: cmp    rbx,rax
    0x20382d8: je     20382ed
    0x20382da: mov    ecx,DWORD PTR [rsp+0x8]
    0x20382de: xchg   ax,ax
    0x20382e0: cmp    DWORD PTR [rbx],ecx
    0x20382e2: je     20382ed
    0x20382e4: add    rbx,0x4
    0x20382e8: cmp    rax,rbx
    0x20382eb: jne    20382e0
    0x20382ed: lea    rdi,[rsp+0x10]
    0x20382f2: call   1e6adc0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20382f7: cmp    rbx,rax
    0x20382fa: je     2038316
    0x20382fc: mov    bl,0x1
    0x20382fe: lea    rcx,[rsp+0x8]
    0x2038303: mov    rdi,r13
    0x2038306: mov    esi,r12d
    0x2038309: mov    edx,r15d
    0x203830c: mov    r8d,r14d
    0x203830f: call   1e4d980 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PolicyTypes const&, int)@plt>
    0x2038314: jmp    2038359
    0x2038316: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203831b: mov    rbx,rax
    0x203831e: lea    rdi,[rsp+0x10]
    0x2038323: call   1fa6550 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038328: movzx  esi,ax
    0x203832b: lea    rdx,[rip+0xdc9993]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038332: mov    rdi,rbx
    0x2038335: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203833a: movzx  eax,ax
    0x203833d: mov    DWORD PTR [rsp+0xc],eax
    0x2038341: lea    rcx,[rsp+0xc]
    0x2038346: mov    rdi,r13
    0x2038349: mov    esi,r12d
    0x203834c: mov    edx,r15d
    0x203834f: mov    r8d,r14d
    0x2038352: call   1fa27f0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PolicyTypes const&, int)@plt>
    0x2038357: xor    ebx,ebx
    0x2038359: lea    rdi,[rsp+0x10]
    0x203835e: call   1fb96b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038363: mov    eax,ebx
    0x2038365: add    rsp,0x28
    0x2038369: pop    rbx
    0x203836a: pop    r12
    0x203836c: pop    r13
    0x203836e: pop    r14
    0x2038370: pop    r15
    0x2038372: pop    rbp
    0x2038373: ret
    0x2038374: jmp    2038378
    0x2038376: jmp    2038378
    0x2038378: mov    rbx,rax
    0x203837b: lea    rdi,[rsp+0x10]
    0x2038380: call   1fb96b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038385: mov    rdi,rbx
    0x2038388: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038280);
}

// XP2 pending 0x2038390
template<> bool TryToSubmitChoiceAndOption<GameCore::ProjectTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ProjectTypes preferredChoice) {
    /* XP2 assembly
    0x2038390: push   rbp
    0x2038391: push   r15
    0x2038393: push   r14
    0x2038395: push   r13
    0x2038397: push   r12
    0x2038399: push   rbx
    0x203839a: sub    rsp,0x28
    0x203839e: mov    r14d,ecx
    0x20383a1: mov    r15d,edx
    0x20383a4: mov    r12d,esi
    0x20383a7: mov    r13,rdi
    0x20383aa: mov    DWORD PTR [rsp+0x8],r8d
    0x20383af: lea    rbx,[rsp+0x10]
    0x20383b4: mov    rdi,rbx
    0x20383b7: call   1e3dcf0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20383bc: mov    rdi,r13
    0x20383bf: mov    esi,r12d
    0x20383c2: mov    edx,r15d
    0x20383c5: mov    rcx,rbx
    0x20383c8: call   1e01d70 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20383cd: lea    rbp,[rsp+0x10]
    0x20383d2: mov    rdi,rbp
    0x20383d5: call   1f0f3f0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20383da: mov    rbx,rax
    0x20383dd: mov    rdi,rbp
    0x20383e0: call   1e03ae0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20383e5: cmp    rbx,rax
    0x20383e8: je     20383fd
    0x20383ea: mov    ecx,DWORD PTR [rsp+0x8]
    0x20383ee: xchg   ax,ax
    0x20383f0: cmp    DWORD PTR [rbx],ecx
    0x20383f2: je     20383fd
    0x20383f4: add    rbx,0x4
    0x20383f8: cmp    rax,rbx
    0x20383fb: jne    20383f0
    0x20383fd: lea    rdi,[rsp+0x10]
    0x2038402: call   1e03ae0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038407: cmp    rbx,rax
    0x203840a: je     2038426
    0x203840c: mov    bl,0x1
    0x203840e: lea    rcx,[rsp+0x8]
    0x2038413: mov    rdi,r13
    0x2038416: mov    esi,r12d
    0x2038419: mov    edx,r15d
    0x203841c: mov    r8d,r14d
    0x203841f: call   1f62d90 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)@plt>
    0x2038424: jmp    2038469
    0x2038426: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203842b: mov    rbx,rax
    0x203842e: lea    rdi,[rsp+0x10]
    0x2038433: call   1f00620 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038438: movzx  esi,ax
    0x203843b: lea    rdx,[rip+0xdc9883]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038442: mov    rdi,rbx
    0x2038445: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203844a: movzx  eax,ax
    0x203844d: mov    DWORD PTR [rsp+0xc],eax
    0x2038451: lea    rcx,[rsp+0xc]
    0x2038456: mov    rdi,r13
    0x2038459: mov    esi,r12d
    0x203845c: mov    edx,r15d
    0x203845f: mov    r8d,r14d
    0x2038462: call   1fb4820 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)@plt>
    0x2038467: xor    ebx,ebx
    0x2038469: lea    rdi,[rsp+0x10]
    0x203846e: call   1fb8d30 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038473: mov    eax,ebx
    0x2038475: add    rsp,0x28
    0x2038479: pop    rbx
    0x203847a: pop    r12
    0x203847c: pop    r13
    0x203847e: pop    r14
    0x2038480: pop    r15
    0x2038482: pop    rbp
    0x2038483: ret
    0x2038484: jmp    2038488
    0x2038486: jmp    2038488
    0x2038488: mov    rbx,rax
    0x203848b: lea    rdi,[rsp+0x10]
    0x2038490: call   1fb8d30 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038495: mov    rdi,rbx
    0x2038498: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038390);
}

// XP2 pending 0x20384a0
template<> bool TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ReligionTypes preferredChoice) {
    /* XP2 assembly
    0x20384a0: push   rbp
    0x20384a1: push   r15
    0x20384a3: push   r14
    0x20384a5: push   r13
    0x20384a7: push   r12
    0x20384a9: push   rbx
    0x20384aa: sub    rsp,0x28
    0x20384ae: mov    r14d,ecx
    0x20384b1: mov    r15d,edx
    0x20384b4: mov    r12d,esi
    0x20384b7: mov    r13,rdi
    0x20384ba: mov    DWORD PTR [rsp+0x8],r8d
    0x20384bf: lea    rbx,[rsp+0x10]
    0x20384c4: mov    rdi,rbx
    0x20384c7: call   1e84750 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20384cc: mov    rdi,r13
    0x20384cf: mov    esi,r12d
    0x20384d2: mov    edx,r15d
    0x20384d5: mov    rcx,rbx
    0x20384d8: call   1f1ac10 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20384dd: lea    rbp,[rsp+0x10]
    0x20384e2: mov    rdi,rbp
    0x20384e5: call   1e43280 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20384ea: mov    rbx,rax
    0x20384ed: mov    rdi,rbp
    0x20384f0: call   1e25020 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20384f5: cmp    rbx,rax
    0x20384f8: je     203850d
    0x20384fa: mov    ecx,DWORD PTR [rsp+0x8]
    0x20384fe: xchg   ax,ax
    0x2038500: cmp    DWORD PTR [rbx],ecx
    0x2038502: je     203850d
    0x2038504: add    rbx,0x4
    0x2038508: cmp    rax,rbx
    0x203850b: jne    2038500
    0x203850d: lea    rdi,[rsp+0x10]
    0x2038512: call   1e25020 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038517: cmp    rbx,rax
    0x203851a: je     2038536
    0x203851c: mov    bl,0x1
    0x203851e: lea    rcx,[rsp+0x8]
    0x2038523: mov    rdi,r13
    0x2038526: mov    esi,r12d
    0x2038529: mov    edx,r15d
    0x203852c: mov    r8d,r14d
    0x203852f: call   1f0efd0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)@plt>
    0x2038534: jmp    2038579
    0x2038536: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203853b: mov    rbx,rax
    0x203853e: lea    rdi,[rsp+0x10]
    0x2038543: call   1f68ce0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038548: movzx  esi,ax
    0x203854b: lea    rdx,[rip+0xdc9773]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038552: mov    rdi,rbx
    0x2038555: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203855a: movzx  eax,ax
    0x203855d: mov    DWORD PTR [rsp+0xc],eax
    0x2038561: lea    rcx,[rsp+0xc]
    0x2038566: mov    rdi,r13
    0x2038569: mov    esi,r12d
    0x203856c: mov    edx,r15d
    0x203856f: mov    r8d,r14d
    0x2038572: call   1e7dda0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)@plt>
    0x2038577: xor    ebx,ebx
    0x2038579: lea    rdi,[rsp+0x10]
    0x203857e: call   1fb8840 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038583: mov    eax,ebx
    0x2038585: add    rsp,0x28
    0x2038589: pop    rbx
    0x203858a: pop    r12
    0x203858c: pop    r13
    0x203858e: pop    r14
    0x2038590: pop    r15
    0x2038592: pop    rbp
    0x2038593: ret
    0x2038594: jmp    2038598
    0x2038596: jmp    2038598
    0x2038598: mov    rbx,rax
    0x203859b: lea    rdi,[rsp+0x10]
    0x20385a0: call   1fb8840 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20385a5: mov    rdi,rbx
    0x20385a8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20384a0);
}

// XP2 pending 0x20385b0
template<> bool TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ResourceTypes preferredChoice) {
    /* XP2 assembly
    0x20385b0: push   rbp
    0x20385b1: push   r15
    0x20385b3: push   r14
    0x20385b5: push   r13
    0x20385b7: push   r12
    0x20385b9: push   rbx
    0x20385ba: sub    rsp,0x28
    0x20385be: mov    r14d,ecx
    0x20385c1: mov    r15d,edx
    0x20385c4: mov    r12d,esi
    0x20385c7: mov    r13,rdi
    0x20385ca: mov    DWORD PTR [rsp+0x8],r8d
    0x20385cf: lea    rbx,[rsp+0x10]
    0x20385d4: mov    rdi,rbx
    0x20385d7: call   1ed6be0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20385dc: mov    rdi,r13
    0x20385df: mov    esi,r12d
    0x20385e2: mov    edx,r15d
    0x20385e5: mov    rcx,rbx
    0x20385e8: call   1e61730 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20385ed: lea    rbp,[rsp+0x10]
    0x20385f2: mov    rdi,rbp
    0x20385f5: call   1f69ef0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20385fa: mov    rbx,rax
    0x20385fd: mov    rdi,rbp
    0x2038600: call   1e91130 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038605: cmp    rbx,rax
    0x2038608: je     203861d
    0x203860a: mov    ecx,DWORD PTR [rsp+0x8]
    0x203860e: xchg   ax,ax
    0x2038610: cmp    DWORD PTR [rbx],ecx
    0x2038612: je     203861d
    0x2038614: add    rbx,0x4
    0x2038618: cmp    rax,rbx
    0x203861b: jne    2038610
    0x203861d: lea    rdi,[rsp+0x10]
    0x2038622: call   1e91130 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038627: cmp    rbx,rax
    0x203862a: je     2038646
    0x203862c: mov    bl,0x1
    0x203862e: lea    rcx,[rsp+0x8]
    0x2038633: mov    rdi,r13
    0x2038636: mov    esi,r12d
    0x2038639: mov    edx,r15d
    0x203863c: mov    r8d,r14d
    0x203863f: call   1e17cf0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ResourceTypes const&, int)@plt>
    0x2038644: jmp    2038689
    0x2038646: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203864b: mov    rbx,rax
    0x203864e: lea    rdi,[rsp+0x10]
    0x2038653: call   1f896e0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038658: movzx  esi,ax
    0x203865b: lea    rdx,[rip+0xdc9663]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038662: mov    rdi,rbx
    0x2038665: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203866a: movzx  eax,ax
    0x203866d: mov    DWORD PTR [rsp+0xc],eax
    0x2038671: lea    rcx,[rsp+0xc]
    0x2038676: mov    rdi,r13
    0x2038679: mov    esi,r12d
    0x203867c: mov    edx,r15d
    0x203867f: mov    r8d,r14d
    0x2038682: call   1f460a0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ResourceTypes const&, int)@plt>
    0x2038687: xor    ebx,ebx
    0x2038689: lea    rdi,[rsp+0x10]
    0x203868e: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038693: mov    eax,ebx
    0x2038695: add    rsp,0x28
    0x2038699: pop    rbx
    0x203869a: pop    r12
    0x203869c: pop    r13
    0x203869e: pop    r14
    0x20386a0: pop    r15
    0x20386a2: pop    rbp
    0x20386a3: ret
    0x20386a4: jmp    20386a8
    0x20386a6: jmp    20386a8
    0x20386a8: mov    rbx,rax
    0x20386ab: lea    rdi,[rsp+0x10]
    0x20386b0: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20386b5: mov    rdi,rbx
    0x20386b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20385b0);
}

// XP2 pending 0x20386c0
template<> bool TryToSubmitChoiceAndOption<GameCore::YieldTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::YieldTypes preferredChoice) {
    /* XP2 assembly
    0x20386c0: push   rbp
    0x20386c1: push   r15
    0x20386c3: push   r14
    0x20386c5: push   r13
    0x20386c7: push   r12
    0x20386c9: push   rbx
    0x20386ca: sub    rsp,0x28
    0x20386ce: mov    r14d,ecx
    0x20386d1: mov    r15d,edx
    0x20386d4: mov    r12d,esi
    0x20386d7: mov    r13,rdi
    0x20386da: mov    DWORD PTR [rsp+0x8],r8d
    0x20386df: lea    rbx,[rsp+0x10]
    0x20386e4: mov    rdi,rbx
    0x20386e7: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20386ec: mov    rdi,r13
    0x20386ef: mov    esi,r12d
    0x20386f2: mov    edx,r15d
    0x20386f5: mov    rcx,rbx
    0x20386f8: call   1f89cb0 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20386fd: lea    rbp,[rsp+0x10]
    0x2038702: mov    rdi,rbp
    0x2038705: call   1e72040 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x203870a: mov    rbx,rax
    0x203870d: mov    rdi,rbp
    0x2038710: call   1e468b0 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038715: cmp    rbx,rax
    0x2038718: je     203872d
    0x203871a: mov    ecx,DWORD PTR [rsp+0x8]
    0x203871e: xchg   ax,ax
    0x2038720: cmp    DWORD PTR [rbx],ecx
    0x2038722: je     203872d
    0x2038724: add    rbx,0x4
    0x2038728: cmp    rax,rbx
    0x203872b: jne    2038720
    0x203872d: lea    rdi,[rsp+0x10]
    0x2038732: call   1e468b0 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038737: cmp    rbx,rax
    0x203873a: je     2038756
    0x203873c: mov    bl,0x1
    0x203873e: lea    rcx,[rsp+0x8]
    0x2038743: mov    rdi,r13
    0x2038746: mov    esi,r12d
    0x2038749: mov    edx,r15d
    0x203874c: mov    r8d,r14d
    0x203874f: call   1f60ef0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)@plt>
    0x2038754: jmp    2038799
    0x2038756: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203875b: mov    rbx,rax
    0x203875e: lea    rdi,[rsp+0x10]
    0x2038763: call   1ea6870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038768: movzx  esi,ax
    0x203876b: lea    rdx,[rip+0xdc9553]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038772: mov    rdi,rbx
    0x2038775: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203877a: movzx  eax,ax
    0x203877d: mov    DWORD PTR [rsp+0xc],eax
    0x2038781: lea    rcx,[rsp+0xc]
    0x2038786: mov    rdi,r13
    0x2038789: mov    esi,r12d
    0x203878c: mov    edx,r15d
    0x203878f: mov    r8d,r14d
    0x2038792: call   1e56740 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)@plt>
    0x2038797: xor    ebx,ebx
    0x2038799: lea    rdi,[rsp+0x10]
    0x203879e: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20387a3: mov    eax,ebx
    0x20387a5: add    rsp,0x28
    0x20387a9: pop    rbx
    0x20387aa: pop    r12
    0x20387ac: pop    r13
    0x20387ae: pop    r14
    0x20387b0: pop    r15
    0x20387b2: pop    rbp
    0x20387b3: ret
    0x20387b4: jmp    20387b8
    0x20387b6: jmp    20387b8
    0x20387b8: mov    rbx,rax
    0x20387bb: lea    rdi,[rsp+0x10]
    0x20387c0: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20387c5: mov    rdi,rbx
    0x20387c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20386c0);
}

// XP2 pending 0x20387d0
template<> bool TryToSubmitChoiceAndOption<GameCore::UnitPromotionClassTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitPromotionClassTypes preferredChoice) {
    /* XP2 assembly
    0x20387d0: push   rbp
    0x20387d1: push   r15
    0x20387d3: push   r14
    0x20387d5: push   r13
    0x20387d7: push   r12
    0x20387d9: push   rbx
    0x20387da: sub    rsp,0x28
    0x20387de: mov    r14d,ecx
    0x20387e1: mov    r15d,edx
    0x20387e4: mov    r12d,esi
    0x20387e7: mov    r13,rdi
    0x20387ea: mov    DWORD PTR [rsp+0x8],r8d
    0x20387ef: lea    rbx,[rsp+0x10]
    0x20387f4: mov    rdi,rbx
    0x20387f7: call   1e12360 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20387fc: mov    rdi,r13
    0x20387ff: mov    esi,r12d
    0x2038802: mov    edx,r15d
    0x2038805: mov    rcx,rbx
    0x2038808: call   1efd690 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203880d: lea    rbp,[rsp+0x10]
    0x2038812: mov    rdi,rbp
    0x2038815: call   1eb8ae0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x203881a: mov    rbx,rax
    0x203881d: mov    rdi,rbp
    0x2038820: call   1f92e40 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038825: cmp    rbx,rax
    0x2038828: je     203883d
    0x203882a: mov    ecx,DWORD PTR [rsp+0x8]
    0x203882e: xchg   ax,ax
    0x2038830: cmp    DWORD PTR [rbx],ecx
    0x2038832: je     203883d
    0x2038834: add    rbx,0x4
    0x2038838: cmp    rax,rbx
    0x203883b: jne    2038830
    0x203883d: lea    rdi,[rsp+0x10]
    0x2038842: call   1f92e40 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038847: cmp    rbx,rax
    0x203884a: je     2038866
    0x203884c: mov    bl,0x1
    0x203884e: lea    rcx,[rsp+0x8]
    0x2038853: mov    rdi,r13
    0x2038856: mov    esi,r12d
    0x2038859: mov    edx,r15d
    0x203885c: mov    r8d,r14d
    0x203885f: call   1e0d6d0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)@plt>
    0x2038864: jmp    20388a9
    0x2038866: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203886b: mov    rbx,rax
    0x203886e: lea    rdi,[rsp+0x10]
    0x2038873: call   1f01010 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038878: movzx  esi,ax
    0x203887b: lea    rdx,[rip+0xdc9443]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038882: mov    rdi,rbx
    0x2038885: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203888a: movzx  eax,ax
    0x203888d: mov    DWORD PTR [rsp+0xc],eax
    0x2038891: lea    rcx,[rsp+0xc]
    0x2038896: mov    rdi,r13
    0x2038899: mov    esi,r12d
    0x203889c: mov    edx,r15d
    0x203889f: mov    r8d,r14d
    0x20388a2: call   1faa530 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)@plt>
    0x20388a7: xor    ebx,ebx
    0x20388a9: lea    rdi,[rsp+0x10]
    0x20388ae: call   1fb96c0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20388b3: mov    eax,ebx
    0x20388b5: add    rsp,0x28
    0x20388b9: pop    rbx
    0x20388ba: pop    r12
    0x20388bc: pop    r13
    0x20388be: pop    r14
    0x20388c0: pop    r15
    0x20388c2: pop    rbp
    0x20388c3: ret
    0x20388c4: jmp    20388c8
    0x20388c6: jmp    20388c8
    0x20388c8: mov    rbx,rax
    0x20388cb: lea    rdi,[rsp+0x10]
    0x20388d0: call   1fb96c0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20388d5: mov    rdi,rbx
    0x20388d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20387d0);
}

// XP2 pending 0x2038960
template<> bool TryToSubmitChoiceAndOption<GameCore::BuildingTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::BuildingTypes preferredChoice) {
    /* XP2 assembly
    0x2038960: push   rbp
    0x2038961: push   r15
    0x2038963: push   r14
    0x2038965: push   r13
    0x2038967: push   r12
    0x2038969: push   rbx
    0x203896a: sub    rsp,0x28
    0x203896e: mov    r14d,ecx
    0x2038971: mov    r15d,edx
    0x2038974: mov    r12d,esi
    0x2038977: mov    r13,rdi
    0x203897a: mov    DWORD PTR [rsp+0x8],r8d
    0x203897f: lea    rbx,[rsp+0x10]
    0x2038984: mov    rdi,rbx
    0x2038987: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x203898c: mov    rdi,r13
    0x203898f: mov    esi,r12d
    0x2038992: mov    edx,r15d
    0x2038995: mov    rcx,rbx
    0x2038998: call   1e9a8e0 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203899d: lea    rbp,[rsp+0x10]
    0x20389a2: mov    rdi,rbp
    0x20389a5: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20389aa: mov    rbx,rax
    0x20389ad: mov    rdi,rbp
    0x20389b0: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20389b5: cmp    rbx,rax
    0x20389b8: je     20389cd
    0x20389ba: mov    ecx,DWORD PTR [rsp+0x8]
    0x20389be: xchg   ax,ax
    0x20389c0: cmp    DWORD PTR [rbx],ecx
    0x20389c2: je     20389cd
    0x20389c4: add    rbx,0x4
    0x20389c8: cmp    rax,rbx
    0x20389cb: jne    20389c0
    0x20389cd: lea    rdi,[rsp+0x10]
    0x20389d2: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20389d7: cmp    rbx,rax
    0x20389da: je     20389f6
    0x20389dc: mov    bl,0x1
    0x20389de: lea    rcx,[rsp+0x8]
    0x20389e3: mov    rdi,r13
    0x20389e6: mov    esi,r12d
    0x20389e9: mov    edx,r15d
    0x20389ec: mov    r8d,r14d
    0x20389ef: call   1e0d620 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)@plt>
    0x20389f4: jmp    2038a39
    0x20389f6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20389fb: mov    rbx,rax
    0x20389fe: lea    rdi,[rsp+0x10]
    0x2038a03: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038a08: movzx  esi,ax
    0x2038a0b: lea    rdx,[rip+0xdc92b3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038a12: mov    rdi,rbx
    0x2038a15: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2038a1a: movzx  eax,ax
    0x2038a1d: mov    DWORD PTR [rsp+0xc],eax
    0x2038a21: lea    rcx,[rsp+0xc]
    0x2038a26: mov    rdi,r13
    0x2038a29: mov    esi,r12d
    0x2038a2c: mov    edx,r15d
    0x2038a2f: mov    r8d,r14d
    0x2038a32: call   1fb73d0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)@plt>
    0x2038a37: xor    ebx,ebx
    0x2038a39: lea    rdi,[rsp+0x10]
    0x2038a3e: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038a43: mov    eax,ebx
    0x2038a45: add    rsp,0x28
    0x2038a49: pop    rbx
    0x2038a4a: pop    r12
    0x2038a4c: pop    r13
    0x2038a4e: pop    r14
    0x2038a50: pop    r15
    0x2038a52: pop    rbp
    0x2038a53: ret
    0x2038a54: jmp    2038a58
    0x2038a56: jmp    2038a58
    0x2038a58: mov    rbx,rax
    0x2038a5b: lea    rdi,[rsp+0x10]
    0x2038a60: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038a65: mov    rdi,rbx
    0x2038a68: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038960);
}

// XP2 pending 0x2038a70
template<> bool TryToSubmitChoiceAndOption<GameCore::GovernorTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernorTypes preferredChoice) {
    /* XP2 assembly
    0x2038a70: push   rbp
    0x2038a71: push   r15
    0x2038a73: push   r14
    0x2038a75: push   r13
    0x2038a77: push   r12
    0x2038a79: push   rbx
    0x2038a7a: sub    rsp,0x28
    0x2038a7e: mov    r14d,ecx
    0x2038a81: mov    r15d,edx
    0x2038a84: mov    r12d,esi
    0x2038a87: mov    r13,rdi
    0x2038a8a: mov    DWORD PTR [rsp+0x8],r8d
    0x2038a8f: lea    rbx,[rsp+0x10]
    0x2038a94: mov    rdi,rbx
    0x2038a97: call   1f9e870 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2038a9c: mov    rdi,r13
    0x2038a9f: mov    esi,r12d
    0x2038aa2: mov    edx,r15d
    0x2038aa5: mov    rcx,rbx
    0x2038aa8: call   1ee1810 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2038aad: lea    rbp,[rsp+0x10]
    0x2038ab2: mov    rdi,rbp
    0x2038ab5: call   1e56eb0 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2038aba: mov    rbx,rax
    0x2038abd: mov    rdi,rbp
    0x2038ac0: call   1f5ea10 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038ac5: cmp    rbx,rax
    0x2038ac8: je     2038add
    0x2038aca: mov    ecx,DWORD PTR [rsp+0x8]
    0x2038ace: xchg   ax,ax
    0x2038ad0: cmp    DWORD PTR [rbx],ecx
    0x2038ad2: je     2038add
    0x2038ad4: add    rbx,0x4
    0x2038ad8: cmp    rax,rbx
    0x2038adb: jne    2038ad0
    0x2038add: lea    rdi,[rsp+0x10]
    0x2038ae2: call   1f5ea10 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038ae7: cmp    rbx,rax
    0x2038aea: je     2038b06
    0x2038aec: mov    bl,0x1
    0x2038aee: lea    rcx,[rsp+0x8]
    0x2038af3: mov    rdi,r13
    0x2038af6: mov    esi,r12d
    0x2038af9: mov    edx,r15d
    0x2038afc: mov    r8d,r14d
    0x2038aff: call   1f65cf0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)@plt>
    0x2038b04: jmp    2038b49
    0x2038b06: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2038b0b: mov    rbx,rax
    0x2038b0e: lea    rdi,[rsp+0x10]
    0x2038b13: call   1e7f5a0 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038b18: movzx  esi,ax
    0x2038b1b: lea    rdx,[rip+0xdc91a3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038b22: mov    rdi,rbx
    0x2038b25: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2038b2a: movzx  eax,ax
    0x2038b2d: mov    DWORD PTR [rsp+0xc],eax
    0x2038b31: lea    rcx,[rsp+0xc]
    0x2038b36: mov    rdi,r13
    0x2038b39: mov    esi,r12d
    0x2038b3c: mov    edx,r15d
    0x2038b3f: mov    r8d,r14d
    0x2038b42: call   1e21d30 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)@plt>
    0x2038b47: xor    ebx,ebx
    0x2038b49: lea    rdi,[rsp+0x10]
    0x2038b4e: call   1fb9678 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038b53: mov    eax,ebx
    0x2038b55: add    rsp,0x28
    0x2038b59: pop    rbx
    0x2038b5a: pop    r12
    0x2038b5c: pop    r13
    0x2038b5e: pop    r14
    0x2038b60: pop    r15
    0x2038b62: pop    rbp
    0x2038b63: ret
    0x2038b64: jmp    2038b68
    0x2038b66: jmp    2038b68
    0x2038b68: mov    rbx,rax
    0x2038b6b: lea    rdi,[rsp+0x10]
    0x2038b70: call   1fb9678 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038b75: mov    rdi,rbx
    0x2038b78: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038a70);
}

// XP2 pending 0x2038b80
template<> bool TryToSubmitChoiceAndOption<GameCore::UnitOperationTypes>(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitOperationTypes preferredChoice) {
    /* XP2 assembly
    0x2038b80: push   rbp
    0x2038b81: push   r15
    0x2038b83: push   r14
    0x2038b85: push   r13
    0x2038b87: push   r12
    0x2038b89: push   rbx
    0x2038b8a: sub    rsp,0x28
    0x2038b8e: mov    r14d,ecx
    0x2038b91: mov    r15d,edx
    0x2038b94: mov    r12d,esi
    0x2038b97: mov    r13,rdi
    0x2038b9a: mov    DWORD PTR [rsp+0x8],r8d
    0x2038b9f: lea    rbx,[rsp+0x10]
    0x2038ba4: mov    rdi,rbx
    0x2038ba7: call   1eb9900 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2038bac: mov    rdi,r13
    0x2038baf: mov    esi,r12d
    0x2038bb2: mov    edx,r15d
    0x2038bb5: mov    rcx,rbx
    0x2038bb8: call   1f18d40 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::UnitOperationTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2038bbd: lea    rbp,[rsp+0x10]
    0x2038bc2: mov    rdi,rbp
    0x2038bc5: call   1e51440 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2038bca: mov    rbx,rax
    0x2038bcd: mov    rdi,rbp
    0x2038bd0: call   1f5a620 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038bd5: cmp    rbx,rax
    0x2038bd8: je     2038bed
    0x2038bda: mov    ecx,DWORD PTR [rsp+0x8]
    0x2038bde: xchg   ax,ax
    0x2038be0: cmp    DWORD PTR [rbx],ecx
    0x2038be2: je     2038bed
    0x2038be4: add    rbx,0x4
    0x2038be8: cmp    rax,rbx
    0x2038beb: jne    2038be0
    0x2038bed: lea    rdi,[rsp+0x10]
    0x2038bf2: call   1f5a620 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038bf7: cmp    rbx,rax
    0x2038bfa: je     2038c16
    0x2038bfc: mov    bl,0x1
    0x2038bfe: lea    rcx,[rsp+0x8]
    0x2038c03: mov    rdi,r13
    0x2038c06: mov    esi,r12d
    0x2038c09: mov    edx,r15d
    0x2038c0c: mov    r8d,r14d
    0x2038c0f: call   1ea03e0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::UnitOperationTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitOperationTypes const&, int)@plt>
    0x2038c14: jmp    2038c59
    0x2038c16: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2038c1b: mov    rbx,rax
    0x2038c1e: lea    rdi,[rsp+0x10]
    0x2038c23: call   1fa4550 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038c28: movzx  esi,ax
    0x2038c2b: lea    rdx,[rip+0xdc9093]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038c32: mov    rdi,rbx
    0x2038c35: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2038c3a: movzx  eax,ax
    0x2038c3d: mov    DWORD PTR [rsp+0xc],eax
    0x2038c41: lea    rcx,[rsp+0xc]
    0x2038c46: mov    rdi,r13
    0x2038c49: mov    esi,r12d
    0x2038c4c: mov    edx,r15d
    0x2038c4f: mov    r8d,r14d
    0x2038c52: call   1f339a0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::UnitOperationTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitOperationTypes const&, int)@plt>
    0x2038c57: xor    ebx,ebx
    0x2038c59: lea    rdi,[rsp+0x10]
    0x2038c5e: call   1fb94a0 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038c63: mov    eax,ebx
    0x2038c65: add    rsp,0x28
    0x2038c69: pop    rbx
    0x2038c6a: pop    r12
    0x2038c6c: pop    r13
    0x2038c6e: pop    r14
    0x2038c70: pop    r15
    0x2038c72: pop    rbp
    0x2038c73: ret
    0x2038c74: jmp    2038c78
    0x2038c76: jmp    2038c78
    0x2038c78: mov    rbx,rax
    0x2038c7b: lea    rdi,[rsp+0x10]
    0x2038c80: call   1fb94a0 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038c85: mov    rdi,rbx
    0x2038c88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038b80);
}

// XP2 pending 0x20601d0
void LogIt(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes ePlayer, const char * pszMsg) {
    /* XP2 assembly
    0x20601d0: push   rbp
    0x20601d1: push   r15
    0x20601d3: push   r14
    0x20601d5: push   r12
    0x20601d7: push   rbx
    0x20601d8: sub    rsp,0x10
    0x20601dc: mov    rbp,rdx
    0x20601df: mov    r14d,esi
    0x20601e2: mov    rbx,rdi
    0x20601e5: test   rbx,rbx
    0x20601e8: je     2060261
    0x20601ea: mov    rax,QWORD PTR [rbx]
    0x20601ed: mov    rdi,rbx
    0x20601f0: call   QWORD PTR [rax+0x38]
    0x20601f3: test   al,al
    0x20601f5: je     2060261
    0x20601f7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20601fc: mov    rdi,rax
    0x20601ff: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2060204: mov    r15d,eax
    0x2060207: lea    r12,[rsp+0x8]
    0x206020c: mov    rdi,r12
    0x206020f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2060214: test   rbp,rbp
    0x2060217: lea    r8,[rip+0xd9cb34]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x206021e: cmovne r8,rbp
    0x2060222: lea    rsi,[rip+0xda3f74]        # 2e0419d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5fd>
    0x2060229: xor    eax,eax
    0x206022b: mov    rdi,r12
    0x206022e: mov    edx,r15d
    0x2060231: mov    ecx,r14d
    0x2060234: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060239: mov    rax,QWORD PTR [rbx]
    0x206023c: mov    rbp,QWORD PTR [rax+0x10]
    0x2060240: lea    rdi,[rsp+0x8]
    0x2060245: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206024a: mov    rcx,rax
    0x206024d: xor    eax,eax
    0x206024f: mov    rdi,rbx
    0x2060252: mov    rsi,rcx
    0x2060255: call   rbp
    0x2060257: lea    rdi,[rsp+0x8]
    0x206025c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060261: add    rsp,0x10
    0x2060265: pop    rbx
    0x2060266: pop    r12
    0x2060268: pop    r14
    0x206026a: pop    r15
    0x206026c: pop    rbp
    0x206026d: ret
    0x206026e: mov    rbx,rax
    0x2060271: lea    rdi,[rsp+0x8]
    0x2060276: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206027b: mov    rdi,rbx
    0x206027e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20601d0);
}

// Linux XP2 RVA 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto& game = *owner.game;
    const auto* diplomacy = owner.GetDiplomacy();
    const auto opponent = PlayerTypes{other.GetID()};
    const auto* state = game.player_lifecycle.diplomacy;
    const auto* emergency = state && state->emergencies ?
        state->emergencies->GetEmergency(other.GetID(), -1) : nullptr;
    const auto cityValue = [&](Player::ComponentID id) {
        const auto* known = owner.GetTargets().GetKnowledgeBase().GetKnownCity(
            Player::CityID(PlayerTypes{id.GetOwner()}, id.GetID()));
        if (!known) return FixedPoint(0);
        const auto& cities = owner.GetCities()->GetList();
        const auto* production = cities.empty() ? nullptr : cities.begin()->second.GetBuildQueue().effects.buildings;
        const auto& definitions = game.map_instance->GetImprovementBuilder().yields.defs;
        return definitions.CityValue(*known, &owner, production ? production->definitions :
            std::span<const Simulation::BuildingDefinition>{}, owner.roster->player.world.pressure);
    };

    FixedPoint value(0);
    if (emergency && !emergency->IsComplete()) {
        bool ignoreFavored = false;
        value -= ValueManager::Value(EmergencyTypes{emergency->GetType()},
            owner.GetGrandStrategicAI().GetPlayerDiscount(), 0,
            emergency->GetTurnsRemaining(game.GetCurrentGameTurn()), owner, opponent, ignoreFavored);
    } else if (owner.GetMilitaryAI().HasActiveOperationAgainst(opponent, true, PlotCoord{}, 5)) {
        for (const auto& [slot, operation] : owner.GetMilitaryAI().GetAllOperations()) {
            if (operation.GetEnemyPlayer() != opponent ||
                operation.GetTargetType() != GlobalAi::Get().indices.TARGET_ENEMY_COMBAT_DISTRICT) continue;
            const auto& plots = game.map_instance->GetImprovementYields().plots;
            const auto city = Simulation::TeleportOperations::GetOwningCity(
                plots.at(game.map->GetPlotIndex(operation.GetTargetPoint())));
            if (city.IsValid()) value -= cityValue(city);
        }
    }
    const auto countWars = [&](const auto& players, int bonus) {
        for (int player : players)
            if (player != owner.GetID() && player != other.GetID() && DiplomaticRelationsFor(owner)->IsAtWar(owner.GetID(), player))
                value += FixedPoint(bonus);
    };
    countWars(game.GetAliveMajorIDs(), 10);
    countWars(game.GetAliveMinorIDs(), 5);

    auto score = owner.GetTargets().GetKnowledgeBase().GetWarKnowledge(opponent).CurrentWarScore();
    if (emergency && !emergency->IsComplete() && score < FixedPoint(0)) score = FixedPoint(0);
    auto magnitude = score;
    if (magnitude.raw < 0) magnitude *= FixedPoint(-1);
    if (FixedPoint(50) < magnitude) value -= score;

    const int points = diplomacy->GetWarWearinessFrom(other.GetID());
    const auto& parameters = *Context::Globals::GetParameters();
    const int perLoss = parameters.WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
    const auto* cities = owner.GetCities();
    if (perLoss > 0 && points / perLoss > 0 && cities) {
        const int after = std::max(0, int(unsigned(points) -
            unsigned(parameters.WAR_WEARINESS_DECAY_PEACE_DECLARED()))) / perLoss;
        const auto addAmenities = [&](int count, int start) {
            if (count <= 0) return;
            FixedPoint best(0);
            for (const auto& [id, city] : cities->GetList())
                best = std::max(best, ValueManager::AmenityValue(owner, city, count,
                    owner.GetGrandStrategicAI().GetPlayerDiscount(), start, 75));
            value += best;
        };
        addAmenities(after, 0);
        addAmenities(points / perLoss - after, 37);
    }

    if (cities) {
        for (const auto& [id, city] : cities->GetList())
            if (Simulation::CityTransfer::GetOriginalOwner(city) == other.GetID() &&
                owner.roster->player.world.IsOccupied(city, true))
                value += cityValue(city.GetComponentID());
    }
    bool lostCity = false;
    if (const auto* theirs = other.GetCities()) {
        for (const auto& [id, city] : theirs->GetList()) {
            if (Simulation::CityTransfer::GetOriginalOwner(city) == owner.GetID() &&
                other.roster->player.world.IsOccupied(city, true)) {
                lostCity = true;
                break;
            }
        }
    }
    if (!lostCity) value = std::min(value, score < FixedPoint(0) ? magnitude : FixedPoint(0));

    const auto* stats = owner.GetStats();
    if (stats->GetOtherPlayerKnownWMDCount(other.GetID()) > 0 ||
        diplomacy->NukesUsedAgainstMe(other.GetID()) > 0) {
        if (owner.GetWMDs().GetAllWMDCounts() == 0) value += FixedPoint(1000);
        value = std::max(value, FixedPoint(0));
    } else if (owner.GetWMDs().GetAllWMDCounts() > 0 &&
               stats->GetOtherPlayerKnownWMDCount(other.GetID()) == 0) {
        value = std::min(value, FixedPoint(0));
    }
    return value;
}

} // namespace GameCore::AI

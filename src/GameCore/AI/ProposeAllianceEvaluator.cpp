#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/ProposeAllianceEvaluator.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <stdexcept>

namespace GameCore::AI {

namespace {
DiplomaticActions firstAllianceAction(AllianceTypes type) {
    if (type == AllianceTypes{-1}) return DiplomaticActions{-1};
    const auto* row = Definitions::GetAllianceDefinitions().At(unsigned(type));
    if (!row) return DiplomaticActions{-1};
    const auto& actions = row->GetActionCollection();
    if (actions.begin() == actions.end()) return DiplomaticActions{-1};
    return static_cast<DiplomaticActions>((*actions.begin())->GetCollectionIndex());
}

int proposalLevel(const Player::Instance& owner, const Player::Instance& other) {
    const auto* diplomacy = owner.GetDiplomacy();
    const auto* world = DiplomaticRelationsFor(owner);
    if (!diplomacy || !world) throw std::logic_error("missing alliance level state");
    // Both XP2 evaluators subtract one from the opponent ID before querying the level.
    return diplomacy->GetAllianceLevelWithPlayer(other.GetID() - 1, *world);
}

FixedPoint proposalBenefits(const Player::Instance& owner, const Player::Instance& other,
                            AllianceTypes type, int level) {
    if (level == 0) throw std::logic_error("alliance level has no modifier list");
    const auto& lists = GlobalAi::Get().GetAllianceModifierAnalyzers(level - 1);
    const auto discount = owner.grand_strategic_ai ? owner.GetGrandStrategicAI().GetPlayerDiscount()
                                                   : GlobalAi::Get().GetDefaultAiDiscount();
    return ValueManager::AllianceBenefits(type, discount, 0, owner, PlayerTypes{other.GetID()},
                                          &lists.at(unsigned(type)));
}

bool shareSecretSociety(const Player::Instance& owner, const Player::Instance& other) {
    const auto* components = Context::Globals::GetGame()->components;
    const auto* societies = components ? Game::SecretSocietyManager::Get(*components) : nullptr;
    return societies && societies->AreMembersOfSameSociety(owner.GetID(), other.GetID()) != -1;
}
} // namespace

// Linux XP2 RVA 0x2089960
GameCore::FixedPoint ProposeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    if (diplo->GetAllianceDesirability(allianceType) == DiplomaticPreference::FAVORED)
        return FixedPoint{};
    const auto action = firstAllianceAction(allianceType);
    if (action == DiplomaticActions{-1}) return FixedPoint{};
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= diplo->GetDiploActionEvaluators()[other.GetID()].GetAllianceValue();
    const int level = proposalLevel(owner, other);
    if (level < 0) return FixedPoint::FromRaw(-Simulation::AICities::invalid_value);
    value -= proposalBenefits(owner, other, allianceType, level);
    if (shareSecretSociety(owner, other)) value *= FixedPoint{0.5f};
    return value;
}

// Linux XP2 RVA 0x2089ba0
GameCore::FixedPoint ProposeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    if (diplo->GetAllianceDesirability(allianceType) == DiplomaticPreference::DISFAVORED)
        return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto action = firstAllianceAction(allianceType);
    if (action == DiplomaticActions{-1}) return FixedPoint{};
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += diplo->GetDiploActionEvaluators()[other.GetID()].GetAllianceValue();
    const int level = proposalLevel(owner, other);
    if (level < 0) return FixedPoint{};
    value += proposalBenefits(owner, other, allianceType, level);
    if (shareSecretSociety(owner, other)) value *= FixedPoint{2};
    return value;
}

// XP2 pending 0x2089de0
bool ProposeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089de0: xor    eax,eax
    0x2089de2: ret
    */
    xp2::unimplemented(0x2089de0);
}

// XP2 pending 0x2089df0
void ProposeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089df0: push   rbp
    0x2089df1: push   r15
    0x2089df3: push   r14
    0x2089df5: push   r13
    0x2089df7: push   r12
    0x2089df9: push   rbx
    0x2089dfa: sub    rsp,0x68
    0x2089dfe: mov    r13d,edx
    0x2089e01: mov    r15,rsi
    0x2089e04: mov    rbp,rdi
    0x2089e07: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e0c: mov    ebx,eax
    0x2089e0e: mov    rdi,r15
    0x2089e11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e16: xor    edi,edi
    0x2089e18: mov    esi,ebx
    0x2089e1a: mov    edx,eax
    0x2089e1c: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2089e21: mov    r12,rax
    0x2089e24: test   r12,r12
    0x2089e27: je     208a19f
    0x2089e2d: mov    rdi,r12
    0x2089e30: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2089e35: lea    rdi,[rsp+0x48]
    0x2089e3a: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2089e3f: mov    rdi,rbp
    0x2089e42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e47: mov    ebx,eax
    0x2089e49: mov    rdi,r15
    0x2089e4c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e51: lea    r9,[rsp+0x48]
    0x2089e56: mov    ecx,0x8bbf84cc
    0x2089e5b: mov    r8d,0x6932036b
    0x2089e61: mov    rdi,r12
    0x2089e64: mov    esi,ebx
    0x2089e66: mov    edx,eax
    0x2089e68: call   1e93470 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2089e6d: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089e72: mov    rdi,rax
    0x2089e75: mov    esi,r13d
    0x2089e78: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089e7d: test   rax,rax
    0x2089e80: mov    QWORD PTR [rsp+0x8],rbp
    0x2089e85: je     2089ea3
    0x2089e87: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089e8c: mov    rdi,rax
    0x2089e8f: mov    esi,r13d
    0x2089e92: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089e97: mov    rdi,rax
    0x2089e9a: call   1f03ca0 <GameCore::Definition::Alliance::GetAllianceTypeHash() const@plt>
    0x2089e9f: mov    ebx,eax
    0x2089ea1: jmp    2089ea8
    0x2089ea3: mov    ebx,0xffffffff
    0x2089ea8: lea    r14,[rsp+0x48]
    0x2089ead: mov    rdi,r14
    0x2089eb0: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2089eb5: mov    rbp,rax
    0x2089eb8: mov    rdi,r14
    0x2089ebb: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2089ec0: mov    r14,rax
    0x2089ec3: cmp    rbp,r14
    0x2089ec6: je     208a195
    0x2089ecc: nop    DWORD PTR [rax+0x0]
    0x2089ed0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2089ed4: mov    rax,QWORD PTR [rdi]
    0x2089ed7: call   QWORD PTR [rax+0x58]
    0x2089eda: mov    rdi,rax
    0x2089edd: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2089ee2: cmp    eax,ebx
    0x2089ee4: je     2089ef4
    0x2089ee6: add    rbp,0x8
    0x2089eea: cmp    r14,rbp
    0x2089eed: jne    2089ed0
    0x2089eef: jmp    208a195
    0x2089ef4: mov    rdi,r12
    0x2089ef7: mov    rsi,rbp
    0x2089efa: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2089eff: mov    rbx,rax
    0x2089f02: mov    r14,QWORD PTR [rsp+0x8]
    0x2089f07: mov    rax,QWORD PTR [rbx]
    0x2089f0a: mov    rbp,QWORD PTR [rax+0x60]
    0x2089f0e: lea    rdi,[rsp+0x28]
    0x2089f13: mov    esi,r13d
    0x2089f16: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2089f1b: lea    rsi,[rsp+0x28]
    0x2089f20: mov    rdi,rbx
    0x2089f23: call   rbp
    0x2089f25: lea    rdi,[rsp+0x28]
    0x2089f2a: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2089f2f: mov    rax,QWORD PTR [rbx]
    0x2089f32: mov    esi,0x1
    0x2089f37: mov    rdi,rbx
    0x2089f3a: call   QWORD PTR [rax+0xc8]
    0x2089f40: mov    rdi,r12
    0x2089f43: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2089f48: mov    rdi,r15
    0x2089f4b: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2089f50: test   al,al
    0x2089f52: je     208a0fb
    0x2089f58: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089f5d: mov    rdi,rax
    0x2089f60: mov    esi,r13d
    0x2089f63: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089f68: mov    rdi,rax
    0x2089f6b: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x2089f70: mov    rbp,rax
    0x2089f73: mov    rdi,rbp
    0x2089f76: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2089f7b: mov    rbx,rax
    0x2089f7e: mov    rdi,rbp
    0x2089f81: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2089f86: cmp    rbx,rax
    0x2089f89: je     208a0fb
    0x2089f8f: mov    rdi,QWORD PTR [rbx]
    0x2089f92: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089f97: mov    ebx,eax
    0x2089f99: cmp    ebx,0xffffffff
    0x2089f9c: je     208a0fb
    0x2089fa2: mov    rdi,r15
    0x2089fa5: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2089faa: mov    rdi,rax
    0x2089fad: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089fb2: mov    rbp,rax
    0x2089fb5: mov    rdi,r14
    0x2089fb8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089fbd: mov    rdi,rbp
    0x2089fc0: mov    esi,eax
    0x2089fc2: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089fc7: lea    rdi,[rsp+0x20]
    0x2089fcc: xor    ecx,ecx
    0x2089fce: xor    r8d,r8d
    0x2089fd1: mov    r9d,0x1
    0x2089fd7: mov    rsi,rax
    0x2089fda: mov    edx,ebx
    0x2089fdc: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2089fe1: lea    rdi,[rsp+0x10]
    0x2089fe6: mov    esi,0x1
    0x2089feb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089ff0: mov    rax,QWORD PTR [rip+0x1a82a09]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2089ff7: mov    edx,DWORD PTR [rax]
    0x2089ff9: lea    rdi,[rsp+0x18]
    0x2089ffe: lea    rsi,[rsp+0x10]
    0x208a003: xor    ecx,ecx
    0x208a005: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x208a00a: mov    rdi,rsp
    0x208a00d: lea    rsi,[rsp+0x20]
    0x208a012: lea    rdx,[rsp+0x18]
    0x208a017: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x208a01c: lea    rdi,[rsp+0x28]
    0x208a021: xor    esi,esi
    0x208a023: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a028: mov    rdi,rsp
    0x208a02b: lea    rsi,[rsp+0x28]
    0x208a030: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208a035: test   al,al
    0x208a037: je     208a0fb
    0x208a03d: lea    rdi,[rsp+0x28]
    0x208a042: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x208a047: mov    rdi,r14
    0x208a04a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a04f: mov    ebx,eax
    0x208a051: mov    rdi,r15
    0x208a054: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a059: lea    r8,[rsp+0x28]
    0x208a05e: mov    ecx,0x5eb0df7
    0x208a063: mov    rdi,r12
    0x208a066: mov    esi,ebx
    0x208a068: mov    edx,eax
    0x208a06a: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x208a06f: lea    rbp,[rsp+0x28]
    0x208a074: mov    rdi,rbp
    0x208a077: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x208a07c: mov    rbx,rax
    0x208a07f: mov    rdi,rbp
    0x208a082: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x208a087: mov    r14,rax
    0x208a08a: cmp    rbx,r14
    0x208a08d: je     208a0ec
    0x208a08f: mov    r13,rsp
    0x208a092: mov    rdi,QWORD PTR [rbx]
    0x208a095: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x208a09a: test   eax,eax
    0x208a09c: jne    208a0b5
    0x208a09e: mov    rdi,QWORD PTR [rbx]
    0x208a0a1: mov    rax,QWORD PTR [rdi]
    0x208a0a4: call   QWORD PTR [rax+0x38]
    0x208a0a7: mov    ebp,eax
    0x208a0a9: mov    rdi,r13
    0x208a0ac: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x208a0b1: cmp    ebp,eax
    0x208a0b3: jge    208a0c0
    0x208a0b5: add    rbx,0x8
    0x208a0b9: cmp    r14,rbx
    0x208a0bc: jne    208a092
    0x208a0be: jmp    208a0ec
    0x208a0c0: mov    rdi,r12
    0x208a0c3: mov    rsi,rbx
    0x208a0c6: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x208a0cb: mov    rbx,rax
    0x208a0ce: mov    rax,QWORD PTR [rbx]
    0x208a0d1: mov    rbp,QWORD PTR [rax+0x40]
    0x208a0d5: mov    rdi,rsp
    0x208a0d8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x208a0dd: mov    rdi,rbx
    0x208a0e0: mov    esi,eax
    0x208a0e2: call   rbp
    0x208a0e4: mov    rdi,r12
    0x208a0e7: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x208a0ec: lea    rdi,[rsp+0x28]
    0x208a0f1: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a0f6: mov    r14,QWORD PTR [rsp+0x8]
    0x208a0fb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208a100: mov    rdi,rax
    0x208a103: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x208a108: lea    rdi,[rax+0x588]
    0x208a10f: mov    ecx,0x4
    0x208a114: mov    rsi,r14
    0x208a117: mov    rdx,r15
    0x208a11a: mov    r8,r12
    0x208a11d: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x208a122: mov    rdi,r14
    0x208a125: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a12a: mov    ebx,eax
    0x208a12c: mov    rdi,r15
    0x208a12f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a134: mov    edi,0x4
    0x208a139: xor    ecx,ecx
    0x208a13b: xor    r8d,r8d
    0x208a13e: mov    esi,ebx
    0x208a140: mov    edx,eax
    0x208a142: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x208a147: mov    rdi,r14
    0x208a14a: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208a14f: mov    rbx,rax
    0x208a152: mov    rdi,r15
    0x208a155: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a15a: mov    ebp,eax
    0x208a15c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208a161: mov    rdi,rax
    0x208a164: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208a169: mov    rdi,rbx
    0x208a16c: mov    esi,ebp
    0x208a16e: mov    edx,eax
    0x208a170: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x208a175: mov    rdi,r15
    0x208a178: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a17d: test   al,al
    0x208a17f: je     208a195
    0x208a181: mov    rdi,QWORD PTR [rsp+0x8]
    0x208a186: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208a18b: xor    esi,esi
    0x208a18d: mov    rdi,rax
    0x208a190: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x208a195: lea    rdi,[rsp+0x48]
    0x208a19a: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a19f: add    rsp,0x68
    0x208a1a3: pop    rbx
    0x208a1a4: pop    r12
    0x208a1a6: pop    r13
    0x208a1a8: pop    r14
    0x208a1aa: pop    r15
    0x208a1ac: pop    rbp
    0x208a1ad: ret
    0x208a1ae: jmp    208a1d5
    0x208a1b0: jmp    208a1e4
    0x208a1b2: jmp    208a1e4
    0x208a1b4: jmp    208a1e4
    0x208a1b6: jmp    208a1d5
    0x208a1b8: jmp    208a1e4
    0x208a1ba: jmp    208a1e4
    0x208a1bc: jmp    208a1e4
    0x208a1be: mov    rbx,rax
    0x208a1c1: lea    rdi,[rsp+0x28]
    0x208a1c6: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x208a1cb: jmp    208a1e7
    0x208a1cd: jmp    208a1e4
    0x208a1cf: jmp    208a1e4
    0x208a1d1: jmp    208a1e4
    0x208a1d3: jmp    208a1e4
    0x208a1d5: mov    rbx,rax
    0x208a1d8: lea    rdi,[rsp+0x28]
    0x208a1dd: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a1e2: jmp    208a1e7
    0x208a1e4: mov    rbx,rax
    0x208a1e7: lea    rdi,[rsp+0x48]
    0x208a1ec: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a1f1: mov    rdi,rbx
    0x208a1f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2089df0);
}

// XP2 pending 0x2093040
void ProposeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093040: ret
    */
    xp2::unimplemented(0x2093040);
}

// XP2 pending 0x2093090
GameCore::FixedPoint ProposeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093090: push   rbx
    0x2093091: mov    rbx,rdi
    0x2093094: xor    esi,esi
    0x2093096: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209309b: mov    rax,rbx
    0x209309e: pop    rbx
    0x209309f: ret
    */
    xp2::unimplemented(0x2093090);
}

} // namespace GameCore::AI

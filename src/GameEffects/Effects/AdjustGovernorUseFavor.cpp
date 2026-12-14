#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Espionage.hpp"

namespace GameEffects::Effects {

namespace {
void change_favor(GameCore::Player::Governors& governors, int owner, int amount) {
    governors.ChangeDiplomaticFavor(amount);
    if (governors.events.report) governors.events.report(0x68e7d3da, owner, amount, 4, {});
}
} // namespace

// Linux XP2 RVA 0x23d0f80
const char* AdjustGovernorUseFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR"; }

// Linux XP2 RVA 0x23d0f90
void AdjustGovernorUseFavor::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustGovernorUseFavor");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Game Effect for granting Favor through promoting the specified governor type OR neutralizing all governors of the specified type");
    info.Argument("GovernorType")
        .Description("A text value indicating the Governor type that grants favor when promoted.")
        .ArgumentType("text")
        .DefaultValue("NO_GOVERNOR");
    info.Argument("Neutralize")
        .Description("A boolean value determining if the Governor type should be neutralized.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("FavorAmount")
        .Description("An integer value indicating the amount of favor gained when the specified governor is promoted")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23d1070
bool AdjustGovernorUseFavor::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_GovernorType = GameCore::GovernorTypes(args.GetDefinitionIndex("GovernorType", data_.governors, UINT32_MAX));
    m_bNeutralize = args.GetBooleanValue("Neutralize", false);
    m_iFavorAmount = FixedPointT<8>::AsInt(args.GetNumericValue("FavorAmount", 0));
    return true;
}

// Linux XP2 RVA 0x23d1160
bool AdjustGovernorUseFavor::Apply(const Player& subject) {
    const int type = int(m_GovernorType);
    if (type == -1) return true;
    auto* player = data_.EditSubject(subject);
    auto* upkeep = player ? player->active_upkeep() : nullptr;
    if (!upkeep || !upkeep->governors) return false;
    auto& governors = *upkeep->governors;
    if (m_bNeutralize && !data_.spy_rules && governors.HasGovernor(type)) return false;
    governors.SetTargetGovernor(type);
    if (!m_bNeutralize) {
        change_favor(governors, player->GetID(), m_iFavorAmount);
    } else if (governors.HasGovernor(type)) {
        if (auto* governor = governors.EditGovernor(type))
            governors.NeutralizeGovernor(governor, data_.spy_rules->NeutralizeGovernorBaseTurns());
    }
    return true;
}

// Linux XP2 RVA 0x23d1220
bool AdjustGovernorUseFavor::Remove(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* upkeep = player ? player->active_upkeep() : nullptr;
    if (!upkeep || !upkeep->governors) return false;
    auto& governors = *upkeep->governors;
    if (int(m_GovernorType) == -1) return true;
    governors.SetTargetGovernor(-1);
    change_favor(governors, player->GetID(), int(0u - m_iFavorAmount));
    return true;
}

// Linux XP2 RVA 0x2437a20
AdjustGovernorUseFavor::~AdjustGovernorUseFavor() = default;

// Linux XP2 RVA 0x25f4db0
AdjustGovernorUseFavor::AdjustGovernorUseFavor(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

} // namespace GameEffects::Effects

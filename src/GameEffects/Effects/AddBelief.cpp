#include "GameEffects/Effects/AddBelief.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "FixedPointT.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23438c0
const char* AddBelief::GetTypeName() { return "EFFECT_ADD_BELIEF"; }

// Linux XP2 RVA 0x23438d0
void AddBelief::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AddBelief");
    info.Description("Awards an extra belief to a player's religion");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.GameCapability("CAPABILITY_RELIGION");
}

// Linux XP2 RVA 0x2343910
bool AddBelief::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iAmount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 256));
    return true;
}

// Linux XP2 RVA 0x23439a0
bool AddBelief::Apply(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* religion = player ? player->EditReligion() : nullptr;
    if (!religion || !data_.founding_effects) return false;
    religion->ChangeNumBeliefsEarned(m_iAmount, data_.terrain.world.build.game.religions,
                                      *data_.founding_effects);
    return true;
}

// Linux XP2 RVA 0x23439c0
bool AddBelief::Remove(const Player&) {
    return false;
}

// Linux XP2 RVA 0x23439d0
bool AddBelief::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x2430e30
AddBelief::~AddBelief() = default;

// Linux XP2 RVA 0x2468a70
AddBelief::AddBelief(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

} // namespace GameEffects::Effects

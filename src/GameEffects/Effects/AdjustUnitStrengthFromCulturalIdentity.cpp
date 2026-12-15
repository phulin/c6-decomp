#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a98f0
const char* AdjustUnitStrengthFromCulturalIdentity::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_FROM_CITY_CULTURAL_IDENTITY"; }

// Linux XP2 RVA 0x23a9900
void AdjustUnitStrengthFromCulturalIdentity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25968e0
AdjustUnitStrengthFromCulturalIdentity::AdjustUnitStrengthFromCulturalIdentity() = default;

// Linux XP2 RVA 0x23a9910
bool AdjustUnitStrengthFromCulturalIdentity::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_iMaxAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_iThresholdPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("ThresholdPercent", 100 * 256));
    m_iCalculatedAmount = 0;
    return true;
}

bool AdjustUnitStrengthFromCulturalIdentity::Adjust(const ModifierObjectReference& subject, bool removing) const {
    const auto* owner = m_Owner ? m_Owner->QueryInterface<IPlayerInterface>() : nullptr;
    auto* view = subject ? subject->QueryInterface<IProposedCombatInterface>() : nullptr;
    const auto* location = subject ? subject->QueryInterface<IPlotInterface>() : nullptr;
    if (!owner || !view || !location) return true;
    const auto* proposal = dynamic_cast<const GameEffects::Objects::ProposedCombat*>(view);
    const auto* objects = proposal ? proposal->Objects() : nullptr;
    const auto* native = location->GetPlot();
    const auto index = native ? native->plot.index : location->GetPlotIndex();
    int amount = 0;
    if (objects && index >= 0) {
        const auto& plot = objects->plots.plots.at(index);
        if (plot.GetOwner() != -1) {
            const auto* city = objects->FindCity(Simulation::TeleportOperations::GetOwningCity(plot));
            if (city) {
                const int percent = city->GetCulturalIdentity().GetAccumulatedIdentityPercent(int(owner->GetPlayerId())) >> 8;
                if (m_iThresholdPercent > 0) {
                    const auto capped = std::min(percent, m_iThresholdPercent);
                    amount = int(std::uint32_t(capped) * std::uint32_t(m_iMaxAmount)) / m_iThresholdPercent;
                    if (removing) amount = int(0u - std::uint32_t(amount));
                }
            }
        }
    }
    if (const auto* player = owner->GetPlayer())
        if (auto* combat = view->EditCombat()) combat->AdjustPlayerStrengthModifier(player->GetID(), amount);
    return true;
}

// Linux XP2 RVA 0x23a9a60
bool AdjustUnitStrengthFromCulturalIdentity::Apply(const ModifierObjectReference& subject, int) { return Adjust(subject, false); }

// Linux XP2 RVA 0x23a9b80
bool AdjustUnitStrengthFromCulturalIdentity::Remove(const ModifierObjectReference& subject, int) { return Adjust(subject, true); }

// XP2 pending 0x23a9ca0
void AdjustUnitStrengthFromCulturalIdentity::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23a9ca0: push   rbx
    0x23a9ca1: mov    rbx,rsi
    0x23a9ca4: mov    esi,DWORD PTR [rdi+0x40]
    0x23a9ca7: mov    rdi,rbx
    0x23a9caa: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23a9caf: mov    rdi,rbx
    0x23a9cb2: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23a9cb7: lea    rdx,[rip+0xaf1596]        # 2e9b254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b24>
    0x23a9cbe: mov    rdi,rbx
    0x23a9cc1: mov    esi,eax
    0x23a9cc3: pop    rbx
    0x23a9cc4: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    xp2::unimplemented(0x23a9ca0);
}

} // namespace GameEffects::Effects

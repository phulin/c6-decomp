#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Magnificences.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaMagnificences.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x2363940
bool GameEffects::Effects::DiplomacyAgendaMagnificences::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363780
bool DiplomacyAgendaMagnificences::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment;
    auto * const owner = GetOwner();
    int netLuxuryTrades = 0;
    bool hasAtLeastOneTrade = false;
    const auto & activeDeals = GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(owner->GetID());
    for (auto * const & activeDeal : activeDeals) {
        if (activeDeal->GetOtherPlayer(owner->GetID()) != object->GetID()) continue;
        for (const auto & dealItem : activeDeal->GetItems()) {
            if (dealItem->GetType() != static_cast<uint>(GameCore::Diplomacy::Deal::Item::Types::RESOURCES)) continue;
            GameCore::ResourceTypes resource = static_cast<GameCore::ResourceTypes>(
                static_cast<int>(dealItem->GetValueType()));
            if (!GameCore::Definition::Utility::IsResourceLuxury(resource)) continue;
            if (dealItem->GetFromPlayer() == owner->GetID()) {
                --netLuxuryTrades;
                continue;
            }
            ++netLuxuryTrades;
            hasAtLeastOneTrade = true;
        }
    }
    const int floor = int(0u - m_maxNetValue);
    diploAdjustment = std::max(floor, std::min(m_maxNetValue, netLuxuryTrades));
    diploAdjustment = hasAtLeastOneTrade ? diploAdjustment : floor;
    SetModifierValue(int(unsigned(diploAdjustment) * m_adjustPerResource));
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2363660
const char * DiplomacyAgendaMagnificences::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_MAGNIFICENCES"; }

// Linux XP2 RVA 0x2363670
void DiplomacyAgendaMagnificences::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2363680
const char * DiplomacyAgendaMagnificences::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const char * result = "LOC_DIPLO_MODIFIER_MAGNIFICENCES_NEGATIVE_TRADE";
    if (int(other) != -1) {
        result = GetCurrentValue(other) > 0
            ? "LOC_DIPLO_MODIFIER_MAGNIFICENCES_POSITIVE_TRADE"
            : "LOC_DIPLO_MODIFIER_MAGNIFICENCES_NEGATIVE_TRADE";
    }
    return result;
}

// Linux XP2 RVA 0x2363930
bool DiplomacyAgendaMagnificences::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23636b0
bool DiplomacyAgendaMagnificences::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_maxNetValue = args.GetNumericValue("MaxNetValue", 3).AsInt();
    m_adjustPerResource = args.GetNumericValue("AdjustPerResource", 3).AsInt();
    return true;
}

// Linux XP2 RVA 0x2363950
void DiplomacyAgendaMagnificences::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>> autoregDiplomacyAgendaMagnificences;
}

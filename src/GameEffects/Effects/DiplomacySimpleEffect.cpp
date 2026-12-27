#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/Functions.hpp"
#include "au/GameEffects/Effects/DiplomacySimpleEffect.cpp.h"

// Linux XP2 RVA 0x2368150
bool GameEffects::Effects::DiplomacySimpleEffect::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2367cd0
DiplomacySimpleEffect::DiplomacySimpleEffect()
    : m_HasMessage(false), m_MessageThrottleTurns(20), m_MessageThreshold(0), m_modifierHash(0),
      m_HasStatement(false), m_HiddenAgenda(false) {}

// Linux XP2 RVA 0x2433e90
// Linux XP2 RVA 0x2434220
DiplomacySimpleEffect::~DiplomacySimpleEffect() = default;

// Linux XP2 RVA 0x2367d70
const char * DiplomacySimpleEffect::GetTypeName() { return "EFFECT_DIPLOMACY_SIMPLE_EFFECT"; }

// Linux XP2 RVA 0x2367d80
void DiplomacySimpleEffect::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2368030
bool DiplomacySimpleEffect::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x2367d90
bool DiplomacySimpleEffect::DiplomacyBaseEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_DiplomacyKey = args.GetStringValue("DiplomacyKey", "").c_str();
    m_HasMessage = m_DiplomacyKey.GetLength() != 0;
    m_MessageThrottleTurns = args.GetNumericValue("MessageThrottle", 20).AsInt();
    m_MessageThreshold = args.GetNumericValue("MessageThreshold", 0).AsInt();
    m_modifierHash = GameCore::Utilities::MakeHash(parameters.Definition->GetId().c_str());
    m_StatementKey = args.GetStringValue("StatementKey", "").c_str();
    m_HasStatement = m_StatementKey.GetLength() != 0;
    m_HiddenAgenda = args.GetBooleanValue("HiddenAgenda", false);
    m_SimpleModifierDescription = args.GetStringValue("SimpleModifierDescription", "").c_str();
    DiplomacySimpleEffect_Initialize(parameters);
    return true;
}

const int DiplomacySimpleEffect::MESSAGE_SENT_TURN = GameCore::Utilities::MakeHash("MESSAGE_SENT_TURN");

// Linux XP2 RVA 0x2368060
bool DiplomacySimpleEffect::CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId) {
    const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const uint messageSentTurn = GetOwner()->GetDiplomacy().GetBlackboard().Get<uint>(
        modifierId, MESSAGE_SENT_TURN, static_cast<int>(otherPlayer));
    if (!GetOwner()->IsHuman() && GetOwner()->IsAlive() && GetOwner()->GetDiplomacy().HasMet(otherPlayer) &&
        (!messageSentTurn || currentTurn - static_cast<int>(messageSentTurn) > m_MessageThrottleTurns)) {
        if (GetCurrentValue(otherPlayer) > m_MessageThreshold && m_MessageThreshold >= 0) return true;
        if (GetCurrentValue(otherPlayer) < m_MessageThreshold && m_MessageThreshold <= 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x235f5c0
bool DiplomacySimpleEffect::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes other = object->GetID();
    uint currentTurn = static_cast<uint>(GameCore::Context::Globals::GetGame()->GetCurrentGameTurn());
    const int previous = GetCurrentValue(other);
    DiplomacyBaseEffect::Apply(object, modifierId);
    if (!CanSendStatement(other, modifierId) || GameCore::Context::Globals::IsUnserializing() ||
        GameCore::Context::Globals::IsGenerating() || (!m_HasStatement && !m_HasMessage)) return true;
    const int current = GetCurrentValue(other);
    if (current == previous) return true;
    if (current >= 0 && current > previous) {
        if (m_HasStatement)
            GetOwner()->EditDiplomacy().SendKudoTo(other, m_modifierHash, m_HiddenAgenda);
    } else if (current < 0 && current < previous) {
        if (m_HasStatement) {
            GetOwner()->EditDiplomacy().SendWarningTo(other, m_modifierHash, m_HiddenAgenda);
        } else if (m_HasMessage) {
            const uint warningHash = GameCore::Utilities::MakeHash(m_DiplomacyKey.c_str());
            if (GetOwner()->GetDiplomacy().HasFavorFor(warningHash))
                GameCore::Diplomacy::Manager::RequestSession(
                    GameCore::Diplomacy::Statement::Warning::Create(
                        static_cast<GameCore::Diplomacy::Statement::Types::Type>(warningHash),
                        GetOwner()->GetID(), object->GetID(), nullptr));
        }
    }
    GetOwner()->EditDiplomacy().EditBlackboard().Set<uint>(
        modifierId, MESSAGE_SENT_TURN, static_cast<int>(other), currentTurn);
    return true;
}

// Linux XP2 RVA 0x235fda0
bool DiplomacySimpleEffect::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacyBaseEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235f870
void DiplomacySimpleEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId,
    GameEffects::ModifierObjectReference subject) const {
    DiplomacyBaseEffect::PushTextArguments(str, modifierId, subject);
    str << m_DiplomacyKey.c_str();
    str.NameArgument(str.GetArgumentCount(), "messageKey");
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>> autoregDiplomacySimpleEffect;
}

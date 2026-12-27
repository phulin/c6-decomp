#include "FixedPointT.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/GrantSpy.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantSpy.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d170
const char * GrantSpy::GetTypeName() { return "EFFECT_GRANT_SPY"; }

// Linux XP2 RVA 0x236d180
void GrantSpy::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236d1b0
bool GrantSpy::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236d270
bool GrantSpy::Remove(GameEffects::PlayerReference object) {
    object->EditEspionage().ChangeSpyCapacity(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantSpy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>> autoregGrantSpy;
}

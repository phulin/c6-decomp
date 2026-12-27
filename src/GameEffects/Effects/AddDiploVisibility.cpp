#include "FixedPointT.inl"
#include "GameEffects/Effects/AddDiploVisibility.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddDiploVisibility.cpp.h"

// Linux XP2 RVA 0x2343d60
bool GameEffects::Effects::AddDiploVisibility::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343bc0
const char * AddDiploVisibility::GetTypeName() { return "EFFECT_ADD_DIPLO_VISIBILITY"; }

// Linux XP2 RVA 0x2343bd0
void AddDiploVisibility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343be0
bool AddDiploVisibility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eSource = static_cast<GameCore::DiplomaticVisibilitySources>(
        args.GetDefinitionIndex("Source", GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions(), UINT32_MAX));
    const auto name = args.GetStringValue("SourceType", "");
    m_eSourceType = GameCore::Definition::Utility::NameToDiplomaticSourceType(
        GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

// Linux XP2 RVA 0x2343d50
bool AddDiploVisibility::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddDiploVisibility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>> autoregAddDiploVisibility;
}

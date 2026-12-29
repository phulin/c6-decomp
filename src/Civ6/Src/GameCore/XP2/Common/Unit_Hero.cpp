#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace Serialization {

static const int CurrentVersion = 5;

// Linux XP2 RVA 0x2c1bb20
OStream& operator<<(OStream& stream, const GameCore::Unit::Hero& value) {
    stream << CurrentVersion;
    stream << value.m_eClass;
    stream << value.m_kOriginCityID;
    return stream;
}

// Linux XP2 RVA 0x2c1bb60
IStream& operator>>(IStream& stream, GameCore::Unit::Hero& value) {
    int version;
    stream >> version;
    stream >> value.m_eClass;
    int obsolete;
    if (version < 4) stream >> obsolete;
    if (version < 5) stream >> obsolete;
    if (version < 2) stream >> obsolete;
    if (version >= 3) stream >> value.m_kOriginCityID;
    return stream;
}

} // namespace Serialization

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c1bdc0
void Hero::DoEndTurn() {
    const Instance* unit = GetUnit();
    if (!unit) return;

    const int maximum = GameCore::Context::Globals::GetParameters()->LOYALTY_MAXIMUM();
    const auto& heroes = GameCore::Game::HeroesManager::Get();
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* player : players) {
        if (!player) continue;
        for (const auto& instance : player->GetCities().GetList()) {
            if (instance.GetCulturalIdentity().IsAlwaysFullyLoyal()) continue;
            if (instance.GetCulturalIdentity().GetLoyalty() >= GameCore::FixedPoint(maximum)) continue;

            const GameCore::FixedPoint change = heroes.CalculateLoyaltyChangePerTurn(instance, unit);
            if (change != GameCore::FixedPoint(0)) {
                GameCore::City::CManager::EditCity(instance.GetComponentID())
                    ->EditCulturalIdentity().ChangeLoyalty(change);

                Localization::String text = change > GameCore::FixedPoint(0)
                    ? Localization::Lookup("LOC_HEROES_LOYALTY_FLYOVER_POS")
                    : Localization::Lookup("LOC_HEROES_LOYALTY_FLYOVER");
                text << change.AsInt();
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6u, 0),
                    instance.GetComponentID(), instance.GetLocation(), text);
            }
        }
    }

    if (const auto* strength = unit->GetDynamicProperties().FindVariant(0xa5429035u)) {
        const int change = *strength;
        if (change) {
            auto* edited = GameCore::Unit::CManager::EditUnit(unit->GetComponentID());
            edited->EditCombatModifiers().ChangeCombatStrengthModifier(change);
            if (edited->GetRangedCombat() > 0)
                edited->EditCombatModifiers().ChangeRangedStrengthModifier(change);
        }
    }

    if (unit->GetDynamicProperties().GetVariant(0xe222b493u)) {
        const int maximumFortifyTurns = GameCore::Context::Globals::GetParameters()->FORTIFY_TURN_MAX();
        GameCore::Unit::CManager::EditUnit(unit->GetComponentID())->SetFortifyTurns(maximumFortifyTurns);
    }
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c1c120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Hero & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit {

void Hero::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

void Hero::Reset() {
    m_eClass = HeroClassTypes::NO_HERO_CLASS;
    m_kOriginCityID = Player::CityID();
}

void Hero::SetOriginCityID(const Player::CityID& kCityID) {
    if (kCityID.IsValid()) m_kOriginCityID = kCityID;
}

void Hero::Set(HeroClassTypes eHeroClass) {
    if (m_pUnit != nullptr) {
        m_eClass = eHeroClass;
        if (eHeroClass == HeroClassTypes::NO_HERO_CLASS) return;
        const int charges = Game::HeroesManager::GetHeroClassBaseCharges(eHeroClass);
        if (charges > 0) m_pUnit->SetActionCharges(charges);
    }
}

Hero::Hero() : m_pUnit(nullptr), m_eClass(HeroClassTypes::NO_HERO_CLASS) {
    Reset();
}

// Linux XP2 RVA 0x2c1bd10
GameCore::Definition::HeroClassReference Hero::GetClassDefinition() const {
    return GameCore::Definitions::GetHeroClassDefinitions().At(static_cast<uint32_t>(GetClass()));
}

// Linux XP2 RVA 0x2c1bd40
AutoVariableString Hero::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eClass: %i", m_eClass);
    return text;
}

} // namespace GameCore::Unit

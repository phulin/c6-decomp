#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Unit/Hero.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "au/GameCore/Unit/Hero.cpp.h"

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

} // namespace GameCore::Unit

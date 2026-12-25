#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "Data/TypedVariant.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x265af90
Player::CityID Hero::GetOriginCityID() const {
    return m_kOriginCityID;
}

// Linux XP2 RVA 0x2c1bc60
void Hero::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c1bc30
void Hero::Reset() {
    m_eClass = HeroClassTypes::NO_HERO_CLASS;
    m_kOriginCityID = Player::CityID();
}

// Linux XP2 RVA 0x265ae40
bool Hero::IsHero() const {
    return m_eClass != HeroClassTypes::NO_HERO_CLASS;
}

// Linux XP2 RVA 0x265b2c0
const Instance* Hero::GetUnit() const {
    return m_pUnit.get();
}

// Linux XP2 RVA 0x2c1bd90
void Hero::SetOriginCityID(const Player::CityID& kCityID) {
    if (kCityID.IsValid()) m_kOriginCityID = kCityID;
}

// Linux XP2 RVA 0x2c1bca0
void Hero::Set(HeroClassTypes eHeroClass) {
    if (m_pUnit != nullptr) {
        m_eClass = eHeroClass;
        if (eHeroClass == HeroClassTypes::NO_HERO_CLASS) return;
        const int charges = Game::HeroesManager::GetHeroClassBaseCharges(eHeroClass);
        if (charges > 0) m_pUnit->SetActionCharges(charges);
    }
}

// Linux XP2 RVA 0x2c1bd10
GameCore::Definition::HeroClassReference Hero::GetClassDefinition() const {
    return GameCore::Definitions::GetHeroClassDefinitions().At(static_cast<uint32_t>(GetClass()));
}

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

// Linux XP2 RVA 0x2c1bbe0
Hero::Hero() : m_pUnit(nullptr), m_eClass(HeroClassTypes::NO_HERO_CLASS) {
    Reset();
}

// Linux XP2 RVA 0x2c1bd40
AutoVariableString Hero::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eClass: %i", m_eClass);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c1c120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Hero & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

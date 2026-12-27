#include "GameCore/Unit/BarbarianTribeIndex.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Definition/Unit.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"

#include "GameCore/AI/BehaviorTree/BarbarianRecruiter.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b34d0
const BarbarianRecruiter::TagList& BarbarianRecruiter::GetNeededUnitTags() {
    return m_neededTags;
}

// Linux XP2 RVA 0x26b3460
BarbarianRecruiter::BarbarianRecruiter(
    int tribe, uint melee, uint ranged, uint siege, uint support,
    GameCore::Definition::BarbarianAttackForceReference def)
    : m_tribe(tribe),
      m_melee(melee),
      m_ranged(ranged),
      m_siege(siege),
      m_support(support),
      m_attackDef(def),
      m_neededTags() {}

// Linux XP2 RVA 0x26b2420
bool BarbarianRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>& availableUnits) {
    using UnitVector =
        ::Types::Vector<GameCore::Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>;
    using TagString =
        ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>;

    GameCore::BarbarianNameTypes tribe =
        GameCore::Barbarian::Manager::Get().GetTribeType(m_tribe);
    const auto& tribeDef = GameCore::Definitions::GetBarbarianTribeNameDefinitions()
                               .At(static_cast<uint>(tribe))
                               ->GetTribeTypeReference();
    const char* const& meleeType =
        m_attackDef ? m_attackDef->GetMeleeTag() : tribeDef->GetMeleeTag();
    const char* const& rangedType =
        m_attackDef ? m_attackDef->GetRangeTag() : tribeDef->GetRangedTag();
    const char* const& siegeType =
        m_attackDef ? m_attackDef->GetSiegeTag() : tribeDef->GetSiegeTag();
    const char* const& supportType =
        m_attackDef ? m_attackDef->GetSupportTag() : tribeDef->GetSupportTag();

    UnitVector meleeUnits;
    meleeUnits.reserve(m_melee);
    UnitVector rangedUnits;
    rangedUnits.reserve(m_ranged);
    UnitVector siegeUnits;
    siegeUnits.reserve(m_siege);
    UnitVector supportUnits;
    supportUnits.reserve(m_support);

    const auto& tagManager = GameCore::Context::Globals::GetTags();
    for (GameCore::Unit::Instance*& unit : availableUnits) {
        if (unit->GetBarbarianTribeIndex() != m_tribe) continue;

        const auto& typeHash = unit->GetDefinition()->GetTypeHash();
        if (meleeType && tagManager->HasTag(typeHash, meleeType)) {
            if (!tagManager->HasTag(typeHash, "CLASS_ZOMBIE")) {
                if (meleeUnits.size() < m_melee) {
                    meleeUnits.push_back(unit);
                } else {
                    for (GameCore::Unit::Instance*& meleeUnit : meleeUnits) {
                        if (unit->GetDamage() < meleeUnit->GetDamage()) {
                            meleeUnit = unit;
                            break;
                        }
                    }
                }
                continue;
            }
        }
        if (rangedType && tagManager->HasTag(typeHash, rangedType)) {
            if (rangedUnits.size() < m_ranged) {
                rangedUnits.push_back(unit);
            } else {
                for (GameCore::Unit::Instance*& rangedUnit : rangedUnits) {
                    if (unit->GetDamage() < rangedUnit->GetDamage()) {
                        rangedUnit = unit;
                        break;
                    }
                }
            }
            continue;
        }
        if (supportType && tagManager->HasTag(typeHash, supportType)) {
            if (supportUnits.size() < m_support) {
                supportUnits.push_back(unit);
            } else {
                for (GameCore::Unit::Instance*& supportUnit : supportUnits) {
                    if (unit->GetDamage() < supportUnit->GetDamage()) {
                        supportUnit = unit;
                        break;
                    }
                }
            }
            continue;
        }
        if (siegeType && tagManager->HasTag(typeHash, siegeType)) {
            if (siegeUnits.size() < m_siege) {
                siegeUnits.push_back(unit);
            } else {
                for (GameCore::Unit::Instance*& siegeUnit : siegeUnits) {
                    if (unit->GetDamage() < siegeUnit->GetDamage()) {
                        siegeUnit = unit;
                        break;
                    }
                }
            }
        }
    }

    if (meleeUnits.size() < m_melee || rangedUnits.size() < m_ranged ||
        supportUnits.size() < m_support || siegeUnits.size() < m_siege) {
        if (m_neededTags.size() == 0) {
            m_neededTags.reserve(m_melee + m_ranged + m_siege + m_support);

            {
                TagString tag(meleeType);
                m_neededTags.push_back_copy(tag, m_melee - meleeUnits.size());
            }
            {
                TagString tag(rangedType);
                m_neededTags.push_back_copy(tag, m_ranged - rangedUnits.size());
            }
            {
                TagString tag(siegeType);
                m_neededTags.push_back_copy(tag, m_siege - siegeUnits.size());
            }
            {
                TagString tag(supportType);
                m_neededTags.push_back_copy(tag, m_support - supportUnits.size());
            }
        }
        return false;
    }

    availableUnits = meleeUnits;
    availableUnits.push_back(rangedUnits.data(), rangedUnits.size());
    availableUnits.push_back(siegeUnits.data(), siegeUnits.size());
    availableUnits.push_back(supportUnits.data(), supportUnits.size());
    return true;
}

} // namespace GameCore::AI::BehaviorTree

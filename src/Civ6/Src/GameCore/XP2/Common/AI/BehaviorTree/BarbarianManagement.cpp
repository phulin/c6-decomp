#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::BehaviorTree {

class BarbarianRecruiter : public GameCore::AI::Control::UnitEvaluator {
    using TagList = ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> >;
    int m_tribe;
    uint m_melee;
    uint m_ranged;
    uint m_siege;
    uint m_support;
    GameCore::Definition::BarbarianAttackForceReference m_attackDef;
    GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList m_neededTags;
public:
    // XP2 declaration 0x26b3460
    BarbarianRecruiter(int tribe, uint melee, uint ranged, uint siege, uint support, GameCore::Definition::BarbarianAttackForceReference def);
    // XP2 declaration 0x26b2420
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
    int Melee() const;
    int Ranged() const;
    int Siege() const;
    int Support() const;
    // XP2 declaration 0x26b34d0
    const GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList & GetNeededUnitTags();
};

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::AI::BehaviorTree {
inline const BarbarianRecruiter::TagList& BarbarianRecruiter::GetNeededUnitTags() {
    return m_neededTags;
}
}
namespace GameCore::AI::BehaviorTree {
inline BarbarianRecruiter::BarbarianRecruiter(
    int tribe, uint melee, uint ranged, uint siege, uint support,
    GameCore::Definition::BarbarianAttackForceReference def)
    : m_tribe(tribe),
      m_melee(melee),
      m_ranged(ranged),
      m_siege(siege),
      m_support(support),
      m_attackDef(def),
      m_neededTags() {}
}

#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

namespace GameCore::AI::BehaviorTree {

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

// Linux XP2 RVA 0x26b2ac0
ACTION_STATE BarbarianRecruitNode::Update(
    NodeData & data, ACTION_STATE, bool,
    const Player::Instance & owner, BehaviorTree & currentTree) {
    BarbarianRecruitData & myData = data.BarbarianRecruit;
    if (!myData.TribeNumber.Get()) return ACTION_STATE::BT_ERROR;

    uint numMeleeNeeded = 0;
    if (myData.NumMelee.Get()) numMeleeNeeded = *myData.NumMelee.Get();
    uint numRangedNeeded = myData.NumRanged.Get() ? *myData.NumRanged.Get() : 0;
    uint numSiegeNeeded = myData.NumSiege.Get() ? *myData.NumSiege.Get() : 0;
    uint numSupportNeeded = myData.NumSupport.Get() ? *myData.NumSupport.Get() : 0;

    Barbarian::Manager & barbarians = Barbarian::Manager::Edit();
    barbarians.AdjustForceNeeded(
        *myData.TribeNumber.Get(), numMeleeNeeded, numRangedNeeded, numSiegeNeeded, numSupportNeeded,
        currentTree.GetTrigger().Handicap,
        myData.RaidingParty.Get() != nullptr && *myData.RaidingParty.Get());

    const Definition::BarbarianAttackForce * const & attackForceDef =
        barbarians.GetAttackForceForTribe(
            *myData.TribeNumber.Get(), currentTree.GetTrigger().Handicap,
            myData.RaidingParty.Get() != nullptr && *myData.RaidingParty.Get());
    BarbarianRecruiter recruiter(
        *myData.TribeNumber.Get(), numMeleeNeeded, numRangedNeeded, numSiegeNeeded,
        numSupportNeeded, attackForceDef);

    owner.GetAiControlManager().RecruitUnits(
        currentTree.GetRecruitPriority(), currentTree.GetControlId(), &recruiter, 0, false);

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() > 0) {
        Operation::Operation * op = currentTree.EditOperation();
        if (op) {
            for (uint & unitId : myUnits) {
                op->AssignToTeam(owner.GetUnits().Find(unitId), 0);
            }
        }
        return ACTION_STATE::BT_SUCCESS;
    } else {
        barbarians.SetNeededSpawns(*myData.TribeNumber.Get(), recruiter.GetNeededUnitTags());
        return ACTION_STATE::BT_RUNNING;
    }
}

// Linux XP2 RVA 0x26b2e20
ACTION_STATE BarbarianRaidingScoreNode::Update(NodeData & data, ACTION_STATE, bool, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.BarbarianRaiding;
    if (myData.TribeNumber.Get() && myData.NeededScore.Get()) {
        const bool * signal = myData.SignalAtStart.Get();
        if (signal && *myData.SignalAtStart.Get() && !myData.HasSignaled && currentTree.GetTrigger().City) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnBarbarianAttackAtCity.Dispatch(
                static_cast<GameCore::BarbarianNameTypes>(*myData.TribeNumber.Get()),
                currentTree.GetTrigger().City);

            const uint tribeNumber = static_cast<uint>(*myData.TribeNumber.Get());
            GameCore::Player::UnitID dummyUnitId(owner.GetID(), tribeNumber);
            const auto cityId = currentTree.GetTrigger().City->GetComponentID();
            GameCore::Reporting::Event::Send(0xad786513u, cityId, dummyUnitId);
        }

        const auto & barbarians = GameCore::Barbarian::Manager::Get();
        if (barbarians.GetRaidScoreForTribe(*myData.TribeNumber.Get()) >= *myData.NeededScore.Get()) return ACTION_STATE::BT_SUCCESS;
        return ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26b3020
ACTION_STATE BarbarianSpawnRateNode::Update(NodeData& data, const Player::Instance&, BehaviorTree&) {
    if (data.BarbarianSpawn.TribeNumber.Get()) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26b30c0
void BarbarianSpawnRateNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance&) {
    const auto& myData = data.BarbarianSpawn;
    int rate = myData.NewRate.Get() ? *myData.NewRate.Get() : -1;
    auto& barbarians = GameCore::Barbarian::Manager::Edit();
    if (rate >= 0) {
        if (const auto* attackForceDef = barbarians.GetAttackForceForTribe(
                *myData.TribeNumber.Get(), tree.GetTrigger().Handicap, (myData.RaidingForce.Get() && *myData.RaidingForce.Get())))
            rate = attackForceDef->GetSpawnRate();
    }
    barbarians.ChangeSpawnRate(*myData.TribeNumber.Get(), rate);
}

// Linux XP2 RVA 0x26b23d0
void NotifyOwnerNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    const NotifyOwnerData & myData = data.NotifyOwner;
    int extraData = 0;
    if (myData.ExtraData.Get() != nullptr) {
        extraData = *myData.ExtraData.Get();
    }
    player.GetSignals().BehaviorTreeNotification.Dispatch(currentTree.GetTreeId(), extraData);
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b23c0
const char* NotifyOwnerNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26b2dc0
const char* BarbarianRecruitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BarbarianRecruit;
    output.Format("Tribe %d: %s", myData.TribeNumber.Get() ? *myData.TribeNumber.Get() : -1,
                  result == ACTION_STATE::BT_SUCCESS ? "Complete" : "Ongoing");
    return output.c_str();
}

// Linux XP2 RVA 0x26b2f70
const char* BarbarianRaidingScoreNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BarbarianRaiding;
    const auto& barbarians = Barbarian::Manager::Get();
    const int score = myData.TribeNumber.Get() ? barbarians.GetRaidScoreForTribe(*myData.TribeNumber.Get()) : -1;
    output.Format("Tribe %d Score: %d of %d", myData.TribeNumber.Get() ? *myData.TribeNumber.Get() : -1, score,
                  myData.NeededScore.Get() ? *myData.NeededScore.Get() : -1);
    return output.c_str();
}

// Linux XP2 RVA 0x26b3040
const char* BarbarianSpawnRateNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BarbarianSpawn;
    const int rate = myData.NewRate.Get() ? *myData.NewRate.Get() : -1;
    const int tribe = myData.TribeNumber.Get() ? *myData.TribeNumber.Get() : -1;
    output.Format("Tribe %d spawn rate %d", tribe, rate);
    return output.c_str();
}

// Linux XP2 RVA 0x26b23b0
ACTION_STATE NotifyOwnerNode::Update(NodeData &, const GameCore::Player::Instance &, BehaviorTree &) {
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

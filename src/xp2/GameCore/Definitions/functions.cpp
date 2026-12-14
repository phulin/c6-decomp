#include "xp2/GameCore/Definitions/functions.hpp"

namespace xp2::GameCore::Definitions {

// XP2 pending 0x21f17e0
const GameCore::Definition::ResourceCollection & GetResourceDefinitions() {
    /* XP2 assembly
    0x21f17e0: push   rax
    0x21f17e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x21f17e6: mov    rdi,rax
    0x21f17e9: call   1ee1420 <GameCore::Definition::Repository::GetResourceDefinitions() const@plt>
    0x21f17ee: pop    rcx
    0x21f17ef: ret
    */
    xp2::unimplemented(0x21f17e0);
}

// XP2 pending 0x2213550
const GameCore::Definition::Adjacency_YieldChangeCollection & GetAdjacency_YieldChangeDefinitions() {
    /* XP2 assembly
    0x2213550: push   rax
    0x2213551: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213556: mov    rdi,rax
    0x2213559: call   1e49e10 <GameCore::Definition::Repository::GetAdjacency_YieldChangeDefinitions() const@plt>
    0x221355e: pop    rcx
    0x221355f: ret
    */
    xp2::unimplemented(0x2213550);
}

// XP2 pending 0x2213560
const GameCore::Definition::Adjacent_AppealYieldChangeCollection & GetAdjacent_AppealYieldChangeDefinitions() {
    /* XP2 assembly
    0x2213560: push   rax
    0x2213561: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213566: mov    rdi,rax
    0x2213569: call   1f1a740 <GameCore::Definition::Repository::GetAdjacent_AppealYieldChangeDefinitions() const@plt>
    0x221356e: pop    rcx
    0x221356f: ret
    */
    xp2::unimplemented(0x2213560);
}

// XP2 pending 0x2213570
const GameCore::Definition::AgendaCollection & GetAgendaDefinitions() {
    /* XP2 assembly
    0x2213570: push   rax
    0x2213571: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213576: mov    rdi,rax
    0x2213579: call   1eb1220 <GameCore::Definition::Repository::GetAgendaDefinitions() const@plt>
    0x221357e: pop    rcx
    0x221357f: ret
    */
    xp2::unimplemented(0x2213570);
}

// XP2 pending 0x2213580
const GameCore::Definition::AgendaPreferredLeaderCollection & GetAgendaPreferredLeaderDefinitions() {
    /* XP2 assembly
    0x2213580: push   rax
    0x2213581: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213586: mov    rdi,rax
    0x2213589: call   1f6d030 <GameCore::Definition::Repository::GetAgendaPreferredLeaderDefinitions() const@plt>
    0x221358e: pop    rcx
    0x221358f: ret
    */
    xp2::unimplemented(0x2213580);
}

// XP2 pending 0x2213590
const GameCore::Definition::AgendaTagCollection & GetAgendaTagDefinitions() {
    /* XP2 assembly
    0x2213590: push   rax
    0x2213591: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213596: mov    rdi,rax
    0x2213599: call   1eacb80 <GameCore::Definition::Repository::GetAgendaTagDefinitions() const@plt>
    0x221359e: pop    rcx
    0x221359f: ret
    */
    xp2::unimplemented(0x2213590);
}

// XP2 pending 0x22135a0
const GameCore::Definition::AgendaTraitCollection & GetAgendaTraitDefinitions() {
    /* XP2 assembly
    0x22135a0: push   rax
    0x22135a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22135a6: mov    rdi,rax
    0x22135a9: call   1e923e0 <GameCore::Definition::Repository::GetAgendaTraitDefinitions() const@plt>
    0x22135ae: pop    rcx
    0x22135af: ret
    */
    xp2::unimplemented(0x22135a0);
}

// XP2 pending 0x22135b0
const GameCore::Definition::AiBuildSpecializationCollection & GetAiBuildSpecializationDefinitions() {
    /* XP2 assembly
    0x22135b0: push   rax
    0x22135b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22135b6: mov    rdi,rax
    0x22135b9: call   1efd4e0 <GameCore::Definition::Repository::GetAiBuildSpecializationDefinitions() const@plt>
    0x22135be: pop    rcx
    0x22135bf: ret
    */
    xp2::unimplemented(0x22135b0);
}

// XP2 pending 0x22135c0
const GameCore::Definition::AiEventCollection & GetAiEventDefinitions() {
    /* XP2 assembly
    0x22135c0: push   rax
    0x22135c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22135c6: mov    rdi,rax
    0x22135c9: call   1fb59a0 <GameCore::Definition::Repository::GetAiEventDefinitions() const@plt>
    0x22135ce: pop    rcx
    0x22135cf: ret
    */
    xp2::unimplemented(0x22135c0);
}

// XP2 pending 0x22135d0
const GameCore::Definition::AiListCollection & GetAiListDefinitions() {
    /* XP2 assembly
    0x22135d0: push   rax
    0x22135d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22135d6: mov    rdi,rax
    0x22135d9: call   1eb7a70 <GameCore::Definition::Repository::GetAiListDefinitions() const@plt>
    0x22135de: pop    rcx
    0x22135df: ret
    */
    xp2::unimplemented(0x22135d0);
}

// XP2 pending 0x22135e0
const GameCore::Definition::AiOperationTypeCollection & GetAiOperationTypeDefinitions() {
    /* XP2 assembly
    0x22135e0: push   rax
    0x22135e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22135e6: mov    rdi,rax
    0x22135e9: call   1e20ef0 <GameCore::Definition::Repository::GetAiOperationTypeDefinitions() const@plt>
    0x22135ee: pop    rcx
    0x22135ef: ret
    */
    xp2::unimplemented(0x22135e0);
}

// XP2 pending 0x22135f0
const GameCore::Definition::AiScoutUseCollection & GetAiScoutUseDefinitions() {
    /* XP2 assembly
    0x22135f0: push   rax
    0x22135f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22135f6: mov    rdi,rax
    0x22135f9: call   1f2f090 <GameCore::Definition::Repository::GetAiScoutUseDefinitions() const@plt>
    0x22135fe: pop    rcx
    0x22135ff: ret
    */
    xp2::unimplemented(0x22135f0);
}

// XP2 pending 0x2213600
const GameCore::Definition::AllianceCollection & GetAllianceDefinitions() {
    /* XP2 assembly
    0x2213600: push   rax
    0x2213601: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213606: mov    rdi,rax
    0x2213609: call   1e704a0 <GameCore::Definition::Repository::GetAllianceDefinitions() const@plt>
    0x221360e: pop    rcx
    0x221360f: ret
    */
    xp2::unimplemented(0x2213600);
}

// XP2 pending 0x2213610
const GameCore::Definition::AllianceEffectCollection & GetAllianceEffectDefinitions() {
    /* XP2 assembly
    0x2213610: push   rax
    0x2213611: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213616: mov    rdi,rax
    0x2213619: call   1e845c0 <GameCore::Definition::Repository::GetAllianceEffectDefinitions() const@plt>
    0x221361e: pop    rcx
    0x221361f: ret
    */
    xp2::unimplemented(0x2213610);
}

// XP2 pending 0x2213620
const GameCore::Definition::AllowedMoveCollection & GetAllowedMoveDefinitions() {
    /* XP2 assembly
    0x2213620: push   rax
    0x2213621: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213626: mov    rdi,rax
    0x2213629: call   1e45870 <GameCore::Definition::Repository::GetAllowedMoveDefinitions() const@plt>
    0x221362e: pop    rcx
    0x221362f: ret
    */
    xp2::unimplemented(0x2213620);
}

// XP2 pending 0x2213630
const GameCore::Definition::AppealHousingChangeCollection & GetAppealHousingChangeDefinitions() {
    /* XP2 assembly
    0x2213630: push   rax
    0x2213631: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213636: mov    rdi,rax
    0x2213639: call   1ee1990 <GameCore::Definition::Repository::GetAppealHousingChangeDefinitions() const@plt>
    0x221363e: pop    rcx
    0x221363f: ret
    */
    xp2::unimplemented(0x2213630);
}

// XP2 pending 0x2213640
const GameCore::Definition::BarbarianAttackForceCollection & GetBarbarianAttackForceDefinitions() {
    /* XP2 assembly
    0x2213640: push   rax
    0x2213641: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213646: mov    rdi,rax
    0x2213649: call   1e938e0 <GameCore::Definition::Repository::GetBarbarianAttackForceDefinitions() const@plt>
    0x221364e: pop    rcx
    0x221364f: ret
    */
    xp2::unimplemented(0x2213640);
}

// XP2 pending 0x2213650
const GameCore::Definition::BarbarianTribeCollection & GetBarbarianTribeDefinitions() {
    /* XP2 assembly
    0x2213650: push   rax
    0x2213651: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213656: mov    rdi,rax
    0x2213659: call   1f872e0 <GameCore::Definition::Repository::GetBarbarianTribeDefinitions() const@plt>
    0x221365e: pop    rcx
    0x221365f: ret
    */
    xp2::unimplemented(0x2213650);
}

// XP2 pending 0x2213660
const GameCore::Definition::BarbarianTribe_ExtraUnitCollection & GetBarbarianTribe_ExtraUnitDefinitions() {
    /* XP2 assembly
    0x2213660: push   rax
    0x2213661: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213666: mov    rdi,rax
    0x2213669: call   1fa29e0 <GameCore::Definition::Repository::GetBarbarianTribe_ExtraUnitDefinitions() const@plt>
    0x221366e: pop    rcx
    0x221366f: ret
    */
    xp2::unimplemented(0x2213660);
}

// XP2 pending 0x2213670
const GameCore::Definition::BarbarianTribe_MapConditionCollection & GetBarbarianTribe_MapConditionDefinitions() {
    /* XP2 assembly
    0x2213670: push   rax
    0x2213671: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213676: mov    rdi,rax
    0x2213679: call   1e66c90 <GameCore::Definition::Repository::GetBarbarianTribe_MapConditionDefinitions() const@plt>
    0x221367e: pop    rcx
    0x221367f: ret
    */
    xp2::unimplemented(0x2213670);
}

// XP2 pending 0x2213680
const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & GetBarbarianTribe_MapConditionSetDefinitions() {
    /* XP2 assembly
    0x2213680: push   rax
    0x2213681: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213686: mov    rdi,rax
    0x2213689: call   1e944a0 <GameCore::Definition::Repository::GetBarbarianTribe_MapConditionSetDefinitions() const@plt>
    0x221368e: pop    rcx
    0x221368f: ret
    */
    xp2::unimplemented(0x2213680);
}

// XP2 pending 0x2213690
const GameCore::Definition::BarbarianTribe_UnitConditionCollection & GetBarbarianTribe_UnitConditionDefinitions() {
    /* XP2 assembly
    0x2213690: push   rax
    0x2213691: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213696: mov    rdi,rax
    0x2213699: call   1f841b0 <GameCore::Definition::Repository::GetBarbarianTribe_UnitConditionDefinitions() const@plt>
    0x221369e: pop    rcx
    0x221369f: ret
    */
    xp2::unimplemented(0x2213690);
}

// XP2 pending 0x22136a0
const GameCore::Definition::BarbarianTribeForceCollection & GetBarbarianTribeForceDefinitions() {
    /* XP2 assembly
    0x22136a0: push   rax
    0x22136a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22136a6: mov    rdi,rax
    0x22136a9: call   1f957d0 <GameCore::Definition::Repository::GetBarbarianTribeForceDefinitions() const@plt>
    0x22136ae: pop    rcx
    0x22136af: ret
    */
    xp2::unimplemented(0x22136a0);
}

// XP2 pending 0x22136b0
const GameCore::Definition::BarbarianTribeNameCollection & GetBarbarianTribeNameDefinitions() {
    /* XP2 assembly
    0x22136b0: push   rax
    0x22136b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22136b6: mov    rdi,rax
    0x22136b9: call   1e93e70 <GameCore::Definition::Repository::GetBarbarianTribeNameDefinitions() const@plt>
    0x22136be: pop    rcx
    0x22136bf: ret
    */
    xp2::unimplemented(0x22136b0);
}

// XP2 pending 0x22136c0
const GameCore::Definition::BehaviorTreeCollection & GetBehaviorTreeDefinitions() {
    /* XP2 assembly
    0x22136c0: push   rax
    0x22136c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22136c6: mov    rdi,rax
    0x22136c9: call   1e01e80 <GameCore::Definition::Repository::GetBehaviorTreeDefinitions() const@plt>
    0x22136ce: pop    rcx
    0x22136cf: ret
    */
    xp2::unimplemented(0x22136c0);
}

// XP2 pending 0x22136d0
const GameCore::Definition::BeliefCollection & GetBeliefDefinitions() {
    /* XP2 assembly
    0x22136d0: push   rax
    0x22136d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22136d6: mov    rdi,rax
    0x22136d9: call   1f0c8d0 <GameCore::Definition::Repository::GetBeliefDefinitions() const@plt>
    0x22136de: pop    rcx
    0x22136df: ret
    */
    xp2::unimplemented(0x22136d0);
}

// XP2 pending 0x22136e0
const GameCore::Definition::BeliefClassCollection & GetBeliefClassDefinitions() {
    /* XP2 assembly
    0x22136e0: push   rax
    0x22136e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22136e6: mov    rdi,rax
    0x22136e9: call   1e86c80 <GameCore::Definition::Repository::GetBeliefClassDefinitions() const@plt>
    0x22136ee: pop    rcx
    0x22136ef: ret
    */
    xp2::unimplemented(0x22136e0);
}

// XP2 pending 0x22136f0
const GameCore::Definition::BonusMinorStartingUnitCollection & GetBonusMinorStartingUnitDefinitions() {
    /* XP2 assembly
    0x22136f0: push   rax
    0x22136f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22136f6: mov    rdi,rax
    0x22136f9: call   1e8d350 <GameCore::Definition::Repository::GetBonusMinorStartingUnitDefinitions() const@plt>
    0x22136fe: pop    rcx
    0x22136ff: ret
    */
    xp2::unimplemented(0x22136f0);
}

// XP2 pending 0x2213700
const GameCore::Definition::BoostCollection & GetBoostDefinitions() {
    /* XP2 assembly
    0x2213700: push   rax
    0x2213701: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213706: mov    rdi,rax
    0x2213709: call   1e39270 <GameCore::Definition::Repository::GetBoostDefinitions() const@plt>
    0x221370e: pop    rcx
    0x221370f: ret
    */
    xp2::unimplemented(0x2213700);
}

// XP2 pending 0x2213710
const GameCore::Definition::BoostHandlerCollection & GetBoostHandlerDefinitions() {
    /* XP2 assembly
    0x2213710: push   rax
    0x2213711: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213716: mov    rdi,rax
    0x2213719: call   1e58da0 <GameCore::Definition::Repository::GetBoostHandlerDefinitions() const@plt>
    0x221371e: pop    rcx
    0x221371f: ret
    */
    xp2::unimplemented(0x2213710);
}

// XP2 pending 0x2213720
const GameCore::Definition::BoostNameCollection & GetBoostNameDefinitions() {
    /* XP2 assembly
    0x2213720: push   rax
    0x2213721: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213726: mov    rdi,rax
    0x2213729: call   1fa1f90 <GameCore::Definition::Repository::GetBoostNameDefinitions() const@plt>
    0x221372e: pop    rcx
    0x221372f: ret
    */
    xp2::unimplemented(0x2213720);
}

// XP2 pending 0x2213730
const GameCore::Definition::BuildingCollection & GetBuildingDefinitions() {
    /* XP2 assembly
    0x2213730: push   rax
    0x2213731: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213736: mov    rdi,rax
    0x2213739: call   1e81dc0 <GameCore::Definition::Repository::GetBuildingDefinitions() const@plt>
    0x221373e: pop    rcx
    0x221373f: ret
    */
    xp2::unimplemented(0x2213730);
}

// XP2 pending 0x2213740
const GameCore::Definition::Building_BuildChargeProductionCollection & GetBuilding_BuildChargeProductionDefinitions() {
    /* XP2 assembly
    0x2213740: push   rax
    0x2213741: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213746: mov    rdi,rax
    0x2213749: call   1f6bdc0 <GameCore::Definition::Repository::GetBuilding_BuildChargeProductionDefinitions() const@plt>
    0x221374e: pop    rcx
    0x221374f: ret
    */
    xp2::unimplemented(0x2213740);
}

// XP2 pending 0x2213750
const GameCore::Definition::Building_CitizenYieldChangeCollection & GetBuilding_CitizenYieldChangeDefinitions() {
    /* XP2 assembly
    0x2213750: push   rax
    0x2213751: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213756: mov    rdi,rax
    0x2213759: call   1f7de20 <GameCore::Definition::Repository::GetBuilding_CitizenYieldChangeDefinitions() const@plt>
    0x221375e: pop    rcx
    0x221375f: ret
    */
    xp2::unimplemented(0x2213750);
}

// XP2 pending 0x2213760
const GameCore::Definition::Building_GreatPersonPointCollection & GetBuilding_GreatPersonPointDefinitions() {
    /* XP2 assembly
    0x2213760: push   rax
    0x2213761: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213766: mov    rdi,rax
    0x2213769: call   1e9eaa0 <GameCore::Definition::Repository::GetBuilding_GreatPersonPointDefinitions() const@plt>
    0x221376e: pop    rcx
    0x221376f: ret
    */
    xp2::unimplemented(0x2213760);
}

// XP2 pending 0x2213770
const GameCore::Definition::Building_GreatWorkCollection & GetBuilding_GreatWorkDefinitions() {
    /* XP2 assembly
    0x2213770: push   rax
    0x2213771: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213776: mov    rdi,rax
    0x2213779: call   1e98530 <GameCore::Definition::Repository::GetBuilding_GreatWorkDefinitions() const@plt>
    0x221377e: pop    rcx
    0x221377f: ret
    */
    xp2::unimplemented(0x2213770);
}

// XP2 pending 0x2213780
const GameCore::Definition::Building_ResourceCostCollection & GetBuilding_ResourceCostDefinitions() {
    /* XP2 assembly
    0x2213780: push   rax
    0x2213781: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213786: mov    rdi,rax
    0x2213789: call   1f39fb0 <GameCore::Definition::Repository::GetBuilding_ResourceCostDefinitions() const@plt>
    0x221378e: pop    rcx
    0x221378f: ret
    */
    xp2::unimplemented(0x2213780);
}

// XP2 pending 0x2213790
const GameCore::Definition::Building_TourismBomb_XP2Collection & GetBuilding_TourismBomb_XP2Definitions() {
    /* XP2 assembly
    0x2213790: push   rax
    0x2213791: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213796: mov    rdi,rax
    0x2213799: call   1f34e00 <GameCore::Definition::Repository::GetBuilding_TourismBomb_XP2Definitions() const@plt>
    0x221379e: pop    rcx
    0x221379f: ret
    */
    xp2::unimplemented(0x2213790);
}

// XP2 pending 0x22137a0
const GameCore::Definition::Building_XP2Collection & GetBuilding_XP2Definitions() {
    /* XP2 assembly
    0x22137a0: push   rax
    0x22137a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22137a6: mov    rdi,rax
    0x22137a9: call   1e47d70 <GameCore::Definition::Repository::GetBuilding_XP2Definitions() const@plt>
    0x22137ae: pop    rcx
    0x22137af: ret
    */
    xp2::unimplemented(0x22137a0);
}

// XP2 pending 0x22137b0
const GameCore::Definition::Building_YieldChangeCollection & GetBuilding_YieldChangeDefinitions() {
    /* XP2 assembly
    0x22137b0: push   rax
    0x22137b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22137b6: mov    rdi,rax
    0x22137b9: call   1f71c40 <GameCore::Definition::Repository::GetBuilding_YieldChangeDefinitions() const@plt>
    0x22137be: pop    rcx
    0x22137bf: ret
    */
    xp2::unimplemented(0x22137b0);
}

// XP2 pending 0x22137c0
const GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & GetBuilding_YieldChangeBonusWithPowerDefinitions() {
    /* XP2 assembly
    0x22137c0: push   rax
    0x22137c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22137c6: mov    rdi,rax
    0x22137c9: call   1fb2fd0 <GameCore::Definition::Repository::GetBuilding_YieldChangeBonusWithPowerDefinitions() const@plt>
    0x22137ce: pop    rcx
    0x22137cf: ret
    */
    xp2::unimplemented(0x22137c0);
}

// XP2 pending 0x22137d0
const GameCore::Definition::Building_YieldDistrictCopyCollection & GetBuilding_YieldDistrictCopyDefinitions() {
    /* XP2 assembly
    0x22137d0: push   rax
    0x22137d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22137d6: mov    rdi,rax
    0x22137d9: call   1f0c4c0 <GameCore::Definition::Repository::GetBuilding_YieldDistrictCopyDefinitions() const@plt>
    0x22137de: pop    rcx
    0x22137df: ret
    */
    xp2::unimplemented(0x22137d0);
}

// XP2 pending 0x22137e0
const GameCore::Definition::Building_YieldPerEraCollection & GetBuilding_YieldPerEraDefinitions() {
    /* XP2 assembly
    0x22137e0: push   rax
    0x22137e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22137e6: mov    rdi,rax
    0x22137e9: call   1e129e0 <GameCore::Definition::Repository::GetBuilding_YieldPerEraDefinitions() const@plt>
    0x22137ee: pop    rcx
    0x22137ef: ret
    */
    xp2::unimplemented(0x22137e0);
}

// XP2 pending 0x22137f0
const GameCore::Definition::BuildingConditionCollection & GetBuildingConditionDefinitions() {
    /* XP2 assembly
    0x22137f0: push   rax
    0x22137f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22137f6: mov    rdi,rax
    0x22137f9: call   1f2b3c0 <GameCore::Definition::Repository::GetBuildingConditionDefinitions() const@plt>
    0x22137fe: pop    rcx
    0x22137ff: ret
    */
    xp2::unimplemented(0x22137f0);
}

// XP2 pending 0x2213800
const GameCore::Definition::BuildingPrereqCollection & GetBuildingPrereqDefinitions() {
    /* XP2 assembly
    0x2213800: push   rax
    0x2213801: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213806: mov    rdi,rax
    0x2213809: call   1f921f0 <GameCore::Definition::Repository::GetBuildingPrereqDefinitions() const@plt>
    0x221380e: pop    rcx
    0x221380f: ret
    */
    xp2::unimplemented(0x2213800);
}

// XP2 pending 0x2213810
const GameCore::Definition::BuildingReplaceCollection & GetBuildingReplaceDefinitions() {
    /* XP2 assembly
    0x2213810: push   rax
    0x2213811: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213816: mov    rdi,rax
    0x2213819: call   1e76850 <GameCore::Definition::Repository::GetBuildingReplaceDefinitions() const@plt>
    0x221381e: pop    rcx
    0x221381f: ret
    */
    xp2::unimplemented(0x2213810);
}

// XP2 pending 0x2213820
const GameCore::Definition::CalendarCollection & GetCalendarDefinitions() {
    /* XP2 assembly
    0x2213820: push   rax
    0x2213821: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213826: mov    rdi,rax
    0x2213829: call   1f67170 <GameCore::Definition::Repository::GetCalendarDefinitions() const@plt>
    0x221382e: pop    rcx
    0x221382f: ret
    */
    xp2::unimplemented(0x2213820);
}

// XP2 pending 0x2213830
const GameCore::Definition::CityEventCollection & GetCityEventDefinitions() {
    /* XP2 assembly
    0x2213830: push   rax
    0x2213831: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213836: mov    rdi,rax
    0x2213839: call   1eeb000 <GameCore::Definition::Repository::GetCityEventDefinitions() const@plt>
    0x221383e: pop    rcx
    0x221383f: ret
    */
    xp2::unimplemented(0x2213830);
}

// XP2 pending 0x2213840
const GameCore::Definition::CityNameCollection & GetCityNameDefinitions() {
    /* XP2 assembly
    0x2213840: push   rax
    0x2213841: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213846: mov    rdi,rax
    0x2213849: call   1e40350 <GameCore::Definition::Repository::GetCityNameDefinitions() const@plt>
    0x221384e: pop    rcx
    0x221384f: ret
    */
    xp2::unimplemented(0x2213840);
}

// XP2 pending 0x2213850
const GameCore::Definition::CivicCollection & GetCivicDefinitions() {
    /* XP2 assembly
    0x2213850: push   rax
    0x2213851: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213856: mov    rdi,rax
    0x2213859: call   1ec6ff0 <GameCore::Definition::Repository::GetCivicDefinitions() const@plt>
    0x221385e: pop    rcx
    0x221385f: ret
    */
    xp2::unimplemented(0x2213850);
}

// XP2 pending 0x2213860
const GameCore::Definition::Civic_XP2Collection & GetCivic_XP2Definitions() {
    /* XP2 assembly
    0x2213860: push   rax
    0x2213861: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213866: mov    rdi,rax
    0x2213869: call   1f7dbc0 <GameCore::Definition::Repository::GetCivic_XP2Definitions() const@plt>
    0x221386e: pop    rcx
    0x221386f: ret
    */
    xp2::unimplemented(0x2213860);
}

// XP2 pending 0x2213870
const GameCore::Definition::CivicPrereqCollection & GetCivicPrereqDefinitions() {
    /* XP2 assembly
    0x2213870: push   rax
    0x2213871: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213876: mov    rdi,rax
    0x2213879: call   1e58eb0 <GameCore::Definition::Repository::GetCivicPrereqDefinitions() const@plt>
    0x221387e: pop    rcx
    0x221387f: ret
    */
    xp2::unimplemented(0x2213870);
}

// XP2 pending 0x2213880
const GameCore::Definition::CivicRandomCostCollection & GetCivicRandomCostDefinitions() {
    /* XP2 assembly
    0x2213880: push   rax
    0x2213881: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213886: mov    rdi,rax
    0x2213889: call   1f5c1b0 <GameCore::Definition::Repository::GetCivicRandomCostDefinitions() const@plt>
    0x221388e: pop    rcx
    0x221388f: ret
    */
    xp2::unimplemented(0x2213880);
}

// XP2 pending 0x2213890
const GameCore::Definition::CivilizationCollection & GetCivilizationDefinitions() {
    /* XP2 assembly
    0x2213890: push   rax
    0x2213891: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213896: mov    rdi,rax
    0x2213899: call   1fb7e20 <GameCore::Definition::Repository::GetCivilizationDefinitions() const@plt>
    0x221389e: pop    rcx
    0x221389f: ret
    */
    xp2::unimplemented(0x2213890);
}

// XP2 pending 0x22138a0
const GameCore::Definition::CivilizationCitizenNameCollection & GetCivilizationCitizenNameDefinitions() {
    /* XP2 assembly
    0x22138a0: push   rax
    0x22138a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22138a6: mov    rdi,rax
    0x22138a9: call   1e7ba60 <GameCore::Definition::Repository::GetCivilizationCitizenNameDefinitions() const@plt>
    0x22138ae: pop    rcx
    0x22138af: ret
    */
    xp2::unimplemented(0x22138a0);
}

// XP2 pending 0x22138b0
const GameCore::Definition::CivilizationLeaderCollection & GetCivilizationLeaderDefinitions() {
    /* XP2 assembly
    0x22138b0: push   rax
    0x22138b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22138b6: mov    rdi,rax
    0x22138b9: call   1e77e10 <GameCore::Definition::Repository::GetCivilizationLeaderDefinitions() const@plt>
    0x22138be: pop    rcx
    0x22138bf: ret
    */
    xp2::unimplemented(0x22138b0);
}

// XP2 pending 0x22138c0
const GameCore::Definition::CivilizationLevelCollection & GetCivilizationLevelDefinitions() {
    /* XP2 assembly
    0x22138c0: push   rax
    0x22138c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22138c6: mov    rdi,rax
    0x22138c9: call   1ef01f0 <GameCore::Definition::Repository::GetCivilizationLevelDefinitions() const@plt>
    0x22138ce: pop    rcx
    0x22138cf: ret
    */
    xp2::unimplemented(0x22138c0);
}

// XP2 pending 0x22138d0
const GameCore::Definition::CivilizationTraitCollection & GetCivilizationTraitDefinitions() {
    /* XP2 assembly
    0x22138d0: push   rax
    0x22138d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22138d6: mov    rdi,rax
    0x22138d9: call   1e2ca30 <GameCore::Definition::Repository::GetCivilizationTraitDefinitions() const@plt>
    0x22138de: pop    rcx
    0x22138df: ret
    */
    xp2::unimplemented(0x22138d0);
}

// XP2 pending 0x22138e0
const GameCore::Definition::CoastalLowlandCollection & GetCoastalLowlandDefinitions() {
    /* XP2 assembly
    0x22138e0: push   rax
    0x22138e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22138e6: mov    rdi,rax
    0x22138e9: call   1e15a60 <GameCore::Definition::Repository::GetCoastalLowlandDefinitions() const@plt>
    0x22138ee: pop    rcx
    0x22138ef: ret
    */
    xp2::unimplemented(0x22138e0);
}

// XP2 pending 0x22138f0
const GameCore::Definition::CommemorationModifiersCollection & GetCommemorationModifiersDefinitions() {
    /* XP2 assembly
    0x22138f0: push   rax
    0x22138f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22138f6: mov    rdi,rax
    0x22138f9: call   1e2c8f0 <GameCore::Definition::Repository::GetCommemorationModifiersDefinitions() const@plt>
    0x22138fe: pop    rcx
    0x22138ff: ret
    */
    xp2::unimplemented(0x22138f0);
}

// XP2 pending 0x2213900
const GameCore::Definition::CommemorationTypeCollection & GetCommemorationTypeDefinitions() {
    /* XP2 assembly
    0x2213900: push   rax
    0x2213901: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213906: mov    rdi,rax
    0x2213909: call   1e78680 <GameCore::Definition::Repository::GetCommemorationTypeDefinitions() const@plt>
    0x221390e: pop    rcx
    0x221390f: ret
    */
    xp2::unimplemented(0x2213900);
}

// XP2 pending 0x2213910
const GameCore::Definition::ComplimentModifiersCollection & GetComplimentModifiersDefinitions() {
    /* XP2 assembly
    0x2213910: push   rax
    0x2213911: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213916: mov    rdi,rax
    0x2213919: call   1ef6270 <GameCore::Definition::Repository::GetComplimentModifiersDefinitions() const@plt>
    0x221391e: pop    rcx
    0x221391f: ret
    */
    xp2::unimplemented(0x2213910);
}

// XP2 pending 0x2213920
const GameCore::Definition::CongressAiChangeCollection & GetCongressAiChangeDefinitions() {
    /* XP2 assembly
    0x2213920: push   rax
    0x2213921: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213926: mov    rdi,rax
    0x2213929: call   1e29ee0 <GameCore::Definition::Repository::GetCongressAiChangeDefinitions() const@plt>
    0x221392e: pop    rcx
    0x221392f: ret
    */
    xp2::unimplemented(0x2213920);
}

// XP2 pending 0x2213930
const GameCore::Definition::ContinentCollection & GetContinentDefinitions() {
    /* XP2 assembly
    0x2213930: push   rax
    0x2213931: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213936: mov    rdi,rax
    0x2213939: call   1f2b120 <GameCore::Definition::Repository::GetContinentDefinitions() const@plt>
    0x221393e: pop    rcx
    0x221393f: ret
    */
    xp2::unimplemented(0x2213930);
}

// XP2 pending 0x2213950
const GameCore::Definition::DealItemCollection & GetDealItemDefinitions() {
    /* XP2 assembly
    0x2213950: push   rax
    0x2213951: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213956: mov    rdi,rax
    0x2213959: call   1e2a310 <GameCore::Definition::Repository::GetDealItemDefinitions() const@plt>
    0x221395e: pop    rcx
    0x221395f: ret
    */
    xp2::unimplemented(0x2213950);
}

// XP2 pending 0x2213960
const GameCore::Definition::DefeatCollection & GetDefeatDefinitions() {
    /* XP2 assembly
    0x2213960: push   rax
    0x2213961: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213966: mov    rdi,rax
    0x2213969: call   1f1f930 <GameCore::Definition::Repository::GetDefeatDefinitions() const@plt>
    0x221396e: pop    rcx
    0x221396f: ret
    */
    xp2::unimplemented(0x2213960);
}

// XP2 pending 0x2213970
const GameCore::Definition::DeforestationEffectCollection & GetDeforestationEffectDefinitions() {
    /* XP2 assembly
    0x2213970: push   rax
    0x2213971: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213976: mov    rdi,rax
    0x2213979: call   1e5b920 <GameCore::Definition::Repository::GetDeforestationEffectDefinitions() const@plt>
    0x221397e: pop    rcx
    0x221397f: ret
    */
    xp2::unimplemented(0x2213970);
}

// XP2 pending 0x2213980
const GameCore::Definition::DeforestationLevelCollection & GetDeforestationLevelDefinitions() {
    /* XP2 assembly
    0x2213980: push   rax
    0x2213981: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213986: mov    rdi,rax
    0x2213989: call   1f63660 <GameCore::Definition::Repository::GetDeforestationLevelDefinitions() const@plt>
    0x221398e: pop    rcx
    0x221398f: ret
    */
    xp2::unimplemented(0x2213980);
}

// XP2 pending 0x2213990
const GameCore::Definition::DifficultyCollection & GetDifficultyDefinitions() {
    /* XP2 assembly
    0x2213990: push   rax
    0x2213991: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213996: mov    rdi,rax
    0x2213999: call   1ee4760 <GameCore::Definition::Repository::GetDifficultyDefinitions() const@plt>
    0x221399e: pop    rcx
    0x221399f: ret
    */
    xp2::unimplemented(0x2213990);
}

// XP2 pending 0x22139a0
const GameCore::Definition::DiplomaticActionCollection & GetDiplomaticActionDefinitions() {
    /* XP2 assembly
    0x22139a0: push   rax
    0x22139a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22139a6: mov    rdi,rax
    0x22139a9: call   1e64730 <GameCore::Definition::Repository::GetDiplomaticActionDefinitions() const@plt>
    0x22139ae: pop    rcx
    0x22139af: ret
    */
    xp2::unimplemented(0x22139a0);
}

// XP2 pending 0x22139b0
const GameCore::Definition::DiplomaticAction_XP1Collection & GetDiplomaticAction_XP1Definitions() {
    /* XP2 assembly
    0x22139b0: push   rax
    0x22139b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22139b6: mov    rdi,rax
    0x22139b9: call   1f6c3e0 <GameCore::Definition::Repository::GetDiplomaticAction_XP1Definitions() const@plt>
    0x22139be: pop    rcx
    0x22139bf: ret
    */
    xp2::unimplemented(0x22139b0);
}

// XP2 pending 0x22139c0
const GameCore::Definition::DiplomaticAction_XP2Collection & GetDiplomaticAction_XP2Definitions() {
    /* XP2 assembly
    0x22139c0: push   rax
    0x22139c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22139c6: mov    rdi,rax
    0x22139c9: call   1ec9a30 <GameCore::Definition::Repository::GetDiplomaticAction_XP2Definitions() const@plt>
    0x22139ce: pop    rcx
    0x22139cf: ret
    */
    xp2::unimplemented(0x22139c0);
}

// XP2 pending 0x22139d0
const GameCore::Definition::DiplomaticStartStateCollection & GetDiplomaticStartStateDefinitions() {
    /* XP2 assembly
    0x22139d0: push   rax
    0x22139d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22139d6: mov    rdi,rax
    0x22139d9: call   1f61040 <GameCore::Definition::Repository::GetDiplomaticStartStateDefinitions() const@plt>
    0x22139de: pop    rcx
    0x22139df: ret
    */
    xp2::unimplemented(0x22139d0);
}

// XP2 pending 0x22139e0
const GameCore::Definition::DiplomaticStateCollection & GetDiplomaticStateDefinitions() {
    /* XP2 assembly
    0x22139e0: push   rax
    0x22139e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22139e6: mov    rdi,rax
    0x22139e9: call   1e0d8a0 <GameCore::Definition::Repository::GetDiplomaticStateDefinitions() const@plt>
    0x22139ee: pop    rcx
    0x22139ef: ret
    */
    xp2::unimplemented(0x22139e0);
}

// XP2 pending 0x22139f0
const GameCore::Definition::DiplomaticStateActionCollection & GetDiplomaticStateActionDefinitions() {
    /* XP2 assembly
    0x22139f0: push   rax
    0x22139f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22139f6: mov    rdi,rax
    0x22139f9: call   1f43300 <GameCore::Definition::Repository::GetDiplomaticStateActionDefinitions() const@plt>
    0x22139fe: pop    rcx
    0x22139ff: ret
    */
    xp2::unimplemented(0x22139f0);
}

// XP2 pending 0x2213a00
const GameCore::Definition::DiplomaticStateTransitionCollection & GetDiplomaticStateTransitionDefinitions() {
    /* XP2 assembly
    0x2213a00: push   rax
    0x2213a01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a06: mov    rdi,rax
    0x2213a09: call   1e08140 <GameCore::Definition::Repository::GetDiplomaticStateTransitionDefinitions() const@plt>
    0x2213a0e: pop    rcx
    0x2213a0f: ret
    */
    xp2::unimplemented(0x2213a00);
}

// XP2 pending 0x2213a10
const GameCore::Definition::DiplomaticTriggerCollection & GetDiplomaticTriggerDefinitions() {
    /* XP2 assembly
    0x2213a10: push   rax
    0x2213a11: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a16: mov    rdi,rax
    0x2213a19: call   1e37700 <GameCore::Definition::Repository::GetDiplomaticTriggerDefinitions() const@plt>
    0x2213a1e: pop    rcx
    0x2213a1f: ret
    */
    xp2::unimplemented(0x2213a10);
}

// XP2 pending 0x2213a20
const GameCore::Definition::DiplomaticTriggeredTransitionCollection & GetDiplomaticTriggeredTransitionDefinitions() {
    /* XP2 assembly
    0x2213a20: push   rax
    0x2213a21: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a26: mov    rdi,rax
    0x2213a29: call   1e99370 <GameCore::Definition::Repository::GetDiplomaticTriggeredTransitionDefinitions() const@plt>
    0x2213a2e: pop    rcx
    0x2213a2f: ret
    */
    xp2::unimplemented(0x2213a20);
}

// XP2 pending 0x2213a30
const GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & GetDiplomaticTriggers_RequiredStateDefinitions() {
    /* XP2 assembly
    0x2213a30: push   rax
    0x2213a31: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a36: mov    rdi,rax
    0x2213a39: call   1f65860 <GameCore::Definition::Repository::GetDiplomaticTriggers_RequiredStateDefinitions() const@plt>
    0x2213a3e: pop    rcx
    0x2213a3f: ret
    */
    xp2::unimplemented(0x2213a30);
}

// XP2 pending 0x2213a40
const GameCore::Definition::DiplomaticVisibilitySourceCollection & GetDiplomaticVisibilitySourceDefinitions() {
    /* XP2 assembly
    0x2213a40: push   rax
    0x2213a41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a46: mov    rdi,rax
    0x2213a49: call   1e59ef0 <GameCore::Definition::Repository::GetDiplomaticVisibilitySourceDefinitions() const@plt>
    0x2213a4e: pop    rcx
    0x2213a4f: ret
    */
    xp2::unimplemented(0x2213a40);
}

// XP2 pending 0x2213a50
const GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & GetDiplomaticVisibilitySource_XP1Definitions() {
    /* XP2 assembly
    0x2213a50: push   rax
    0x2213a51: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a56: mov    rdi,rax
    0x2213a59: call   1e779d0 <GameCore::Definition::Repository::GetDiplomaticVisibilitySource_XP1Definitions() const@plt>
    0x2213a5e: pop    rcx
    0x2213a5f: ret
    */
    xp2::unimplemented(0x2213a50);
}

// XP2 pending 0x2213a60
const GameCore::Definition::DiscussionCollection & GetDiscussionDefinitions() {
    /* XP2 assembly
    0x2213a60: push   rax
    0x2213a61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a66: mov    rdi,rax
    0x2213a69: call   1ecb4e0 <GameCore::Definition::Repository::GetDiscussionDefinitions() const@plt>
    0x2213a6e: pop    rcx
    0x2213a6f: ret
    */
    xp2::unimplemented(0x2213a60);
}

// XP2 pending 0x2213a70
const GameCore::Definition::DistrictCollection & GetDistrictDefinitions() {
    /* XP2 assembly
    0x2213a70: push   rax
    0x2213a71: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a76: mov    rdi,rax
    0x2213a79: call   1dfef80 <GameCore::Definition::Repository::GetDistrictDefinitions() const@plt>
    0x2213a7e: pop    rcx
    0x2213a7f: ret
    */
    xp2::unimplemented(0x2213a70);
}

// XP2 pending 0x2213a80
const GameCore::Definition::District_AdjacencyCollection & GetDistrict_AdjacencyDefinitions() {
    /* XP2 assembly
    0x2213a80: push   rax
    0x2213a81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a86: mov    rdi,rax
    0x2213a89: call   1e0b350 <GameCore::Definition::Repository::GetDistrict_AdjacencyDefinitions() const@plt>
    0x2213a8e: pop    rcx
    0x2213a8f: ret
    */
    xp2::unimplemented(0x2213a80);
}

// XP2 pending 0x2213a90
const GameCore::Definition::District_BuildChargeProductionCollection & GetDistrict_BuildChargeProductionDefinitions() {
    /* XP2 assembly
    0x2213a90: push   rax
    0x2213a91: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213a96: mov    rdi,rax
    0x2213a99: call   1eb5060 <GameCore::Definition::Repository::GetDistrict_BuildChargeProductionDefinitions() const@plt>
    0x2213a9e: pop    rcx
    0x2213a9f: ret
    */
    xp2::unimplemented(0x2213a90);
}

// XP2 pending 0x2213aa0
const GameCore::Definition::District_CitizenGreatPersonPointCollection & GetDistrict_CitizenGreatPersonPointDefinitions() {
    /* XP2 assembly
    0x2213aa0: push   rax
    0x2213aa1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213aa6: mov    rdi,rax
    0x2213aa9: call   1f28940 <GameCore::Definition::Repository::GetDistrict_CitizenGreatPersonPointDefinitions() const@plt>
    0x2213aae: pop    rcx
    0x2213aaf: ret
    */
    xp2::unimplemented(0x2213aa0);
}

// XP2 pending 0x2213ab0
const GameCore::Definition::District_CitizenYieldChangeCollection & GetDistrict_CitizenYieldChangeDefinitions() {
    /* XP2 assembly
    0x2213ab0: push   rax
    0x2213ab1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ab6: mov    rdi,rax
    0x2213ab9: call   1eb0c80 <GameCore::Definition::Repository::GetDistrict_CitizenYieldChangeDefinitions() const@plt>
    0x2213abe: pop    rcx
    0x2213abf: ret
    */
    xp2::unimplemented(0x2213ab0);
}

// XP2 pending 0x2213ac0
const GameCore::Definition::District_GreatPersonPointCollection & GetDistrict_GreatPersonPointDefinitions() {
    /* XP2 assembly
    0x2213ac0: push   rax
    0x2213ac1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ac6: mov    rdi,rax
    0x2213ac9: call   1edb6e0 <GameCore::Definition::Repository::GetDistrict_GreatPersonPointDefinitions() const@plt>
    0x2213ace: pop    rcx
    0x2213acf: ret
    */
    xp2::unimplemented(0x2213ac0);
}

// XP2 pending 0x2213ad0
const GameCore::Definition::District_TradeRouteYieldCollection & GetDistrict_TradeRouteYieldDefinitions() {
    /* XP2 assembly
    0x2213ad0: push   rax
    0x2213ad1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ad6: mov    rdi,rax
    0x2213ad9: call   1e387d0 <GameCore::Definition::Repository::GetDistrict_TradeRouteYieldDefinitions() const@plt>
    0x2213ade: pop    rcx
    0x2213adf: ret
    */
    xp2::unimplemented(0x2213ad0);
}

// XP2 pending 0x2213ae0
const GameCore::Definition::District_XP2Collection & GetDistrict_XP2Definitions() {
    /* XP2 assembly
    0x2213ae0: push   rax
    0x2213ae1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ae6: mov    rdi,rax
    0x2213ae9: call   1f77840 <GameCore::Definition::Repository::GetDistrict_XP2Definitions() const@plt>
    0x2213aee: pop    rcx
    0x2213aef: ret
    */
    xp2::unimplemented(0x2213ae0);
}

// XP2 pending 0x2213af0
const GameCore::Definition::DistrictReplaceCollection & GetDistrictReplaceDefinitions() {
    /* XP2 assembly
    0x2213af0: push   rax
    0x2213af1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213af6: mov    rdi,rax
    0x2213af9: call   1eb84b0 <GameCore::Definition::Repository::GetDistrictReplaceDefinitions() const@plt>
    0x2213afe: pop    rcx
    0x2213aff: ret
    */
    xp2::unimplemented(0x2213af0);
}

// XP2 pending 0x2213b00
const GameCore::Definition::EmergencyAllianceCollection & GetEmergencyAllianceDefinitions() {
    /* XP2 assembly
    0x2213b00: push   rax
    0x2213b01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b06: mov    rdi,rax
    0x2213b09: call   1e580a0 <GameCore::Definition::Repository::GetEmergencyAllianceDefinitions() const@plt>
    0x2213b0e: pop    rcx
    0x2213b0f: ret
    */
    xp2::unimplemented(0x2213b00);
}

// XP2 pending 0x2213b10
const GameCore::Definition::EmergencyAlliance_XP2Collection & GetEmergencyAlliance_XP2Definitions() {
    /* XP2 assembly
    0x2213b10: push   rax
    0x2213b11: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b16: mov    rdi,rax
    0x2213b19: call   1ec4f60 <GameCore::Definition::Repository::GetEmergencyAlliance_XP2Definitions() const@plt>
    0x2213b1e: pop    rcx
    0x2213b1f: ret
    */
    xp2::unimplemented(0x2213b10);
}

// XP2 pending 0x2213b20
const GameCore::Definition::EmergencyBuffCollection & GetEmergencyBuffDefinitions() {
    /* XP2 assembly
    0x2213b20: push   rax
    0x2213b21: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b26: mov    rdi,rax
    0x2213b29: call   1e11790 <GameCore::Definition::Repository::GetEmergencyBuffDefinitions() const@plt>
    0x2213b2e: pop    rcx
    0x2213b2f: ret
    */
    xp2::unimplemented(0x2213b20);
}

// XP2 pending 0x2213b30
const GameCore::Definition::EmergencyGoalTextCollection & GetEmergencyGoalTextDefinitions() {
    /* XP2 assembly
    0x2213b30: push   rax
    0x2213b31: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b36: mov    rdi,rax
    0x2213b39: call   1eb8500 <GameCore::Definition::Repository::GetEmergencyGoalTextDefinitions() const@plt>
    0x2213b3e: pop    rcx
    0x2213b3f: ret
    */
    xp2::unimplemented(0x2213b30);
}

// XP2 pending 0x2213b40
const GameCore::Definition::EmergencyRewardCollection & GetEmergencyRewardDefinitions() {
    /* XP2 assembly
    0x2213b40: push   rax
    0x2213b41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b46: mov    rdi,rax
    0x2213b49: call   1e597c0 <GameCore::Definition::Repository::GetEmergencyRewardDefinitions() const@plt>
    0x2213b4e: pop    rcx
    0x2213b4f: ret
    */
    xp2::unimplemented(0x2213b40);
}

// XP2 pending 0x2213b50
const GameCore::Definition::EmergencyScoreSourceCollection & GetEmergencyScoreSourceDefinitions() {
    /* XP2 assembly
    0x2213b50: push   rax
    0x2213b51: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b56: mov    rdi,rax
    0x2213b59: call   1e52d50 <GameCore::Definition::Repository::GetEmergencyScoreSourceDefinitions() const@plt>
    0x2213b5e: pop    rcx
    0x2213b5f: ret
    */
    xp2::unimplemented(0x2213b50);
}

// XP2 pending 0x2213b60
const GameCore::Definition::EmergencyTextCollection & GetEmergencyTextDefinitions() {
    /* XP2 assembly
    0x2213b60: push   rax
    0x2213b61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b66: mov    rdi,rax
    0x2213b69: call   1e55de0 <GameCore::Definition::Repository::GetEmergencyTextDefinitions() const@plt>
    0x2213b6e: pop    rcx
    0x2213b6f: ret
    */
    xp2::unimplemented(0x2213b60);
}

// XP2 pending 0x2213b70
const GameCore::Definition::EraCollection & GetEraDefinitions() {
    /* XP2 assembly
    0x2213b70: push   rax
    0x2213b71: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b76: mov    rdi,rax
    0x2213b79: call   1ef6100 <GameCore::Definition::Repository::GetEraDefinitions() const@plt>
    0x2213b7e: pop    rcx
    0x2213b7f: ret
    */
    xp2::unimplemented(0x2213b70);
}

// XP2 pending 0x2213b80
const GameCore::Definition::Era_XP1Collection & GetEra_XP1Definitions() {
    /* XP2 assembly
    0x2213b80: push   rax
    0x2213b81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b86: mov    rdi,rax
    0x2213b89: call   1e94e30 <GameCore::Definition::Repository::GetEra_XP1Definitions() const@plt>
    0x2213b8e: pop    rcx
    0x2213b8f: ret
    */
    xp2::unimplemented(0x2213b80);
}

// XP2 pending 0x2213b90
const GameCore::Definition::Era_XP2Collection & GetEra_XP2Definitions() {
    /* XP2 assembly
    0x2213b90: push   rax
    0x2213b91: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213b96: mov    rdi,rax
    0x2213b99: call   1ec3e00 <GameCore::Definition::Repository::GetEra_XP2Definitions() const@plt>
    0x2213b9e: pop    rcx
    0x2213b9f: ret
    */
    xp2::unimplemented(0x2213b90);
}

// XP2 pending 0x2213ba0
const GameCore::Definition::ExcludedAdjacencyCollection & GetExcludedAdjacencyDefinitions() {
    /* XP2 assembly
    0x2213ba0: push   rax
    0x2213ba1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ba6: mov    rdi,rax
    0x2213ba9: call   1ed8280 <GameCore::Definition::Repository::GetExcludedAdjacencyDefinitions() const@plt>
    0x2213bae: pop    rcx
    0x2213baf: ret
    */
    xp2::unimplemented(0x2213ba0);
}

// XP2 pending 0x2213bb0
const GameCore::Definition::ExcludedDistrictCollection & GetExcludedDistrictDefinitions() {
    /* XP2 assembly
    0x2213bb0: push   rax
    0x2213bb1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213bb6: mov    rdi,rax
    0x2213bb9: call   1f80920 <GameCore::Definition::Repository::GetExcludedDistrictDefinitions() const@plt>
    0x2213bbe: pop    rcx
    0x2213bbf: ret
    */
    xp2::unimplemented(0x2213bb0);
}

// XP2 pending 0x2213bc0
const GameCore::Definition::ExcludedGreatPersonClassCollection & GetExcludedGreatPersonClassDefinitions() {
    /* XP2 assembly
    0x2213bc0: push   rax
    0x2213bc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213bc6: mov    rdi,rax
    0x2213bc9: call   1ebd290 <GameCore::Definition::Repository::GetExcludedGreatPersonClassDefinitions() const@plt>
    0x2213bce: pop    rcx
    0x2213bcf: ret
    */
    xp2::unimplemented(0x2213bc0);
}

// XP2 pending 0x2213bd0
const GameCore::Definition::ExclusiveAgendaCollection & GetExclusiveAgendaDefinitions() {
    /* XP2 assembly
    0x2213bd0: push   rax
    0x2213bd1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213bd6: mov    rdi,rax
    0x2213bd9: call   1f2f810 <GameCore::Definition::Repository::GetExclusiveAgendaDefinitions() const@plt>
    0x2213bde: pop    rcx
    0x2213bdf: ret
    */
    xp2::unimplemented(0x2213bd0);
}

// XP2 pending 0x2213be0
const GameCore::Definition::FavoredReligionCollection & GetFavoredReligionDefinitions() {
    /* XP2 assembly
    0x2213be0: push   rax
    0x2213be1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213be6: mov    rdi,rax
    0x2213be9: call   1f825d0 <GameCore::Definition::Repository::GetFavoredReligionDefinitions() const@plt>
    0x2213bee: pop    rcx
    0x2213bef: ret
    */
    xp2::unimplemented(0x2213be0);
}

// XP2 pending 0x2213bf0
const GameCore::Definition::FeatureCollection & GetFeatureDefinitions() {
    /* XP2 assembly
    0x2213bf0: push   rax
    0x2213bf1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213bf6: mov    rdi,rax
    0x2213bf9: call   1e4a6f0 <GameCore::Definition::Repository::GetFeatureDefinitions() const@plt>
    0x2213bfe: pop    rcx
    0x2213bff: ret
    */
    xp2::unimplemented(0x2213bf0);
}

// XP2 pending 0x2213c00
const GameCore::Definition::Feature_AdjacentYieldCollection & GetFeature_AdjacentYieldDefinitions() {
    /* XP2 assembly
    0x2213c00: push   rax
    0x2213c01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c06: mov    rdi,rax
    0x2213c09: call   1f7afb0 <GameCore::Definition::Repository::GetFeature_AdjacentYieldDefinitions() const@plt>
    0x2213c0e: pop    rcx
    0x2213c0f: ret
    */
    xp2::unimplemented(0x2213c00);
}

// XP2 pending 0x2213c10
const GameCore::Definition::Feature_FloodplainCollection & GetFeature_FloodplainDefinitions() {
    /* XP2 assembly
    0x2213c10: push   rax
    0x2213c11: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c16: mov    rdi,rax
    0x2213c19: call   1e58760 <GameCore::Definition::Repository::GetFeature_FloodplainDefinitions() const@plt>
    0x2213c1e: pop    rcx
    0x2213c1f: ret
    */
    xp2::unimplemented(0x2213c10);
}

// XP2 pending 0x2213c20
const GameCore::Definition::Feature_RemoveCollection & GetFeature_RemoveDefinitions() {
    /* XP2 assembly
    0x2213c20: push   rax
    0x2213c21: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c26: mov    rdi,rax
    0x2213c29: call   1e592b0 <GameCore::Definition::Repository::GetFeature_RemoveDefinitions() const@plt>
    0x2213c2e: pop    rcx
    0x2213c2f: ret
    */
    xp2::unimplemented(0x2213c20);
}

// XP2 pending 0x2213c30
const GameCore::Definition::Feature_UnitMovementCollection & GetFeature_UnitMovementDefinitions() {
    /* XP2 assembly
    0x2213c30: push   rax
    0x2213c31: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c36: mov    rdi,rax
    0x2213c39: call   1f02310 <GameCore::Definition::Repository::GetFeature_UnitMovementDefinitions() const@plt>
    0x2213c3e: pop    rcx
    0x2213c3f: ret
    */
    xp2::unimplemented(0x2213c30);
}

// XP2 pending 0x2213c40
const GameCore::Definition::Feature_XP2Collection & GetFeature_XP2Definitions() {
    /* XP2 assembly
    0x2213c40: push   rax
    0x2213c41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c46: mov    rdi,rax
    0x2213c49: call   1f307c0 <GameCore::Definition::Repository::GetFeature_XP2Definitions() const@plt>
    0x2213c4e: pop    rcx
    0x2213c4f: ret
    */
    xp2::unimplemented(0x2213c40);
}

// XP2 pending 0x2213c50
const GameCore::Definition::Feature_YieldChangeCollection & GetFeature_YieldChangeDefinitions() {
    /* XP2 assembly
    0x2213c50: push   rax
    0x2213c51: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c56: mov    rdi,rax
    0x2213c59: call   1f38c70 <GameCore::Definition::Repository::GetFeature_YieldChangeDefinitions() const@plt>
    0x2213c5e: pop    rcx
    0x2213c5f: ret
    */
    xp2::unimplemented(0x2213c50);
}

// XP2 pending 0x2213c60
const GameCore::Definition::FlavorCollection & GetFlavorDefinitions() {
    /* XP2 assembly
    0x2213c60: push   rax
    0x2213c61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c66: mov    rdi,rax
    0x2213c69: call   1f55e70 <GameCore::Definition::Repository::GetFlavorDefinitions() const@plt>
    0x2213c6e: pop    rcx
    0x2213c6f: ret
    */
    xp2::unimplemented(0x2213c60);
}

// XP2 pending 0x2213c70
const GameCore::Definition::GameSpeedCollection & GetGameSpeedDefinitions() {
    /* XP2 assembly
    0x2213c70: push   rax
    0x2213c71: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c76: mov    rdi,rax
    0x2213c79: call   1e68170 <GameCore::Definition::Repository::GetGameSpeedDefinitions() const@plt>
    0x2213c7e: pop    rcx
    0x2213c7f: ret
    */
    xp2::unimplemented(0x2213c70);
}

// XP2 pending 0x2213c80
const GameCore::Definition::GameSpeed_DurationCollection & GetGameSpeed_DurationDefinitions() {
    /* XP2 assembly
    0x2213c80: push   rax
    0x2213c81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c86: mov    rdi,rax
    0x2213c89: call   1ebd0a0 <GameCore::Definition::Repository::GetGameSpeed_DurationDefinitions() const@plt>
    0x2213c8e: pop    rcx
    0x2213c8f: ret
    */
    xp2::unimplemented(0x2213c80);
}

// XP2 pending 0x2213c90
const GameCore::Definition::GameSpeed_ScalingCollection & GetGameSpeed_ScalingDefinitions() {
    /* XP2 assembly
    0x2213c90: push   rax
    0x2213c91: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213c96: mov    rdi,rax
    0x2213c99: call   1ef5960 <GameCore::Definition::Repository::GetGameSpeed_ScalingDefinitions() const@plt>
    0x2213c9e: pop    rcx
    0x2213c9f: ret
    */
    xp2::unimplemented(0x2213c90);
}

// XP2 pending 0x2213ca0
const GameCore::Definition::GameSpeed_TurnCollection & GetGameSpeed_TurnDefinitions() {
    /* XP2 assembly
    0x2213ca0: push   rax
    0x2213ca1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ca6: mov    rdi,rax
    0x2213ca9: call   1ef2b40 <GameCore::Definition::Repository::GetGameSpeed_TurnDefinitions() const@plt>
    0x2213cae: pop    rcx
    0x2213caf: ret
    */
    xp2::unimplemented(0x2213ca0);
}

// XP2 pending 0x2213cb0
const GameCore::Definition::GoodyHutCollection & GetGoodyHutDefinitions() {
    /* XP2 assembly
    0x2213cb0: push   rax
    0x2213cb1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213cb6: mov    rdi,rax
    0x2213cb9: call   1eb0210 <GameCore::Definition::Repository::GetGoodyHutDefinitions() const@plt>
    0x2213cbe: pop    rcx
    0x2213cbf: ret
    */
    xp2::unimplemented(0x2213cb0);
}

// XP2 pending 0x2213cc0
const GameCore::Definition::GoodyHutSubTypeCollection & GetGoodyHutSubTypeDefinitions() {
    /* XP2 assembly
    0x2213cc0: push   rax
    0x2213cc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213cc6: mov    rdi,rax
    0x2213cc9: call   1f76680 <GameCore::Definition::Repository::GetGoodyHutSubTypeDefinitions() const@plt>
    0x2213cce: pop    rcx
    0x2213ccf: ret
    */
    xp2::unimplemented(0x2213cc0);
}

// XP2 pending 0x2213cd0
const GameCore::Definition::GoodyHutSubType_XP2Collection & GetGoodyHutSubType_XP2Definitions() {
    /* XP2 assembly
    0x2213cd0: push   rax
    0x2213cd1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213cd6: mov    rdi,rax
    0x2213cd9: call   1f12f40 <GameCore::Definition::Repository::GetGoodyHutSubType_XP2Definitions() const@plt>
    0x2213cde: pop    rcx
    0x2213cdf: ret
    */
    xp2::unimplemented(0x2213cd0);
}

// XP2 pending 0x2213ce0
const GameCore::Definition::GossipCollection & GetGossipDefinitions() {
    /* XP2 assembly
    0x2213ce0: push   rax
    0x2213ce1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ce6: mov    rdi,rax
    0x2213ce9: call   1f5a5e0 <GameCore::Definition::Repository::GetGossipDefinitions() const@plt>
    0x2213cee: pop    rcx
    0x2213cef: ret
    */
    xp2::unimplemented(0x2213ce0);
}

// XP2 pending 0x2213cf0
const GameCore::Definition::GovernmentCollection & GetGovernmentDefinitions() {
    /* XP2 assembly
    0x2213cf0: push   rax
    0x2213cf1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213cf6: mov    rdi,rax
    0x2213cf9: call   1f680d0 <GameCore::Definition::Repository::GetGovernmentDefinitions() const@plt>
    0x2213cfe: pop    rcx
    0x2213cff: ret
    */
    xp2::unimplemented(0x2213cf0);
}

// XP2 pending 0x2213d00
const GameCore::Definition::Government_SlotCountCollection & GetGovernment_SlotCountDefinitions() {
    /* XP2 assembly
    0x2213d00: push   rax
    0x2213d01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d06: mov    rdi,rax
    0x2213d09: call   1f682b0 <GameCore::Definition::Repository::GetGovernment_SlotCountDefinitions() const@plt>
    0x2213d0e: pop    rcx
    0x2213d0f: ret
    */
    xp2::unimplemented(0x2213d00);
}

// XP2 pending 0x2213d10
const GameCore::Definition::Government_XP2Collection & GetGovernment_XP2Definitions() {
    /* XP2 assembly
    0x2213d10: push   rax
    0x2213d11: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d16: mov    rdi,rax
    0x2213d19: call   1e4f720 <GameCore::Definition::Repository::GetGovernment_XP2Definitions() const@plt>
    0x2213d1e: pop    rcx
    0x2213d1f: ret
    */
    xp2::unimplemented(0x2213d10);
}

// XP2 pending 0x2213d20
const GameCore::Definition::GovernmentBonusNameCollection & GetGovernmentBonusNameDefinitions() {
    /* XP2 assembly
    0x2213d20: push   rax
    0x2213d21: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d26: mov    rdi,rax
    0x2213d29: call   1f3b980 <GameCore::Definition::Repository::GetGovernmentBonusNameDefinitions() const@plt>
    0x2213d2e: pop    rcx
    0x2213d2f: ret
    */
    xp2::unimplemented(0x2213d20);
}

// XP2 pending 0x2213d30
const GameCore::Definition::GovernmentSlotCollection & GetGovernmentSlotDefinitions() {
    /* XP2 assembly
    0x2213d30: push   rax
    0x2213d31: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d36: mov    rdi,rax
    0x2213d39: call   1e92050 <GameCore::Definition::Repository::GetGovernmentSlotDefinitions() const@plt>
    0x2213d3e: pop    rcx
    0x2213d3f: ret
    */
    xp2::unimplemented(0x2213d30);
}

// XP2 pending 0x2213d40
const GameCore::Definition::GovernmentTierCollection & GetGovernmentTierDefinitions() {
    /* XP2 assembly
    0x2213d40: push   rax
    0x2213d41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d46: mov    rdi,rax
    0x2213d49: call   1fa05c0 <GameCore::Definition::Repository::GetGovernmentTierDefinitions() const@plt>
    0x2213d4e: pop    rcx
    0x2213d4f: ret
    */
    xp2::unimplemented(0x2213d40);
}

// XP2 pending 0x2213d50
const GameCore::Definition::GovernorCollection & GetGovernorDefinitions() {
    /* XP2 assembly
    0x2213d50: push   rax
    0x2213d51: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d56: mov    rdi,rax
    0x2213d59: call   1f10ac0 <GameCore::Definition::Repository::GetGovernorDefinitions() const@plt>
    0x2213d5e: pop    rcx
    0x2213d5f: ret
    */
    xp2::unimplemented(0x2213d50);
}

// XP2 pending 0x2213d60
const GameCore::Definition::Governor_XP2Collection & GetGovernor_XP2Definitions() {
    /* XP2 assembly
    0x2213d60: push   rax
    0x2213d61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d66: mov    rdi,rax
    0x2213d69: call   1e5c450 <GameCore::Definition::Repository::GetGovernor_XP2Definitions() const@plt>
    0x2213d6e: pop    rcx
    0x2213d6f: ret
    */
    xp2::unimplemented(0x2213d60);
}

// XP2 pending 0x2213d70
const GameCore::Definition::GovernorCannotAssignCollection & GetGovernorCannotAssignDefinitions() {
    /* XP2 assembly
    0x2213d70: push   rax
    0x2213d71: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d76: mov    rdi,rax
    0x2213d79: call   1eec710 <GameCore::Definition::Repository::GetGovernorCannotAssignDefinitions() const@plt>
    0x2213d7e: pop    rcx
    0x2213d7f: ret
    */
    xp2::unimplemented(0x2213d70);
}

// XP2 pending 0x2213d80
const GameCore::Definition::GovernorModifiersCollection & GetGovernorModifiersDefinitions() {
    /* XP2 assembly
    0x2213d80: push   rax
    0x2213d81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d86: mov    rdi,rax
    0x2213d89: call   1f17290 <GameCore::Definition::Repository::GetGovernorModifiersDefinitions() const@plt>
    0x2213d8e: pop    rcx
    0x2213d8f: ret
    */
    xp2::unimplemented(0x2213d80);
}

// XP2 pending 0x2213d90
const GameCore::Definition::GovernorPromotionCollection & GetGovernorPromotionDefinitions() {
    /* XP2 assembly
    0x2213d90: push   rax
    0x2213d91: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213d96: mov    rdi,rax
    0x2213d99: call   1ee35d0 <GameCore::Definition::Repository::GetGovernorPromotionDefinitions() const@plt>
    0x2213d9e: pop    rcx
    0x2213d9f: ret
    */
    xp2::unimplemented(0x2213d90);
}

// XP2 pending 0x2213da0
const GameCore::Definition::GovernorPromotionConditionCollection & GetGovernorPromotionConditionDefinitions() {
    /* XP2 assembly
    0x2213da0: push   rax
    0x2213da1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213da6: mov    rdi,rax
    0x2213da9: call   1f786a0 <GameCore::Definition::Repository::GetGovernorPromotionConditionDefinitions() const@plt>
    0x2213dae: pop    rcx
    0x2213daf: ret
    */
    xp2::unimplemented(0x2213da0);
}

// XP2 pending 0x2213db0
const GameCore::Definition::GovernorPromotionModifierCollection & GetGovernorPromotionModifierDefinitions() {
    /* XP2 assembly
    0x2213db0: push   rax
    0x2213db1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213db6: mov    rdi,rax
    0x2213db9: call   1e1a590 <GameCore::Definition::Repository::GetGovernorPromotionModifierDefinitions() const@plt>
    0x2213dbe: pop    rcx
    0x2213dbf: ret
    */
    xp2::unimplemented(0x2213db0);
}

// XP2 pending 0x2213dc0
const GameCore::Definition::GovernorPromotionPrereqCollection & GetGovernorPromotionPrereqDefinitions() {
    /* XP2 assembly
    0x2213dc0: push   rax
    0x2213dc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213dc6: mov    rdi,rax
    0x2213dc9: call   1eff030 <GameCore::Definition::Repository::GetGovernorPromotionPrereqDefinitions() const@plt>
    0x2213dce: pop    rcx
    0x2213dcf: ret
    */
    xp2::unimplemented(0x2213dc0);
}

// XP2 pending 0x2213dd0
const GameCore::Definition::GovernorPromotionSetCollection & GetGovernorPromotionSetDefinitions() {
    /* XP2 assembly
    0x2213dd0: push   rax
    0x2213dd1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213dd6: mov    rdi,rax
    0x2213dd9: call   1ee11a0 <GameCore::Definition::Repository::GetGovernorPromotionSetDefinitions() const@plt>
    0x2213dde: pop    rcx
    0x2213ddf: ret
    */
    xp2::unimplemented(0x2213dd0);
}

// XP2 pending 0x2213de0
const GameCore::Definition::GovernorReplaceCollection & GetGovernorReplaceDefinitions() {
    /* XP2 assembly
    0x2213de0: push   rax
    0x2213de1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213de6: mov    rdi,rax
    0x2213de9: call   1e30050 <GameCore::Definition::Repository::GetGovernorReplaceDefinitions() const@plt>
    0x2213dee: pop    rcx
    0x2213def: ret
    */
    xp2::unimplemented(0x2213de0);
}

// XP2 pending 0x2213df0
const GameCore::Definition::GreatPersonClassCollection & GetGreatPersonClassDefinitions() {
    /* XP2 assembly
    0x2213df0: push   rax
    0x2213df1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213df6: mov    rdi,rax
    0x2213df9: call   1e41aa0 <GameCore::Definition::Repository::GetGreatPersonClassDefinitions() const@plt>
    0x2213dfe: pop    rcx
    0x2213dff: ret
    */
    xp2::unimplemented(0x2213df0);
}

// XP2 pending 0x2213e00
const GameCore::Definition::GreatPersonIndividualCollection & GetGreatPersonIndividualDefinitions() {
    /* XP2 assembly
    0x2213e00: push   rax
    0x2213e01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e06: mov    rdi,rax
    0x2213e09: call   1ef4a60 <GameCore::Definition::Repository::GetGreatPersonIndividualDefinitions() const@plt>
    0x2213e0e: pop    rcx
    0x2213e0f: ret
    */
    xp2::unimplemented(0x2213e00);
}

// XP2 pending 0x2213e10
const GameCore::Definition::GreatWorkCollection & GetGreatWorkDefinitions() {
    /* XP2 assembly
    0x2213e10: push   rax
    0x2213e11: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e16: mov    rdi,rax
    0x2213e19: call   1e36870 <GameCore::Definition::Repository::GetGreatWorkDefinitions() const@plt>
    0x2213e1e: pop    rcx
    0x2213e1f: ret
    */
    xp2::unimplemented(0x2213e10);
}

// XP2 pending 0x2213e20
const GameCore::Definition::GreatWork_ImprovementTypeCollection & GetGreatWork_ImprovementTypeDefinitions() {
    /* XP2 assembly
    0x2213e20: push   rax
    0x2213e21: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e26: mov    rdi,rax
    0x2213e29: call   1f60e10 <GameCore::Definition::Repository::GetGreatWork_ImprovementTypeDefinitions() const@plt>
    0x2213e2e: pop    rcx
    0x2213e2f: ret
    */
    xp2::unimplemented(0x2213e20);
}

// XP2 pending 0x2213e30
const GameCore::Definition::GreatWork_MODECollection & GetGreatWork_MODEDefinitions() {
    /* XP2 assembly
    0x2213e30: push   rax
    0x2213e31: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e36: mov    rdi,rax
    0x2213e39: call   1f23fd0 <GameCore::Definition::Repository::GetGreatWork_MODEDefinitions() const@plt>
    0x2213e3e: pop    rcx
    0x2213e3f: ret
    */
    xp2::unimplemented(0x2213e30);
}

// XP2 pending 0x2213e40
const GameCore::Definition::GreatWork_ValidSubTypeCollection & GetGreatWork_ValidSubTypeDefinitions() {
    /* XP2 assembly
    0x2213e40: push   rax
    0x2213e41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e46: mov    rdi,rax
    0x2213e49: call   1faba20 <GameCore::Definition::Repository::GetGreatWork_ValidSubTypeDefinitions() const@plt>
    0x2213e4e: pop    rcx
    0x2213e4f: ret
    */
    xp2::unimplemented(0x2213e40);
}

// XP2 pending 0x2213e50
const GameCore::Definition::GreatWork_YieldChangeCollection & GetGreatWork_YieldChangeDefinitions() {
    /* XP2 assembly
    0x2213e50: push   rax
    0x2213e51: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e56: mov    rdi,rax
    0x2213e59: call   1e1a0a0 <GameCore::Definition::Repository::GetGreatWork_YieldChangeDefinitions() const@plt>
    0x2213e5e: pop    rcx
    0x2213e5f: ret
    */
    xp2::unimplemented(0x2213e50);
}

// XP2 pending 0x2213e60
const GameCore::Definition::GreatWorkModifierCollection & GetGreatWorkModifierDefinitions() {
    /* XP2 assembly
    0x2213e60: push   rax
    0x2213e61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e66: mov    rdi,rax
    0x2213e69: call   1e18630 <GameCore::Definition::Repository::GetGreatWorkModifierDefinitions() const@plt>
    0x2213e6e: pop    rcx
    0x2213e6f: ret
    */
    xp2::unimplemented(0x2213e60);
}

// XP2 pending 0x2213e70
const GameCore::Definition::GreatWorkObjectTypeCollection & GetGreatWorkObjectTypeDefinitions() {
    /* XP2 assembly
    0x2213e70: push   rax
    0x2213e71: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e76: mov    rdi,rax
    0x2213e79: call   1e3dc80 <GameCore::Definition::Repository::GetGreatWorkObjectTypeDefinitions() const@plt>
    0x2213e7e: pop    rcx
    0x2213e7f: ret
    */
    xp2::unimplemented(0x2213e70);
}

// XP2 pending 0x2213e80
const GameCore::Definition::GreatWorkSlotTypeCollection & GetGreatWorkSlotTypeDefinitions() {
    /* XP2 assembly
    0x2213e80: push   rax
    0x2213e81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e86: mov    rdi,rax
    0x2213e89: call   1ebe200 <GameCore::Definition::Repository::GetGreatWorkSlotTypeDefinitions() const@plt>
    0x2213e8e: pop    rcx
    0x2213e8f: ret
    */
    xp2::unimplemented(0x2213e80);
}

// XP2 pending 0x2213e90
const GameCore::Definition::HappinessCollection & GetHappinessDefinitions() {
    /* XP2 assembly
    0x2213e90: push   rax
    0x2213e91: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213e96: mov    rdi,rax
    0x2213e99: call   1e61360 <GameCore::Definition::Repository::GetHappinessDefinitions() const@plt>
    0x2213e9e: pop    rcx
    0x2213e9f: ret
    */
    xp2::unimplemented(0x2213e90);
}

// XP2 pending 0x2213ea0
const GameCore::Definition::Happiness_XP1Collection & GetHappiness_XP1Definitions() {
    /* XP2 assembly
    0x2213ea0: push   rax
    0x2213ea1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ea6: mov    rdi,rax
    0x2213ea9: call   1e53c20 <GameCore::Definition::Repository::GetHappiness_XP1Definitions() const@plt>
    0x2213eae: pop    rcx
    0x2213eaf: ret
    */
    xp2::unimplemented(0x2213ea0);
}

// XP2 pending 0x2213ee0
const GameCore::Definition::ImprovementCollection & GetImprovementDefinitions() {
    /* XP2 assembly
    0x2213ee0: push   rax
    0x2213ee1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ee6: mov    rdi,rax
    0x2213ee9: call   1f530c0 <GameCore::Definition::Repository::GetImprovementDefinitions() const@plt>
    0x2213eee: pop    rcx
    0x2213eef: ret
    */
    xp2::unimplemented(0x2213ee0);
}

// XP2 pending 0x2213ef0
const GameCore::Definition::Improvement_AdjacencyCollection & GetImprovement_AdjacencyDefinitions() {
    /* XP2 assembly
    0x2213ef0: push   rax
    0x2213ef1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ef6: mov    rdi,rax
    0x2213ef9: call   1fa2f10 <GameCore::Definition::Repository::GetImprovement_AdjacencyDefinitions() const@plt>
    0x2213efe: pop    rcx
    0x2213eff: ret
    */
    xp2::unimplemented(0x2213ef0);
}

// XP2 pending 0x2213f00
const GameCore::Definition::Improvement_BonusYieldChangeCollection & GetImprovement_BonusYieldChangeDefinitions() {
    /* XP2 assembly
    0x2213f00: push   rax
    0x2213f01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f06: mov    rdi,rax
    0x2213f09: call   1f783a0 <GameCore::Definition::Repository::GetImprovement_BonusYieldChangeDefinitions() const@plt>
    0x2213f0e: pop    rcx
    0x2213f0f: ret
    */
    xp2::unimplemented(0x2213f00);
}

// XP2 pending 0x2213f10
const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & GetImprovement_InvalidAdjacentFeatureDefinitions() {
    /* XP2 assembly
    0x2213f10: push   rax
    0x2213f11: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f16: mov    rdi,rax
    0x2213f19: call   1e037f0 <GameCore::Definition::Repository::GetImprovement_InvalidAdjacentFeatureDefinitions() const@plt>
    0x2213f1e: pop    rcx
    0x2213f1f: ret
    */
    xp2::unimplemented(0x2213f10);
}

// XP2 pending 0x2213f20
const GameCore::Definition::Improvement_MODECollection & GetImprovement_MODEDefinitions() {
    /* XP2 assembly
    0x2213f20: push   rax
    0x2213f21: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f26: mov    rdi,rax
    0x2213f29: call   1f90190 <GameCore::Definition::Repository::GetImprovement_MODEDefinitions() const@plt>
    0x2213f2e: pop    rcx
    0x2213f2f: ret
    */
    xp2::unimplemented(0x2213f20);
}

// XP2 pending 0x2213f30
const GameCore::Definition::Improvement_TourismCollection & GetImprovement_TourismDefinitions() {
    /* XP2 assembly
    0x2213f30: push   rax
    0x2213f31: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f36: mov    rdi,rax
    0x2213f39: call   1e17a80 <GameCore::Definition::Repository::GetImprovement_TourismDefinitions() const@plt>
    0x2213f3e: pop    rcx
    0x2213f3f: ret
    */
    xp2::unimplemented(0x2213f30);
}

// XP2 pending 0x2213f40
const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & GetImprovement_ValidAdjacentResourceDefinitions() {
    /* XP2 assembly
    0x2213f40: push   rax
    0x2213f41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f46: mov    rdi,rax
    0x2213f49: call   1e30e00 <GameCore::Definition::Repository::GetImprovement_ValidAdjacentResourceDefinitions() const@plt>
    0x2213f4e: pop    rcx
    0x2213f4f: ret
    */
    xp2::unimplemented(0x2213f40);
}

// XP2 pending 0x2213f50
const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & GetImprovement_ValidAdjacentTerrainDefinitions() {
    /* XP2 assembly
    0x2213f50: push   rax
    0x2213f51: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f56: mov    rdi,rax
    0x2213f59: call   1ea31e0 <GameCore::Definition::Repository::GetImprovement_ValidAdjacentTerrainDefinitions() const@plt>
    0x2213f5e: pop    rcx
    0x2213f5f: ret
    */
    xp2::unimplemented(0x2213f50);
}

// XP2 pending 0x2213f60
const GameCore::Definition::Improvement_ValidBuildUnitCollection & GetImprovement_ValidBuildUnitDefinitions() {
    /* XP2 assembly
    0x2213f60: push   rax
    0x2213f61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f66: mov    rdi,rax
    0x2213f69: call   1e96950 <GameCore::Definition::Repository::GetImprovement_ValidBuildUnitDefinitions() const@plt>
    0x2213f6e: pop    rcx
    0x2213f6f: ret
    */
    xp2::unimplemented(0x2213f60);
}

// XP2 pending 0x2213f70
const GameCore::Definition::Improvement_ValidFeatureCollection & GetImprovement_ValidFeatureDefinitions() {
    /* XP2 assembly
    0x2213f70: push   rax
    0x2213f71: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f76: mov    rdi,rax
    0x2213f79: call   1eb7890 <GameCore::Definition::Repository::GetImprovement_ValidFeatureDefinitions() const@plt>
    0x2213f7e: pop    rcx
    0x2213f7f: ret
    */
    xp2::unimplemented(0x2213f70);
}

// XP2 pending 0x2213f80
const GameCore::Definition::Improvement_ValidResourceCollection & GetImprovement_ValidResourceDefinitions() {
    /* XP2 assembly
    0x2213f80: push   rax
    0x2213f81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f86: mov    rdi,rax
    0x2213f89: call   1ec3fe0 <GameCore::Definition::Repository::GetImprovement_ValidResourceDefinitions() const@plt>
    0x2213f8e: pop    rcx
    0x2213f8f: ret
    */
    xp2::unimplemented(0x2213f80);
}

// XP2 pending 0x2213f90
const GameCore::Definition::Improvement_ValidTerrainCollection & GetImprovement_ValidTerrainDefinitions() {
    /* XP2 assembly
    0x2213f90: push   rax
    0x2213f91: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213f96: mov    rdi,rax
    0x2213f99: call   1f398d0 <GameCore::Definition::Repository::GetImprovement_ValidTerrainDefinitions() const@plt>
    0x2213f9e: pop    rcx
    0x2213f9f: ret
    */
    xp2::unimplemented(0x2213f90);
}

// XP2 pending 0x2213fa0
const GameCore::Definition::Improvement_XP2Collection & GetImprovement_XP2Definitions() {
    /* XP2 assembly
    0x2213fa0: push   rax
    0x2213fa1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213fa6: mov    rdi,rax
    0x2213fa9: call   1eb7ac0 <GameCore::Definition::Repository::GetImprovement_XP2Definitions() const@plt>
    0x2213fae: pop    rcx
    0x2213faf: ret
    */
    xp2::unimplemented(0x2213fa0);
}

// XP2 pending 0x2213fb0
const GameCore::Definition::Improvement_YieldChangeCollection & GetImprovement_YieldChangeDefinitions() {
    /* XP2 assembly
    0x2213fb0: push   rax
    0x2213fb1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213fb6: mov    rdi,rax
    0x2213fb9: call   1f4ab00 <GameCore::Definition::Repository::GetImprovement_YieldChangeDefinitions() const@plt>
    0x2213fbe: pop    rcx
    0x2213fbf: ret
    */
    xp2::unimplemented(0x2213fb0);
}

// XP2 pending 0x2213fc0
const GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection & GetImprovement_YieldsOutsideTerritoryDefinitions() {
    /* XP2 assembly
    0x2213fc0: push   rax
    0x2213fc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213fc6: mov    rdi,rax
    0x2213fc9: call   1f2aff0 <GameCore::Definition::Repository::GetImprovement_YieldsOutsideTerritoryDefinitions() const@plt>
    0x2213fce: pop    rcx
    0x2213fcf: ret
    */
    xp2::unimplemented(0x2213fc0);
}

// XP2 pending 0x2213fd0
const GameCore::Definition::KindCollection & GetKindDefinitions() {
    /* XP2 assembly
    0x2213fd0: push   rax
    0x2213fd1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213fd6: mov    rdi,rax
    0x2213fd9: call   1fb02d0 <GameCore::Definition::Repository::GetKindDefinitions() const@plt>
    0x2213fde: pop    rcx
    0x2213fdf: ret
    */
    xp2::unimplemented(0x2213fd0);
}

// XP2 pending 0x2213fe0
const GameCore::Definition::LeaderCollection & GetLeaderDefinitions() {
    /* XP2 assembly
    0x2213fe0: push   rax
    0x2213fe1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213fe6: mov    rdi,rax
    0x2213fe9: call   1f6b7c0 <GameCore::Definition::Repository::GetLeaderDefinitions() const@plt>
    0x2213fee: pop    rcx
    0x2213fef: ret
    */
    xp2::unimplemented(0x2213fe0);
}

// XP2 pending 0x2213ff0
const GameCore::Definition::Leader_XP2Collection & GetLeader_XP2Definitions() {
    /* XP2 assembly
    0x2213ff0: push   rax
    0x2213ff1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2213ff6: mov    rdi,rax
    0x2213ff9: call   1e7e7d0 <GameCore::Definition::Repository::GetLeader_XP2Definitions() const@plt>
    0x2213ffe: pop    rcx
    0x2213fff: ret
    */
    xp2::unimplemented(0x2213ff0);
}

// XP2 pending 0x2214000
const GameCore::Definition::LeaderTraitCollection & GetLeaderTraitDefinitions() {
    /* XP2 assembly
    0x2214000: push   rax
    0x2214001: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214006: mov    rdi,rax
    0x2214009: call   1fa9c80 <GameCore::Definition::Repository::GetLeaderTraitDefinitions() const@plt>
    0x221400e: pop    rcx
    0x221400f: ret
    */
    xp2::unimplemented(0x2214000);
}

// XP2 pending 0x2214010
const GameCore::Definition::LoyaltyLevelCollection & GetLoyaltyLevelDefinitions() {
    /* XP2 assembly
    0x2214010: push   rax
    0x2214011: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214016: mov    rdi,rax
    0x2214019: call   1ed4450 <GameCore::Definition::Repository::GetLoyaltyLevelDefinitions() const@plt>
    0x221401e: pop    rcx
    0x221401f: ret
    */
    xp2::unimplemented(0x2214010);
}

// XP2 pending 0x2214020
const GameCore::Definition::MajorStartingUnitCollection & GetMajorStartingUnitDefinitions() {
    /* XP2 assembly
    0x2214020: push   rax
    0x2214021: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214026: mov    rdi,rax
    0x2214029: call   1fb2e00 <GameCore::Definition::Repository::GetMajorStartingUnitDefinitions() const@plt>
    0x221402e: pop    rcx
    0x221402f: ret
    */
    xp2::unimplemented(0x2214020);
}

// XP2 pending 0x2214030
const GameCore::Definition::MapCollection & GetMapDefinitions() {
    /* XP2 assembly
    0x2214030: push   rax
    0x2214031: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214036: mov    rdi,rax
    0x2214039: call   1f29ba0 <GameCore::Definition::Repository::GetMapDefinitions() const@plt>
    0x221403e: pop    rcx
    0x221403f: ret
    */
    xp2::unimplemented(0x2214030);
}

// XP2 pending 0x2214040
const GameCore::Definition::Map_GreatPersonClassCollection & GetMap_GreatPersonClassDefinitions() {
    /* XP2 assembly
    0x2214040: push   rax
    0x2214041: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214046: mov    rdi,rax
    0x2214049: call   1e93870 <GameCore::Definition::Repository::GetMap_GreatPersonClassDefinitions() const@plt>
    0x221404e: pop    rcx
    0x221404f: ret
    */
    xp2::unimplemented(0x2214040);
}

// XP2 pending 0x2214050
const GameCore::Definition::Map_XP2Collection & GetMap_XP2Definitions() {
    /* XP2 assembly
    0x2214050: push   rax
    0x2214051: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214056: mov    rdi,rax
    0x2214059: call   1ecf9d0 <GameCore::Definition::Repository::GetMap_XP2Definitions() const@plt>
    0x221405e: pop    rcx
    0x221405f: ret
    */
    xp2::unimplemented(0x2214050);
}

// XP2 pending 0x2214060
const GameCore::Definition::MapTemperatureCollection & GetMapTemperatureDefinitions() {
    /* XP2 assembly
    0x2214060: push   rax
    0x2214061: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214066: mov    rdi,rax
    0x2214069: call   1e4e690 <GameCore::Definition::Repository::GetMapTemperatureDefinitions() const@plt>
    0x221406e: pop    rcx
    0x221406f: ret
    */
    xp2::unimplemented(0x2214060);
}

// XP2 pending 0x2214070
const GameCore::Definition::MinorCivBonusCollection & GetMinorCivBonusDefinitions() {
    /* XP2 assembly
    0x2214070: push   rax
    0x2214071: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214076: mov    rdi,rax
    0x2214079: call   1f8f480 <GameCore::Definition::Repository::GetMinorCivBonusDefinitions() const@plt>
    0x221407e: pop    rcx
    0x221407f: ret
    */
    xp2::unimplemented(0x2214070);
}

// XP2 pending 0x2214080
const GameCore::Definition::MomentCollection & GetMomentDefinitions() {
    /* XP2 assembly
    0x2214080: push   rax
    0x2214081: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214086: mov    rdi,rax
    0x2214089: call   1f4acc0 <GameCore::Definition::Repository::GetMomentDefinitions() const@plt>
    0x221408e: pop    rcx
    0x221408f: ret
    */
    xp2::unimplemented(0x2214080);
}

// XP2 pending 0x2214090
const GameCore::Definition::MomentDataTypeCollection & GetMomentDataTypeDefinitions() {
    /* XP2 assembly
    0x2214090: push   rax
    0x2214091: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214096: mov    rdi,rax
    0x2214099: call   1e61a90 <GameCore::Definition::Repository::GetMomentDataTypeDefinitions() const@plt>
    0x221409e: pop    rcx
    0x221409f: ret
    */
    xp2::unimplemented(0x2214090);
}

// XP2 pending 0x22140a0
const GameCore::Definition::MomentIllustrationCollection & GetMomentIllustrationDefinitions() {
    /* XP2 assembly
    0x22140a0: push   rax
    0x22140a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22140a6: mov    rdi,rax
    0x22140a9: call   1eeec50 <GameCore::Definition::Repository::GetMomentIllustrationDefinitions() const@plt>
    0x22140ae: pop    rcx
    0x22140af: ret
    */
    xp2::unimplemented(0x22140a0);
}

// XP2 pending 0x22140b0
const GameCore::Definition::MomentIllustrationTypeCollection & GetMomentIllustrationTypeDefinitions() {
    /* XP2 assembly
    0x22140b0: push   rax
    0x22140b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22140b6: mov    rdi,rax
    0x22140b9: call   1ec37c0 <GameCore::Definition::Repository::GetMomentIllustrationTypeDefinitions() const@plt>
    0x22140be: pop    rcx
    0x22140bf: ret
    */
    xp2::unimplemented(0x22140b0);
}

// XP2 pending 0x22140c0
const GameCore::Definition::MonthCollection & GetMonthDefinitions() {
    /* XP2 assembly
    0x22140c0: push   rax
    0x22140c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22140c6: mov    rdi,rax
    0x22140c9: call   1f8f170 <GameCore::Definition::Repository::GetMonthDefinitions() const@plt>
    0x22140ce: pop    rcx
    0x22140cf: ret
    */
    xp2::unimplemented(0x22140c0);
}

// XP2 pending 0x22140d0
const GameCore::Definition::MutuallyExclusiveBuildingCollection & GetMutuallyExclusiveBuildingDefinitions() {
    /* XP2 assembly
    0x22140d0: push   rax
    0x22140d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22140d6: mov    rdi,rax
    0x22140d9: call   1fb8720 <GameCore::Definition::Repository::GetMutuallyExclusiveBuildingDefinitions() const@plt>
    0x22140de: pop    rcx
    0x22140df: ret
    */
    xp2::unimplemented(0x22140d0);
}

// XP2 pending 0x22140e0
const GameCore::Definition::MutuallyExclusiveDistrictCollection & GetMutuallyExclusiveDistrictDefinitions() {
    /* XP2 assembly
    0x22140e0: push   rax
    0x22140e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22140e6: mov    rdi,rax
    0x22140e9: call   1e259b0 <GameCore::Definition::Repository::GetMutuallyExclusiveDistrictDefinitions() const@plt>
    0x22140ee: pop    rcx
    0x22140ef: ret
    */
    xp2::unimplemented(0x22140e0);
}

// XP2 pending 0x22140f0
const GameCore::Definition::NamedDesertCollection & GetNamedDesertDefinitions() {
    /* XP2 assembly
    0x22140f0: push   rax
    0x22140f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22140f6: mov    rdi,rax
    0x22140f9: call   1f08ef0 <GameCore::Definition::Repository::GetNamedDesertDefinitions() const@plt>
    0x22140fe: pop    rcx
    0x22140ff: ret
    */
    xp2::unimplemented(0x22140f0);
}

// XP2 pending 0x2214100
const GameCore::Definition::NamedDesertCivilizationCollection & GetNamedDesertCivilizationDefinitions() {
    /* XP2 assembly
    0x2214100: push   rax
    0x2214101: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214106: mov    rdi,rax
    0x2214109: call   1f3dfc0 <GameCore::Definition::Repository::GetNamedDesertCivilizationDefinitions() const@plt>
    0x221410e: pop    rcx
    0x221410f: ret
    */
    xp2::unimplemented(0x2214100);
}

// XP2 pending 0x2214110
const GameCore::Definition::NamedLakeCollection & GetNamedLakeDefinitions() {
    /* XP2 assembly
    0x2214110: push   rax
    0x2214111: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214116: mov    rdi,rax
    0x2214119: call   1f6aa10 <GameCore::Definition::Repository::GetNamedLakeDefinitions() const@plt>
    0x221411e: pop    rcx
    0x221411f: ret
    */
    xp2::unimplemented(0x2214110);
}

// XP2 pending 0x2214120
const GameCore::Definition::NamedLakeCivilizationCollection & GetNamedLakeCivilizationDefinitions() {
    /* XP2 assembly
    0x2214120: push   rax
    0x2214121: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214126: mov    rdi,rax
    0x2214129: call   1e720e0 <GameCore::Definition::Repository::GetNamedLakeCivilizationDefinitions() const@plt>
    0x221412e: pop    rcx
    0x221412f: ret
    */
    xp2::unimplemented(0x2214120);
}

// XP2 pending 0x2214130
const GameCore::Definition::NamedMountainCollection & GetNamedMountainDefinitions() {
    /* XP2 assembly
    0x2214130: push   rax
    0x2214131: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214136: mov    rdi,rax
    0x2214139: call   1f4ffc0 <GameCore::Definition::Repository::GetNamedMountainDefinitions() const@plt>
    0x221413e: pop    rcx
    0x221413f: ret
    */
    xp2::unimplemented(0x2214130);
}

// XP2 pending 0x2214140
const GameCore::Definition::NamedMountainCivilizationCollection & GetNamedMountainCivilizationDefinitions() {
    /* XP2 assembly
    0x2214140: push   rax
    0x2214141: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214146: mov    rdi,rax
    0x2214149: call   1e107d0 <GameCore::Definition::Repository::GetNamedMountainCivilizationDefinitions() const@plt>
    0x221414e: pop    rcx
    0x221414f: ret
    */
    xp2::unimplemented(0x2214140);
}

// XP2 pending 0x2214150
const GameCore::Definition::NamedOceanCollection & GetNamedOceanDefinitions() {
    /* XP2 assembly
    0x2214150: push   rax
    0x2214151: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214156: mov    rdi,rax
    0x2214159: call   1eed630 <GameCore::Definition::Repository::GetNamedOceanDefinitions() const@plt>
    0x221415e: pop    rcx
    0x221415f: ret
    */
    xp2::unimplemented(0x2214150);
}

// XP2 pending 0x2214160
const GameCore::Definition::NamedOceanCivilizationCollection & GetNamedOceanCivilizationDefinitions() {
    /* XP2 assembly
    0x2214160: push   rax
    0x2214161: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214166: mov    rdi,rax
    0x2214169: call   1e831b0 <GameCore::Definition::Repository::GetNamedOceanCivilizationDefinitions() const@plt>
    0x221416e: pop    rcx
    0x221416f: ret
    */
    xp2::unimplemented(0x2214160);
}

// XP2 pending 0x2214170
const GameCore::Definition::NamedRiverCollection & GetNamedRiverDefinitions() {
    /* XP2 assembly
    0x2214170: push   rax
    0x2214171: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214176: mov    rdi,rax
    0x2214179: call   1e0c710 <GameCore::Definition::Repository::GetNamedRiverDefinitions() const@plt>
    0x221417e: pop    rcx
    0x221417f: ret
    */
    xp2::unimplemented(0x2214170);
}

// XP2 pending 0x2214180
const GameCore::Definition::NamedRiverCivilizationCollection & GetNamedRiverCivilizationDefinitions() {
    /* XP2 assembly
    0x2214180: push   rax
    0x2214181: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214186: mov    rdi,rax
    0x2214189: call   1f8acf0 <GameCore::Definition::Repository::GetNamedRiverCivilizationDefinitions() const@plt>
    0x221418e: pop    rcx
    0x221418f: ret
    */
    xp2::unimplemented(0x2214180);
}

// XP2 pending 0x2214190
const GameCore::Definition::NamedSeaCollection & GetNamedSeaDefinitions() {
    /* XP2 assembly
    0x2214190: push   rax
    0x2214191: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214196: mov    rdi,rax
    0x2214199: call   1e04440 <GameCore::Definition::Repository::GetNamedSeaDefinitions() const@plt>
    0x221419e: pop    rcx
    0x221419f: ret
    */
    xp2::unimplemented(0x2214190);
}

// XP2 pending 0x22141a0
const GameCore::Definition::NamedSeaCivilizationCollection & GetNamedSeaCivilizationDefinitions() {
    /* XP2 assembly
    0x22141a0: push   rax
    0x22141a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22141a6: mov    rdi,rax
    0x22141a9: call   1e9fc00 <GameCore::Definition::Repository::GetNamedSeaCivilizationDefinitions() const@plt>
    0x22141ae: pop    rcx
    0x22141af: ret
    */
    xp2::unimplemented(0x22141a0);
}

// XP2 pending 0x22141b0
const GameCore::Definition::NamedVolcanoCollection & GetNamedVolcanoDefinitions() {
    /* XP2 assembly
    0x22141b0: push   rax
    0x22141b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22141b6: mov    rdi,rax
    0x22141b9: call   1f8ba20 <GameCore::Definition::Repository::GetNamedVolcanoDefinitions() const@plt>
    0x22141be: pop    rcx
    0x22141bf: ret
    */
    xp2::unimplemented(0x22141b0);
}

// XP2 pending 0x22141c0
const GameCore::Definition::NamedVolcanoCivilizationCollection & GetNamedVolcanoCivilizationDefinitions() {
    /* XP2 assembly
    0x22141c0: push   rax
    0x22141c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22141c6: mov    rdi,rax
    0x22141c9: call   1ee3f30 <GameCore::Definition::Repository::GetNamedVolcanoCivilizationDefinitions() const@plt>
    0x22141ce: pop    rcx
    0x22141cf: ret
    */
    xp2::unimplemented(0x22141c0);
}

// XP2 pending 0x22141d0
const GameCore::Definition::NodeDefinitionCollection & GetNodeDefinitionDefinitions() {
    /* XP2 assembly
    0x22141d0: push   rax
    0x22141d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22141d6: mov    rdi,rax
    0x22141d9: call   1f3a7f0 <GameCore::Definition::Repository::GetNodeDefinitionDefinitions() const@plt>
    0x22141de: pop    rcx
    0x22141df: ret
    */
    xp2::unimplemented(0x22141d0);
}

// XP2 pending 0x22141e0
const GameCore::Definition::NotificationCollection & GetNotificationDefinitions() {
    /* XP2 assembly
    0x22141e0: push   rax
    0x22141e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22141e6: mov    rdi,rax
    0x22141e9: call   1e708b0 <GameCore::Definition::Repository::GetNotificationDefinitions() const@plt>
    0x22141ee: pop    rcx
    0x22141ef: ret
    */
    xp2::unimplemented(0x22141e0);
}

// XP2 pending 0x22141f0
const GameCore::Definition::ObsoletePolicyCollection & GetObsoletePolicyDefinitions() {
    /* XP2 assembly
    0x22141f0: push   rax
    0x22141f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22141f6: mov    rdi,rax
    0x22141f9: call   1e70420 <GameCore::Definition::Repository::GetObsoletePolicyDefinitions() const@plt>
    0x22141fe: pop    rcx
    0x22141ff: ret
    */
    xp2::unimplemented(0x22141f0);
}

// XP2 pending 0x2214200
const GameCore::Definition::PlotEvalConditionCollection & GetPlotEvalConditionDefinitions() {
    /* XP2 assembly
    0x2214200: push   rax
    0x2214201: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214206: mov    rdi,rax
    0x2214209: call   1fb1ca0 <GameCore::Definition::Repository::GetPlotEvalConditionDefinitions() const@plt>
    0x221420e: pop    rcx
    0x221420f: ret
    */
    xp2::unimplemented(0x2214200);
}

// XP2 pending 0x2214210
const GameCore::Definition::PolicyCollection & GetPolicyDefinitions() {
    /* XP2 assembly
    0x2214210: push   rax
    0x2214211: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214216: mov    rdi,rax
    0x2214219: call   1f14950 <GameCore::Definition::Repository::GetPolicyDefinitions() const@plt>
    0x221421e: pop    rcx
    0x221421f: ret
    */
    xp2::unimplemented(0x2214210);
}

// XP2 pending 0x2214220
const GameCore::Definition::Policy_GovernmentExclusive_XP2Collection & GetPolicy_GovernmentExclusive_XP2Definitions() {
    /* XP2 assembly
    0x2214220: push   rax
    0x2214221: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214226: mov    rdi,rax
    0x2214229: call   1e2ee60 <GameCore::Definition::Repository::GetPolicy_GovernmentExclusive_XP2Definitions() const@plt>
    0x221422e: pop    rcx
    0x221422f: ret
    */
    xp2::unimplemented(0x2214220);
}

// XP2 pending 0x2214230
const GameCore::Definition::Policy_XP1Collection & GetPolicy_XP1Definitions() {
    /* XP2 assembly
    0x2214230: push   rax
    0x2214231: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214236: mov    rdi,rax
    0x2214239: call   1f06980 <GameCore::Definition::Repository::GetPolicy_XP1Definitions() const@plt>
    0x221423e: pop    rcx
    0x221423f: ret
    */
    xp2::unimplemented(0x2214230);
}

// XP2 pending 0x2214240
const GameCore::Definition::PolicyModifierCollection & GetPolicyModifierDefinitions() {
    /* XP2 assembly
    0x2214240: push   rax
    0x2214241: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214246: mov    rdi,rax
    0x2214249: call   1f7fc20 <GameCore::Definition::Repository::GetPolicyModifierDefinitions() const@plt>
    0x221424e: pop    rcx
    0x221424f: ret
    */
    xp2::unimplemented(0x2214240);
}

// XP2 pending 0x2214250
const GameCore::Definition::PrevailingWindCollection & GetPrevailingWindDefinitions() {
    /* XP2 assembly
    0x2214250: push   rax
    0x2214251: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214256: mov    rdi,rax
    0x2214259: call   1f63d30 <GameCore::Definition::Repository::GetPrevailingWindDefinitions() const@plt>
    0x221425e: pop    rcx
    0x221425f: ret
    */
    xp2::unimplemented(0x2214250);
}

// XP2 pending 0x2214260
const GameCore::Definition::ProjectCollection & GetProjectDefinitions() {
    /* XP2 assembly
    0x2214260: push   rax
    0x2214261: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214266: mov    rdi,rax
    0x2214269: call   1efffc0 <GameCore::Definition::Repository::GetProjectDefinitions() const@plt>
    0x221426e: pop    rcx
    0x221426f: ret
    */
    xp2::unimplemented(0x2214260);
}

// XP2 pending 0x2214270
const GameCore::Definition::Project_BuildingCostCollection & GetProject_BuildingCostDefinitions() {
    /* XP2 assembly
    0x2214270: push   rax
    0x2214271: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214276: mov    rdi,rax
    0x2214279: call   1f4f8d0 <GameCore::Definition::Repository::GetProject_BuildingCostDefinitions() const@plt>
    0x221427e: pop    rcx
    0x221427f: ret
    */
    xp2::unimplemented(0x2214270);
}

// XP2 pending 0x2214280
const GameCore::Definition::Project_GreatPersonPointCollection & GetProject_GreatPersonPointDefinitions() {
    /* XP2 assembly
    0x2214280: push   rax
    0x2214281: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214286: mov    rdi,rax
    0x2214289: call   1f2da60 <GameCore::Definition::Repository::GetProject_GreatPersonPointDefinitions() const@plt>
    0x221428e: pop    rcx
    0x221428f: ret
    */
    xp2::unimplemented(0x2214280);
}

// XP2 pending 0x2214290
const GameCore::Definition::Project_MODECollection & GetProject_MODEDefinitions() {
    /* XP2 assembly
    0x2214290: push   rax
    0x2214291: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214296: mov    rdi,rax
    0x2214299: call   1e89c80 <GameCore::Definition::Repository::GetProject_MODEDefinitions() const@plt>
    0x221429e: pop    rcx
    0x221429f: ret
    */
    xp2::unimplemented(0x2214290);
}

// XP2 pending 0x22142a0
const GameCore::Definition::Project_ResourceCostCollection & GetProject_ResourceCostDefinitions() {
    /* XP2 assembly
    0x22142a0: push   rax
    0x22142a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22142a6: mov    rdi,rax
    0x22142a9: call   1e92a90 <GameCore::Definition::Repository::GetProject_ResourceCostDefinitions() const@plt>
    0x22142ae: pop    rcx
    0x22142af: ret
    */
    xp2::unimplemented(0x22142a0);
}

// XP2 pending 0x22142b0
const GameCore::Definition::Project_XP1Collection & GetProject_XP1Definitions() {
    /* XP2 assembly
    0x22142b0: push   rax
    0x22142b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22142b6: mov    rdi,rax
    0x22142b9: call   1edc7f0 <GameCore::Definition::Repository::GetProject_XP1Definitions() const@plt>
    0x22142be: pop    rcx
    0x22142bf: ret
    */
    xp2::unimplemented(0x22142b0);
}

// XP2 pending 0x22142c0
const GameCore::Definition::Project_XP2Collection & GetProject_XP2Definitions() {
    /* XP2 assembly
    0x22142c0: push   rax
    0x22142c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22142c6: mov    rdi,rax
    0x22142c9: call   1f3d130 <GameCore::Definition::Repository::GetProject_XP2Definitions() const@plt>
    0x22142ce: pop    rcx
    0x22142cf: ret
    */
    xp2::unimplemented(0x22142c0);
}

// XP2 pending 0x22142d0
const GameCore::Definition::Project_YieldConversionCollection & GetProject_YieldConversionDefinitions() {
    /* XP2 assembly
    0x22142d0: push   rax
    0x22142d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22142d6: mov    rdi,rax
    0x22142d9: call   1f24550 <GameCore::Definition::Repository::GetProject_YieldConversionDefinitions() const@plt>
    0x22142de: pop    rcx
    0x22142df: ret
    */
    xp2::unimplemented(0x22142d0);
}

// XP2 pending 0x22142e0
const GameCore::Definition::ProjectPrereqCollection & GetProjectPrereqDefinitions() {
    /* XP2 assembly
    0x22142e0: push   rax
    0x22142e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22142e6: mov    rdi,rax
    0x22142e9: call   1eb5890 <GameCore::Definition::Repository::GetProjectPrereqDefinitions() const@plt>
    0x22142ee: pop    rcx
    0x22142ef: ret
    */
    xp2::unimplemented(0x22142e0);
}

// XP2 pending 0x22142f0
const GameCore::Definition::ProposalBlockerCollection & GetProposalBlockerDefinitions() {
    /* XP2 assembly
    0x22142f0: push   rax
    0x22142f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22142f6: mov    rdi,rax
    0x22142f9: call   1ec6720 <GameCore::Definition::Repository::GetProposalBlockerDefinitions() const@plt>
    0x22142fe: pop    rcx
    0x22142ff: ret
    */
    xp2::unimplemented(0x22142f0);
}

// XP2 pending 0x2214300
const GameCore::Definition::ProposalTypeCollection & GetProposalTypeDefinitions() {
    /* XP2 assembly
    0x2214300: push   rax
    0x2214301: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214306: mov    rdi,rax
    0x2214309: call   1e81630 <GameCore::Definition::Repository::GetProposalTypeDefinitions() const@plt>
    0x221430e: pop    rcx
    0x221430f: ret
    */
    xp2::unimplemented(0x2214300);
}

// XP2 pending 0x2214310
const GameCore::Definition::PseudoYieldCollection & GetPseudoYieldDefinitions() {
    /* XP2 assembly
    0x2214310: push   rax
    0x2214311: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214316: mov    rdi,rax
    0x2214319: call   1f826a0 <GameCore::Definition::Repository::GetPseudoYieldDefinitions() const@plt>
    0x221431e: pop    rcx
    0x221431f: ret
    */
    xp2::unimplemented(0x2214310);
}

// XP2 pending 0x2214320
const GameCore::Definition::QuestCollection & GetQuestDefinitions() {
    /* XP2 assembly
    0x2214320: push   rax
    0x2214321: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214326: mov    rdi,rax
    0x2214329: call   1f412d0 <GameCore::Definition::Repository::GetQuestDefinitions() const@plt>
    0x221432e: pop    rcx
    0x221432f: ret
    */
    xp2::unimplemented(0x2214320);
}

// XP2 pending 0x2214330
const GameCore::Definition::RandomAgendaCollection & GetRandomAgendaDefinitions() {
    /* XP2 assembly
    0x2214330: push   rax
    0x2214331: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214336: mov    rdi,rax
    0x2214339: call   1e94aa0 <GameCore::Definition::Repository::GetRandomAgendaDefinitions() const@plt>
    0x221433e: pop    rcx
    0x221433f: ret
    */
    xp2::unimplemented(0x2214330);
}

// XP2 pending 0x2214340
const GameCore::Definition::RandomAgenda_XP2Collection & GetRandomAgenda_XP2Definitions() {
    /* XP2 assembly
    0x2214340: push   rax
    0x2214341: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214346: mov    rdi,rax
    0x2214349: call   1f5f820 <GameCore::Definition::Repository::GetRandomAgenda_XP2Definitions() const@plt>
    0x221434e: pop    rcx
    0x221434f: ret
    */
    xp2::unimplemented(0x2214340);
}

// XP2 pending 0x2214350
const GameCore::Definition::RandomAgendaCivicTagCollection & GetRandomAgendaCivicTagDefinitions() {
    /* XP2 assembly
    0x2214350: push   rax
    0x2214351: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214356: mov    rdi,rax
    0x2214359: call   1e4c850 <GameCore::Definition::Repository::GetRandomAgendaCivicTagDefinitions() const@plt>
    0x221435e: pop    rcx
    0x221435f: ret
    */
    xp2::unimplemented(0x2214350);
}

// XP2 pending 0x2214360
const GameCore::Definition::RandomAgendaEraTagCollection & GetRandomAgendaEraTagDefinitions() {
    /* XP2 assembly
    0x2214360: push   rax
    0x2214361: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214366: mov    rdi,rax
    0x2214369: call   1e3c880 <GameCore::Definition::Repository::GetRandomAgendaEraTagDefinitions() const@plt>
    0x221436e: pop    rcx
    0x221436f: ret
    */
    xp2::unimplemented(0x2214360);
}

// XP2 pending 0x2214370
const GameCore::Definition::RandomAgendaForCivicCollection & GetRandomAgendaForCivicDefinitions() {
    /* XP2 assembly
    0x2214370: push   rax
    0x2214371: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214376: mov    rdi,rax
    0x2214379: call   1e0b3e0 <GameCore::Definition::Repository::GetRandomAgendaForCivicDefinitions() const@plt>
    0x221437e: pop    rcx
    0x221437f: ret
    */
    xp2::unimplemented(0x2214370);
}

// XP2 pending 0x2214380
const GameCore::Definition::RandomAgendaInEraCollection & GetRandomAgendaInEraDefinitions() {
    /* XP2 assembly
    0x2214380: push   rax
    0x2214381: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214386: mov    rdi,rax
    0x2214389: call   1f94150 <GameCore::Definition::Repository::GetRandomAgendaInEraDefinitions() const@plt>
    0x221438e: pop    rcx
    0x221438f: ret
    */
    xp2::unimplemented(0x2214380);
}

// XP2 pending 0x2214390
const GameCore::Definition::RandomEventCollection & GetRandomEventDefinitions() {
    /* XP2 assembly
    0x2214390: push   rax
    0x2214391: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214396: mov    rdi,rax
    0x2214399: call   1e1b300 <GameCore::Definition::Repository::GetRandomEventDefinitions() const@plt>
    0x221439e: pop    rcx
    0x221439f: ret
    */
    xp2::unimplemented(0x2214390);
}

// XP2 pending 0x22143a0
const GameCore::Definition::RandomEvent_DamageCollection & GetRandomEvent_DamageDefinitions() {
    /* XP2 assembly
    0x22143a0: push   rax
    0x22143a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22143a6: mov    rdi,rax
    0x22143a9: call   1e36fc0 <GameCore::Definition::Repository::GetRandomEvent_DamageDefinitions() const@plt>
    0x22143ae: pop    rcx
    0x22143af: ret
    */
    xp2::unimplemented(0x22143a0);
}

// XP2 pending 0x22143b0
const GameCore::Definition::RandomEvent_DamagedUnitCollection & GetRandomEvent_DamagedUnitDefinitions() {
    /* XP2 assembly
    0x22143b0: push   rax
    0x22143b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22143b6: mov    rdi,rax
    0x22143b9: call   1e01b10 <GameCore::Definition::Repository::GetRandomEvent_DamagedUnitDefinitions() const@plt>
    0x22143be: pop    rcx
    0x22143bf: ret
    */
    xp2::unimplemented(0x22143b0);
}

// XP2 pending 0x22143c0
const GameCore::Definition::RandomEvent_FeatureCollection & GetRandomEvent_FeatureDefinitions() {
    /* XP2 assembly
    0x22143c0: push   rax
    0x22143c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22143c6: mov    rdi,rax
    0x22143c9: call   1ec5d90 <GameCore::Definition::Repository::GetRandomEvent_FeatureDefinitions() const@plt>
    0x22143ce: pop    rcx
    0x22143cf: ret
    */
    xp2::unimplemented(0x22143c0);
}

// XP2 pending 0x22143d0
const GameCore::Definition::RandomEvent_FrequencyCollection & GetRandomEvent_FrequencyDefinitions() {
    /* XP2 assembly
    0x22143d0: push   rax
    0x22143d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22143d6: mov    rdi,rax
    0x22143d9: call   1f3e310 <GameCore::Definition::Repository::GetRandomEvent_FrequencyDefinitions() const@plt>
    0x22143de: pop    rcx
    0x22143df: ret
    */
    xp2::unimplemented(0x22143d0);
}

// XP2 pending 0x22143e0
const GameCore::Definition::RandomEvent_ImprovementPlacementCollection & GetRandomEvent_ImprovementPlacementDefinitions() {
    /* XP2 assembly
    0x22143e0: push   rax
    0x22143e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22143e6: mov    rdi,rax
    0x22143e9: call   1ec5a70 <GameCore::Definition::Repository::GetRandomEvent_ImprovementPlacementDefinitions() const@plt>
    0x22143ee: pop    rcx
    0x22143ef: ret
    */
    xp2::unimplemented(0x22143e0);
}

// XP2 pending 0x22143f0
const GameCore::Definition::RandomEvent_NotificationCollection & GetRandomEvent_NotificationDefinitions() {
    /* XP2 assembly
    0x22143f0: push   rax
    0x22143f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22143f6: mov    rdi,rax
    0x22143f9: call   1fa4800 <GameCore::Definition::Repository::GetRandomEvent_NotificationDefinitions() const@plt>
    0x22143fe: pop    rcx
    0x22143ff: ret
    */
    xp2::unimplemented(0x22143f0);
}

// XP2 pending 0x2214400
const GameCore::Definition::RandomEvent_PillagedBuildingCollection & GetRandomEvent_PillagedBuildingDefinitions() {
    /* XP2 assembly
    0x2214400: push   rax
    0x2214401: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214406: mov    rdi,rax
    0x2214409: call   1fa1d70 <GameCore::Definition::Repository::GetRandomEvent_PillagedBuildingDefinitions() const@plt>
    0x221440e: pop    rcx
    0x221440f: ret
    */
    xp2::unimplemented(0x2214400);
}

// XP2 pending 0x2214410
const GameCore::Definition::RandomEvent_PillagedDistrictCollection & GetRandomEvent_PillagedDistrictDefinitions() {
    /* XP2 assembly
    0x2214410: push   rax
    0x2214411: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214416: mov    rdi,rax
    0x2214419: call   1f9d360 <GameCore::Definition::Repository::GetRandomEvent_PillagedDistrictDefinitions() const@plt>
    0x221441e: pop    rcx
    0x221441f: ret
    */
    xp2::unimplemented(0x2214410);
}

// XP2 pending 0x2214420
const GameCore::Definition::RandomEvent_PillagedImprovementCollection & GetRandomEvent_PillagedImprovementDefinitions() {
    /* XP2 assembly
    0x2214420: push   rax
    0x2214421: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214426: mov    rdi,rax
    0x2214429: call   1e4a440 <GameCore::Definition::Repository::GetRandomEvent_PillagedImprovementDefinitions() const@plt>
    0x221442e: pop    rcx
    0x221442f: ret
    */
    xp2::unimplemented(0x2214420);
}

// XP2 pending 0x2214430
const GameCore::Definition::RandomEvent_TerrainCollection & GetRandomEvent_TerrainDefinitions() {
    /* XP2 assembly
    0x2214430: push   rax
    0x2214431: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214436: mov    rdi,rax
    0x2214439: call   1f447c0 <GameCore::Definition::Repository::GetRandomEvent_TerrainDefinitions() const@plt>
    0x221443e: pop    rcx
    0x221443f: ret
    */
    xp2::unimplemented(0x2214430);
}

// XP2 pending 0x2214440
const GameCore::Definition::RandomEvent_YieldCollection & GetRandomEvent_YieldDefinitions() {
    /* XP2 assembly
    0x2214440: push   rax
    0x2214441: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214446: mov    rdi,rax
    0x2214449: call   1f62900 <GameCore::Definition::Repository::GetRandomEvent_YieldDefinitions() const@plt>
    0x221444e: pop    rcx
    0x221444f: ret
    */
    xp2::unimplemented(0x2214440);
}

// XP2 pending 0x2214450
const GameCore::Definition::RealismSettingCollection & GetRealismSettingDefinitions() {
    /* XP2 assembly
    0x2214450: push   rax
    0x2214451: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214456: mov    rdi,rax
    0x2214459: call   1eebb30 <GameCore::Definition::Repository::GetRealismSettingDefinitions() const@plt>
    0x221445e: pop    rcx
    0x221445f: ret
    */
    xp2::unimplemented(0x2214450);
}

// XP2 pending 0x2214460
const GameCore::Definition::ReligionCollection & GetReligionDefinitions() {
    /* XP2 assembly
    0x2214460: push   rax
    0x2214461: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214466: mov    rdi,rax
    0x2214469: call   1e8c930 <GameCore::Definition::Repository::GetReligionDefinitions() const@plt>
    0x221446e: pop    rcx
    0x221446f: ret
    */
    xp2::unimplemented(0x2214460);
}

// XP2 pending 0x2214470
const GameCore::Definition::ResolutionCollection & GetResolutionDefinitions() {
    /* XP2 assembly
    0x2214470: push   rax
    0x2214471: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214476: mov    rdi,rax
    0x2214479: call   1eb1450 <GameCore::Definition::Repository::GetResolutionDefinitions() const@plt>
    0x221447e: pop    rcx
    0x221447f: ret
    */
    xp2::unimplemented(0x2214470);
}

// XP2 pending 0x2214480
const GameCore::Definition::ResolutionEffectCollection & GetResolutionEffectDefinitions() {
    /* XP2 assembly
    0x2214480: push   rax
    0x2214481: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214486: mov    rdi,rax
    0x2214489: call   1efc170 <GameCore::Definition::Repository::GetResolutionEffectDefinitions() const@plt>
    0x221448e: pop    rcx
    0x221448f: ret
    */
    xp2::unimplemented(0x2214480);
}

// XP2 pending 0x2214490
const GameCore::Definition::Resource_ConditionCollection & GetResource_ConditionDefinitions() {
    /* XP2 assembly
    0x2214490: push   rax
    0x2214491: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214496: mov    rdi,rax
    0x2214499: call   1ec5c30 <GameCore::Definition::Repository::GetResource_ConditionDefinitions() const@plt>
    0x221449e: pop    rcx
    0x221449f: ret
    */
    xp2::unimplemented(0x2214490);
}

// XP2 pending 0x22144a0
const GameCore::Definition::Resource_ConsumptionCollection & GetResource_ConsumptionDefinitions() {
    /* XP2 assembly
    0x22144a0: push   rax
    0x22144a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22144a6: mov    rdi,rax
    0x22144a9: call   1f34140 <GameCore::Definition::Repository::GetResource_ConsumptionDefinitions() const@plt>
    0x22144ae: pop    rcx
    0x22144af: ret
    */
    xp2::unimplemented(0x22144a0);
}

// XP2 pending 0x22144b0
const GameCore::Definition::Resource_DistributionCollection & GetResource_DistributionDefinitions() {
    /* XP2 assembly
    0x22144b0: push   rax
    0x22144b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22144b6: mov    rdi,rax
    0x22144b9: call   1eed170 <GameCore::Definition::Repository::GetResource_DistributionDefinitions() const@plt>
    0x22144be: pop    rcx
    0x22144bf: ret
    */
    xp2::unimplemented(0x22144b0);
}

// XP2 pending 0x22144c0
const GameCore::Definition::Resource_HarvestCollection & GetResource_HarvestDefinitions() {
    /* XP2 assembly
    0x22144c0: push   rax
    0x22144c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22144c6: mov    rdi,rax
    0x22144c9: call   1faaa40 <GameCore::Definition::Repository::GetResource_HarvestDefinitions() const@plt>
    0x22144ce: pop    rcx
    0x22144cf: ret
    */
    xp2::unimplemented(0x22144c0);
}

// XP2 pending 0x22144d0
const GameCore::Definition::Resource_SeaLuxuryCollection & GetResource_SeaLuxuryDefinitions() {
    /* XP2 assembly
    0x22144d0: push   rax
    0x22144d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22144d6: mov    rdi,rax
    0x22144d9: call   1ecdbb0 <GameCore::Definition::Repository::GetResource_SeaLuxuryDefinitions() const@plt>
    0x22144de: pop    rcx
    0x22144df: ret
    */
    xp2::unimplemented(0x22144d0);
}

// XP2 pending 0x22144e0
const GameCore::Definition::Resource_SeaStrategicCollection & GetResource_SeaStrategicDefinitions() {
    /* XP2 assembly
    0x22144e0: push   rax
    0x22144e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22144e6: mov    rdi,rax
    0x22144e9: call   1fb39c0 <GameCore::Definition::Repository::GetResource_SeaStrategicDefinitions() const@plt>
    0x22144ee: pop    rcx
    0x22144ef: ret
    */
    xp2::unimplemented(0x22144e0);
}

// XP2 pending 0x22144f0
const GameCore::Definition::Resource_TradeRouteYieldCollection & GetResource_TradeRouteYieldDefinitions() {
    /* XP2 assembly
    0x22144f0: push   rax
    0x22144f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22144f6: mov    rdi,rax
    0x22144f9: call   1e85520 <GameCore::Definition::Repository::GetResource_TradeRouteYieldDefinitions() const@plt>
    0x22144fe: pop    rcx
    0x22144ff: ret
    */
    xp2::unimplemented(0x22144f0);
}

// XP2 pending 0x2214500
const GameCore::Definition::Resource_ValidFeatureCollection & GetResource_ValidFeatureDefinitions() {
    /* XP2 assembly
    0x2214500: push   rax
    0x2214501: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214506: mov    rdi,rax
    0x2214509: call   1ee2a10 <GameCore::Definition::Repository::GetResource_ValidFeatureDefinitions() const@plt>
    0x221450e: pop    rcx
    0x221450f: ret
    */
    xp2::unimplemented(0x2214500);
}

// XP2 pending 0x2214510
const GameCore::Definition::Resource_YieldChangeCollection & GetResource_YieldChangeDefinitions() {
    /* XP2 assembly
    0x2214510: push   rax
    0x2214511: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214516: mov    rdi,rax
    0x2214519: call   1e4ee70 <GameCore::Definition::Repository::GetResource_YieldChangeDefinitions() const@plt>
    0x221451e: pop    rcx
    0x221451f: ret
    */
    xp2::unimplemented(0x2214510);
}

// XP2 pending 0x2214530
const GameCore::Definition::ResourceIndustryCollection & GetResourceIndustryDefinitions() {
    /* XP2 assembly
    0x2214530: push   rax
    0x2214531: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214536: mov    rdi,rax
    0x2214539: call   1ebb020 <GameCore::Definition::Repository::GetResourceIndustryDefinitions() const@plt>
    0x221453e: pop    rcx
    0x221453f: ret
    */
    xp2::unimplemented(0x2214530);
}

// XP2 pending 0x2214540
const GameCore::Definition::RouteCollection & GetRouteDefinitions() {
    /* XP2 assembly
    0x2214540: push   rax
    0x2214541: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214546: mov    rdi,rax
    0x2214549: call   1e2edd0 <GameCore::Definition::Repository::GetRouteDefinitions() const@plt>
    0x221454e: pop    rcx
    0x221454f: ret
    */
    xp2::unimplemented(0x2214540);
}

// XP2 pending 0x2214550
const GameCore::Definition::Route_ResourceCostCollection & GetRoute_ResourceCostDefinitions() {
    /* XP2 assembly
    0x2214550: push   rax
    0x2214551: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214556: mov    rdi,rax
    0x2214559: call   1e2d3e0 <GameCore::Definition::Repository::GetRoute_ResourceCostDefinitions() const@plt>
    0x221455e: pop    rcx
    0x221455f: ret
    */
    xp2::unimplemented(0x2214550);
}

// XP2 pending 0x2214560
const GameCore::Definition::Route_ValidBuildUnitCollection & GetRoute_ValidBuildUnitDefinitions() {
    /* XP2 assembly
    0x2214560: push   rax
    0x2214561: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214566: mov    rdi,rax
    0x2214569: call   1eda6a0 <GameCore::Definition::Repository::GetRoute_ValidBuildUnitDefinitions() const@plt>
    0x221456e: pop    rcx
    0x221456f: ret
    */
    xp2::unimplemented(0x2214560);
}

// XP2 pending 0x2214570
const GameCore::Definition::Route_XP2Collection & GetRoute_XP2Definitions() {
    /* XP2 assembly
    0x2214570: push   rax
    0x2214571: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214576: mov    rdi,rax
    0x2214579: call   1e20070 <GameCore::Definition::Repository::GetRoute_XP2Definitions() const@plt>
    0x221457e: pop    rcx
    0x221457f: ret
    */
    xp2::unimplemented(0x2214570);
}

// XP2 pending 0x2214580
const GameCore::Definition::SavingTypeCollection & GetSavingTypeDefinitions() {
    /* XP2 assembly
    0x2214580: push   rax
    0x2214581: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214586: mov    rdi,rax
    0x2214589: call   1f69600 <GameCore::Definition::Repository::GetSavingTypeDefinitions() const@plt>
    0x221458e: pop    rcx
    0x221458f: ret
    */
    xp2::unimplemented(0x2214580);
}

// XP2 pending 0x2214590
const GameCore::Definition::ScenarioSpecificCommandCollection & GetScenarioSpecificCommandDefinitions() {
    /* XP2 assembly
    0x2214590: push   rax
    0x2214591: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214596: mov    rdi,rax
    0x2214599: call   1e11500 <GameCore::Definition::Repository::GetScenarioSpecificCommandDefinitions() const@plt>
    0x221459e: pop    rcx
    0x221459f: ret
    */
    xp2::unimplemented(0x2214590);
}

// XP2 pending 0x22145a0
const GameCore::Definition::ScoringCategoryCollection & GetScoringCategoryDefinitions() {
    /* XP2 assembly
    0x22145a0: push   rax
    0x22145a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22145a6: mov    rdi,rax
    0x22145a9: call   1f0eee0 <GameCore::Definition::Repository::GetScoringCategoryDefinitions() const@plt>
    0x22145ae: pop    rcx
    0x22145af: ret
    */
    xp2::unimplemented(0x22145a0);
}

// XP2 pending 0x22145b0
const GameCore::Definition::ScoringLineItemCollection & GetScoringLineItemDefinitions() {
    /* XP2 assembly
    0x22145b0: push   rax
    0x22145b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22145b6: mov    rdi,rax
    0x22145b9: call   1e56ea0 <GameCore::Definition::Repository::GetScoringLineItemDefinitions() const@plt>
    0x22145be: pop    rcx
    0x22145bf: ret
    */
    xp2::unimplemented(0x22145b0);
}

// XP2 pending 0x22145c0
const GameCore::Definition::SeasonCollection & GetSeasonDefinitions() {
    /* XP2 assembly
    0x22145c0: push   rax
    0x22145c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22145c6: mov    rdi,rax
    0x22145c9: call   1ec18a0 <GameCore::Definition::Repository::GetSeasonDefinitions() const@plt>
    0x22145ce: pop    rcx
    0x22145cf: ret
    */
    xp2::unimplemented(0x22145c0);
}

// XP2 pending 0x22145e0
const GameCore::Definition::SettlementPreferenceCollection & GetSettlementPreferenceDefinitions() {
    /* XP2 assembly
    0x22145e0: push   rax
    0x22145e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22145e6: mov    rdi,rax
    0x22145e9: call   1fa6700 <GameCore::Definition::Repository::GetSettlementPreferenceDefinitions() const@plt>
    0x22145ee: pop    rcx
    0x22145ef: ret
    */
    xp2::unimplemented(0x22145e0);
}

// XP2 pending 0x22145f0
const GameCore::Definition::StartBiasFeatureCollection & GetStartBiasFeatureDefinitions() {
    /* XP2 assembly
    0x22145f0: push   rax
    0x22145f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22145f6: mov    rdi,rax
    0x22145f9: call   1f725c0 <GameCore::Definition::Repository::GetStartBiasFeatureDefinitions() const@plt>
    0x22145fe: pop    rcx
    0x22145ff: ret
    */
    xp2::unimplemented(0x22145f0);
}

// XP2 pending 0x2214600
const GameCore::Definition::StartBiasResourceCollection & GetStartBiasResourceDefinitions() {
    /* XP2 assembly
    0x2214600: push   rax
    0x2214601: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214606: mov    rdi,rax
    0x2214609: call   1ece270 <GameCore::Definition::Repository::GetStartBiasResourceDefinitions() const@plt>
    0x221460e: pop    rcx
    0x221460f: ret
    */
    xp2::unimplemented(0x2214600);
}

// XP2 pending 0x2214610
const GameCore::Definition::StartBiasRiverCollection & GetStartBiasRiverDefinitions() {
    /* XP2 assembly
    0x2214610: push   rax
    0x2214611: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214616: mov    rdi,rax
    0x2214619: call   1efee60 <GameCore::Definition::Repository::GetStartBiasRiverDefinitions() const@plt>
    0x221461e: pop    rcx
    0x221461f: ret
    */
    xp2::unimplemented(0x2214610);
}

// XP2 pending 0x2214620
const GameCore::Definition::StartBiasTerrainCollection & GetStartBiasTerrainDefinitions() {
    /* XP2 assembly
    0x2214620: push   rax
    0x2214621: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214626: mov    rdi,rax
    0x2214629: call   1eec4e0 <GameCore::Definition::Repository::GetStartBiasTerrainDefinitions() const@plt>
    0x221462e: pop    rcx
    0x221462f: ret
    */
    xp2::unimplemented(0x2214620);
}

// XP2 pending 0x2214630
const GameCore::Definition::StartEraCollection & GetStartEraDefinitions() {
    /* XP2 assembly
    0x2214630: push   rax
    0x2214631: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214636: mov    rdi,rax
    0x2214639: call   1e60b10 <GameCore::Definition::Repository::GetStartEraDefinitions() const@plt>
    0x221463e: pop    rcx
    0x221463f: ret
    */
    xp2::unimplemented(0x2214630);
}

// XP2 pending 0x2214640
const GameCore::Definition::StartEra_XP2Collection & GetStartEra_XP2Definitions() {
    /* XP2 assembly
    0x2214640: push   rax
    0x2214641: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214646: mov    rdi,rax
    0x2214649: call   1eeef70 <GameCore::Definition::Repository::GetStartEra_XP2Definitions() const@plt>
    0x221464e: pop    rcx
    0x221464f: ret
    */
    xp2::unimplemented(0x2214640);
}

// XP2 pending 0x2214650
const GameCore::Definition::StartingBoostedCivicCollection & GetStartingBoostedCivicDefinitions() {
    /* XP2 assembly
    0x2214650: push   rax
    0x2214651: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214656: mov    rdi,rax
    0x2214659: call   1fb6b50 <GameCore::Definition::Repository::GetStartingBoostedCivicDefinitions() const@plt>
    0x221465e: pop    rcx
    0x221465f: ret
    */
    xp2::unimplemented(0x2214650);
}

// XP2 pending 0x2214660
const GameCore::Definition::StartingBoostedTechnologyCollection & GetStartingBoostedTechnologyDefinitions() {
    /* XP2 assembly
    0x2214660: push   rax
    0x2214661: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214666: mov    rdi,rax
    0x2214669: call   1f35a20 <GameCore::Definition::Repository::GetStartingBoostedTechnologyDefinitions() const@plt>
    0x221466e: pop    rcx
    0x221466f: ret
    */
    xp2::unimplemented(0x2214660);
}

// XP2 pending 0x2214670
const GameCore::Definition::StartingBuildingCollection & GetStartingBuildingDefinitions() {
    /* XP2 assembly
    0x2214670: push   rax
    0x2214671: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214676: mov    rdi,rax
    0x2214679: call   1f97860 <GameCore::Definition::Repository::GetStartingBuildingDefinitions() const@plt>
    0x221467e: pop    rcx
    0x221467f: ret
    */
    xp2::unimplemented(0x2214670);
}

// XP2 pending 0x2214680
const GameCore::Definition::StartingCivicCollection & GetStartingCivicDefinitions() {
    /* XP2 assembly
    0x2214680: push   rax
    0x2214681: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214686: mov    rdi,rax
    0x2214689: call   1faab50 <GameCore::Definition::Repository::GetStartingCivicDefinitions() const@plt>
    0x221468e: pop    rcx
    0x221468f: ret
    */
    xp2::unimplemented(0x2214680);
}

// XP2 pending 0x2214690
const GameCore::Definition::StartingGovernmentCollection & GetStartingGovernmentDefinitions() {
    /* XP2 assembly
    0x2214690: push   rax
    0x2214691: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214696: mov    rdi,rax
    0x2214699: call   1f48060 <GameCore::Definition::Repository::GetStartingGovernmentDefinitions() const@plt>
    0x221469e: pop    rcx
    0x221469f: ret
    */
    xp2::unimplemented(0x2214690);
}

// XP2 pending 0x22146a0
const GameCore::Definition::StrategyCollection & GetStrategyDefinitions() {
    /* XP2 assembly
    0x22146a0: push   rax
    0x22146a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22146a6: mov    rdi,rax
    0x22146a9: call   1e98540 <GameCore::Definition::Repository::GetStrategyDefinitions() const@plt>
    0x22146ae: pop    rcx
    0x22146af: ret
    */
    xp2::unimplemented(0x22146a0);
}

// XP2 pending 0x22146b0
const GameCore::Definition::Strategy_PriorityCollection & GetStrategy_PriorityDefinitions() {
    /* XP2 assembly
    0x22146b0: push   rax
    0x22146b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22146b6: mov    rdi,rax
    0x22146b9: call   1f97e30 <GameCore::Definition::Repository::GetStrategy_PriorityDefinitions() const@plt>
    0x22146be: pop    rcx
    0x22146bf: ret
    */
    xp2::unimplemented(0x22146b0);
}

// XP2 pending 0x22146c0
const GameCore::Definition::Strategy_YieldPriorityCollection & GetStrategy_YieldPriorityDefinitions() {
    /* XP2 assembly
    0x22146c0: push   rax
    0x22146c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22146c6: mov    rdi,rax
    0x22146c9: call   1ef7580 <GameCore::Definition::Repository::GetStrategy_YieldPriorityDefinitions() const@plt>
    0x22146ce: pop    rcx
    0x22146cf: ret
    */
    xp2::unimplemented(0x22146c0);
}

// XP2 pending 0x22146d0
const GameCore::Definition::StrategyConditionCollection & GetStrategyConditionDefinitions() {
    /* XP2 assembly
    0x22146d0: push   rax
    0x22146d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22146d6: mov    rdi,rax
    0x22146d9: call   1fb0630 <GameCore::Definition::Repository::GetStrategyConditionDefinitions() const@plt>
    0x22146de: pop    rcx
    0x22146df: ret
    */
    xp2::unimplemented(0x22146d0);
}

// XP2 pending 0x22146e0
const GameCore::Definition::TargetTypeCollection & GetTargetTypeDefinitions() {
    /* XP2 assembly
    0x22146e0: push   rax
    0x22146e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22146e6: mov    rdi,rax
    0x22146e9: call   1fae440 <GameCore::Definition::Repository::GetTargetTypeDefinitions() const@plt>
    0x22146ee: pop    rcx
    0x22146ef: ret
    */
    xp2::unimplemented(0x22146e0);
}

// XP2 pending 0x22146f0
const GameCore::Definition::TechnologyCollection & GetTechnologyDefinitions() {
    /* XP2 assembly
    0x22146f0: push   rax
    0x22146f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22146f6: mov    rdi,rax
    0x22146f9: call   1e4d7f0 <GameCore::Definition::Repository::GetTechnologyDefinitions() const@plt>
    0x22146fe: pop    rcx
    0x22146ff: ret
    */
    xp2::unimplemented(0x22146f0);
}

// XP2 pending 0x2214700
const GameCore::Definition::Technology_XP2Collection & GetTechnology_XP2Definitions() {
    /* XP2 assembly
    0x2214700: push   rax
    0x2214701: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214706: mov    rdi,rax
    0x2214709: call   1e6c3e0 <GameCore::Definition::Repository::GetTechnology_XP2Definitions() const@plt>
    0x221470e: pop    rcx
    0x221470f: ret
    */
    xp2::unimplemented(0x2214700);
}

// XP2 pending 0x2214710
const GameCore::Definition::TechnologyPrereqCollection & GetTechnologyPrereqDefinitions() {
    /* XP2 assembly
    0x2214710: push   rax
    0x2214711: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214716: mov    rdi,rax
    0x2214719: call   1e86620 <GameCore::Definition::Repository::GetTechnologyPrereqDefinitions() const@plt>
    0x221471e: pop    rcx
    0x221471f: ret
    */
    xp2::unimplemented(0x2214710);
}

// XP2 pending 0x2214720
const GameCore::Definition::TechnologyRandomCostCollection & GetTechnologyRandomCostDefinitions() {
    /* XP2 assembly
    0x2214720: push   rax
    0x2214721: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214726: mov    rdi,rax
    0x2214729: call   1e9b530 <GameCore::Definition::Repository::GetTechnologyRandomCostDefinitions() const@plt>
    0x221472e: pop    rcx
    0x221472f: ret
    */
    xp2::unimplemented(0x2214720);
}

// XP2 pending 0x2214730
const GameCore::Definition::TerrainCollection & GetTerrainDefinitions() {
    /* XP2 assembly
    0x2214730: push   rax
    0x2214731: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214736: mov    rdi,rax
    0x2214739: call   1fa8f70 <GameCore::Definition::Repository::GetTerrainDefinitions() const@plt>
    0x221473e: pop    rcx
    0x221473f: ret
    */
    xp2::unimplemented(0x2214730);
}

// XP2 pending 0x2214740
const GameCore::Definition::Terrain_YieldChangeCollection & GetTerrain_YieldChangeDefinitions() {
    /* XP2 assembly
    0x2214740: push   rax
    0x2214741: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214746: mov    rdi,rax
    0x2214749: call   1e7c670 <GameCore::Definition::Repository::GetTerrain_YieldChangeDefinitions() const@plt>
    0x221474e: pop    rcx
    0x221474f: ret
    */
    xp2::unimplemented(0x2214740);
}

// XP2 pending 0x2214750
const GameCore::Definition::TerrainClassCollection & GetTerrainClassDefinitions() {
    /* XP2 assembly
    0x2214750: push   rax
    0x2214751: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214756: mov    rdi,rax
    0x2214759: call   1e51a30 <GameCore::Definition::Repository::GetTerrainClassDefinitions() const@plt>
    0x221475e: pop    rcx
    0x221475f: ret
    */
    xp2::unimplemented(0x2214750);
}

// XP2 pending 0x2214760
const GameCore::Definition::TraitCollection & GetTraitDefinitions() {
    /* XP2 assembly
    0x2214760: push   rax
    0x2214761: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214766: mov    rdi,rax
    0x2214769: call   1f85b60 <GameCore::Definition::Repository::GetTraitDefinitions() const@plt>
    0x221476e: pop    rcx
    0x221476f: ret
    */
    xp2::unimplemented(0x2214760);
}

// XP2 pending 0x2214770
const GameCore::Definition::TraitModifierCollection & GetTraitModifierDefinitions() {
    /* XP2 assembly
    0x2214770: push   rax
    0x2214771: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214776: mov    rdi,rax
    0x2214779: call   1f44850 <GameCore::Definition::Repository::GetTraitModifierDefinitions() const@plt>
    0x221477e: pop    rcx
    0x221477f: ret
    */
    xp2::unimplemented(0x2214770);
}

// XP2 pending 0x2214780
const GameCore::Definition::TriggeredBehaviorTreeCollection & GetTriggeredBehaviorTreeDefinitions() {
    /* XP2 assembly
    0x2214780: push   rax
    0x2214781: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214786: mov    rdi,rax
    0x2214789: call   1ef3180 <GameCore::Definition::Repository::GetTriggeredBehaviorTreeDefinitions() const@plt>
    0x221478e: pop    rcx
    0x221478f: ret
    */
    xp2::unimplemented(0x2214780);
}

// XP2 pending 0x2214790
const GameCore::Definition::TurnPhaseCollection & GetTurnPhaseDefinitions() {
    /* XP2 assembly
    0x2214790: push   rax
    0x2214791: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214796: mov    rdi,rax
    0x2214799: call   1e02ee0 <GameCore::Definition::Repository::GetTurnPhaseDefinitions() const@plt>
    0x221479e: pop    rcx
    0x221479f: ret
    */
    xp2::unimplemented(0x2214790);
}

// XP2 pending 0x22147a0
const GameCore::Definition::TurnSegmentCollection & GetTurnSegmentDefinitions() {
    /* XP2 assembly
    0x22147a0: push   rax
    0x22147a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22147a6: mov    rdi,rax
    0x22147a9: call   1e26750 <GameCore::Definition::Repository::GetTurnSegmentDefinitions() const@plt>
    0x22147ae: pop    rcx
    0x22147af: ret
    */
    xp2::unimplemented(0x22147a0);
}

// XP2 pending 0x22147b0
const GameCore::Definition::TurnTimerCollection & GetTurnTimerDefinitions() {
    /* XP2 assembly
    0x22147b0: push   rax
    0x22147b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22147b6: mov    rdi,rax
    0x22147b9: call   1f140d0 <GameCore::Definition::Repository::GetTurnTimerDefinitions() const@plt>
    0x22147be: pop    rcx
    0x22147bf: ret
    */
    xp2::unimplemented(0x22147b0);
}

// XP2 pending 0x22147c0
const GameCore::Definition::TypeCollection & GetTypeDefinitions() {
    /* XP2 assembly
    0x22147c0: push   rax
    0x22147c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22147c6: mov    rdi,rax
    0x22147c9: call   1f39780 <GameCore::Definition::Repository::GetTypeDefinitions() const@plt>
    0x22147ce: pop    rcx
    0x22147cf: ret
    */
    xp2::unimplemented(0x22147c0);
}

// XP2 pending 0x22147d0
const GameCore::Definition::UnitCollection & GetUnitDefinitions() {
    /* XP2 assembly
    0x22147d0: push   rax
    0x22147d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22147d6: mov    rdi,rax
    0x22147d9: call   1eef600 <GameCore::Definition::Repository::GetUnitDefinitions() const@plt>
    0x22147de: pop    rcx
    0x22147df: ret
    */
    xp2::unimplemented(0x22147d0);
}

// XP2 pending 0x22147e0
const GameCore::Definition::Unit_BuildingPrereqCollection & GetUnit_BuildingPrereqDefinitions() {
    /* XP2 assembly
    0x22147e0: push   rax
    0x22147e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22147e6: mov    rdi,rax
    0x22147e9: call   1f4ce90 <GameCore::Definition::Repository::GetUnit_BuildingPrereqDefinitions() const@plt>
    0x22147ee: pop    rcx
    0x22147ef: ret
    */
    xp2::unimplemented(0x22147e0);
}

// XP2 pending 0x22147f0
const GameCore::Definition::Unit_MODECollection & GetUnit_MODEDefinitions() {
    /* XP2 assembly
    0x22147f0: push   rax
    0x22147f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22147f6: mov    rdi,rax
    0x22147f9: call   1e4e670 <GameCore::Definition::Repository::GetUnit_MODEDefinitions() const@plt>
    0x22147fe: pop    rcx
    0x22147ff: ret
    */
    xp2::unimplemented(0x22147f0);
}

// XP2 pending 0x2214800
const GameCore::Definition::Unit_RebellionTagCollection & GetUnit_RebellionTagDefinitions() {
    /* XP2 assembly
    0x2214800: push   rax
    0x2214801: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214806: mov    rdi,rax
    0x2214809: call   1f4bce0 <GameCore::Definition::Repository::GetUnit_RebellionTagDefinitions() const@plt>
    0x221480e: pop    rcx
    0x221480f: ret
    */
    xp2::unimplemented(0x2214800);
}

// XP2 pending 0x2214810
const GameCore::Definition::Unit_RockbandResult_XP2Collection & GetUnit_RockbandResult_XP2Definitions() {
    /* XP2 assembly
    0x2214810: push   rax
    0x2214811: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214816: mov    rdi,rax
    0x2214819: call   1e02520 <GameCore::Definition::Repository::GetUnit_RockbandResult_XP2Definitions() const@plt>
    0x221481e: pop    rcx
    0x221481f: ret
    */
    xp2::unimplemented(0x2214810);
}

// XP2 pending 0x2214820
const GameCore::Definition::Unit_XP2Collection & GetUnit_XP2Definitions() {
    /* XP2 assembly
    0x2214820: push   rax
    0x2214821: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214826: mov    rdi,rax
    0x2214829: call   1eee610 <GameCore::Definition::Repository::GetUnit_XP2Definitions() const@plt>
    0x221482e: pop    rcx
    0x221482f: ret
    */
    xp2::unimplemented(0x2214820);
}

// XP2 pending 0x2214830
const GameCore::Definition::UnitAbilityCollection & GetUnitAbilityDefinitions() {
    /* XP2 assembly
    0x2214830: push   rax
    0x2214831: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214836: mov    rdi,rax
    0x2214839: call   1e46da0 <GameCore::Definition::Repository::GetUnitAbilityDefinitions() const@plt>
    0x221483e: pop    rcx
    0x221483f: ret
    */
    xp2::unimplemented(0x2214830);
}

// XP2 pending 0x2214840
const GameCore::Definition::UnitAbilityModifierCollection & GetUnitAbilityModifierDefinitions() {
    /* XP2 assembly
    0x2214840: push   rax
    0x2214841: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214846: mov    rdi,rax
    0x2214849: call   1f38b00 <GameCore::Definition::Repository::GetUnitAbilityModifierDefinitions() const@plt>
    0x221484e: pop    rcx
    0x221484f: ret
    */
    xp2::unimplemented(0x2214840);
}

// XP2 pending 0x2214850
const GameCore::Definition::UnitAiInfoCollection & GetUnitAiInfoDefinitions() {
    /* XP2 assembly
    0x2214850: push   rax
    0x2214851: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214856: mov    rdi,rax
    0x2214859: call   1f23a30 <GameCore::Definition::Repository::GetUnitAiInfoDefinitions() const@plt>
    0x221485e: pop    rcx
    0x221485f: ret
    */
    xp2::unimplemented(0x2214850);
}

// XP2 pending 0x2214860
const GameCore::Definition::UnitAiTypeCollection & GetUnitAiTypeDefinitions() {
    /* XP2 assembly
    0x2214860: push   rax
    0x2214861: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214866: mov    rdi,rax
    0x2214869: call   1f0c1e0 <GameCore::Definition::Repository::GetUnitAiTypeDefinitions() const@plt>
    0x221486e: pop    rcx
    0x221486f: ret
    */
    xp2::unimplemented(0x2214860);
}

// XP2 pending 0x2214870
const GameCore::Definition::UnitCaptureCollection & GetUnitCaptureDefinitions() {
    /* XP2 assembly
    0x2214870: push   rax
    0x2214871: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214876: mov    rdi,rax
    0x2214879: call   1ee8620 <GameCore::Definition::Repository::GetUnitCaptureDefinitions() const@plt>
    0x221487e: pop    rcx
    0x221487f: ret
    */
    xp2::unimplemented(0x2214870);
}

// XP2 pending 0x2214880
const GameCore::Definition::UnitCommandCollection & GetUnitCommandDefinitions() {
    /* XP2 assembly
    0x2214880: push   rax
    0x2214881: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214886: mov    rdi,rax
    0x2214889: call   1f1b260 <GameCore::Definition::Repository::GetUnitCommandDefinitions() const@plt>
    0x221488e: pop    rcx
    0x221488f: ret
    */
    xp2::unimplemented(0x2214880);
}

// XP2 pending 0x2214890
const GameCore::Definition::UnitOperationCollection & GetUnitOperationDefinitions() {
    /* XP2 assembly
    0x2214890: push   rax
    0x2214891: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214896: mov    rdi,rax
    0x2214899: call   1e03660 <GameCore::Definition::Repository::GetUnitOperationDefinitions() const@plt>
    0x221489e: pop    rcx
    0x221489f: ret
    */
    xp2::unimplemented(0x2214890);
}

// XP2 pending 0x22148a0
const GameCore::Definition::UnitOperation_XP2Collection & GetUnitOperation_XP2Definitions() {
    /* XP2 assembly
    0x22148a0: push   rax
    0x22148a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22148a6: mov    rdi,rax
    0x22148a9: call   1f5d670 <GameCore::Definition::Repository::GetUnitOperation_XP2Definitions() const@plt>
    0x22148ae: pop    rcx
    0x22148af: ret
    */
    xp2::unimplemented(0x22148a0);
}

// XP2 pending 0x22148b0
const GameCore::Definition::UnitPromotionCollection & GetUnitPromotionDefinitions() {
    /* XP2 assembly
    0x22148b0: push   rax
    0x22148b1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22148b6: mov    rdi,rax
    0x22148b9: call   1f55140 <GameCore::Definition::Repository::GetUnitPromotionDefinitions() const@plt>
    0x22148be: pop    rcx
    0x22148bf: ret
    */
    xp2::unimplemented(0x22148b0);
}

// XP2 pending 0x22148c0
const GameCore::Definition::UnitPromotionClassCollection & GetUnitPromotionClassDefinitions() {
    /* XP2 assembly
    0x22148c0: push   rax
    0x22148c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22148c6: mov    rdi,rax
    0x22148c9: call   1e75ea0 <GameCore::Definition::Repository::GetUnitPromotionClassDefinitions() const@plt>
    0x22148ce: pop    rcx
    0x22148cf: ret
    */
    xp2::unimplemented(0x22148c0);
}

// XP2 pending 0x22148d0
const GameCore::Definition::UnitPromotionPrereqCollection & GetUnitPromotionPrereqDefinitions() {
    /* XP2 assembly
    0x22148d0: push   rax
    0x22148d1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22148d6: mov    rdi,rax
    0x22148d9: call   1f8e810 <GameCore::Definition::Repository::GetUnitPromotionPrereqDefinitions() const@plt>
    0x22148de: pop    rcx
    0x22148df: ret
    */
    xp2::unimplemented(0x22148d0);
}

// XP2 pending 0x22148e0
const GameCore::Definition::UnitReplaceCollection & GetUnitReplaceDefinitions() {
    /* XP2 assembly
    0x22148e0: push   rax
    0x22148e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22148e6: mov    rdi,rax
    0x22148e9: call   1e7bab0 <GameCore::Definition::Repository::GetUnitReplaceDefinitions() const@plt>
    0x22148ee: pop    rcx
    0x22148ef: ret
    */
    xp2::unimplemented(0x22148e0);
}

// XP2 pending 0x22148f0
const GameCore::Definition::UnitRetreat_XP1Collection & GetUnitRetreat_XP1Definitions() {
    /* XP2 assembly
    0x22148f0: push   rax
    0x22148f1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x22148f6: mov    rdi,rax
    0x22148f9: call   1edf7a0 <GameCore::Definition::Repository::GetUnitRetreat_XP1Definitions() const@plt>
    0x22148fe: pop    rcx
    0x22148ff: ret
    */
    xp2::unimplemented(0x22148f0);
}

// XP2 pending 0x2214900
const GameCore::Definition::UnitUpgradeCollection & GetUnitUpgradeDefinitions() {
    /* XP2 assembly
    0x2214900: push   rax
    0x2214901: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214906: mov    rdi,rax
    0x2214909: call   1f53b60 <GameCore::Definition::Repository::GetUnitUpgradeDefinitions() const@plt>
    0x221490e: pop    rcx
    0x221490f: ret
    */
    xp2::unimplemented(0x2214900);
}

// XP2 pending 0x2214910
const GameCore::Definition::VictoryCollection & GetVictoryDefinitions() {
    /* XP2 assembly
    0x2214910: push   rax
    0x2214911: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214916: mov    rdi,rax
    0x2214919: call   1ef4900 <GameCore::Definition::Repository::GetVictoryDefinitions() const@plt>
    0x221491e: pop    rcx
    0x221491f: ret
    */
    xp2::unimplemented(0x2214910);
}

// XP2 pending 0x2214920
const GameCore::Definition::VisibilityCollection & GetVisibilityDefinitions() {
    /* XP2 assembly
    0x2214920: push   rax
    0x2214921: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214926: mov    rdi,rax
    0x2214929: call   1ebf180 <GameCore::Definition::Repository::GetVisibilityDefinitions() const@plt>
    0x221492e: pop    rcx
    0x221492f: ret
    */
    xp2::unimplemented(0x2214920);
}

// XP2 pending 0x2214930
const GameCore::Definition::Visibility_XP2Collection & GetVisibility_XP2Definitions() {
    /* XP2 assembly
    0x2214930: push   rax
    0x2214931: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214936: mov    rdi,rax
    0x2214939: call   1eb4680 <GameCore::Definition::Repository::GetVisibility_XP2Definitions() const@plt>
    0x221493e: pop    rcx
    0x221493f: ret
    */
    xp2::unimplemented(0x2214930);
}

// XP2 pending 0x2214940
const GameCore::Definition::VotingBlockerCollection & GetVotingBlockerDefinitions() {
    /* XP2 assembly
    0x2214940: push   rax
    0x2214941: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214946: mov    rdi,rax
    0x2214949: call   1e70d10 <GameCore::Definition::Repository::GetVotingBlockerDefinitions() const@plt>
    0x221494e: pop    rcx
    0x221494f: ret
    */
    xp2::unimplemented(0x2214940);
}

// XP2 pending 0x2214950
const GameCore::Definition::WarCollection & GetWarDefinitions() {
    /* XP2 assembly
    0x2214950: push   rax
    0x2214951: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214956: mov    rdi,rax
    0x2214959: call   1ef68c0 <GameCore::Definition::Repository::GetWarDefinitions() const@plt>
    0x221495e: pop    rcx
    0x221495f: ret
    */
    xp2::unimplemented(0x2214950);
}

// XP2 pending 0x2214970
const GameCore::Definition::YieldCollection & GetYieldDefinitions() {
    /* XP2 assembly
    0x2214970: push   rax
    0x2214971: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2214976: mov    rdi,rax
    0x2214979: call   1f958b0 <GameCore::Definition::Repository::GetYieldDefinitions() const@plt>
    0x221497e: pop    rcx
    0x221497f: ret
    */
    xp2::unimplemented(0x2214970);
}

} // namespace xp2::GameCore::Definitions

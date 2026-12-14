
#if 0 // XP2 scaffold
// GameCore::Definition::Repository
// XP2 pending 0x220a250
GameCore::Definition::Repository::Repository() {
    /* XP2 assembly
    0x220a250: push   rbx
    0x220a251: mov    rbx,rdi
    0x220a254: call   1f5ff00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::DefinitionCollection()@plt>
    0x220a259: lea    rdi,[rbx+0x18]
    0x220a25d: call   1ec6c20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::DefinitionCollection()@plt>
    0x220a262: lea    rdi,[rbx+0x30]
    0x220a266: call   1f92610 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a26b: lea    rdi,[rbx+0x60]
    0x220a26f: call   1f35530 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::DefinitionCollection()@plt>
    0x220a274: lea    rdi,[rbx+0x78]
    0x220a278: call   1e46dd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a27d: lea    rdi,[rbx+0xa8]
    0x220a284: call   1eb4ea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::DefinitionCollection()@plt>
    0x220a289: lea    rdi,[rbx+0xc0]
    0x220a290: call   1ed9720 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::DefinitionCollection()@plt>
    0x220a295: lea    rdi,[rbx+0xd8]
    0x220a29c: call   1e8c660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a2a1: lea    rdi,[rbx+0x108]
    0x220a2a8: call   1f72290 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::DefinitionCollection()@plt>
    0x220a2ad: lea    rdi,[rbx+0x120]
    0x220a2b4: call   1f87280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a2b9: lea    rdi,[rbx+0x150]
    0x220a2c0: call   1dfe9d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a2c5: lea    rdi,[rbx+0x180]
    0x220a2cc: call   1f28be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a2d1: lea    rdi,[rbx+0x1b0]
    0x220a2d8: call   1f92b10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::DefinitionCollection()@plt>
    0x220a2dd: lea    rdi,[rbx+0x1c8]
    0x220a2e4: call   1eafb90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a2e9: lea    rdi,[rbx+0x1f8]
    0x220a2f0: call   1ec77f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::DefinitionCollection()@plt>
    0x220a2f5: lea    rdi,[rbx+0x210]
    0x220a2fc: call   1f3fd50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a301: lea    rdi,[rbx+0x240]
    0x220a308: call   1f4a4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a30d: lea    rdi,[rbx+0x270]
    0x220a314: call   1eb1250 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::DefinitionCollection()@plt>
    0x220a319: lea    rdi,[rbx+0x288]
    0x220a320: call   1e70a10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::DefinitionCollection()@plt>
    0x220a325: lea    rdi,[rbx+0x2a0]
    0x220a32c: call   1f32e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a331: lea    rdi,[rbx+0x2d0]
    0x220a338: call   1f83910 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::DefinitionCollection()@plt>
    0x220a33d: lea    rdi,[rbx+0x2e8]
    0x220a344: call   1e4bb60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::DefinitionCollection()@plt>
    0x220a349: lea    rdi,[rbx+0x300]
    0x220a350: call   1ec7be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a355: lea    rdi,[rbx+0x330]
    0x220a35c: call   1e56190 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::DefinitionCollection()@plt>
    0x220a361: lea    rdi,[rbx+0x348]
    0x220a368: call   1f630a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a36d: lea    rdi,[rbx+0x378]
    0x220a374: call   1e294b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a379: lea    rdi,[rbx+0x3a8]
    0x220a380: call   1e46690 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionCollection()@plt>
    0x220a385: lea    rdi,[rbx+0x3c0]
    0x220a38c: call   1f2d690 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::DefinitionCollection()@plt>
    0x220a391: lea    rdi,[rbx+0x3d8]
    0x220a398: call   1e898f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::DefinitionCollection()@plt>
    0x220a39d: lea    rdi,[rbx+0x3f0]
    0x220a3a4: call   1f8dcb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a3a9: lea    rdi,[rbx+0x420]
    0x220a3b0: call   1eb2e50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a3b5: lea    rdi,[rbx+0x450]
    0x220a3bc: call   1e96140 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::DefinitionCollection()@plt>
    0x220a3c1: lea    rdi,[rbx+0x468]
    0x220a3c8: call   1e62e60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::DefinitionCollection()@plt>
    0x220a3cd: lea    rdi,[rbx+0x480]
    0x220a3d4: call   1e01950 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::DefinitionCollection()@plt>
    0x220a3d9: lea    rdi,[rbx+0x498]
    0x220a3e0: call   1f3e5c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::DefinitionCollection()@plt>
    0x220a3e5: lea    rdi,[rbx+0x4b0]
    0x220a3ec: call   1e126f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::DefinitionCollection()@plt>
    0x220a3f1: lea    rdi,[rbx+0x4c8]
    0x220a3f8: call   1f7e550 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a3fd: lea    rdi,[rbx+0x4f8]
    0x220a404: call   1e28ae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a409: lea    rdi,[rbx+0x528]
    0x220a410: call   1e6e4f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::DefinitionCollection()@plt>
    0x220a415: lea    rdi,[rbx+0x540]
    0x220a41c: call   1f65290 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::DefinitionCollection()@plt>
    0x220a421: lea    rdi,[rbx+0x558]
    0x220a428: call   1f8f850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::DefinitionCollection()@plt>
    0x220a42d: lea    rdi,[rbx+0x570]
    0x220a434: call   1ec9830 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::DefinitionCollection()@plt>
    0x220a439: lea    rdi,[rbx+0x588]
    0x220a440: call   1e5db30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a445: lea    rdi,[rbx+0x5b8]
    0x220a44c: call   1f94b40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::DefinitionCollection()@plt>
    0x220a451: lea    rdi,[rbx+0x5d0]
    0x220a458: call   1ed8d90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::DefinitionCollection()@plt>
    0x220a45d: lea    rdi,[rbx+0x5e8]
    0x220a464: call   1ed9f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a469: lea    rdi,[rbx+0x618]
    0x220a470: call   1e1cfd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a475: lea    rdi,[rbx+0x648]
    0x220a47c: call   1f73d40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::DefinitionCollection()@plt>
    0x220a481: lea    rdi,[rbx+0x660]
    0x220a488: call   1e7d2b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a48d: lea    rdi,[rbx+0x690]
    0x220a494: call   1e7aa00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a499: lea    rdi,[rbx+0x6c0]
    0x220a4a0: call   1f9fba0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::DefinitionCollection()@plt>
    0x220a4a5: lea    rdi,[rbx+0x6d8]
    0x220a4ac: call   1f268b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::DefinitionCollection()@plt>
    0x220a4b1: lea    rdi,[rbx+0x6f0]
    0x220a4b8: call   1ea45b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a4bd: lea    rdi,[rbx+0x720]
    0x220a4c4: call   1f1f9c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::DefinitionCollection()@plt>
    0x220a4c9: lea    rdi,[rbx+0x738]
    0x220a4d0: call   1e63190 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::DefinitionCollection()@plt>
    0x220a4d5: lea    rdi,[rbx+0x750]
    0x220a4dc: call   1ea86a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a4e1: lea    rdi,[rbx+0x780]
    0x220a4e8: call   1ec1760 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::DefinitionCollection()@plt>
    0x220a4ed: lea    rdi,[rbx+0x798]
    0x220a4f4: call   1f3a8f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a4f9: lea    rdi,[rbx+0x7c8]
    0x220a500: call   1f2d7c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::DefinitionCollection()@plt>
    0x220a505: lea    rdi,[rbx+0x7e0]
    0x220a50c: call   1e4c730 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a511: lea    rdi,[rbx+0x810]
    0x220a518: call   1e37310 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::DefinitionCollection()@plt>
    0x220a51d: lea    rdi,[rbx+0x828]
    0x220a524: call   1eb7c40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::DefinitionCollection()@plt>
    0x220a529: lea    rdi,[rbx+0x840]
    0x220a530: call   1e578f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a535: lea    rdi,[rbx+0x870]
    0x220a53c: call   1ef8ea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::DefinitionCollection()@plt>
    0x220a541: lea    rdi,[rbx+0x888]
    0x220a548: call   1e66600 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a54d: lea    rdi,[rbx+0x8b8]
    0x220a554: call   1edee70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a559: lea    rdi,[rbx+0x8e8]
    0x220a560: call   1edcb90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a565: lea    rdi,[rbx+0x918]
    0x220a56c: call   1fa5c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a571: lea    rdi,[rbx+0x948]
    0x220a578: call   1e0cd80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a57d: lea    rdi,[rbx+0x978]
    0x220a584: call   1ebefa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a589: lea    rdi,[rbx+0x9a8]
    0x220a590: call   1eab860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a595: lea    rdi,[rbx+0x9d8]
    0x220a59c: call   1e246c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a5a1: lea    rdi,[rbx+0xa08]
    0x220a5a8: call   1f17260 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::DefinitionCollection()@plt>
    0x220a5ad: lea    rdi,[rbx+0xa20]
    0x220a5b4: call   1ebf2c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a5b9: lea    rdi,[rbx+0xa50]
    0x220a5c0: call   1eace50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionCollection()@plt>
    0x220a5c5: lea    rdi,[rbx+0xa68]
    0x220a5cc: call   1e864c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::DefinitionCollection()@plt>
    0x220a5d1: lea    rdi,[rbx+0xa80]
    0x220a5d8: call   1e80360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a5dd: lea    rdi,[rbx+0xab0]
    0x220a5e4: call   1ec9cc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::DefinitionCollection()@plt>
    0x220a5e9: lea    rdi,[rbx+0xac8]
    0x220a5f0: call   1e11720 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::DefinitionCollection()@plt>
    0x220a5f5: lea    rdi,[rbx+0xae0]
    0x220a5fc: call   1e8c850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a601: lea    rdi,[rbx+0xb10]
    0x220a608: call   1f6ec70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a60d: lea    rdi,[rbx+0xb40]
    0x220a614: call   1f36b00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a619: lea    rdi,[rbx+0xb70]
    0x220a620: call   1f02130 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a625: lea    rdi,[rbx+0xba0]
    0x220a62c: call   1f1f3c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::DefinitionCollection()@plt>
    0x220a631: lea    rdi,[rbx+0xbb8]
    0x220a638: call   1e5c580 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::DefinitionCollection()@plt>
    0x220a63d: lea    rdi,[rbx+0xbd0]
    0x220a644: call   1ebbbc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::DefinitionCollection()@plt>
    0x220a649: lea    rdi,[rbx+0xbe8]
    0x220a650: call   1e0b810 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::DefinitionCollection()@plt>
    0x220a655: lea    rdi,[rbx+0xc00]
    0x220a65c: call   1ed9020 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::DefinitionCollection()@plt>
    0x220a661: lea    rdi,[rbx+0xc18]
    0x220a668: call   1f227c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::DefinitionCollection()@plt>
    0x220a66d: lea    rdi,[rbx+0xc30]
    0x220a674: call   1e0d610 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a679: lea    rdi,[rbx+0xc60]
    0x220a680: call   1e764e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a685: lea    rdi,[rbx+0xc90]
    0x220a68c: call   1e90d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a691: lea    rdi,[rbx+0xcc0]
    0x220a698: call   1e90940 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a69d: lea    rdi,[rbx+0xcf0]
    0x220a6a4: call   1f57820 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::DefinitionCollection()@plt>
    0x220a6a9: lea    rdi,[rbx+0xd08]
    0x220a6b0: call   1e30550 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a6b5: lea    rdi,[rbx+0xd38]
    0x220a6bc: call   1f94560 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::DefinitionCollection()@plt>
    0x220a6c1: lea    rdi,[rbx+0xd50]
    0x220a6c8: call   1e483c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a6cd: lea    rdi,[rbx+0xd80]
    0x220a6d4: call   1e1e510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a6d9: lea    rdi,[rbx+0xdb0]
    0x220a6e0: call   1eb95f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a6e5: lea    rdi,[rbx+0xde0]
    0x220a6ec: call   1ed82e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a6f1: lea    rdi,[rbx+0xe10]
    0x220a6f8: call   1f978f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a6fd: lea    rdi,[rbx+0xe40]
    0x220a704: call   1fa7a40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::DefinitionCollection()@plt>
    0x220a709: lea    rdi,[rbx+0xe58]
    0x220a710: call   1f99cf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::DefinitionCollection()@plt>
    0x220a715: lea    rdi,[rbx+0xe70]
    0x220a71c: call   1ebf470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::DefinitionCollection()@plt>
    0x220a721: lea    rdi,[rbx+0xe88]
    0x220a728: call   1f0d750 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::DefinitionCollection()@plt>
    0x220a72d: lea    rdi,[rbx+0xea0]
    0x220a734: call   1e6a030 <GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::DefinitionCollection()@plt>
    0x220a739: lea    rdi,[rbx+0xeb8]
    0x220a740: call   1ecfc20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a745: lea    rdi,[rbx+0xee8]
    0x220a74c: call   1ec7de0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::DefinitionCollection()@plt>
    0x220a751: lea    rdi,[rbx+0xf00]
    0x220a758: call   1ec0e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a75d: lea    rdi,[rbx+0xf30]
    0x220a764: call   1e9e430 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::DefinitionCollection()@plt>
    0x220a769: lea    rdi,[rbx+0xf48]
    0x220a770: call   1e33a50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a775: lea    rdi,[rbx+0xf78]
    0x220a77c: call   1eb80f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a781: lea    rdi,[rbx+0xfa8]
    0x220a788: call   1e39850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::DefinitionCollection()@plt>
    0x220a78d: lea    rdi,[rbx+0xfc0]
    0x220a794: call   1e99270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a799: lea    rdi,[rbx+0xff0]
    0x220a7a0: call   1ec9400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a7a5: lea    rdi,[rbx+0x1020]
    0x220a7ac: call   1f42370 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::DefinitionCollection()@plt>
    0x220a7b1: lea    rdi,[rbx+0x1038]
    0x220a7b8: call   1f7e740 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a7bd: lea    rdi,[rbx+0x1068]
    0x220a7c4: call   1f8dfb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::DefinitionCollection()@plt>
    0x220a7c9: lea    rdi,[rbx+0x1080]
    0x220a7d0: call   1efa1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a7d5: lea    rdi,[rbx+0x10b0]
    0x220a7dc: call   1f99fc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a7e1: lea    rdi,[rbx+0x10e0]
    0x220a7e8: call   1f7a060 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a7ed: lea    rdi,[rbx+0x1110]
    0x220a7f4: call   1ef51b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a7f9: lea    rdi,[rbx+0x1140]
    0x220a800: call   1e04550 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a805: lea    rdi,[rbx+0x1170]
    0x220a80c: call   1f55fb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::DefinitionCollection()@plt>
    0x220a811: lea    rdi,[rbx+0x1188]
    0x220a818: call   1f83350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a81d: lea    rdi,[rbx+0x11b8]
    0x220a824: call   1f65c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a829: lea    rdi,[rbx+0x11e8]
    0x220a830: call   1e07c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a835: lea    rdi,[rbx+0x1218]
    0x220a83c: call   1f7ec40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a841: lea    rdi,[rbx+0x1248]
    0x220a848: call   1ede880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a84d: lea    rdi,[rbx+0x1278]
    0x220a854: call   1e3a150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a859: lea    rdi,[rbx+0x12a8]
    0x220a860: call   1f6ef90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a865: lea    rdi,[rbx+0x12d8]
    0x220a86c: call   1f274c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::DefinitionCollection()@plt>
    0x220a871: lea    rdi,[rbx+0x12f0]
    0x220a878: call   1f9c050 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a87d: lea    rdi,[rbx+0x1320]
    0x220a884: call   1ecebf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a889: lea    rdi,[rbx+0x1350]
    0x220a890: call   1ebabf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::DefinitionCollection()@plt>
    0x220a895: lea    rdi,[rbx+0x1368]
    0x220a89c: call   1ef4e30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::DefinitionCollection()@plt>
    0x220a8a1: lea    rdi,[rbx+0x1380]
    0x220a8a8: call   1ea4010 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::DefinitionCollection()@plt>
    0x220a8ad: lea    rdi,[rbx+0x1398]
    0x220a8b4: call   1e0a4f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::DefinitionCollection()@plt>
    0x220a8b9: lea    rdi,[rbx+0x13b0]
    0x220a8c0: call   1ede8d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a8c5: lea    rdi,[rbx+0x13e0]
    0x220a8cc: call   1e065c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a8d1: lea    rdi,[rbx+0x1410]
    0x220a8d8: call   1ecbf60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a8dd: lea    rdi,[rbx+0x1440]
    0x220a8e4: call   1f10e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a8e9: lea    rdi,[rbx+0x1470]
    0x220a8f0: call   1e65630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a8f5: lea    rdi,[rbx+0x14a0]
    0x220a8fc: call   1ec2b90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::DefinitionCollection()@plt>
    0x220a901: lea    rdi,[rbx+0x14b8]
    0x220a908: call   1f82260 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::DefinitionCollection()@plt>
    0x220a90d: lea    rdi,[rbx+0x14d0]
    0x220a914: call   1fa23a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::DefinitionCollection()@plt>
    0x220a919: lea    rdi,[rbx+0x14e8]
    0x220a920: call   1e8ab20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a925: lea    rdi,[rbx+0x1518]
    0x220a92c: call   1ebf430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a931: lea    rdi,[rbx+0x1548]
    0x220a938: call   1eee480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a93d: lea    rdi,[rbx+0x1578]
    0x220a944: call   1f2c3b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a949: lea    rdi,[rbx+0x15a8]
    0x220a950: call   1f88360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a955: lea    rdi,[rbx+0x15d8]
    0x220a95c: call   1f62720 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::DefinitionCollection()@plt>
    0x220a961: lea    rdi,[rbx+0x15f0]
    0x220a968: call   1ed3ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::DefinitionCollection()@plt>
    0x220a96d: lea    rdi,[rbx+0x1608]
    0x220a974: call   1e0c200 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a979: lea    rdi,[rbx+0x1638]
    0x220a980: call   1e2c530 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::DefinitionCollection()@plt>
    0x220a985: lea    rdi,[rbx+0x1650]
    0x220a98c: call   1ecc730 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionCollection()@plt>
    0x220a991: lea    rdi,[rbx+0x1668]
    0x220a998: call   1e1cb90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::DefinitionCollection()@plt>
    0x220a99d: lea    rdi,[rbx+0x1680]
    0x220a9a4: call   1e4f420 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a9a9: lea    rdi,[rbx+0x16b0]
    0x220a9b0: call   1e67a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::DefinitionCollectionWithTypeIndex()@plt>
    0x220a9b5: lea    rdi,[rbx+0x16e0]
    0x220a9bc: call   1e8cb90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionCollection()@plt>
    0x220a9c1: lea    rdi,[rbx+0x16f8]
    0x220a9c8: call   1f07710 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionCollection()@plt>
    0x220a9cd: lea    rdi,[rbx+0x1710]
    0x220a9d4: call   1f19a50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::DefinitionCollection()@plt>
    0x220a9d9: lea    rdi,[rbx+0x1728]
    0x220a9e0: call   1f86ed0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::DefinitionCollection()@plt>
    0x220a9e5: lea    rdi,[rbx+0x1740]
    0x220a9ec: call   1ee8250 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionCollection()@plt>
    0x220a9f1: lea    rdi,[rbx+0x1758]
    0x220a9f8: call   1e42ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::DefinitionCollection()@plt>
    0x220a9fd: lea    rdi,[rbx+0x1770]
    0x220aa04: call   1ea1cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa09: lea    rdi,[rbx+0x17a0]
    0x220aa10: call   1ee8490 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::DefinitionCollection()@plt>
    0x220aa15: lea    rdi,[rbx+0x17b8]
    0x220aa1c: call   1edadb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa21: lea    rdi,[rbx+0x17e8]
    0x220aa28: call   1e30740 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::DefinitionCollection()@plt>
    0x220aa2d: lea    rdi,[rbx+0x1800]
    0x220aa34: call   1e2e360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa39: lea    rdi,[rbx+0x1830]
    0x220aa40: call   1ec0b50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa45: lea    rdi,[rbx+0x1860]
    0x220aa4c: call   1f00410 <GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::DefinitionCollection()@plt>
    0x220aa51: lea    rdi,[rbx+0x1878]
    0x220aa58: call   1f1a230 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa5d: lea    rdi,[rbx+0x18a8]
    0x220aa64: call   1ed8df0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::DefinitionCollection()@plt>
    0x220aa69: lea    rdi,[rbx+0x18c0]
    0x220aa70: call   1ec1210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa75: lea    rdi,[rbx+0x18f0]
    0x220aa7c: call   1e6db30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::DefinitionCollection()@plt>
    0x220aa81: lea    rdi,[rbx+0x1908]
    0x220aa88: call   1f13210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa8d: lea    rdi,[rbx+0x1938]
    0x220aa94: call   1e02040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aa99: lea    rdi,[rbx+0x1968]
    0x220aaa0: call   1f8b540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aaa5: lea    rdi,[rbx+0x1998]
    0x220aaac: call   1f0e2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aab1: lea    rdi,[rbx+0x19c8]
    0x220aab8: call   1effa80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aabd: lea    rdi,[rbx+0x19f8]
    0x220aac4: call   1f5fd60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::DefinitionCollection()@plt>
    0x220aac9: lea    rdi,[rbx+0x1a10]
    0x220aad0: call   1ed4250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aad5: lea    rdi,[rbx+0x1a40]
    0x220aadc: call   1f7fb70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aae1: lea    rdi,[rbx+0x1a70]
    0x220aae8: call   1fa5d80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::DefinitionCollection()@plt>
    0x220aaed: lea    rdi,[rbx+0x1a88]
    0x220aaf4: call   1f2abf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::DefinitionCollection()@plt>
    0x220aaf9: lea    rdi,[rbx+0x1aa0]
    0x220ab00: call   1e4dec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab05: lea    rdi,[rbx+0x1ad0]
    0x220ab0c: call   1fb34b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::DefinitionCollection()@plt>
    0x220ab11: lea    rdi,[rbx+0x1ae8]
    0x220ab18: call   1f66ed0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab1d: lea    rdi,[rbx+0x1b18]
    0x220ab24: call   1e24cf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::DefinitionCollection()@plt>
    0x220ab29: lea    rdi,[rbx+0x1b30]
    0x220ab30: call   1f0c6e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab35: lea    rdi,[rbx+0x1b60]
    0x220ab3c: call   1f21bd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::DefinitionCollection()@plt>
    0x220ab41: lea    rdi,[rbx+0x1b78]
    0x220ab48: call   1f50030 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab4d: lea    rdi,[rbx+0x1ba8]
    0x220ab54: call   1e922e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::DefinitionCollection()@plt>
    0x220ab59: lea    rdi,[rbx+0x1bc0]
    0x220ab60: call   1f7fc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab65: lea    rdi,[rbx+0x1bf0]
    0x220ab6c: call   1f826d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::DefinitionCollection()@plt>
    0x220ab71: lea    rdi,[rbx+0x1c08]
    0x220ab78: call   1e70680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab7d: lea    rdi,[rbx+0x1c38]
    0x220ab84: call   1ea3220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::DefinitionCollection()@plt>
    0x220ab89: lea    rdi,[rbx+0x1c50]
    0x220ab90: call   1eaa3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ab95: lea    rdi,[rbx+0x1c80]
    0x220ab9c: call   1f16c80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::DefinitionCollection()@plt>
    0x220aba1: lea    rdi,[rbx+0x1c98]
    0x220aba8: call   1e4a6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::DefinitionCollectionWithTypeIndex()@plt>
    0x220abad: lea    rdi,[rbx+0x1cc8]
    0x220abb4: call   1f01d10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::DefinitionCollectionWithTypeIndex()@plt>
    0x220abb9: lea    rdi,[rbx+0x1cf8]
    0x220abc0: call   1f54f60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::DefinitionCollection()@plt>
    0x220abc5: lea    rdi,[rbx+0x1d10]
    0x220abcc: call   1f66a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::DefinitionCollectionWithTypeIndex()@plt>
    0x220abd1: lea    rdi,[rbx+0x1d40]
    0x220abd8: call   1f93520 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::DefinitionCollectionWithTypeIndex()@plt>
    0x220abdd: lea    rdi,[rbx+0x1d70]
    0x220abe4: call   1e6ce70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::DefinitionCollection()@plt>
    0x220abe9: lea    rdi,[rbx+0x1d88]
    0x220abf0: call   1f17800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::DefinitionCollectionWithTypeIndex()@plt>
    0x220abf5: lea    rdi,[rbx+0x1db8]
    0x220abfc: call   1e821a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::DefinitionCollection()@plt>
    0x220ac01: lea    rdi,[rbx+0x1dd0]
    0x220ac08: call   1e8f310 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::DefinitionCollection()@plt>
    0x220ac0d: lea    rdi,[rbx+0x1de8]
    0x220ac14: call   1e626e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac19: lea    rdi,[rbx+0x1e18]
    0x220ac20: call   1e0bea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::DefinitionCollection()@plt>
    0x220ac25: lea    rdi,[rbx+0x1e30]
    0x220ac2c: call   1f92370 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::DefinitionCollection()@plt>
    0x220ac31: lea    rdi,[rbx+0x1e48]
    0x220ac38: call   1e43330 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac3d: lea    rdi,[rbx+0x1e78]
    0x220ac44: call   1f034d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::DefinitionCollection()@plt>
    0x220ac49: lea    rdi,[rbx+0x1e90]
    0x220ac50: call   1ea8620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac55: lea    rdi,[rbx+0x1ec0]
    0x220ac5c: call   1ed6e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac61: lea    rdi,[rbx+0x1ef0]
    0x220ac68: call   1f7a160 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::DefinitionCollection()@plt>
    0x220ac6d: lea    rdi,[rbx+0x1f08]
    0x220ac74: call   1fb6430 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::DefinitionCollection()@plt>
    0x220ac79: lea    rdi,[rbx+0x1f20]
    0x220ac80: call   1f6abf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac85: lea    rdi,[rbx+0x1f50]
    0x220ac8c: call   1f1dcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac91: lea    rdi,[rbx+0x1f80]
    0x220ac98: call   1f2c390 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ac9d: lea    rdi,[rbx+0x1fb0]
    0x220aca4: call   1ee2420 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aca9: lea    rdi,[rbx+0x1fe0]
    0x220acb0: call   1f94e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::DefinitionCollectionWithTypeIndex()@plt>
    0x220acb5: lea    rdi,[rbx+0x2010]
    0x220acbc: call   1eb1000 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220acc1: lea    rdi,[rbx+0x2040]
    0x220acc8: call   1fb6af0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::DefinitionCollection()@plt>
    0x220accd: lea    rdi,[rbx+0x2058]
    0x220acd4: call   1e472c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::DefinitionCollection()@plt>
    0x220acd9: lea    rdi,[rbx+0x2070]
    0x220ace0: call   1e06d10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ace5: lea    rdi,[rbx+0x20a0]
    0x220acec: call   1e9f4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::DefinitionCollectionWithTypeIndex()@plt>
    0x220acf1: lea    rdi,[rbx+0x20d0]
    0x220acf8: call   1eaedf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::DefinitionCollectionWithTypeIndex()@plt>
    0x220acfd: lea    rdi,[rbx+0x2100]
    0x220ad04: call   1ece240 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::DefinitionCollection()@plt>
    0x220ad09: lea    rdi,[rbx+0x2118]
    0x220ad10: call   1f941a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::DefinitionCollection()@plt>
    0x220ad15: lea    rdi,[rbx+0x2130]
    0x220ad1c: call   1e148d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::DefinitionCollection()@plt>
    0x220ad21: lea    rdi,[rbx+0x2148]
    0x220ad28: call   1e758c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::DefinitionCollection()@plt>
    0x220ad2d: lea    rdi,[rbx+0x2160]
    0x220ad34: call   1e04a20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::DefinitionCollection()@plt>
    0x220ad39: lea    rdi,[rbx+0x2178]
    0x220ad40: call   1e774d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::DefinitionCollection()@plt>
    0x220ad45: lea    rdi,[rbx+0x2190]
    0x220ad4c: call   1f030f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::DefinitionCollection()@plt>
    0x220ad51: lea    rdi,[rbx+0x21a8]
    0x220ad58: call   1e26340 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::DefinitionCollection()@plt>
    0x220ad5d: lea    rdi,[rbx+0x21c0]
    0x220ad64: call   1e01da0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::DefinitionCollection()@plt>
    0x220ad69: lea    rdi,[rbx+0x21d8]
    0x220ad70: call   1ecb880 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::DefinitionCollection()@plt>
    0x220ad75: lea    rdi,[rbx+0x21f0]
    0x220ad7c: call   1e07f80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::DefinitionCollection()@plt>
    0x220ad81: lea    rdi,[rbx+0x2208]
    0x220ad88: call   1f955c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ad8d: lea    rdi,[rbx+0x2238]
    0x220ad94: call   1f7a870 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ad99: lea    rdi,[rbx+0x2268]
    0x220ada0: call   1f35d10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ada5: lea    rdi,[rbx+0x2298]
    0x220adac: call   1f9acd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::DefinitionCollection()@plt>
    0x220adb1: lea    rdi,[rbx+0x22b0]
    0x220adb8: call   1e0a600 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::DefinitionCollectionWithTypeIndex()@plt>
    0x220adbd: lea    rdi,[rbx+0x22e0]
    0x220adc4: call   1eccf90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::DefinitionCollectionWithTypeIndex()@plt>
    0x220adc9: lea    rdi,[rbx+0x2310]
    0x220add0: call   1fad9b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::DefinitionCollectionWithTypeIndex()@plt>
    0x220add5: lea    rdi,[rbx+0x2340]
    0x220addc: call   1f3a120 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::DefinitionCollection()@plt>
    0x220ade1: lea    rdi,[rbx+0x2358]
    0x220ade8: call   1f93110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::DefinitionCollection()@plt>
    0x220aded: lea    rdi,[rbx+0x2370]
    0x220adf4: call   1e65530 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::DefinitionCollection()@plt>
    0x220adf9: lea    rdi,[rbx+0x2388]
    0x220ae00: call   1f8d850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::DefinitionCollection()@plt>
    0x220ae05: lea    rdi,[rbx+0x23a0]
    0x220ae0c: call   1f245a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::DefinitionCollection()@plt>
    0x220ae11: lea    rdi,[rbx+0x23b8]
    0x220ae18: call   1f7fb60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::DefinitionCollection()@plt>
    0x220ae1d: lea    rdi,[rbx+0x23d0]
    0x220ae24: call   1e935f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::DefinitionCollection()@plt>
    0x220ae29: lea    rdi,[rbx+0x23e8]
    0x220ae30: call   1f8c260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ae35: lea    rdi,[rbx+0x2418]
    0x220ae3c: call   1eca590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ae41: lea    rdi,[rbx+0x2448]
    0x220ae48: call   1e050b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ae4d: lea    rdi,[rbx+0x2478]
    0x220ae54: call   1e177f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::DefinitionCollection()@plt>
    0x220ae59: lea    rdi,[rbx+0x2490]
    0x220ae60: call   1e5bf70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::DefinitionCollection()@plt>
    0x220ae65: lea    rdi,[rbx+0x24a8]
    0x220ae6c: call   1f91330 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ae71: lea    rdi,[rbx+0x24d8]
    0x220ae78: call   1f05640 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ae7d: lea    rdi,[rbx+0x2508]
    0x220ae84: call   1e3dc20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::DefinitionCollection()@plt>
    0x220ae89: lea    rdi,[rbx+0x2520]
    0x220ae90: call   1f17e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::DefinitionCollectionWithTypeIndex()@plt>
    0x220ae95: lea    rdi,[rbx+0x2550]
    0x220ae9c: call   1f45260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aea1: lea    rdi,[rbx+0x2580]
    0x220aea8: call   1f04620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aead: lea    rdi,[rbx+0x25b0]
    0x220aeb4: call   1f6af40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aeb9: lea    rdi,[rbx+0x25e0]
    0x220aec0: call   1e48c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aec5: lea    rdi,[rbx+0x2610]
    0x220aecc: call   1f64d00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::DefinitionCollection()@plt>
    0x220aed1: lea    rdi,[rbx+0x2628]
    0x220aed8: call   1fa74f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::DefinitionCollection()@plt>
    0x220aedd: lea    rdi,[rbx+0x2640]
    0x220aee4: call   1f442e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::DefinitionCollectionWithTypeIndex()@plt>
    0x220aee9: lea    rdi,[rbx+0x2670]
    0x220aef0: call   1e58390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::DefinitionCollection()@plt>
    0x220aef5: lea    rdi,[rbx+0x2688]
    0x220aefc: call   1f829f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::DefinitionCollectionWithTypeIndex()@plt>
    0x220af01: lea    rdi,[rbx+0x26b8]
    0x220af08: call   1e43cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220af0d: lea    rdi,[rbx+0x26e8]
    0x220af14: call   1e3df30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::DefinitionCollection()@plt>
    0x220af19: lea    rdi,[rbx+0x2700]
    0x220af20: call   1f87f70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::DefinitionCollection()@plt>
    0x220af25: lea    rdi,[rbx+0x2718]
    0x220af2c: call   1e07b90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::DefinitionCollection()@plt>
    0x220af31: lea    rdi,[rbx+0x2730]
    0x220af38: call   1f2cd80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::DefinitionCollection()@plt>
    0x220af3d: lea    rdi,[rbx+0x2748]
    0x220af44: call   1e12e80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::DefinitionCollection()@plt>
    0x220af49: lea    rdi,[rbx+0x2760]
    0x220af50: call   1f7a8f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::DefinitionCollectionWithTypeIndex()@plt>
    0x220af55: lea    rdi,[rbx+0x2790]
    0x220af5c: call   1e1dc70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::DefinitionCollection()@plt>
    0x220af61: lea    rdi,[rbx+0x27a8]
    0x220af68: call   1fb0fb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::DefinitionCollection()@plt>
    0x220af6d: lea    rdi,[rbx+0x27c0]
    0x220af74: call   1e431a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::DefinitionCollection()@plt>
    0x220af79: lea    rdi,[rbx+0x27d8]
    0x220af80: call   1e86980 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220af85: lea    rdi,[rbx+0x2808]
    0x220af8c: call   1f7eee0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::DefinitionCollectionWithTypeIndex()@plt>
    0x220af91: lea    rdi,[rbx+0x2838]
    0x220af98: call   1eead90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220af9d: lea    rdi,[rbx+0x2868]
    0x220afa4: call   1e29db0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::DefinitionCollection()@plt>
    0x220afa9: lea    rdi,[rbx+0x2880]
    0x220afb0: call   1f30060 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::DefinitionCollection()@plt>
    0x220afb5: lea    rdi,[rbx+0x2898]
    0x220afbc: call   1e24be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::DefinitionCollectionWithTypeIndex()@plt>
    0x220afc1: lea    rdi,[rbx+0x28c8]
    0x220afc8: call   1e11b90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::DefinitionCollection()@plt>
    0x220afcd: lea    rdi,[rbx+0x28e0]
    0x220afd4: call   1e5ac60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::DefinitionCollectionWithTypeIndex()@plt>
    0x220afd9: lea    rdi,[rbx+0x2910]
    0x220afe0: call   1f5c830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::DefinitionCollectionWithTypeIndex()@plt>
    0x220afe5: lea    rdi,[rbx+0x2940]
    0x220afec: call   1f29bd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::DefinitionCollection()@plt>
    0x220aff1: lea    rdi,[rbx+0x2958]
    0x220aff8: call   1edf060 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::DefinitionCollectionWithTypeIndex()@plt>
    0x220affd: lea    rdi,[rbx+0x2988]
    0x220b004: call   1e2f440 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::DefinitionCollection()@plt>
    0x220b009: lea    rdi,[rbx+0x29a0]
    0x220b010: call   1e2dc30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b015: lea    rdi,[rbx+0x29d0]
    0x220b01c: call   1f3f090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b021: lea    rdi,[rbx+0x2a00]
    0x220b028: call   1e60d10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b02d: lea    rdi,[rbx+0x2a30]
    0x220b034: call   1ead710 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b039: lea    rdi,[rbx+0x2a60]
    0x220b040: call   1e63d80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::DefinitionCollection()@plt>
    0x220b045: lea    rdi,[rbx+0x2a78]
    0x220b04c: call   1ec7d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b051: lea    rdi,[rbx+0x2aa8]
    0x220b058: call   1f1e9b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::DefinitionCollection()@plt>
    0x220b05d: lea    rdi,[rbx+0x2ac0]
    0x220b064: call   1f617f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b069: lea    rdi,[rbx+0x2af0]
    0x220b070: call   1e36070 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b075: lea    rdi,[rbx+0x2b20]
    0x220b07c: call   1f70e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b081: lea    rdi,[rbx+0x2b50]
    0x220b088: call   1e0d280 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionCollection()@plt>
    0x220b08d: lea    rdi,[rbx+0x2b68]
    0x220b094: call   1f5a2e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::DefinitionCollection()@plt>
    0x220b099: lea    rdi,[rbx+0x2b80]
    0x220b0a0: call   1ea9450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b0a5: lea    rdi,[rbx+0x2bb0]
    0x220b0ac: call   1e228a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::DefinitionCollection()@plt>
    0x220b0b1: lea    rdi,[rbx+0x2bc8]
    0x220b0b8: call   1f5bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b0bd: lea    rdi,[rbx+0x2bf8]
    0x220b0c4: call   1f0bd30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b0c9: lea    rdi,[rbx+0x2c28]
    0x220b0d0: call   1f4b0a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b0d5: lea    rdi,[rbx+0x2c58]
    0x220b0dc: call   1f08d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b0e1: lea    rdi,[rbx+0x2c88]
    0x220b0e8: call   1e3dda0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b0ed: lea    rdi,[rbx+0x2cb8]
    0x220b0f4: call   1f15e60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::DefinitionCollection()@plt>
    0x220b0f9: lea    rdi,[rbx+0x2cd0]
    0x220b100: call   1f80b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b105: lea    rdi,[rbx+0x2d00]
    0x220b10c: call   1f27db0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::DefinitionCollection()@plt>
    0x220b111: lea    rdi,[rbx+0x2d18]
    0x220b118: call   1f60040 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::DefinitionCollection()@plt>
    0x220b11d: lea    rdi,[rbx+0x2d30]
    0x220b124: call   1ee3920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b129: lea    rdi,[rbx+0x2d60]
    0x220b130: call   1e2b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b135: lea    rdi,[rbx+0x2d90]
    0x220b13c: call   1f06b70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b141: lea    rdi,[rbx+0x2dc0]
    0x220b148: call   1f0d9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b14d: lea    rdi,[rbx+0x2df0]
    0x220b154: call   1efeb20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b159: lea    rdi,[rbx+0x2e20]
    0x220b160: call   1e4de30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::DefinitionCollectionWithTypeIndex()@plt>
    0x220b165: add    rbx,0x2e50
    0x220b16c: mov    rdi,rbx
    0x220b16f: pop    rbx
    0x220b170: jmp    1f75dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::DefinitionCollectionWithTypeIndex()@plt>
    */
    throw "TODO: reconstruct 0x220a250";
}
// XP2 pending 0x220b180
GameCore::Definition::Repository::~Repository() {
    /* XP2 assembly
    0x220b180: push   rbx
    0x220b181: mov    rbx,rdi
    0x220b184: lea    rdi,[rbx+0x2e50]
    0x220b18b: call   1e90d90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b190: lea    rdi,[rbx+0x2e20]
    0x220b197: call   1e47ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b19c: lea    rdi,[rbx+0x2df0]
    0x220b1a3: call   1f756c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b1a8: lea    rdi,[rbx+0x2dc0]
    0x220b1af: call   1ec2bb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b1b4: lea    rdi,[rbx+0x2d90]
    0x220b1bb: call   1eeadf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b1c0: lea    rdi,[rbx+0x2d60]
    0x220b1c7: call   1e30f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b1cc: lea    rdi,[rbx+0x2d30]
    0x220b1d3: call   1f9b330 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b1d8: lea    rdi,[rbx+0x2d18]
    0x220b1df: call   1e87b70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::~DefinitionCollection()@plt>
    0x220b1e4: lea    rdi,[rbx+0x2d00]
    0x220b1eb: call   1f80a40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::~DefinitionCollection()@plt>
    0x220b1f0: lea    rdi,[rbx+0x2cd0]
    0x220b1f7: call   1f65eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b1fc: lea    rdi,[rbx+0x2cb8]
    0x220b203: call   1ea4500 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::~DefinitionCollection()@plt>
    0x220b208: lea    rdi,[rbx+0x2c88]
    0x220b20f: call   1eca150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b214: lea    rdi,[rbx+0x2c58]
    0x220b21b: call   1f27d90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b220: lea    rdi,[rbx+0x2c28]
    0x220b227: call   1f9bde0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b22c: lea    rdi,[rbx+0x2bf8]
    0x220b233: call   1ebf870 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b238: lea    rdi,[rbx+0x2bc8]
    0x220b23f: call   1e41840 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b244: lea    rdi,[rbx+0x2bb0]
    0x220b24b: call   1e4c470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::~DefinitionCollection()@plt>
    0x220b250: lea    rdi,[rbx+0x2b80]
    0x220b257: call   1e7a1a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b25c: lea    rdi,[rbx+0x2b68]
    0x220b263: call   1ea6d40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::~DefinitionCollection()@plt>
    0x220b268: lea    rdi,[rbx+0x2b50]
    0x220b26f: call   1fb1070 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionCollection()@plt>
    0x220b274: lea    rdi,[rbx+0x2b20]
    0x220b27b: call   1e39f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b280: lea    rdi,[rbx+0x2af0]
    0x220b287: call   1e5f480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b28c: lea    rdi,[rbx+0x2ac0]
    0x220b293: call   1f2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b298: lea    rdi,[rbx+0x2aa8]
    0x220b29f: call   1eda6c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::~DefinitionCollection()@plt>
    0x220b2a4: lea    rdi,[rbx+0x2a78]
    0x220b2ab: call   1e00be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b2b0: lea    rdi,[rbx+0x2a60]
    0x220b2b7: call   1f7e050 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::~DefinitionCollection()@plt>
    0x220b2bc: lea    rdi,[rbx+0x2a30]
    0x220b2c3: call   1eec310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b2c8: lea    rdi,[rbx+0x2a00]
    0x220b2cf: call   1f15f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b2d4: lea    rdi,[rbx+0x29d0]
    0x220b2db: call   1e7dfd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b2e0: lea    rdi,[rbx+0x29a0]
    0x220b2e7: call   1f02fb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b2ec: lea    rdi,[rbx+0x2988]
    0x220b2f3: call   1f8f030 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::~DefinitionCollection()@plt>
    0x220b2f8: lea    rdi,[rbx+0x2958]
    0x220b2ff: call   1eafd80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b304: lea    rdi,[rbx+0x2940]
    0x220b30b: call   1dffb60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::~DefinitionCollection()@plt>
    0x220b310: lea    rdi,[rbx+0x2910]
    0x220b317: call   1eb4990 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b31c: lea    rdi,[rbx+0x28e0]
    0x220b323: call   1ec0b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b328: lea    rdi,[rbx+0x28c8]
    0x220b32f: call   1faaed0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::~DefinitionCollection()@plt>
    0x220b334: lea    rdi,[rbx+0x2898]
    0x220b33b: call   1e22be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b340: lea    rdi,[rbx+0x2880]
    0x220b347: call   1e77350 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::~DefinitionCollection()@plt>
    0x220b34c: lea    rdi,[rbx+0x2868]
    0x220b353: call   1e16660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionCollection()@plt>
    0x220b358: lea    rdi,[rbx+0x2838]
    0x220b35f: call   1ea07e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b364: lea    rdi,[rbx+0x2808]
    0x220b36b: call   1ec3bb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b370: lea    rdi,[rbx+0x27d8]
    0x220b377: call   1e2c940 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b37c: lea    rdi,[rbx+0x27c0]
    0x220b383: call   1e2f1b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::~DefinitionCollection()@plt>
    0x220b388: lea    rdi,[rbx+0x27a8]
    0x220b38f: call   1f57990 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::~DefinitionCollection()@plt>
    0x220b394: lea    rdi,[rbx+0x2790]
    0x220b39b: call   1f0f6c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::~DefinitionCollection()@plt>
    0x220b3a0: lea    rdi,[rbx+0x2760]
    0x220b3a7: call   1ebc210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b3ac: lea    rdi,[rbx+0x2748]
    0x220b3b3: call   1f66ba0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::~DefinitionCollection()@plt>
    0x220b3b8: lea    rdi,[rbx+0x2730]
    0x220b3bf: call   1f056e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::~DefinitionCollection()@plt>
    0x220b3c4: lea    rdi,[rbx+0x2718]
    0x220b3cb: call   1f6bb50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::~DefinitionCollection()@plt>
    0x220b3d0: lea    rdi,[rbx+0x2700]
    0x220b3d7: call   1edc800 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionCollection()@plt>
    0x220b3dc: lea    rdi,[rbx+0x26e8]
    0x220b3e3: call   1e1ff60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionCollection()@plt>
    0x220b3e8: lea    rdi,[rbx+0x26b8]
    0x220b3ef: call   1ef3220 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b3f4: lea    rdi,[rbx+0x2688]
    0x220b3fb: call   1e90170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b400: lea    rdi,[rbx+0x2670]
    0x220b407: call   1f12680 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionCollection()@plt>
    0x220b40c: lea    rdi,[rbx+0x2640]
    0x220b413: call   1e27c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b418: lea    rdi,[rbx+0x2628]
    0x220b41f: call   1eef940 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::~DefinitionCollection()@plt>
    0x220b424: lea    rdi,[rbx+0x2610]
    0x220b42b: call   1e65e50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::~DefinitionCollection()@plt>
    0x220b430: lea    rdi,[rbx+0x25e0]
    0x220b437: call   1e27330 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b43c: lea    rdi,[rbx+0x25b0]
    0x220b443: call   1e025b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b448: lea    rdi,[rbx+0x2580]
    0x220b44f: call   1e55da0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b454: lea    rdi,[rbx+0x2550]
    0x220b45b: call   1f9f880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b460: lea    rdi,[rbx+0x2520]
    0x220b467: call   1ed56f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b46c: lea    rdi,[rbx+0x2508]
    0x220b473: call   1f57f30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::~DefinitionCollection()@plt>
    0x220b478: lea    rdi,[rbx+0x24d8]
    0x220b47f: call   1e965b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b484: lea    rdi,[rbx+0x24a8]
    0x220b48b: call   1ea0520 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b490: lea    rdi,[rbx+0x2490]
    0x220b497: call   1e030a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::~DefinitionCollection()@plt>
    0x220b49c: lea    rdi,[rbx+0x2478]
    0x220b4a3: call   1f4bee0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::~DefinitionCollection()@plt>
    0x220b4a8: lea    rdi,[rbx+0x2448]
    0x220b4af: call   1f96760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b4b4: lea    rdi,[rbx+0x2418]
    0x220b4bb: call   1f4f2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b4c0: lea    rdi,[rbx+0x23e8]
    0x220b4c7: call   1f3fa00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b4cc: lea    rdi,[rbx+0x23d0]
    0x220b4d3: call   1ebaeb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionCollection()@plt>
    0x220b4d8: lea    rdi,[rbx+0x23b8]
    0x220b4df: call   1ec5a80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::~DefinitionCollection()@plt>
    0x220b4e4: lea    rdi,[rbx+0x23a0]
    0x220b4eb: call   1e2c390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::~DefinitionCollection()@plt>
    0x220b4f0: lea    rdi,[rbx+0x2388]
    0x220b4f7: call   1e8b680 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::~DefinitionCollection()@plt>
    0x220b4fc: lea    rdi,[rbx+0x2370]
    0x220b503: call   1e434e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::~DefinitionCollection()@plt>
    0x220b508: lea    rdi,[rbx+0x2358]
    0x220b50f: call   1f48720 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::~DefinitionCollection()@plt>
    0x220b514: lea    rdi,[rbx+0x2340]
    0x220b51b: call   1e3ced0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::~DefinitionCollection()@plt>
    0x220b520: lea    rdi,[rbx+0x2310]
    0x220b527: call   1ee4c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b52c: lea    rdi,[rbx+0x22e0]
    0x220b533: call   1f92c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b538: lea    rdi,[rbx+0x22b0]
    0x220b53f: call   1f57890 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b544: lea    rdi,[rbx+0x2298]
    0x220b54b: call   1fa2db0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::~DefinitionCollection()@plt>
    0x220b550: lea    rdi,[rbx+0x2268]
    0x220b557: call   1efb620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b55c: lea    rdi,[rbx+0x2238]
    0x220b563: call   1eab7c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b568: lea    rdi,[rbx+0x2208]
    0x220b56f: call   1f5d910 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b574: lea    rdi,[rbx+0x21f0]
    0x220b57b: call   1eb5a90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionCollection()@plt>
    0x220b580: lea    rdi,[rbx+0x21d8]
    0x220b587: call   1edaa70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionCollection()@plt>
    0x220b58c: lea    rdi,[rbx+0x21c0]
    0x220b593: call   1e07f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionCollection()@plt>
    0x220b598: lea    rdi,[rbx+0x21a8]
    0x220b59f: call   1ee0f00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::~DefinitionCollection()@plt>
    0x220b5a4: lea    rdi,[rbx+0x2190]
    0x220b5ab: call   1e67390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::~DefinitionCollection()@plt>
    0x220b5b0: lea    rdi,[rbx+0x2178]
    0x220b5b7: call   1f68290 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::~DefinitionCollection()@plt>
    0x220b5bc: lea    rdi,[rbx+0x2160]
    0x220b5c3: call   1e26c10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::~DefinitionCollection()@plt>
    0x220b5c8: lea    rdi,[rbx+0x2148]
    0x220b5cf: call   1e9aa40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionCollection()@plt>
    0x220b5d4: lea    rdi,[rbx+0x2130]
    0x220b5db: call   1edbfd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::~DefinitionCollection()@plt>
    0x220b5e0: lea    rdi,[rbx+0x2118]
    0x220b5e7: call   1e49ff0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::~DefinitionCollection()@plt>
    0x220b5ec: lea    rdi,[rbx+0x2100]
    0x220b5f3: call   1e1f470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionCollection()@plt>
    0x220b5f8: lea    rdi,[rbx+0x20d0]
    0x220b5ff: call   1e1bb20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b604: lea    rdi,[rbx+0x20a0]
    0x220b60b: call   1eabd60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b610: lea    rdi,[rbx+0x2070]
    0x220b617: call   1f136c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b61c: lea    rdi,[rbx+0x2058]
    0x220b623: call   1e9f990 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::~DefinitionCollection()@plt>
    0x220b628: lea    rdi,[rbx+0x2040]
    0x220b62f: call   1f5bc10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::~DefinitionCollection()@plt>
    0x220b634: lea    rdi,[rbx+0x2010]
    0x220b63b: call   1e8d0f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b640: lea    rdi,[rbx+0x1fe0]
    0x220b647: call   1e347a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b64c: lea    rdi,[rbx+0x1fb0]
    0x220b653: call   1f3c990 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b658: lea    rdi,[rbx+0x1f80]
    0x220b65f: call   1f79830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b664: lea    rdi,[rbx+0x1f50]
    0x220b66b: call   1f1bf20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b670: lea    rdi,[rbx+0x1f20]
    0x220b677: call   1efaa80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b67c: lea    rdi,[rbx+0x1f08]
    0x220b683: call   1e3f290 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::~DefinitionCollection()@plt>
    0x220b688: lea    rdi,[rbx+0x1ef0]
    0x220b68f: call   1ee01a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionCollection()@plt>
    0x220b694: lea    rdi,[rbx+0x1ec0]
    0x220b69b: call   1f4c270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b6a0: lea    rdi,[rbx+0x1e90]
    0x220b6a7: call   1fa7170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b6ac: lea    rdi,[rbx+0x1e78]
    0x220b6b3: call   1e8e220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::~DefinitionCollection()@plt>
    0x220b6b8: lea    rdi,[rbx+0x1e48]
    0x220b6bf: call   1f5cd90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b6c4: lea    rdi,[rbx+0x1e30]
    0x220b6cb: call   1ef2140 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionCollection()@plt>
    0x220b6d0: lea    rdi,[rbx+0x1e18]
    0x220b6d7: call   1fb03c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::~DefinitionCollection()@plt>
    0x220b6dc: lea    rdi,[rbx+0x1de8]
    0x220b6e3: call   1f1c800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b6e8: lea    rdi,[rbx+0x1dd0]
    0x220b6ef: call   1e017c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::~DefinitionCollection()@plt>
    0x220b6f4: lea    rdi,[rbx+0x1db8]
    0x220b6fb: call   1f9be50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::~DefinitionCollection()@plt>
    0x220b700: lea    rdi,[rbx+0x1d88]
    0x220b707: call   1e31d10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b70c: lea    rdi,[rbx+0x1d70]
    0x220b713: call   1ed3b90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::~DefinitionCollection()@plt>
    0x220b718: lea    rdi,[rbx+0x1d40]
    0x220b71f: call   1f01a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b724: lea    rdi,[rbx+0x1d10]
    0x220b72b: call   1e8e0b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b730: lea    rdi,[rbx+0x1cf8]
    0x220b737: call   1ec28b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::~DefinitionCollection()@plt>
    0x220b73c: lea    rdi,[rbx+0x1cc8]
    0x220b743: call   1f4ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b748: lea    rdi,[rbx+0x1c98]
    0x220b74f: call   1e34590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b754: lea    rdi,[rbx+0x1c80]
    0x220b75b: call   1e68e20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::~DefinitionCollection()@plt>
    0x220b760: lea    rdi,[rbx+0x1c50]
    0x220b767: call   1f72bb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b76c: lea    rdi,[rbx+0x1c38]
    0x220b773: call   1e4af70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::~DefinitionCollection()@plt>
    0x220b778: lea    rdi,[rbx+0x1c08]
    0x220b77f: call   1e1df20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b784: lea    rdi,[rbx+0x1bf0]
    0x220b78b: call   1e85070 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::~DefinitionCollection()@plt>
    0x220b790: lea    rdi,[rbx+0x1bc0]
    0x220b797: call   1f5d710 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b79c: lea    rdi,[rbx+0x1ba8]
    0x220b7a3: call   1e6dce0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::~DefinitionCollection()@plt>
    0x220b7a8: lea    rdi,[rbx+0x1b78]
    0x220b7af: call   1e6df00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b7b4: lea    rdi,[rbx+0x1b60]
    0x220b7bb: call   1ed6040 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::~DefinitionCollection()@plt>
    0x220b7c0: lea    rdi,[rbx+0x1b30]
    0x220b7c7: call   1e0ebd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b7cc: lea    rdi,[rbx+0x1b18]
    0x220b7d3: call   1fa0e80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::~DefinitionCollection()@plt>
    0x220b7d8: lea    rdi,[rbx+0x1ae8]
    0x220b7df: call   1ee4540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b7e4: lea    rdi,[rbx+0x1ad0]
    0x220b7eb: call   1fab890 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::~DefinitionCollection()@plt>
    0x220b7f0: lea    rdi,[rbx+0x1aa0]
    0x220b7f7: call   1f77fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b7fc: lea    rdi,[rbx+0x1a88]
    0x220b803: call   1f0f7c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::~DefinitionCollection()@plt>
    0x220b808: lea    rdi,[rbx+0x1a70]
    0x220b80f: call   1f65d40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::~DefinitionCollection()@plt>
    0x220b814: lea    rdi,[rbx+0x1a40]
    0x220b81b: call   1f93350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b820: lea    rdi,[rbx+0x1a10]
    0x220b827: call   1ee3090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b82c: lea    rdi,[rbx+0x19f8]
    0x220b833: call   1e619d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::~DefinitionCollection()@plt>
    0x220b838: lea    rdi,[rbx+0x19c8]
    0x220b83f: call   1edd4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b844: lea    rdi,[rbx+0x1998]
    0x220b84b: call   1f31e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b850: lea    rdi,[rbx+0x1968]
    0x220b857: call   1f1c090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b85c: lea    rdi,[rbx+0x1938]
    0x220b863: call   1f9aac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b868: lea    rdi,[rbx+0x1908]
    0x220b86f: call   1ed54b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b874: lea    rdi,[rbx+0x18f0]
    0x220b87b: call   1f4fdd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::~DefinitionCollection()@plt>
    0x220b880: lea    rdi,[rbx+0x18c0]
    0x220b887: call   1e3d5f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b88c: lea    rdi,[rbx+0x18a8]
    0x220b893: call   1ef76e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionCollection()@plt>
    0x220b898: lea    rdi,[rbx+0x1878]
    0x220b89f: call   1f7f7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b8a4: lea    rdi,[rbx+0x1860]
    0x220b8ab: call   1f110e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::~DefinitionCollection()@plt>
    0x220b8b0: lea    rdi,[rbx+0x1830]
    0x220b8b7: call   1e0c810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b8bc: lea    rdi,[rbx+0x1800]
    0x220b8c3: call   1f343f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b8c8: lea    rdi,[rbx+0x17e8]
    0x220b8cf: call   1f48cf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::~DefinitionCollection()@plt>
    0x220b8d4: lea    rdi,[rbx+0x17b8]
    0x220b8db: call   1f79490 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b8e0: lea    rdi,[rbx+0x17a0]
    0x220b8e7: call   1e64be0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::~DefinitionCollection()@plt>
    0x220b8ec: lea    rdi,[rbx+0x1770]
    0x220b8f3: call   1f7da20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b8f8: lea    rdi,[rbx+0x1758]
    0x220b8ff: call   1e15040 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::~DefinitionCollection()@plt>
    0x220b904: lea    rdi,[rbx+0x1740]
    0x220b90b: call   1fb04b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionCollection()@plt>
    0x220b910: lea    rdi,[rbx+0x1728]
    0x220b917: call   1e28b60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::~DefinitionCollection()@plt>
    0x220b91c: lea    rdi,[rbx+0x1710]
    0x220b923: call   1ef6120 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::~DefinitionCollection()@plt>
    0x220b928: lea    rdi,[rbx+0x16f8]
    0x220b92f: call   1e14a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionCollection()@plt>
    0x220b934: lea    rdi,[rbx+0x16e0]
    0x220b93b: call   1ea7f60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionCollection()@plt>
    0x220b940: lea    rdi,[rbx+0x16b0]
    0x220b947: call   1ec2720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b94c: lea    rdi,[rbx+0x1680]
    0x220b953: call   1f12d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b958: lea    rdi,[rbx+0x1668]
    0x220b95f: call   1ea0d50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::~DefinitionCollection()@plt>
    0x220b964: lea    rdi,[rbx+0x1650]
    0x220b96b: call   1f335a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionCollection()@plt>
    0x220b970: lea    rdi,[rbx+0x1638]
    0x220b977: call   1e99020 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::~DefinitionCollection()@plt>
    0x220b97c: lea    rdi,[rbx+0x1608]
    0x220b983: call   1f569e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b988: lea    rdi,[rbx+0x15f0]
    0x220b98f: call   1f673c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::~DefinitionCollection()@plt>
    0x220b994: lea    rdi,[rbx+0x15d8]
    0x220b99b: call   1f17870 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::~DefinitionCollection()@plt>
    0x220b9a0: lea    rdi,[rbx+0x15a8]
    0x220b9a7: call   1dfff60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b9ac: lea    rdi,[rbx+0x1578]
    0x220b9b3: call   1f32950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b9b8: lea    rdi,[rbx+0x1548]
    0x220b9bf: call   1f3bbb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b9c4: lea    rdi,[rbx+0x1518]
    0x220b9cb: call   1f6dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b9d0: lea    rdi,[rbx+0x14e8]
    0x220b9d7: call   1f6a370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220b9dc: lea    rdi,[rbx+0x14d0]
    0x220b9e3: call   1e96990 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::~DefinitionCollection()@plt>
    0x220b9e8: lea    rdi,[rbx+0x14b8]
    0x220b9ef: call   1eb2250 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::~DefinitionCollection()@plt>
    0x220b9f4: lea    rdi,[rbx+0x14a0]
    0x220b9fb: call   1e4fa10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::~DefinitionCollection()@plt>
    0x220ba00: lea    rdi,[rbx+0x1470]
    0x220ba07: call   1e99c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba0c: lea    rdi,[rbx+0x1440]
    0x220ba13: call   1f3eea0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba18: lea    rdi,[rbx+0x1410]
    0x220ba1f: call   1faefe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba24: lea    rdi,[rbx+0x13e0]
    0x220ba2b: call   1e46ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba30: lea    rdi,[rbx+0x13b0]
    0x220ba37: call   1f652c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba3c: lea    rdi,[rbx+0x1398]
    0x220ba43: call   1f40ad0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::~DefinitionCollection()@plt>
    0x220ba48: lea    rdi,[rbx+0x1380]
    0x220ba4f: call   1fafe50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::~DefinitionCollection()@plt>
    0x220ba54: lea    rdi,[rbx+0x1368]
    0x220ba5b: call   1ecfaa0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::~DefinitionCollection()@plt>
    0x220ba60: lea    rdi,[rbx+0x1350]
    0x220ba67: call   1f890f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::~DefinitionCollection()@plt>
    0x220ba6c: lea    rdi,[rbx+0x1320]
    0x220ba73: call   1ecfcb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba78: lea    rdi,[rbx+0x12f0]
    0x220ba7f: call   1e5ef00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba84: lea    rdi,[rbx+0x12d8]
    0x220ba8b: call   1f651f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::~DefinitionCollection()@plt>
    0x220ba90: lea    rdi,[rbx+0x12a8]
    0x220ba97: call   1e8ac90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220ba9c: lea    rdi,[rbx+0x1278]
    0x220baa3: call   1f53a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220baa8: lea    rdi,[rbx+0x1248]
    0x220baaf: call   1e15570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bab4: lea    rdi,[rbx+0x1218]
    0x220babb: call   1f91820 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bac0: lea    rdi,[rbx+0x11e8]
    0x220bac7: call   1eea060 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bacc: lea    rdi,[rbx+0x11b8]
    0x220bad3: call   1f40540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bad8: lea    rdi,[rbx+0x1188]
    0x220badf: call   1eb3a00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bae4: lea    rdi,[rbx+0x1170]
    0x220baeb: call   1e62b10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::~DefinitionCollection()@plt>
    0x220baf0: lea    rdi,[rbx+0x1140]
    0x220baf7: call   1e8bbc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bafc: lea    rdi,[rbx+0x1110]
    0x220bb03: call   1e54830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb08: lea    rdi,[rbx+0x10e0]
    0x220bb0f: call   1ecf310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb14: lea    rdi,[rbx+0x10b0]
    0x220bb1b: call   1f41a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb20: lea    rdi,[rbx+0x1080]
    0x220bb27: call   1e9ed30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb2c: lea    rdi,[rbx+0x1068]
    0x220bb33: call   1f4f9b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::~DefinitionCollection()@plt>
    0x220bb38: lea    rdi,[rbx+0x1038]
    0x220bb3f: call   1ec4bc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb44: lea    rdi,[rbx+0x1020]
    0x220bb4b: call   1e883f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::~DefinitionCollection()@plt>
    0x220bb50: lea    rdi,[rbx+0xff0]
    0x220bb57: call   1f2bc30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb5c: lea    rdi,[rbx+0xfc0]
    0x220bb63: call   1f65790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb68: lea    rdi,[rbx+0xfa8]
    0x220bb6f: call   1e238a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionCollection()@plt>
    0x220bb74: lea    rdi,[rbx+0xf78]
    0x220bb7b: call   1e42140 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb80: lea    rdi,[rbx+0xf48]
    0x220bb87: call   1e716a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bb8c: lea    rdi,[rbx+0xf30]
    0x220bb93: call   1f3fab0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::~DefinitionCollection()@plt>
    0x220bb98: lea    rdi,[rbx+0xf00]
    0x220bb9f: call   1e106f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bba4: lea    rdi,[rbx+0xee8]
    0x220bbab: call   1f9d2c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::~DefinitionCollection()@plt>
    0x220bbb0: lea    rdi,[rbx+0xeb8]
    0x220bbb7: call   1ee9c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bbbc: lea    rdi,[rbx+0xea0]
    0x220bbc3: call   1f944a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::~DefinitionCollection()@plt>
    0x220bbc8: lea    rdi,[rbx+0xe88]
    0x220bbcf: call   1edbb50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::~DefinitionCollection()@plt>
    0x220bbd4: lea    rdi,[rbx+0xe70]
    0x220bbdb: call   1f75e60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::~DefinitionCollection()@plt>
    0x220bbe0: lea    rdi,[rbx+0xe58]
    0x220bbe7: call   1e39c00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::~DefinitionCollection()@plt>
    0x220bbec: lea    rdi,[rbx+0xe40]
    0x220bbf3: call   1eebf20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::~DefinitionCollection()@plt>
    0x220bbf8: lea    rdi,[rbx+0xe10]
    0x220bbff: call   1e074e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc04: lea    rdi,[rbx+0xde0]
    0x220bc0b: call   1e1c620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc10: lea    rdi,[rbx+0xdb0]
    0x220bc17: call   1e985c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc1c: lea    rdi,[rbx+0xd80]
    0x220bc23: call   1e585a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc28: lea    rdi,[rbx+0xd50]
    0x220bc2f: call   1ece7f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc34: lea    rdi,[rbx+0xd38]
    0x220bc3b: call   1e6ae80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::~DefinitionCollection()@plt>
    0x220bc40: lea    rdi,[rbx+0xd08]
    0x220bc47: call   1e44500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc4c: lea    rdi,[rbx+0xcf0]
    0x220bc53: call   1ec7760 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::~DefinitionCollection()@plt>
    0x220bc58: lea    rdi,[rbx+0xcc0]
    0x220bc5f: call   1e0ec80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc64: lea    rdi,[rbx+0xc90]
    0x220bc6b: call   1fb1050 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc70: lea    rdi,[rbx+0xc60]
    0x220bc77: call   1e49000 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc7c: lea    rdi,[rbx+0xc30]
    0x220bc83: call   1f57de0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bc88: lea    rdi,[rbx+0xc18]
    0x220bc8f: call   1f4f7a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::~DefinitionCollection()@plt>
    0x220bc94: lea    rdi,[rbx+0xc00]
    0x220bc9b: call   1edbd50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::~DefinitionCollection()@plt>
    0x220bca0: lea    rdi,[rbx+0xbe8]
    0x220bca7: call   1e9c4f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::~DefinitionCollection()@plt>
    0x220bcac: lea    rdi,[rbx+0xbd0]
    0x220bcb3: call   1e61620 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::~DefinitionCollection()@plt>
    0x220bcb8: lea    rdi,[rbx+0xbb8]
    0x220bcbf: call   1e1a0e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::~DefinitionCollection()@plt>
    0x220bcc4: lea    rdi,[rbx+0xba0]
    0x220bccb: call   1e2c000 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::~DefinitionCollection()@plt>
    0x220bcd0: lea    rdi,[rbx+0xb70]
    0x220bcd7: call   1f45410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bcdc: lea    rdi,[rbx+0xb40]
    0x220bce3: call   1e7d100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bce8: lea    rdi,[rbx+0xb10]
    0x220bcef: call   1edd8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bcf4: lea    rdi,[rbx+0xae0]
    0x220bcfb: call   1f24ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd00: lea    rdi,[rbx+0xac8]
    0x220bd07: call   1ecb830 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::~DefinitionCollection()@plt>
    0x220bd0c: lea    rdi,[rbx+0xab0]
    0x220bd13: call   1f4e340 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::~DefinitionCollection()@plt>
    0x220bd18: lea    rdi,[rbx+0xa80]
    0x220bd1f: call   1f39960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd24: lea    rdi,[rbx+0xa68]
    0x220bd2b: call   1f404c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::~DefinitionCollection()@plt>
    0x220bd30: lea    rdi,[rbx+0xa50]
    0x220bd37: call   1f07ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionCollection()@plt>
    0x220bd3c: lea    rdi,[rbx+0xa20]
    0x220bd43: call   1f97640 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd48: lea    rdi,[rbx+0xa08]
    0x220bd4f: call   1e78e00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::~DefinitionCollection()@plt>
    0x220bd54: lea    rdi,[rbx+0x9d8]
    0x220bd5b: call   1f849c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd60: lea    rdi,[rbx+0x9a8]
    0x220bd67: call   1f9e7a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd6c: lea    rdi,[rbx+0x978]
    0x220bd73: call   1e57a50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd78: lea    rdi,[rbx+0x948]
    0x220bd7f: call   1eb14d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd84: lea    rdi,[rbx+0x918]
    0x220bd8b: call   1f740b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd90: lea    rdi,[rbx+0x8e8]
    0x220bd97: call   1e34db0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bd9c: lea    rdi,[rbx+0x8b8]
    0x220bda3: call   1e6ad90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bda8: lea    rdi,[rbx+0x888]
    0x220bdaf: call   1eee7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bdb4: lea    rdi,[rbx+0x870]
    0x220bdbb: call   1f1d4a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::~DefinitionCollection()@plt>
    0x220bdc0: lea    rdi,[rbx+0x840]
    0x220bdc7: call   1f56cb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bdcc: lea    rdi,[rbx+0x828]
    0x220bdd3: call   1e14510 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::~DefinitionCollection()@plt>
    0x220bdd8: lea    rdi,[rbx+0x810]
    0x220bddf: call   1e29330 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::~DefinitionCollection()@plt>
    0x220bde4: lea    rdi,[rbx+0x7e0]
    0x220bdeb: call   1e74ea0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bdf0: lea    rdi,[rbx+0x7c8]
    0x220bdf7: call   1ec0c40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::~DefinitionCollection()@plt>
    0x220bdfc: lea    rdi,[rbx+0x798]
    0x220be03: call   1f65960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be08: lea    rdi,[rbx+0x780]
    0x220be0f: call   1f76180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::~DefinitionCollection()@plt>
    0x220be14: lea    rdi,[rbx+0x750]
    0x220be1b: call   1e246e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be20: lea    rdi,[rbx+0x738]
    0x220be27: call   1f9ab70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::~DefinitionCollection()@plt>
    0x220be2c: lea    rdi,[rbx+0x720]
    0x220be33: call   1f0be10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::~DefinitionCollection()@plt>
    0x220be38: lea    rdi,[rbx+0x6f0]
    0x220be3f: call   1f95770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be44: lea    rdi,[rbx+0x6d8]
    0x220be4b: call   1e26e10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::~DefinitionCollection()@plt>
    0x220be50: lea    rdi,[rbx+0x6c0]
    0x220be57: call   1f44ab0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::~DefinitionCollection()@plt>
    0x220be5c: lea    rdi,[rbx+0x690]
    0x220be63: call   1e60030 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be68: lea    rdi,[rbx+0x660]
    0x220be6f: call   1e3d2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be74: lea    rdi,[rbx+0x648]
    0x220be7b: call   1e94c10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::~DefinitionCollection()@plt>
    0x220be80: lea    rdi,[rbx+0x618]
    0x220be87: call   1e67b80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be8c: lea    rdi,[rbx+0x5e8]
    0x220be93: call   1e07530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220be98: lea    rdi,[rbx+0x5d0]
    0x220be9f: call   1ea4960 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::~DefinitionCollection()@plt>
    0x220bea4: lea    rdi,[rbx+0x5b8]
    0x220beab: call   1f97700 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::~DefinitionCollection()@plt>
    0x220beb0: lea    rdi,[rbx+0x588]
    0x220beb7: call   1ec52c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bebc: lea    rdi,[rbx+0x570]
    0x220bec3: call   1eecee0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::~DefinitionCollection()@plt>
    0x220bec8: lea    rdi,[rbx+0x558]
    0x220becf: call   1f7c7a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::~DefinitionCollection()@plt>
    0x220bed4: lea    rdi,[rbx+0x540]
    0x220bedb: call   1e2f740 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::~DefinitionCollection()@plt>
    0x220bee0: lea    rdi,[rbx+0x528]
    0x220bee7: call   1edf790 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::~DefinitionCollection()@plt>
    0x220beec: lea    rdi,[rbx+0x4f8]
    0x220bef3: call   1f4a7a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bef8: lea    rdi,[rbx+0x4c8]
    0x220beff: call   1f2ebf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bf04: lea    rdi,[rbx+0x4b0]
    0x220bf0b: call   1f20ab0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::~DefinitionCollection()@plt>
    0x220bf10: lea    rdi,[rbx+0x498]
    0x220bf17: call   1f0cca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::~DefinitionCollection()@plt>
    0x220bf1c: lea    rdi,[rbx+0x480]
    0x220bf23: call   1e43710 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::~DefinitionCollection()@plt>
    0x220bf28: lea    rdi,[rbx+0x468]
    0x220bf2f: call   1e40de0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::~DefinitionCollection()@plt>
    0x220bf34: lea    rdi,[rbx+0x450]
    0x220bf3b: call   1e28f50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::~DefinitionCollection()@plt>
    0x220bf40: lea    rdi,[rbx+0x420]
    0x220bf47: call   1efffa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bf4c: lea    rdi,[rbx+0x3f0]
    0x220bf53: call   1eb89b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bf58: lea    rdi,[rbx+0x3d8]
    0x220bf5f: call   1f3ec50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::~DefinitionCollection()@plt>
    0x220bf64: lea    rdi,[rbx+0x3c0]
    0x220bf6b: call   1ed3da0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::~DefinitionCollection()@plt>
    0x220bf70: lea    rdi,[rbx+0x3a8]
    0x220bf77: call   1fb6c50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionCollection()@plt>
    0x220bf7c: lea    rdi,[rbx+0x378]
    0x220bf83: call   1ee4960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bf88: lea    rdi,[rbx+0x348]
    0x220bf8f: call   1ef27e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bf94: lea    rdi,[rbx+0x330]
    0x220bf9b: call   1ed9bf0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::~DefinitionCollection()@plt>
    0x220bfa0: lea    rdi,[rbx+0x300]
    0x220bfa7: call   1e7aeb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bfac: lea    rdi,[rbx+0x2e8]
    0x220bfb3: call   1f44a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::~DefinitionCollection()@plt>
    0x220bfb8: lea    rdi,[rbx+0x2d0]
    0x220bfbf: call   1fa4700 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::~DefinitionCollection()@plt>
    0x220bfc4: lea    rdi,[rbx+0x2a0]
    0x220bfcb: call   1f04ee0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bfd0: lea    rdi,[rbx+0x288]
    0x220bfd7: call   1fa4a30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::~DefinitionCollection()@plt>
    0x220bfdc: lea    rdi,[rbx+0x270]
    0x220bfe3: call   1e807e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::~DefinitionCollection()@plt>
    0x220bfe8: lea    rdi,[rbx+0x240]
    0x220bfef: call   1e63bb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220bff4: lea    rdi,[rbx+0x210]
    0x220bffb: call   1e6a480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c000: lea    rdi,[rbx+0x1f8]
    0x220c007: call   1e29710 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::~DefinitionCollection()@plt>
    0x220c00c: lea    rdi,[rbx+0x1c8]
    0x220c013: call   1fab8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c018: lea    rdi,[rbx+0x1b0]
    0x220c01f: call   1f370b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::~DefinitionCollection()@plt>
    0x220c024: lea    rdi,[rbx+0x180]
    0x220c02b: call   1efae90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c030: lea    rdi,[rbx+0x150]
    0x220c037: call   1e6afd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c03c: lea    rdi,[rbx+0x120]
    0x220c043: call   1f71720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c048: lea    rdi,[rbx+0x108]
    0x220c04f: call   1e6ff30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::~DefinitionCollection()@plt>
    0x220c054: lea    rdi,[rbx+0xd8]
    0x220c05b: call   1f8cf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c060: lea    rdi,[rbx+0xc0]
    0x220c067: call   1e208f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::~DefinitionCollection()@plt>
    0x220c06c: lea    rdi,[rbx+0xa8]
    0x220c073: call   1e54e80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::~DefinitionCollection()@plt>
    0x220c078: lea    rdi,[rbx+0x78]
    0x220c07c: call   1e0f370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c081: lea    rdi,[rbx+0x60]
    0x220c085: call   1f23480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::~DefinitionCollection()@plt>
    0x220c08a: lea    rdi,[rbx+0x30]
    0x220c08e: call   1e6fc30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::~DefinitionCollectionWithTypeIndex()@plt>
    0x220c093: lea    rdi,[rbx+0x18]
    0x220c097: call   1e8a0f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::~DefinitionCollection()@plt>
    0x220c09c: mov    rdi,rbx
    0x220c09f: pop    rbx
    0x220c0a0: jmp    1e5f3d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::~DefinitionCollection()@plt>
    */
    throw "TODO: reconstruct 0x220b180";
}
// XP2 pending 0x220c0b0
void GameCore::Definition::Repository::Initialize(Database::IDatabaseConnection1 * db) {
    /* XP2 assembly
    0x220c0b0: push   rbp
    0x220c0b1: push   r15
    0x220c0b3: push   r14
    0x220c0b5: push   r13
    0x220c0b7: push   r12
    0x220c0b9: push   rbx
    0x220c0ba: sub    rsp,0xa28
    0x220c0c1: mov    r13,rsi
    0x220c0c4: mov    r15,rdi
    0x220c0c7: lea    rbx,[rsp+0xa20]
    0x220c0cf: mov    rdi,rbx
    0x220c0d2: call   1e14370 <GameCore::Definition::DefinitionCollectionBuilder::DefinitionCollectionBuilder(Database::IDatabaseConnection1*)@plt>
    0x220c0d7: mov    rdi,rbx
    0x220c0da: mov    rsi,r15
    0x220c0dd: call   1ea1910 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Adjacency_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&)@plt>
    0x220c0e2: lea    rsi,[r15+0x18]
    0x220c0e6: mov    QWORD PTR [rsp+0x2a0],rsi
    0x220c0ee: mov    rdi,rbx
    0x220c0f1: call   1e62cb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>&)@plt>
    0x220c0f6: lea    rsi,[r15+0x30]
    0x220c0fa: mov    QWORD PTR [rsp+0xb8],rsi
    0x220c102: mov    rdi,rbx
    0x220c105: call   1ebeab0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&)@plt>
    0x220c10a: lea    rsi,[r15+0x60]
    0x220c10e: mov    QWORD PTR [rsp+0x298],rsi
    0x220c116: mov    rdi,rbx
    0x220c119: call   1e75400 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaPreferredLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&)@plt>
    0x220c11e: lea    rsi,[r15+0x78]
    0x220c122: mov    QWORD PTR [rsp+0x2c8],rsi
    0x220c12a: mov    rdi,rbx
    0x220c12d: call   1ef5050 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaTagCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>&)@plt>
    0x220c132: lea    rsi,[r15+0xa8]
    0x220c139: mov    QWORD PTR [rsp+0xa18],rsi
    0x220c141: mov    rdi,rbx
    0x220c144: call   1e4d770 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AgendaTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>&)@plt>
    0x220c149: lea    rsi,[r15+0xc0]
    0x220c150: mov    QWORD PTR [rsp+0x538],rsi
    0x220c158: mov    rdi,rbx
    0x220c15b: call   1e03240 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiBuildSpecializationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&)@plt>
    0x220c160: lea    rsi,[r15+0xd8]
    0x220c167: mov    QWORD PTR [rsp+0x578],rsi
    0x220c16f: mov    rdi,rbx
    0x220c172: call   1f71320 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>&)@plt>
    0x220c177: lea    rsi,[r15+0x108]
    0x220c17e: mov    QWORD PTR [rsp+0x530],rsi
    0x220c186: mov    rdi,rbx
    0x220c189: call   1f0dfb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiListCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&)@plt>
    0x220c18e: lea    rsi,[r15+0x120]
    0x220c195: mov    QWORD PTR [rsp+0xa10],rsi
    0x220c19d: mov    rdi,rbx
    0x220c1a0: call   1e56a40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiOperationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>&)@plt>
    0x220c1a5: lea    rsi,[r15+0x150]
    0x220c1ac: mov    QWORD PTR [rsp+0xa08],rsi
    0x220c1b4: mov    rdi,rbx
    0x220c1b7: call   1e0a500 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AiScoutUseCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>&)@plt>
    0x220c1bc: lea    rsi,[r15+0x180]
    0x220c1c3: mov    QWORD PTR [rsp+0x148],rsi
    0x220c1cb: mov    rdi,rbx
    0x220c1ce: call   1f5cdc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>&)@plt>
    0x220c1d3: lea    rsi,[r15+0x1b0]
    0x220c1da: mov    QWORD PTR [rsp+0xa00],rsi
    0x220c1e2: mov    rdi,rbx
    0x220c1e5: call   1eda270 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AllianceEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>&)@plt>
    0x220c1ea: lea    rsi,[r15+0x1c8]
    0x220c1f1: mov    QWORD PTR [rsp+0x9f8],rsi
    0x220c1f9: mov    rdi,rbx
    0x220c1fc: call   1e3cd60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AllowedMoveCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>&)@plt>
    0x220c201: lea    rsi,[r15+0x1f8]
    0x220c208: mov    QWORD PTR [rsp+0x6f0],rsi
    0x220c210: mov    rdi,rbx
    0x220c213: call   1e21250 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::AppealHousingChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>&)@plt>
    0x220c218: lea    rsi,[r15+0x210]
    0x220c21f: mov    QWORD PTR [rsp+0x528],rsi
    0x220c227: mov    rdi,rbx
    0x220c22a: call   1f3e3a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianAttackForceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&)@plt>
    0x220c22f: lea    rsi,[r15+0x240]
    0x220c236: mov    QWORD PTR [rsp+0x520],rsi
    0x220c23e: mov    rdi,rbx
    0x220c241: call   1e00d40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&)@plt>
    0x220c246: lea    rsi,[r15+0x270]
    0x220c24d: mov    QWORD PTR [rsp+0x9f0],rsi
    0x220c255: mov    rdi,rbx
    0x220c258: call   1edfde0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>&)@plt>
    0x220c25d: lea    rsi,[r15+0x288]
    0x220c264: mov    QWORD PTR [rsp+0x6e8],rsi
    0x220c26c: mov    rdi,rbx
    0x220c26f: call   1f6ed90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>&)@plt>
    0x220c274: lea    rsi,[r15+0x2a0]
    0x220c27b: mov    QWORD PTR [rsp+0x540],rsi
    0x220c283: mov    rdi,rbx
    0x220c286: call   1eb8540 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>&)@plt>
    0x220c28b: lea    rsi,[r15+0x2d0]
    0x220c292: mov    QWORD PTR [rsp+0x9e8],rsi
    0x220c29a: mov    rdi,rbx
    0x220c29d: call   1f6c8f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>&)@plt>
    0x220c2a2: lea    rsi,[r15+0x2e8]
    0x220c2a9: mov    QWORD PTR [rsp+0x9e0],rsi
    0x220c2b1: mov    rdi,rbx
    0x220c2b4: call   1e2cdb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribeForceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>&)@plt>
    0x220c2b9: lea    rsi,[r15+0x300]
    0x220c2c0: mov    QWORD PTR [rsp+0x548],rsi
    0x220c2c8: mov    rdi,rbx
    0x220c2cb: call   1eaa590 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BarbarianTribeNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&)@plt>
    0x220c2d0: lea    rsi,[r15+0x330]
    0x220c2d7: mov    QWORD PTR [rsp+0x2d0],rsi
    0x220c2df: mov    rdi,rbx
    0x220c2e2: call   1e5b1b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>&)@plt>
    0x220c2e7: lea    rsi,[r15+0x348]
    0x220c2ee: mov    QWORD PTR [rsp+0x6e0],rsi
    0x220c2f6: mov    rdi,rbx
    0x220c2f9: call   1f3c350 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BeliefCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>&)@plt>
    0x220c2fe: lea    rsi,[r15+0x378]
    0x220c305: mov    QWORD PTR [rsp+0x6d8],rsi
    0x220c30d: mov    rdi,rbx
    0x220c310: call   1ef2bb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BeliefClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>&)@plt>
    0x220c315: lea    rsi,[r15+0x3a8]
    0x220c31c: mov    QWORD PTR [rsp+0xc8],rsi
    0x220c324: mov    rdi,rbx
    0x220c327: call   1fb4920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BonusMinorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&)@plt>
    0x220c32c: lea    rsi,[r15+0x3c0]
    0x220c333: mov    QWORD PTR [rsp+0xf8],rsi
    0x220c33b: mov    rdi,rbx
    0x220c33e: call   1dfea40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BoostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&)@plt>
    0x220c343: lea    rsi,[r15+0x3d8]
    0x220c34a: mov    QWORD PTR [rsp+0x6d0],rsi
    0x220c352: mov    rdi,rbx
    0x220c355: call   1ebcd30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BoostHandlerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>&)@plt>
    0x220c35a: lea    rsi,[r15+0x3f0]
    0x220c361: mov    QWORD PTR [rsp+0x278],rsi
    0x220c369: mov    rdi,rbx
    0x220c36c: call   1edd380 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BoostNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>&)@plt>
    0x220c371: lea    rsi,[r15+0x420]
    0x220c378: mov    QWORD PTR [rsp+0x50],rsi
    0x220c37d: mov    rdi,rbx
    0x220c380: call   1e515f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&)@plt>
    0x220c385: lea    rsi,[r15+0x450]
    0x220c38c: mov    QWORD PTR [rsp+0x9d8],rsi
    0x220c394: mov    rdi,rbx
    0x220c397: call   1e5dc70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>&)@plt>
    0x220c39c: lea    rsi,[r15+0x468]
    0x220c3a3: mov    QWORD PTR [rsp+0x248],rsi
    0x220c3ab: mov    rdi,rbx
    0x220c3ae: call   1eb3d20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>&)@plt>
    0x220c3b3: lea    rsi,[r15+0x480]
    0x220c3ba: mov    QWORD PTR [rsp+0x240],rsi
    0x220c3c2: mov    rdi,rbx
    0x220c3c5: call   1efb040 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&)@plt>
    0x220c3ca: lea    rsi,[r15+0x498]
    0x220c3d1: mov    QWORD PTR [rsp+0x238],rsi
    0x220c3d9: mov    rdi,rbx
    0x220c3dc: call   1eeec70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>&)@plt>
    0x220c3e1: lea    rsi,[r15+0x4b0]
    0x220c3e8: mov    QWORD PTR [rsp+0x458],rsi
    0x220c3f0: mov    rdi,rbx
    0x220c3f3: call   1f27860 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&)@plt>
    0x220c3f8: lea    rsi,[r15+0x4c8]
    0x220c3ff: mov    QWORD PTR [rsp+0x6c8],rsi
    0x220c407: mov    rdi,rbx
    0x220c40a: call   1e81cc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>&)@plt>
    0x220c40f: lea    rsi,[r15+0x4f8]
    0x220c416: mov    QWORD PTR [rsp+0x450],rsi
    0x220c41e: mov    rdi,rbx
    0x220c421: call   1ef9800 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&)@plt>
    0x220c426: lea    rsi,[r15+0x528]
    0x220c42d: mov    QWORD PTR [rsp+0x448],rsi
    0x220c435: mov    rdi,rbx
    0x220c438: call   1f4b680 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>&)@plt>
    0x220c43d: lea    rsi,[r15+0x540]
    0x220c444: mov    QWORD PTR [rsp+0x6b0],rsi
    0x220c44c: mov    rdi,rbx
    0x220c44f: call   1e3a970 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>&)@plt>
    0x220c454: lea    rsi,[r15+0x558]
    0x220c45b: mov    QWORD PTR [rsp+0x220],rsi
    0x220c463: mov    rdi,rbx
    0x220c466: call   1f6e150 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&)@plt>
    0x220c46b: lea    rsi,[r15+0x570]
    0x220c472: mov    QWORD PTR [rsp+0x6c0],rsi
    0x220c47a: mov    rdi,rbx
    0x220c47d: call   1fb6f50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Building_YieldPerEraCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>&)@plt>
    0x220c482: lea    rsi,[r15+0x588]
    0x220c489: mov    QWORD PTR [rsp+0x6b8],rsi
    0x220c491: mov    rdi,rbx
    0x220c494: call   1f89cc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>&)@plt>
    0x220c499: lea    rsi,[r15+0x5b8]
    0x220c4a0: mov    QWORD PTR [rsp+0x440],rsi
    0x220c4a8: mov    rdi,rbx
    0x220c4ab: call   1f8d170 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&)@plt>
    0x220c4b0: lea    rsi,[r15+0x5d0]
    0x220c4b7: mov    QWORD PTR [rsp+0x218],rsi
    0x220c4bf: mov    rdi,rbx
    0x220c4c2: call   1f5afa0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::BuildingReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&)@plt>
    0x220c4c7: lea    rsi,[r15+0x5e8]
    0x220c4ce: mov    QWORD PTR [rsp+0x9d0],rsi
    0x220c4d6: mov    rdi,rbx
    0x220c4d9: call   1e53e80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CalendarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>&)@plt>
    0x220c4de: lea    rsi,[r15+0x618]
    0x220c4e5: mov    QWORD PTR [rsp+0x9c8],rsi
    0x220c4ed: mov    rdi,rbx
    0x220c4f0: call   1e17330 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CityEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>&)@plt>
    0x220c4f5: lea    rsi,[r15+0x648]
    0x220c4fc: mov    QWORD PTR [rsp+0x6a8],rsi
    0x220c504: mov    rdi,rbx
    0x220c507: call   1f15bf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CityNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>&)@plt>
    0x220c50c: lea    rsi,[r15+0x660]
    0x220c513: mov    QWORD PTR [rsp+0x18],rsi
    0x220c518: mov    rdi,rbx
    0x220c51b: call   1e3aac0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&)@plt>
    0x220c520: lea    rsi,[r15+0x690]
    0x220c527: mov    QWORD PTR [rsp+0x9c0],rsi
    0x220c52f: mov    rdi,rbx
    0x220c532: call   1e898c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Civic_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>&)@plt>
    0x220c537: lea    rsi,[r15+0x6c0]
    0x220c53e: mov    QWORD PTR [rsp+0x3d0],rsi
    0x220c546: mov    rdi,rbx
    0x220c549: call   1f88e40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivicPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&)@plt>
    0x220c54e: lea    rsi,[r15+0x6d8]
    0x220c555: mov    QWORD PTR [rsp+0x6a0],rsi
    0x220c55d: mov    rdi,rbx
    0x220c560: call   1f97bb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivicRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>&)@plt>
    0x220c565: lea    rsi,[r15+0x6f0]
    0x220c56c: mov    QWORD PTR [rsp+0x80],rsi
    0x220c574: mov    rdi,rbx
    0x220c577: call   1f22b60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&)@plt>
    0x220c57c: lea    rsi,[r15+0x720]
    0x220c583: mov    QWORD PTR [rsp+0x698],rsi
    0x220c58b: mov    rdi,rbx
    0x220c58e: call   1f75910 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationCitizenNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>&)@plt>
    0x220c593: lea    rsi,[r15+0x738]
    0x220c59a: mov    QWORD PTR [rsp+0x9b8],rsi
    0x220c5a2: mov    rdi,rbx
    0x220c5a5: call   1ebaa10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>&)@plt>
    0x220c5aa: lea    rsi,[r15+0x750]
    0x220c5b1: mov    QWORD PTR [rsp+0xd8],rsi
    0x220c5b9: mov    rdi,rbx
    0x220c5bc: call   1efb920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>&)@plt>
    0x220c5c1: lea    rsi,[r15+0x780]
    0x220c5c8: mov    QWORD PTR [rsp+0x9b0],rsi
    0x220c5d0: mov    rdi,rbx
    0x220c5d3: call   1fb2300 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CivilizationTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>&)@plt>
    0x220c5d8: lea    rsi,[r15+0x798]
    0x220c5df: mov    QWORD PTR [rsp+0x9a8],rsi
    0x220c5e7: mov    rdi,rbx
    0x220c5ea: call   1f1ae70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CoastalLowlandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>&)@plt>
    0x220c5ef: lea    rsi,[r15+0x7c8]
    0x220c5f6: mov    QWORD PTR [rsp+0x690],rsi
    0x220c5fe: mov    rdi,rbx
    0x220c601: call   1e6a5a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CommemorationModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>&)@plt>
    0x220c606: lea    rsi,[r15+0x7e0]
    0x220c60d: mov    QWORD PTR [rsp+0x1c0],rsi
    0x220c615: mov    rdi,rbx
    0x220c618: call   1e7b7c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CommemorationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&)@plt>
    0x220c61d: lea    rsi,[r15+0x810]
    0x220c624: mov    QWORD PTR [rsp+0x688],rsi
    0x220c62c: mov    rdi,rbx
    0x220c62f: call   1e57f40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ComplimentModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>&)@plt>
    0x220c634: lea    rsi,[r15+0x828]
    0x220c63b: mov    QWORD PTR [rsp+0xf0],rsi
    0x220c643: mov    rdi,rbx
    0x220c646: call   1e01ad0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CongressAiChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&)@plt>
    0x220c64b: lea    rsi,[r15+0x840]
    0x220c652: mov    QWORD PTR [rsp+0x9a0],rsi
    0x220c65a: mov    rdi,rbx
    0x220c65d: call   1f3e230 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ContinentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>&)@plt>
    0x220c662: lea    rsi,[r15+0x870]
    0x220c669: mov    QWORD PTR [rsp+0x998],rsi
    0x220c671: mov    rdi,rbx
    0x220c674: call   1ebff80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::CorporationNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>&)@plt>
    0x220c679: lea    rsi,[r15+0x888]
    0x220c680: mov    QWORD PTR [rsp+0x990],rsi
    0x220c688: mov    rdi,rbx
    0x220c68b: call   1e45460 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DealItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>&)@plt>
    0x220c690: lea    rsi,[r15+0x8b8]
    0x220c697: mov    QWORD PTR [rsp+0x988],rsi
    0x220c69f: mov    rdi,rbx
    0x220c6a2: call   1f851b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DefeatCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>&)@plt>
    0x220c6a7: lea    rsi,[r15+0x8e8]
    0x220c6ae: mov    QWORD PTR [rsp+0x980],rsi
    0x220c6b6: mov    rdi,rbx
    0x220c6b9: call   1e44be0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DeforestationEffectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>&)@plt>
    0x220c6be: lea    rsi,[r15+0x918]
    0x220c6c5: mov    QWORD PTR [rsp+0x978],rsi
    0x220c6cd: mov    rdi,rbx
    0x220c6d0: call   1f0d940 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DeforestationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>&)@plt>
    0x220c6d5: lea    rsi,[r15+0x948]
    0x220c6dc: mov    QWORD PTR [rsp+0xa0],rsi
    0x220c6e4: mov    rdi,rbx
    0x220c6e7: call   1e29220 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DifficultyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>&)@plt>
    0x220c6ec: lea    rsi,[r15+0x978]
    0x220c6f3: mov    QWORD PTR [rsp+0x1c8],rsi
    0x220c6fb: mov    rdi,rbx
    0x220c6fe: call   1e158c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticActionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&)@plt>
    0x220c703: lea    rsi,[r15+0x9a8]
    0x220c70a: mov    QWORD PTR [rsp+0x3c8],rsi
    0x220c712: mov    rdi,rbx
    0x220c715: call   1e55a60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticAction_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&)@plt>
    0x220c71a: lea    rsi,[r15+0x9d8]
    0x220c721: mov    QWORD PTR [rsp+0x970],rsi
    0x220c729: mov    rdi,rbx
    0x220c72c: call   1ebfa10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticAction_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>&)@plt>
    0x220c731: lea    rsi,[r15+0xa08]
    0x220c738: mov    QWORD PTR [rsp+0x1d0],rsi
    0x220c740: mov    rdi,rbx
    0x220c743: call   1f2a0a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStartStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&)@plt>
    0x220c748: lea    rsi,[r15+0xa20]
    0x220c74f: mov    QWORD PTR [rsp+0x378],rsi
    0x220c757: mov    rdi,rbx
    0x220c75a: call   1e1c730 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStateCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&)@plt>
    0x220c75f: lea    rsi,[r15+0xa50]
    0x220c766: mov    QWORD PTR [rsp+0x3c0],rsi
    0x220c76e: mov    rdi,rbx
    0x220c771: call   1fb0d50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStateActionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&)@plt>
    0x220c776: lea    rsi,[r15+0xa68]
    0x220c77d: mov    QWORD PTR [rsp+0x3b8],rsi
    0x220c785: mov    rdi,rbx
    0x220c788: call   1ebb110 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticStateTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&)@plt>
    0x220c78d: lea    rsi,[r15+0xa80]
    0x220c794: mov    QWORD PTR [rsp+0x3a8],rsi
    0x220c79c: mov    rdi,rbx
    0x220c79f: call   1f782e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticTriggerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>&)@plt>
    0x220c7a4: lea    rsi,[r15+0xab0]
    0x220c7ab: mov    QWORD PTR [rsp+0x3b0],rsi
    0x220c7b3: mov    rdi,rbx
    0x220c7b6: call   1e912f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&)@plt>
    0x220c7bb: lea    rsi,[r15+0xac8]
    0x220c7c2: mov    QWORD PTR [rsp+0x680],rsi
    0x220c7ca: mov    rdi,rbx
    0x220c7cd: call   1f02a50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>&)@plt>
    0x220c7d2: lea    rsi,[r15+0xae0]
    0x220c7d9: mov    QWORD PTR [rsp+0x3a0],rsi
    0x220c7e1: mov    rdi,rbx
    0x220c7e4: call   1e49560 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&)@plt>
    0x220c7e9: lea    rsi,[r15+0xb10]
    0x220c7f0: mov    QWORD PTR [rsp+0x678],rsi
    0x220c7f8: mov    rdi,rbx
    0x220c7fb: call   1e7cc60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>&)@plt>
    0x220c800: lea    rsi,[r15+0xb40]
    0x220c807: mov    QWORD PTR [rsp+0xe8],rsi
    0x220c80f: mov    rdi,rbx
    0x220c812: call   1e86580 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DiscussionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&)@plt>
    0x220c817: lea    rsi,[r15+0xb70]
    0x220c81e: mov    QWORD PTR [rsp+0x30],rsi
    0x220c823: mov    rdi,rbx
    0x220c826: call   1f9ece0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DistrictCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&)@plt>
    0x220c82b: lea    rsi,[r15+0xba0]
    0x220c832: mov    QWORD PTR [rsp+0x318],rsi
    0x220c83a: mov    rdi,rbx
    0x220c83d: call   1e186d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>&)@plt>
    0x220c842: lea    rsi,[r15+0xbb8]
    0x220c849: mov    QWORD PTR [rsp+0x968],rsi
    0x220c851: mov    rdi,rbx
    0x220c854: call   1ee27c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>&)@plt>
    0x220c859: lea    rsi,[r15+0xbd0]
    0x220c860: mov    QWORD PTR [rsp+0x178],rsi
    0x220c868: mov    rdi,rbx
    0x220c86b: call   1ece470 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&)@plt>
    0x220c870: lea    rsi,[r15+0xbe8]
    0x220c877: mov    QWORD PTR [rsp+0x170],rsi
    0x220c87f: mov    rdi,rbx
    0x220c882: call   1f1b2c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&)@plt>
    0x220c887: lea    rsi,[r15+0xc00]
    0x220c88e: mov    QWORD PTR [rsp+0x168],rsi
    0x220c896: mov    rdi,rbx
    0x220c899: call   1fad9e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&)@plt>
    0x220c89e: lea    rsi,[r15+0xc18]
    0x220c8a5: mov    QWORD PTR [rsp+0x160],rsi
    0x220c8ad: mov    rdi,rbx
    0x220c8b0: call   1f0fd80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&)@plt>
    0x220c8b5: lea    rsi,[r15+0xc30]
    0x220c8bc: mov    QWORD PTR [rsp+0x960],rsi
    0x220c8c4: mov    rdi,rbx
    0x220c8c7: call   1f460e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::District_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>&)@plt>
    0x220c8cc: lea    rsi,[r15+0xc60]
    0x220c8d3: mov    QWORD PTR [rsp+0x158],rsi
    0x220c8db: mov    rdi,rbx
    0x220c8de: call   1e0e030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::DistrictReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&)@plt>
    0x220c8e3: lea    rsi,[r15+0xc90]
    0x220c8ea: mov    QWORD PTR [rsp+0x150],rsi
    0x220c8f2: mov    rdi,rbx
    0x220c8f5: call   1fa6100 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyAllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&)@plt>
    0x220c8fa: lea    rsi,[r15+0xcc0]
    0x220c901: mov    QWORD PTR [rsp+0x310],rsi
    0x220c909: mov    rdi,rbx
    0x220c90c: call   1e8af60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&)@plt>
    0x220c911: lea    rsi,[r15+0xcf0]
    0x220c918: mov    QWORD PTR [rsp+0x308],rsi
    0x220c920: mov    rdi,rbx
    0x220c923: call   1e50bf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyBuffCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>&)@plt>
    0x220c928: lea    rsi,[r15+0xd08]
    0x220c92f: mov    QWORD PTR [rsp+0x670],rsi
    0x220c937: mov    rdi,rbx
    0x220c93a: call   1e22d70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyGoalTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>&)@plt>
    0x220c93f: lea    rsi,[r15+0xd38]
    0x220c946: mov    QWORD PTR [rsp+0x668],rsi
    0x220c94e: mov    rdi,rbx
    0x220c951: call   1f99310 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyRewardCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>&)@plt>
    0x220c956: lea    rsi,[r15+0xd50]
    0x220c95d: mov    QWORD PTR [rsp+0x2f8],rsi
    0x220c965: mov    rdi,rbx
    0x220c968: call   1eb40b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyScoreSourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>&)@plt>
    0x220c96d: lea    rsi,[r15+0xd80]
    0x220c974: mov    QWORD PTR [rsp+0x660],rsi
    0x220c97c: mov    rdi,rbx
    0x220c97f: call   1f80020 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EmergencyTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>&)@plt>
    0x220c984: lea    rsi,[r15+0xdb0]
    0x220c98b: mov    QWORD PTR [rsp+0x20],rsi
    0x220c990: mov    rdi,rbx
    0x220c993: call   1f96bf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::EraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&)@plt>
    0x220c998: lea    rsi,[r15+0xde0]
    0x220c99f: mov    QWORD PTR [rsp+0x958],rsi
    0x220c9a7: mov    rdi,rbx
    0x220c9aa: call   1ec3780 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Era_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>&)@plt>
    0x220c9af: lea    rsi,[r15+0xe10]
    0x220c9b6: mov    QWORD PTR [rsp+0x950],rsi
    0x220c9be: mov    rdi,rbx
    0x220c9c1: call   1f2eb60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Era_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>&)@plt>
    0x220c9c6: lea    rsi,[r15+0xe40]
    0x220c9cd: mov    QWORD PTR [rsp+0x658],rsi
    0x220c9d5: mov    rdi,rbx
    0x220c9d8: call   1fa9f30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExcludedAdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>&)@plt>
    0x220c9dd: lea    rsi,[r15+0xe58]
    0x220c9e4: mov    QWORD PTR [rsp+0x2f0],rsi
    0x220c9ec: mov    rdi,rbx
    0x220c9ef: call   1e3cc20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExcludedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>&)@plt>
    0x220c9f4: lea    rsi,[r15+0xe70]
    0x220c9fb: mov    QWORD PTR [rsp+0x180],rsi
    0x220ca03: mov    rdi,rbx
    0x220ca06: call   1f4f9f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>&)@plt>
    0x220ca0b: lea    rsi,[r15+0xe88]
    0x220ca12: mov    QWORD PTR [rsp+0x320],rsi
    0x220ca1a: mov    rdi,rbx
    0x220ca1d: call   1e63760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ExclusiveAgendaCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&)@plt>
    0x220ca22: lea    rsi,[r15+0xea0]
    0x220ca29: mov    QWORD PTR [rsp+0x948],rsi
    0x220ca31: mov    rdi,rbx
    0x220ca34: call   1efe9c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::FavoredReligionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>&)@plt>
    0x220ca39: lea    rsi,[r15+0xeb8]
    0x220ca40: mov    QWORD PTR [rsp+0x48],rsi
    0x220ca45: mov    rdi,rbx
    0x220ca48: call   1f044e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::FeatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&)@plt>
    0x220ca4d: lea    rsi,[r15+0xee8]
    0x220ca54: mov    QWORD PTR [rsp+0x328],rsi
    0x220ca5c: mov    rdi,rbx
    0x220ca5f: call   1e68b60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_AdjacentYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>&)@plt>
    0x220ca64: lea    rsi,[r15+0xf00]
    0x220ca6b: mov    QWORD PTR [rsp+0x940],rsi
    0x220ca73: mov    rdi,rbx
    0x220ca76: call   1f6acc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_FloodplainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>&)@plt>
    0x220ca7b: lea    rsi,[r15+0xf30]
    0x220ca82: mov    QWORD PTR [rsp+0x188],rsi
    0x220ca8a: mov    rdi,rbx
    0x220ca8d: call   1f9fc90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_RemoveCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&)@plt>
    0x220ca92: lea    rsi,[r15+0xf48]
    0x220ca99: mov    QWORD PTR [rsp+0x650],rsi
    0x220caa1: mov    rdi,rbx
    0x220caa4: call   1f40330 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_UnitMovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>&)@plt>
    0x220caa9: lea    rsi,[r15+0xf78]
    0x220cab0: mov    QWORD PTR [rsp+0x938],rsi
    0x220cab8: mov    rdi,rbx
    0x220cabb: call   1e3dc00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>&)@plt>
    0x220cac0: lea    rsi,[r15+0xfa8]
    0x220cac7: mov    QWORD PTR [rsp+0x348],rsi
    0x220cacf: mov    rdi,rbx
    0x220cad2: call   1eda200 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Feature_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>&)@plt>
    0x220cad7: lea    rsi,[r15+0xfc0]
    0x220cade: mov    QWORD PTR [rsp+0x930],rsi
    0x220cae6: mov    rdi,rbx
    0x220cae9: call   1f38b70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::FlavorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>&)@plt>
    0x220caee: lea    rsi,[r15+0xff0]
    0x220caf5: mov    QWORD PTR [rsp+0x368],rsi
    0x220cafd: mov    rdi,rbx
    0x220cb00: call   1f44ea0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeedCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&)@plt>
    0x220cb05: lea    rsi,[r15+0x1020]
    0x220cb0c: mov    QWORD PTR [rsp+0x648],rsi
    0x220cb14: mov    rdi,rbx
    0x220cb17: call   1ef0c20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeed_DurationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>&)@plt>
    0x220cb1c: lea    rsi,[r15+0x1038]
    0x220cb23: mov    QWORD PTR [rsp+0x350],rsi
    0x220cb2b: mov    rdi,rbx
    0x220cb2e: call   1e53030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeed_ScalingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>&)@plt>
    0x220cb33: lea    rsi,[r15+0x1068]
    0x220cb3a: mov    QWORD PTR [rsp+0x358],rsi
    0x220cb42: mov    rdi,rbx
    0x220cb45: call   1f9cc40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GameSpeed_TurnCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>&)@plt>
    0x220cb4a: lea    rsi,[r15+0x1080]
    0x220cb51: mov    QWORD PTR [rsp+0x360],rsi
    0x220cb59: mov    rdi,rbx
    0x220cb5c: call   1e63a40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GoodyHutCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&)@plt>
    0x220cb61: lea    rsi,[r15+0x10b0]
    0x220cb68: mov    QWORD PTR [rsp+0x640],rsi
    0x220cb70: mov    rdi,rbx
    0x220cb73: call   1e7ce40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GoodyHutSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>&)@plt>
    0x220cb78: lea    rsi,[r15+0x10e0]
    0x220cb7f: mov    QWORD PTR [rsp+0x928],rsi
    0x220cb87: mov    rdi,rbx
    0x220cb8a: call   1eb2850 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>&)@plt>
    0x220cb8f: lea    rsi,[r15+0x1110]
    0x220cb96: mov    QWORD PTR [rsp+0x920],rsi
    0x220cb9e: mov    rdi,rbx
    0x220cba1: call   1e8ced0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GossipCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>&)@plt>
    0x220cba6: lea    rsi,[r15+0x1140]
    0x220cbad: mov    QWORD PTR [rsp+0xe0],rsi
    0x220cbb5: mov    rdi,rbx
    0x220cbb8: call   1eb33b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&)@plt>
    0x220cbbd: lea    rsi,[r15+0x1170]
    0x220cbc4: mov    QWORD PTR [rsp+0x340],rsi
    0x220cbcc: mov    rdi,rbx
    0x220cbcf: call   1e7ba40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Government_SlotCountCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&)@plt>
    0x220cbd4: lea    rsi,[r15+0x1188]
    0x220cbdb: mov    QWORD PTR [rsp+0x918],rsi
    0x220cbe3: mov    rdi,rbx
    0x220cbe6: call   1f79f00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Government_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>&)@plt>
    0x220cbeb: lea    rsi,[r15+0x11b8]
    0x220cbf2: mov    QWORD PTR [rsp+0x910],rsi
    0x220cbfa: mov    rdi,rbx
    0x220cbfd: call   1fb7e70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentBonusNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>&)@plt>
    0x220cc02: lea    rsi,[r15+0x11e8]
    0x220cc09: mov    QWORD PTR [rsp+0x198],rsi
    0x220cc11: mov    rdi,rbx
    0x220cc14: call   1ebaa20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentSlotCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>&)@plt>
    0x220cc19: lea    rsi,[r15+0x1218]
    0x220cc20: mov    QWORD PTR [rsp+0x2e8],rsi
    0x220cc28: mov    rdi,rbx
    0x220cc2b: call   1f44370 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernmentTierCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>&)@plt>
    0x220cc30: lea    rsi,[r15+0x1248]
    0x220cc37: mov    QWORD PTR [rsp+0x190],rsi
    0x220cc3f: mov    rdi,rbx
    0x220cc42: call   1e7e120 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&)@plt>
    0x220cc47: lea    rsi,[r15+0x1278]
    0x220cc4e: mov    QWORD PTR [rsp+0x908],rsi
    0x220cc56: mov    rdi,rbx
    0x220cc59: call   1f8a890 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Governor_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>&)@plt>
    0x220cc5e: lea    rsi,[r15+0x12a8]
    0x220cc65: mov    QWORD PTR [rsp+0x900],rsi
    0x220cc6d: mov    rdi,rbx
    0x220cc70: call   1fa6800 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorCannotAssignCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>&)@plt>
    0x220cc75: lea    rsi,[r15+0x12d8]
    0x220cc7c: mov    QWORD PTR [rsp+0x8f8],rsi
    0x220cc84: mov    rdi,rbx
    0x220cc87: call   1f9a090 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>&)@plt>
    0x220cc8c: lea    rsi,[r15+0x12f0]
    0x220cc93: mov    QWORD PTR [rsp+0x330],rsi
    0x220cc9b: mov    rdi,rbx
    0x220cc9e: call   1f049f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&)@plt>
    0x220cca3: lea    rsi,[r15+0x1320]
    0x220ccaa: mov    QWORD PTR [rsp+0x638],rsi
    0x220ccb2: mov    rdi,rbx
    0x220ccb5: call   1f887b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>&)@plt>
    0x220ccba: lea    rsi,[r15+0x1350]
    0x220ccc1: mov    QWORD PTR [rsp+0x630],rsi
    0x220ccc9: mov    rdi,rbx
    0x220cccc: call   1f73c60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>&)@plt>
    0x220ccd1: lea    rsi,[r15+0x1368]
    0x220ccd8: mov    QWORD PTR [rsp+0x8f0],rsi
    0x220cce0: mov    rdi,rbx
    0x220cce3: call   1f9a510 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>&)@plt>
    0x220cce8: lea    rsi,[r15+0x1380]
    0x220ccef: mov    QWORD PTR [rsp+0x8e8],rsi
    0x220ccf7: mov    rdi,rbx
    0x220ccfa: call   1e1cc40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorPromotionSetCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>&)@plt>
    0x220ccff: lea    rsi,[r15+0x1398]
    0x220cd06: mov    QWORD PTR [rsp+0x338],rsi
    0x220cd0e: mov    rdi,rbx
    0x220cd11: call   1e22960 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GovernorReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&)@plt>
    0x220cd16: lea    rsi,[r15+0x13b0]
    0x220cd1d: mov    QWORD PTR [rsp+0x68],rsi
    0x220cd22: mov    rdi,rbx
    0x220cd25: call   1e15120 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&)@plt>
    0x220cd2a: lea    rsi,[r15+0x13e0]
    0x220cd31: mov    QWORD PTR [rsp+0x1a0],rsi
    0x220cd39: mov    rdi,rbx
    0x220cd3c: call   1e943e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatPersonIndividualCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&)@plt>
    0x220cd41: lea    rsi,[r15+0x1410]
    0x220cd48: mov    QWORD PTR [rsp+0x370],rsi
    0x220cd50: mov    rdi,rbx
    0x220cd53: call   1f08e20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&)@plt>
    0x220cd58: lea    rsi,[r15+0x1440]
    0x220cd5f: mov    QWORD PTR [rsp+0x8e0],rsi
    0x220cd67: mov    rdi,rbx
    0x220cd6a: call   1e417e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>&)@plt>
    0x220cd6f: lea    rsi,[r15+0x1470]
    0x220cd76: mov    QWORD PTR [rsp+0x8d8],rsi
    0x220cd7e: mov    rdi,rbx
    0x220cd81: call   1e12940 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>&)@plt>
    0x220cd86: lea    rsi,[r15+0x14a0]
    0x220cd8d: mov    QWORD PTR [rsp+0x398],rsi
    0x220cd95: mov    rdi,rbx
    0x220cd98: call   1e744e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&)@plt>
    0x220cd9d: lea    rsi,[r15+0x14b8]
    0x220cda4: mov    QWORD PTR [rsp+0x388],rsi
    0x220cdac: mov    rdi,rbx
    0x220cdaf: call   1e646b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWork_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>&)@plt>
    0x220cdb4: lea    rsi,[r15+0x14d0]
    0x220cdbb: mov    QWORD PTR [rsp+0x8d0],rsi
    0x220cdc3: mov    rdi,rbx
    0x220cdc6: call   1f64d80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>&)@plt>
    0x220cdcb: lea    rsi,[r15+0x14e8]
    0x220cdd2: mov    QWORD PTR [rsp+0xd0],rsi
    0x220cdda: mov    rdi,rbx
    0x220cddd: call   1ed36f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkObjectTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&)@plt>
    0x220cde2: lea    rsi,[r15+0x1518]
    0x220cde9: mov    QWORD PTR [rsp+0x628],rsi
    0x220cdf1: mov    rdi,rbx
    0x220cdf4: call   1e66200 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::GreatWorkSlotTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>&)@plt>
    0x220cdf9: lea    rsi,[r15+0x1548]
    0x220ce00: mov    QWORD PTR [rsp+0x8c8],rsi
    0x220ce08: mov    rdi,rbx
    0x220ce0b: call   1f588a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HappinessCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>&)@plt>
    0x220ce10: lea    rsi,[r15+0x1578]
    0x220ce17: mov    QWORD PTR [rsp+0x8c0],rsi
    0x220ce1f: mov    rdi,rbx
    0x220ce22: call   1ed2920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Happiness_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>&)@plt>
    0x220ce27: lea    rsi,[r15+0x15a8]
    0x220ce2e: mov    QWORD PTR [rsp+0x380],rsi
    0x220ce36: mov    rdi,rbx
    0x220ce39: call   1f76370 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HeroClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&)@plt>
    0x220ce3e: lea    rsi,[r15+0x15d8]
    0x220ce45: mov    QWORD PTR [rsp+0x620],rsi
    0x220ce4d: mov    rdi,rbx
    0x220ce50: call   1eba750 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HeroClassProgressionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>&)@plt>
    0x220ce55: lea    rsi,[r15+0x15f0]
    0x220ce5c: mov    QWORD PTR [rsp+0x390],rsi
    0x220ce64: mov    rdi,rbx
    0x220ce67: call   1f87010 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::HeroClassUnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&)@plt>
    0x220ce6c: lea    rsi,[r15+0x1608]
    0x220ce73: mov    QWORD PTR [rsp+0x60],rsi
    0x220ce78: mov    rdi,rbx
    0x220ce7b: call   1ea0df0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ImprovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&)@plt>
    0x220ce80: lea    rsi,[r15+0x1638]
    0x220ce87: mov    QWORD PTR [rsp+0x1b0],rsi
    0x220ce8f: mov    rdi,rbx
    0x220ce92: call   1f04190 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>&)@plt>
    0x220ce97: lea    rsi,[r15+0x1650]
    0x220ce9e: mov    QWORD PTR [rsp+0x1a8],rsi
    0x220cea6: mov    rdi,rbx
    0x220cea9: call   1f2a9a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&)@plt>
    0x220ceae: lea    rsi,[r15+0x1668]
    0x220ceb5: mov    QWORD PTR [rsp+0x1d8],rsi
    0x220cebd: mov    rdi,rbx
    0x220cec0: call   1e55e70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&)@plt>
    0x220cec5: lea    rsi,[r15+0x1680]
    0x220cecc: mov    QWORD PTR [rsp+0x8b8],rsi
    0x220ced4: mov    rdi,rbx
    0x220ced7: call   1e7daf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>&)@plt>
    0x220cedc: lea    rsi,[r15+0x16b0]
    0x220cee3: mov    QWORD PTR [rsp+0x88],rsi
    0x220ceeb: mov    rdi,rbx
    0x220ceee: call   1e16910 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_TourismCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&)@plt>
    0x220cef3: lea    rsi,[r15+0x16e0]
    0x220cefa: mov    QWORD PTR [rsp+0x100],rsi
    0x220cf02: mov    rdi,rbx
    0x220cf05: call   1e7bbe0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&)@plt>
    0x220cf0a: lea    rsi,[r15+0x16f8]
    0x220cf11: mov    QWORD PTR [rsp+0x108],rsi
    0x220cf19: mov    rdi,rbx
    0x220cf1c: call   1f5fcf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&)@plt>
    0x220cf21: lea    rsi,[r15+0x1710]
    0x220cf28: mov    QWORD PTR [rsp+0x1b8],rsi
    0x220cf30: mov    rdi,rbx
    0x220cf33: call   1e11060 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>&)@plt>
    0x220cf38: lea    rsi,[r15+0x1728]
    0x220cf3f: mov    QWORD PTR [rsp+0x3d8],rsi
    0x220cf47: mov    rdi,rbx
    0x220cf4a: call   1ef1d50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&)@plt>
    0x220cf4f: lea    rsi,[r15+0x1740]
    0x220cf56: mov    QWORD PTR [rsp+0x110],rsi
    0x220cf5e: mov    rdi,rbx
    0x220cf61: call   1eabbe0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&)@plt>
    0x220cf66: lea    rsi,[r15+0x1758]
    0x220cf6d: mov    QWORD PTR [rsp+0x1f0],rsi
    0x220cf75: mov    rdi,rbx
    0x220cf78: call   1ee1280 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_ValidTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&)@plt>
    0x220cf7d: lea    rsi,[r15+0x1770]
    0x220cf84: mov    QWORD PTR [rsp+0x8b0],rsi
    0x220cf8c: mov    rdi,rbx
    0x220cf8f: call   1f7ffc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>&)@plt>
    0x220cf94: lea    rsi,[r15+0x17a0]
    0x220cf9b: mov    QWORD PTR [rsp+0x1e8],rsi
    0x220cfa3: mov    rdi,rbx
    0x220cfa6: call   1f509f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&)@plt>
    0x220cfab: lea    rsi,[r15+0x17b8]
    0x220cfb2: mov    QWORD PTR [rsp+0x8a8],rsi
    0x220cfba: mov    rdi,rbx
    0x220cfbd: call   1ef6d10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>&)@plt>
    0x220cfc2: lea    rsi,[r15+0x17e8]
    0x220cfc9: mov    QWORD PTR [rsp+0x8a0],rsi
    0x220cfd1: mov    rdi,rbx
    0x220cfd4: call   1e4ad40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::KindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>&)@plt>
    0x220cfd9: lea    rsi,[r15+0x1800]
    0x220cfe0: mov    QWORD PTR [rsp+0xc0],rsi
    0x220cfe8: mov    rdi,rbx
    0x220cfeb: call   1f07eb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::LeaderCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&)@plt>
    0x220cff0: lea    rsi,[r15+0x1830]
    0x220cff7: mov    QWORD PTR [rsp+0x898],rsi
    0x220cfff: mov    rdi,rbx
    0x220d002: call   1effb70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Leader_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>&)@plt>
    0x220d007: lea    rsi,[r15+0x1860]
    0x220d00e: mov    QWORD PTR [rsp+0x890],rsi
    0x220d016: mov    rdi,rbx
    0x220d019: call   1f21210 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::LeaderTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>&)@plt>
    0x220d01e: lea    rsi,[r15+0x1878]
    0x220d025: mov    QWORD PTR [rsp+0x888],rsi
    0x220d02d: mov    rdi,rbx
    0x220d030: call   1f3a460 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::LoyaltyLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>&)@plt>
    0x220d035: lea    rsi,[r15+0x18a8]
    0x220d03c: mov    QWORD PTR [rsp+0x118],rsi
    0x220d044: mov    rdi,rbx
    0x220d047: call   1f7a360 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MajorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&)@plt>
    0x220d04c: lea    rsi,[r15+0x18c0]
    0x220d053: mov    QWORD PTR [rsp+0x438],rsi
    0x220d05b: mov    rdi,rbx
    0x220d05e: call   1f6de00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MapCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>&)@plt>
    0x220d063: lea    rsi,[r15+0x18f0]
    0x220d06a: mov    QWORD PTR [rsp+0x428],rsi
    0x220d072: mov    rdi,rbx
    0x220d075: call   1f29610 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Map_GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&)@plt>
    0x220d07a: lea    rsi,[r15+0x1908]
    0x220d081: mov    QWORD PTR [rsp+0x880],rsi
    0x220d089: mov    rdi,rbx
    0x220d08c: call   1e39c50 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Map_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>&)@plt>
    0x220d091: lea    rsi,[r15+0x1938]
    0x220d098: mov    QWORD PTR [rsp+0x878],rsi
    0x220d0a0: mov    rdi,rbx
    0x220d0a3: call   1e56760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MapTemperatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>&)@plt>
    0x220d0a8: lea    rsi,[r15+0x1968]
    0x220d0af: mov    QWORD PTR [rsp+0x870],rsi
    0x220d0b7: mov    rdi,rbx
    0x220d0ba: call   1ee6570 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MinorCivBonusCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>&)@plt>
    0x220d0bf: lea    rsi,[r15+0x1998]
    0x220d0c6: mov    QWORD PTR [rsp+0x3e8],rsi
    0x220d0ce: mov    rdi,rbx
    0x220d0d1: call   1e294a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&)@plt>
    0x220d0d6: lea    rsi,[r15+0x19c8]
    0x220d0dd: mov    QWORD PTR [rsp+0x868],rsi
    0x220d0e5: mov    rdi,rbx
    0x220d0e8: call   1e0cd40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentDataTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>&)@plt>
    0x220d0ed: lea    rsi,[r15+0x19f8]
    0x220d0f4: mov    QWORD PTR [rsp+0x860],rsi
    0x220d0fc: mov    rdi,rbx
    0x220d0ff: call   1f7c1b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentIllustrationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>&)@plt>
    0x220d104: lea    rsi,[r15+0x1a10]
    0x220d10b: mov    QWORD PTR [rsp+0x858],rsi
    0x220d113: mov    rdi,rbx
    0x220d116: call   1e749c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MomentIllustrationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>&)@plt>
    0x220d11b: lea    rsi,[r15+0x1a40]
    0x220d122: mov    QWORD PTR [rsp+0x850],rsi
    0x220d12a: mov    rdi,rbx
    0x220d12d: call   1e29e10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MonthCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>&)@plt>
    0x220d132: lea    rsi,[r15+0x1a70]
    0x220d139: mov    QWORD PTR [rsp+0x1f8],rsi
    0x220d141: mov    rdi,rbx
    0x220d144: call   1e40d20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&)@plt>
    0x220d149: lea    rsi,[r15+0x1a88]
    0x220d150: mov    QWORD PTR [rsp+0x200],rsi
    0x220d158: mov    rdi,rbx
    0x220d15b: call   1e28ad0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&)@plt>
    0x220d160: lea    rsi,[r15+0x1aa0]
    0x220d167: mov    QWORD PTR [rsp+0x420],rsi
    0x220d16f: mov    rdi,rbx
    0x220d172: call   1f32660 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedDesertCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>&)@plt>
    0x220d177: lea    rsi,[r15+0x1ad0]
    0x220d17e: mov    QWORD PTR [rsp+0x618],rsi
    0x220d186: mov    rdi,rbx
    0x220d189: call   1edc440 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedDesertCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>&)@plt>
    0x220d18e: lea    rsi,[r15+0x1ae8]
    0x220d195: mov    QWORD PTR [rsp+0x418],rsi
    0x220d19d: mov    rdi,rbx
    0x220d1a0: call   1f6b120 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedLakeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>&)@plt>
    0x220d1a5: lea    rsi,[r15+0x1b18]
    0x220d1ac: mov    QWORD PTR [rsp+0x610],rsi
    0x220d1b4: mov    rdi,rbx
    0x220d1b7: call   1efcca0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedLakeCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>&)@plt>
    0x220d1bc: lea    rsi,[r15+0x1b30]
    0x220d1c3: mov    QWORD PTR [rsp+0x410],rsi
    0x220d1cb: mov    rdi,rbx
    0x220d1ce: call   1fb7940 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedMountainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>&)@plt>
    0x220d1d3: lea    rsi,[r15+0x1b60]
    0x220d1da: mov    QWORD PTR [rsp+0x608],rsi
    0x220d1e2: mov    rdi,rbx
    0x220d1e5: call   1e8ae40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedMountainCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>&)@plt>
    0x220d1ea: lea    rsi,[r15+0x1b78]
    0x220d1f1: mov    QWORD PTR [rsp+0x408],rsi
    0x220d1f9: mov    rdi,rbx
    0x220d1fc: call   1f28480 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedOceanCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>&)@plt>
    0x220d201: lea    rsi,[r15+0x1ba8]
    0x220d208: mov    QWORD PTR [rsp+0x600],rsi
    0x220d210: mov    rdi,rbx
    0x220d213: call   1e90db0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedOceanCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>&)@plt>
    0x220d218: lea    rsi,[r15+0x1bc0]
    0x220d21f: mov    QWORD PTR [rsp+0x400],rsi
    0x220d227: mov    rdi,rbx
    0x220d22a: call   1e21280 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>&)@plt>
    0x220d22f: lea    rsi,[r15+0x1bf0]
    0x220d236: mov    QWORD PTR [rsp+0x5f8],rsi
    0x220d23e: mov    rdi,rbx
    0x220d241: call   1e497f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedRiverCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>&)@plt>
    0x220d246: lea    rsi,[r15+0x1c08]
    0x220d24d: mov    QWORD PTR [rsp+0x3f8],rsi
    0x220d255: mov    rdi,rbx
    0x220d258: call   1f0e1f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedSeaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>&)@plt>
    0x220d25d: lea    rsi,[r15+0x1c38]
    0x220d264: mov    QWORD PTR [rsp+0x5f0],rsi
    0x220d26c: mov    rdi,rbx
    0x220d26f: call   1fafe80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedSeaCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>&)@plt>
    0x220d274: lea    rsi,[r15+0x1c50]
    0x220d27b: mov    QWORD PTR [rsp+0x3f0],rsi
    0x220d283: mov    rdi,rbx
    0x220d286: call   1f282c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedVolcanoCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>&)@plt>
    0x220d28b: lea    rsi,[r15+0x1c80]
    0x220d292: mov    QWORD PTR [rsp+0x5e8],rsi
    0x220d29a: mov    rdi,rbx
    0x220d29d: call   1ef9510 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>&)@plt>
    0x220d2a2: lea    rsi,[r15+0x1c98]
    0x220d2a9: mov    QWORD PTR [rsp+0x848],rsi
    0x220d2b1: mov    rdi,rbx
    0x220d2b4: call   1ef0f30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NodeDefinitionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>&)@plt>
    0x220d2b9: lea    rsi,[r15+0x1cc8]
    0x220d2c0: mov    QWORD PTR [rsp+0x840],rsi
    0x220d2c8: mov    rdi,rbx
    0x220d2cb: call   1f45b60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::NotificationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>&)@plt>
    0x220d2d0: lea    rsi,[r15+0x1cf8]
    0x220d2d7: mov    QWORD PTR [rsp+0x3e0],rsi
    0x220d2df: mov    rdi,rbx
    0x220d2e2: call   1f58a00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ObsoletePolicyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&)@plt>
    0x220d2e7: lea    rsi,[r15+0x1d10]
    0x220d2ee: mov    QWORD PTR [rsp+0x838],rsi
    0x220d2f6: mov    rdi,rbx
    0x220d2f9: call   1f3e7d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PlotEvalConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>&)@plt>
    0x220d2fe: lea    rsi,[r15+0x1d40]
    0x220d305: mov    QWORD PTR [rsp+0x90],rsi
    0x220d30d: mov    rdi,rbx
    0x220d310: call   1f3b720 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PolicyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&)@plt>
    0x220d315: lea    rsi,[r15+0x1d70]
    0x220d31c: mov    QWORD PTR [rsp+0x830],rsi
    0x220d324: mov    rdi,rbx
    0x220d327: call   1e91b90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>&)@plt>
    0x220d32c: lea    rsi,[r15+0x1d88]
    0x220d333: mov    QWORD PTR [rsp+0x430],rsi
    0x220d33b: mov    rdi,rbx
    0x220d33e: call   1fb2e40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Policy_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&)@plt>
    0x220d343: lea    rsi,[r15+0x1db8]
    0x220d34a: mov    QWORD PTR [rsp+0x5e0],rsi
    0x220d352: mov    rdi,rbx
    0x220d355: call   1f79c90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PolicyModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>&)@plt>
    0x220d35a: lea    rsi,[r15+0x1dd0]
    0x220d361: mov    QWORD PTR [rsp+0x828],rsi
    0x220d369: mov    rdi,rbx
    0x220d36c: call   1e28860 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PrevailingWindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>&)@plt>
    0x220d371: lea    rsi,[r15+0x1de8]
    0x220d378: mov    QWORD PTR [rsp+0x98],rsi
    0x220d380: mov    rdi,rbx
    0x220d383: call   1f7c7d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProjectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&)@plt>
    0x220d388: lea    rsi,[r15+0x1e18]
    0x220d38f: mov    QWORD PTR [rsp+0x460],rsi
    0x220d397: mov    rdi,rbx
    0x220d39a: call   1e1c7b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_BuildingCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&)@plt>
    0x220d39f: lea    rsi,[r15+0x1e30]
    0x220d3a6: mov    QWORD PTR [rsp+0x208],rsi
    0x220d3ae: mov    rdi,rbx
    0x220d3b1: call   1e48a80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&)@plt>
    0x220d3b6: lea    rsi,[r15+0x1e48]
    0x220d3bd: mov    QWORD PTR [rsp+0x820],rsi
    0x220d3c5: mov    rdi,rbx
    0x220d3c8: call   1f53200 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>&)@plt>
    0x220d3cd: lea    rsi,[r15+0x1e78]
    0x220d3d4: mov    QWORD PTR [rsp+0x478],rsi
    0x220d3dc: mov    rdi,rbx
    0x220d3df: call   1e99620 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&)@plt>
    0x220d3e4: lea    rsi,[r15+0x1e90]
    0x220d3eb: mov    QWORD PTR [rsp+0x818],rsi
    0x220d3f3: mov    rdi,rbx
    0x220d3f6: call   1ecdf00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>&)@plt>
    0x220d3fb: lea    rsi,[r15+0x1ec0]
    0x220d402: mov    QWORD PTR [rsp+0x470],rsi
    0x220d40a: mov    rdi,rbx
    0x220d40d: call   1f77670 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&)@plt>
    0x220d412: lea    rsi,[r15+0x1ef0]
    0x220d419: mov    QWORD PTR [rsp+0x210],rsi
    0x220d421: mov    rdi,rbx
    0x220d424: call   1f81b80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Project_YieldConversionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&)@plt>
    0x220d429: lea    rsi,[r15+0x1f08]
    0x220d430: mov    QWORD PTR [rsp+0x1e0],rsi
    0x220d438: mov    rdi,rbx
    0x220d43b: call   1f45630 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProjectPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&)@plt>
    0x220d440: lea    rsi,[r15+0x1f20]
    0x220d447: mov    QWORD PTR [rsp+0x810],rsi
    0x220d44f: mov    rdi,rbx
    0x220d452: call   1ed6820 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProposalBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>&)@plt>
    0x220d457: lea    rsi,[r15+0x1f50]
    0x220d45e: mov    QWORD PTR [rsp+0x808],rsi
    0x220d466: mov    rdi,rbx
    0x220d469: call   1f202e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ProposalTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>&)@plt>
    0x220d46e: lea    rsi,[r15+0x1f80]
    0x220d475: mov    QWORD PTR [rsp+0x70],rsi
    0x220d47a: mov    rdi,rbx
    0x220d47d: call   1e65930 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::PseudoYieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>&)@plt>
    0x220d482: lea    rsi,[r15+0x1fb0]
    0x220d489: mov    QWORD PTR [rsp+0x800],rsi
    0x220d491: mov    rdi,rbx
    0x220d494: call   1f46e60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::QuestCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>&)@plt>
    0x220d499: lea    rsi,[r15+0x1fe0]
    0x220d4a0: mov    QWORD PTR [rsp+0x140],rsi
    0x220d4a8: mov    rdi,rbx
    0x220d4ab: call   1e95af0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&)@plt>
    0x220d4b0: lea    rsi,[r15+0x2010]
    0x220d4b7: mov    QWORD PTR [rsp+0x488],rsi
    0x220d4bf: mov    rdi,rbx
    0x220d4c2: call   1ead920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgenda_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&)@plt>
    0x220d4c7: lea    rsi,[r15+0x2040]
    0x220d4ce: mov    QWORD PTR [rsp+0x7f8],rsi
    0x220d4d6: mov    rdi,rbx
    0x220d4d9: call   1e31d40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaCivicTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>&)@plt>
    0x220d4de: lea    rsi,[r15+0x2058]
    0x220d4e5: mov    QWORD PTR [rsp+0x7f0],rsi
    0x220d4ed: mov    rdi,rbx
    0x220d4f0: call   1f590b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaEraTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>&)@plt>
    0x220d4f5: lea    rsi,[r15+0x2070]
    0x220d4fc: mov    QWORD PTR [rsp+0x480],rsi
    0x220d504: mov    rdi,rbx
    0x220d507: call   1f7f2a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaForCivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&)@plt>
    0x220d50c: lea    rsi,[r15+0x20a0]
    0x220d513: mov    QWORD PTR [rsp+0x490],rsi
    0x220d51b: mov    rdi,rbx
    0x220d51e: call   1f7b370 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomAgendaInEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&)@plt>
    0x220d523: lea    rsi,[r15+0x20d0]
    0x220d52a: mov    QWORD PTR [rsp+0x4b8],rsi
    0x220d532: mov    rdi,rbx
    0x220d535: call   1fa6e60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&)@plt>
    0x220d53a: lea    rsi,[r15+0x2100]
    0x220d541: mov    QWORD PTR [rsp+0x4a8],rsi
    0x220d549: mov    rdi,rbx
    0x220d54c: call   1e3e4e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_DamageCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>&)@plt>
    0x220d551: lea    rsi,[r15+0x2118]
    0x220d558: mov    QWORD PTR [rsp+0x7e8],rsi
    0x220d560: mov    rdi,rbx
    0x220d563: call   1f03550 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>&)@plt>
    0x220d568: lea    rsi,[r15+0x2130]
    0x220d56f: mov    QWORD PTR [rsp+0x7e0],rsi
    0x220d577: mov    rdi,rbx
    0x220d57a: call   1face60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_FeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>&)@plt>
    0x220d57f: lea    rsi,[r15+0x2148]
    0x220d586: mov    QWORD PTR [rsp+0x5d8],rsi
    0x220d58e: mov    rdi,rbx
    0x220d591: call   1f57880 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_FrequencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>&)@plt>
    0x220d596: lea    rsi,[r15+0x2160]
    0x220d59d: mov    QWORD PTR [rsp+0x7d8],rsi
    0x220d5a5: mov    rdi,rbx
    0x220d5a8: call   1f9e140 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>&)@plt>
    0x220d5ad: lea    rsi,[r15+0x2178]
    0x220d5b4: mov    QWORD PTR [rsp+0x7d0],rsi
    0x220d5bc: mov    rdi,rbx
    0x220d5bf: call   1e50e70 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_NotificationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>&)@plt>
    0x220d5c4: lea    rsi,[r15+0x2190]
    0x220d5cb: mov    QWORD PTR [rsp+0x7c8],rsi
    0x220d5d3: mov    rdi,rbx
    0x220d5d6: call   1e6f5e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>&)@plt>
    0x220d5db: lea    rsi,[r15+0x21a8]
    0x220d5e2: mov    QWORD PTR [rsp+0x7c0],rsi
    0x220d5ea: mov    rdi,rbx
    0x220d5ed: call   1f3c2b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>&)@plt>
    0x220d5f2: lea    rsi,[r15+0x21c0]
    0x220d5f9: mov    QWORD PTR [rsp+0x5d0],rsi
    0x220d601: mov    rdi,rbx
    0x220d604: call   1f8fdc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&)@plt>
    0x220d609: lea    rsi,[r15+0x21d8]
    0x220d610: mov    QWORD PTR [rsp+0x5c8],rsi
    0x220d618: mov    rdi,rbx
    0x220d61b: call   1ef4530 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_TerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>&)@plt>
    0x220d620: lea    rsi,[r15+0x21f0]
    0x220d627: mov    QWORD PTR [rsp+0x5c0],rsi
    0x220d62f: mov    rdi,rbx
    0x220d632: call   1e27ee0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RandomEvent_YieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>&)@plt>
    0x220d637: lea    rsi,[r15+0x2208]
    0x220d63e: mov    QWORD PTR [rsp+0x7b8],rsi
    0x220d646: mov    rdi,rbx
    0x220d649: call   1e632c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RealismSettingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>&)@plt>
    0x220d64e: lea    rsi,[r15+0x2238]
    0x220d655: mov    QWORD PTR [rsp+0x2e0],rsi
    0x220d65d: mov    rdi,rbx
    0x220d660: call   1e392c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ReligionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>&)@plt>
    0x220d665: lea    rsi,[r15+0x2268]
    0x220d66c: mov    QWORD PTR [rsp+0x228],rsi
    0x220d674: mov    rdi,rbx
    0x220d677: call   1ed2dc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResolutionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&)@plt>
    0x220d67c: lea    rsi,[r15+0x2298]
    0x220d683: mov    QWORD PTR [rsp+0x5b8],rsi
    0x220d68b: mov    rdi,rbx
    0x220d68e: call   1ea8020 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResolutionEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>&)@plt>
    0x220d693: lea    rsi,[r15+0x22b0]
    0x220d69a: mov    QWORD PTR [rsp+0x28],rsi
    0x220d69f: mov    rdi,rbx
    0x220d6a2: call   1fa40e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&)@plt>
    0x220d6a7: lea    rsi,[r15+0x22e0]
    0x220d6ae: mov    QWORD PTR [rsp+0x5b0],rsi
    0x220d6b6: mov    rdi,rbx
    0x220d6b9: call   1e03580 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_ConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>&)@plt>
    0x220d6be: lea    rsi,[r15+0x2310]
    0x220d6c5: mov    QWORD PTR [rsp+0x4d8],rsi
    0x220d6cd: mov    rdi,rbx
    0x220d6d0: call   1f33640 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_ConsumptionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&)@plt>
    0x220d6d5: lea    rsi,[r15+0x2340]
    0x220d6dc: mov    QWORD PTR [rsp+0x7b0],rsi
    0x220d6e4: mov    rdi,rbx
    0x220d6e7: call   1ebca00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_DistributionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>&)@plt>
    0x220d6ec: lea    rsi,[r15+0x2358]
    0x220d6f3: mov    QWORD PTR [rsp+0x260],rsi
    0x220d6fb: mov    rdi,rbx
    0x220d6fe: call   1f0d010 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_HarvestCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&)@plt>
    0x220d703: lea    rsi,[r15+0x2370]
    0x220d70a: mov    QWORD PTR [rsp+0x7a8],rsi
    0x220d712: mov    rdi,rbx
    0x220d715: call   1f02c80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_SeaLuxuryCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>&)@plt>
    0x220d71a: lea    rsi,[r15+0x2388]
    0x220d721: mov    QWORD PTR [rsp+0x7a0],rsi
    0x220d729: mov    rdi,rbx
    0x220d72c: call   1f995f0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_SeaStrategicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>&)@plt>
    0x220d731: lea    rsi,[r15+0x23a0]
    0x220d738: mov    QWORD PTR [rsp+0x468],rsi
    0x220d740: mov    rdi,rbx
    0x220d743: call   1e1f260 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>&)@plt>
    0x220d748: lea    rsi,[r15+0x23b8]
    0x220d74f: mov    QWORD PTR [rsp+0x798],rsi
    0x220d757: mov    rdi,rbx
    0x220d75a: call   1e68020 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>&)@plt>
    0x220d75f: lea    rsi,[r15+0x23d0]
    0x220d766: mov    QWORD PTR [rsp+0x230],rsi
    0x220d76e: mov    rdi,rbx
    0x220d771: call   1f902b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Resource_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>&)@plt>
    0x220d776: lea    rsi,[r15+0x23e8]
    0x220d77d: mov    QWORD PTR [rsp+0x790],rsi
    0x220d785: mov    rdi,rbx
    0x220d788: call   1e3d710 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResourceCorporationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>&)@plt>
    0x220d78d: lea    rsi,[r15+0x2418]
    0x220d794: mov    QWORD PTR [rsp+0x788],rsi
    0x220d79c: mov    rdi,rbx
    0x220d79f: call   1f6b500 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ResourceIndustryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>&)@plt>
    0x220d7a4: lea    rsi,[r15+0x2448]
    0x220d7ab: mov    QWORD PTR [rsp+0x4a0],rsi
    0x220d7b3: mov    rdi,rbx
    0x220d7b6: call   1f16060 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::RouteCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&)@plt>
    0x220d7bb: lea    rsi,[r15+0x2478]
    0x220d7c2: mov    QWORD PTR [rsp+0x4b0],rsi
    0x220d7ca: mov    rdi,rbx
    0x220d7cd: call   1ecb710 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Route_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&)@plt>
    0x220d7d2: lea    rsi,[r15+0x2490]
    0x220d7d9: mov    QWORD PTR [rsp+0x498],rsi
    0x220d7e1: mov    rdi,rbx
    0x220d7e4: call   1ed4480 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Route_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&)@plt>
    0x220d7e9: lea    rsi,[r15+0x24a8]
    0x220d7f0: mov    QWORD PTR [rsp+0x4d0],rsi
    0x220d7f8: mov    rdi,rbx
    0x220d7fb: call   1e0b310 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Route_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&)@plt>
    0x220d800: lea    rsi,[r15+0x24d8]
    0x220d807: mov    QWORD PTR [rsp+0x780],rsi
    0x220d80f: mov    rdi,rbx
    0x220d812: call   1f1ecb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SavingTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>&)@plt>
    0x220d817: lea    rsi,[r15+0x2508]
    0x220d81e: mov    QWORD PTR [rsp+0x778],rsi
    0x220d826: mov    rdi,rbx
    0x220d829: call   1f76e60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ScenarioSpecificCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>&)@plt>
    0x220d82e: lea    rsi,[r15+0x2520]
    0x220d835: mov    QWORD PTR [rsp+0x4c8],rsi
    0x220d83d: mov    rdi,rbx
    0x220d840: call   1e34a30 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ScoringCategoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>&)@plt>
    0x220d845: lea    rsi,[r15+0x2550]
    0x220d84c: mov    QWORD PTR [rsp+0x4c0],rsi
    0x220d854: mov    rdi,rbx
    0x220d857: call   1f5c760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::ScoringLineItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>&)@plt>
    0x220d85c: lea    rsi,[r15+0x2580]
    0x220d863: mov    QWORD PTR [rsp+0x770],rsi
    0x220d86b: mov    rdi,rbx
    0x220d86e: call   1e3bd90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SeasonCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>&)@plt>
    0x220d873: lea    rsi,[r15+0x25b0]
    0x220d87a: mov    QWORD PTR [rsp+0x290],rsi
    0x220d882: mov    rdi,rbx
    0x220d885: call   1ea86b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SecretSocietyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>&)@plt>
    0x220d88a: lea    rsi,[r15+0x25e0]
    0x220d891: mov    QWORD PTR [rsp+0x768],rsi
    0x220d899: mov    rdi,rbx
    0x220d89c: call   1f1d5e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::SettlementPreferenceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>&)@plt>
    0x220d8a1: lea    rsi,[r15+0x2610]
    0x220d8a8: mov    QWORD PTR [rsp+0x120],rsi
    0x220d8b0: mov    rdi,rbx
    0x220d8b3: call   1f73480 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&)@plt>
    0x220d8b8: lea    rsi,[r15+0x2628]
    0x220d8bf: mov    QWORD PTR [rsp+0x128],rsi
    0x220d8c7: mov    rdi,rbx
    0x220d8ca: call   1fa38e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&)@plt>
    0x220d8cf: lea    rsi,[r15+0x2640]
    0x220d8d6: mov    QWORD PTR [rsp+0x2c0],rsi
    0x220d8de: mov    rdi,rbx
    0x220d8e1: call   1e38b40 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>&)@plt>
    0x220d8e6: lea    rsi,[r15+0x2670]
    0x220d8ed: mov    QWORD PTR [rsp+0x130],rsi
    0x220d8f5: mov    rdi,rbx
    0x220d8f8: call   1e0bfb0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartBiasTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&)@plt>
    0x220d8fd: lea    rsi,[r15+0x2688]
    0x220d904: mov    QWORD PTR [rsp+0x2d8],rsi
    0x220d90c: mov    rdi,rbx
    0x220d90f: call   1f2a810 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>&)@plt>
    0x220d914: lea    rsi,[r15+0x26b8]
    0x220d91b: mov    QWORD PTR [rsp+0x760],rsi
    0x220d923: mov    rdi,rbx
    0x220d926: call   1fa8cd0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartEra_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>&)@plt>
    0x220d92b: lea    rsi,[r15+0x26e8]
    0x220d932: mov    QWORD PTR [rsp+0x250],rsi
    0x220d93a: mov    rdi,rbx
    0x220d93d: call   1ea5df0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingBoostedCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&)@plt>
    0x220d942: lea    rsi,[r15+0x2700]
    0x220d949: mov    QWORD PTR [rsp+0x258],rsi
    0x220d951: mov    rdi,rbx
    0x220d954: call   1e58410 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingBoostedTechnologyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&)@plt>
    0x220d959: lea    rsi,[r15+0x2718]
    0x220d960: mov    QWORD PTR [rsp+0x78],rsi
    0x220d965: mov    rdi,rbx
    0x220d968: call   1e509a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&)@plt>
    0x220d96d: lea    rsi,[r15+0x2730]
    0x220d974: mov    QWORD PTR [rsp+0xb0],rsi
    0x220d97c: mov    rdi,rbx
    0x220d97f: call   1e6f0a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&)@plt>
    0x220d984: lea    rsi,[r15+0x2748]
    0x220d98b: mov    QWORD PTR [rsp+0xa8],rsi
    0x220d993: mov    rdi,rbx
    0x220d996: call   1f62e90 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StartingGovernmentCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&)@plt>
    0x220d99b: lea    rsi,[r15+0x2760]
    0x220d9a2: mov    QWORD PTR [rsp+0x4e8],rsi
    0x220d9aa: mov    rdi,rbx
    0x220d9ad: call   1ee62b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StrategyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&)@plt>
    0x220d9b2: lea    rsi,[r15+0x2790]
    0x220d9b9: mov    QWORD PTR [rsp+0x5a8],rsi
    0x220d9c1: mov    rdi,rbx
    0x220d9c4: call   1efe920 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Strategy_PriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>&)@plt>
    0x220d9c9: lea    rsi,[r15+0x27a8]
    0x220d9d0: mov    QWORD PTR [rsp+0x4f0],rsi
    0x220d9d8: mov    rdi,rbx
    0x220d9db: call   1ef1140 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Strategy_YieldPriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&)@plt>
    0x220d9e0: lea    rsi,[r15+0x27c0]
    0x220d9e7: mov    QWORD PTR [rsp+0x4e0],rsi
    0x220d9ef: mov    rdi,rbx
    0x220d9f2: call   1f80c60 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::StrategyConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>&)@plt>
    0x220d9f7: lea    rsi,[r15+0x27d8]
    0x220d9fe: mov    QWORD PTR [rsp+0x758],rsi
    0x220da06: mov    rdi,rbx
    0x220da09: call   1f0b0c0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TargetTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>&)@plt>
    0x220da0e: lea    rbp,[r15+0x2808]
    0x220da15: mov    rdi,rbx
    0x220da18: mov    rsi,rbp
    0x220da1b: call   1e20dc0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TechnologyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&)@plt>
    0x220da20: lea    rsi,[r15+0x2838]
    0x220da27: mov    QWORD PTR [rsp+0x750],rsi
    0x220da2f: mov    rdi,rbx
    0x220da32: call   1f809b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Technology_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>&)@plt>
    0x220da37: lea    rsi,[r15+0x2868]
    0x220da3e: mov    QWORD PTR [rsp+0x4f8],rsi
    0x220da46: mov    rdi,rbx
    0x220da49: call   1ef5880 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TechnologyPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&)@plt>
    0x220da4e: lea    rsi,[r15+0x2880]
    0x220da55: mov    QWORD PTR [rsp+0x5a0],rsi
    0x220da5d: mov    rdi,rbx
    0x220da60: call   1f55290 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TechnologyRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>&)@plt>
    0x220da65: lea    r12,[r15+0x2898]
    0x220da6c: mov    rdi,rbx
    0x220da6f: mov    rsi,r12
    0x220da72: mov    QWORD PTR [rsp+0x40],r12
    0x220da77: call   1e47760 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TerrainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&)@plt>
    0x220da7c: lea    rsi,[r15+0x28c8]
    0x220da83: mov    QWORD PTR [rsp+0x518],rsi
    0x220da8b: mov    rdi,rbx
    0x220da8e: call   1f06ae0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Terrain_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>&)@plt>
    0x220da93: lea    rsi,[r15+0x28e0]
    0x220da9a: mov    QWORD PTR [rsp+0x500],rsi
    0x220daa2: mov    rdi,rbx
    0x220daa5: call   1f10f20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TerrainClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>&)@plt>
    0x220daaa: lea    rsi,[r15+0x2910]
    0x220dab1: mov    QWORD PTR [rsp+0x58],rsi
    0x220dab6: mov    rdi,rbx
    0x220dab9: call   1eddc80 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TraitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>&)@plt>
    0x220dabe: lea    rsi,[r15+0x2940]
    0x220dac5: mov    QWORD PTR [rsp+0x598],rsi
    0x220dacd: mov    rdi,rbx
    0x220dad0: call   1f51030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TraitModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>&)@plt>
    0x220dad5: lea    rsi,[r15+0x2958]
    0x220dadc: mov    QWORD PTR [rsp+0x288],rsi
    0x220dae4: mov    rdi,rbx
    0x220dae7: call   1e69280 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&)@plt>
    0x220daec: lea    rsi,[r15+0x2988]
    0x220daf3: mov    QWORD PTR [rsp+0x510],rsi
    0x220dafb: mov    rdi,rbx
    0x220dafe: call   1ef8d20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TurnPhaseCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&)@plt>
    0x220db03: lea    rsi,[r15+0x29a0]
    0x220db0a: mov    QWORD PTR [rsp+0x508],rsi
    0x220db12: mov    rdi,rbx
    0x220db15: call   1eca2d0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TurnSegmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>&)@plt>
    0x220db1a: lea    rsi,[r15+0x29d0]
    0x220db21: mov    QWORD PTR [rsp+0x748],rsi
    0x220db29: mov    rdi,rbx
    0x220db2c: call   1e9c460 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TurnTimerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>&)@plt>
    0x220db31: lea    rsi,[r15+0x2a00]
    0x220db38: mov    QWORD PTR [rsp+0x740],rsi
    0x220db40: mov    rdi,rbx
    0x220db43: call   1e42060 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::TypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>&)@plt>
    0x220db48: lea    rsi,[r15+0x2a30]
    0x220db4f: mov    QWORD PTR [rsp+0x38],rsi
    0x220db54: mov    rdi,rbx
    0x220db57: call   1e7d170 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&)@plt>
    0x220db5c: lea    rsi,[r15+0x2a60]
    0x220db63: mov    QWORD PTR [rsp+0x560],rsi
    0x220db6b: mov    rdi,rbx
    0x220db6e: call   1f81700 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&)@plt>
    0x220db73: lea    rsi,[r15+0x2a78]
    0x220db7a: mov    QWORD PTR [rsp+0x738],rsi
    0x220db82: mov    rdi,rbx
    0x220db85: call   1ec3ff0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>&)@plt>
    0x220db8a: lea    rsi,[r15+0x2aa8]
    0x220db91: mov    QWORD PTR [rsp+0x730],rsi
    0x220db99: mov    rdi,rbx
    0x220db9c: call   1e0fa10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_RebellionTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>&)@plt>
    0x220dba1: lea    rsi,[r15+0x2ac0]
    0x220dba8: mov    QWORD PTR [rsp+0x728],rsi
    0x220dbb0: mov    rdi,rbx
    0x220dbb3: call   1f2d2b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>&)@plt>
    0x220dbb8: lea    rsi,[r15+0x2af0]
    0x220dbbf: mov    QWORD PTR [rsp+0x590],rsi
    0x220dbc7: mov    rdi,rbx
    0x220dbca: call   1ebfff0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Unit_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>&)@plt>
    0x220dbcf: lea    rsi,[r15+0x2b20]
    0x220dbd6: mov    QWORD PTR [rsp+0x588],rsi
    0x220dbde: mov    rdi,rbx
    0x220dbe1: call   1f417b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAbilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>&)@plt>
    0x220dbe6: lea    rsi,[r15+0x2b50]
    0x220dbed: mov    QWORD PTR [rsp+0x580],rsi
    0x220dbf5: mov    rdi,rbx
    0x220dbf8: call   1e3c610 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAbilityModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>&)@plt>
    0x220dbfd: lea    rsi,[r15+0x2b68]
    0x220dc04: mov    QWORD PTR [rsp+0x268],rsi
    0x220dc0c: mov    rdi,rbx
    0x220dc0f: call   1f82490 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAiInfoCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>&)@plt>
    0x220dc14: lea    rsi,[r15+0x2b80]
    0x220dc1b: mov    QWORD PTR [rsp+0x570],rsi
    0x220dc23: mov    rdi,rbx
    0x220dc26: call   1e862b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitAiTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>&)@plt>
    0x220dc2b: lea    rsi,[r15+0x2bb0]
    0x220dc32: mov    QWORD PTR [rsp+0x270],rsi
    0x220dc3a: mov    rdi,rbx
    0x220dc3d: call   1f3e050 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitCaptureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>&)@plt>
    0x220dc42: lea    rsi,[r15+0x2bc8]
    0x220dc49: mov    QWORD PTR [rsp+0x2a8],rsi
    0x220dc51: mov    rdi,rbx
    0x220dc54: call   1f8a610 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&)@plt>
    0x220dc59: lea    rsi,[r15+0x2bf8]
    0x220dc60: mov    QWORD PTR [rsp+0x558],rsi
    0x220dc68: mov    rdi,rbx
    0x220dc6b: call   1efddf0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitOperationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&)@plt>
    0x220dc70: lea    rsi,[r15+0x2c28]
    0x220dc77: mov    QWORD PTR [rsp+0x720],rsi
    0x220dc7f: mov    rdi,rbx
    0x220dc82: call   1e3ade0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitOperation_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>&)@plt>
    0x220dc87: lea    rsi,[r15+0x2c58]
    0x220dc8e: mov    QWORD PTR [rsp+0x2b0],rsi
    0x220dc96: mov    rdi,rbx
    0x220dc99: call   1eb33a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&)@plt>
    0x220dc9e: lea    rsi,[r15+0x2c88]
    0x220dca5: mov    QWORD PTR [rsp+0x2b8],rsi
    0x220dcad: mov    rdi,rbx
    0x220dcb0: call   1e135e0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitPromotionClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&)@plt>
    0x220dcb5: lea    rsi,[r15+0x2cb8]
    0x220dcbc: mov    QWORD PTR [rsp+0x550],rsi
    0x220dcc4: mov    rdi,rbx
    0x220dcc7: call   1e25e00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&)@plt>
    0x220dccc: lea    rsi,[r15+0x2cd0]
    0x220dcd3: mov    QWORD PTR [rsp+0x280],rsi
    0x220dcdb: mov    rdi,rbx
    0x220dcde: call   1e6f1b0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&)@plt>
    0x220dce3: lea    rsi,[r15+0x2d00]
    0x220dcea: mov    QWORD PTR [rsp+0x718],rsi
    0x220dcf2: mov    rdi,rbx
    0x220dcf5: call   1edaef0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitRetreat_XP1CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>&)@plt>
    0x220dcfa: lea    rsi,[r15+0x2d18]
    0x220dd01: mov    QWORD PTR [rsp+0x138],rsi
    0x220dd09: mov    rdi,rbx
    0x220dd0c: call   1e36ed0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::UnitUpgradeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&)@plt>
    0x220dd11: lea    rsi,[r15+0x2d30]
    0x220dd18: mov    QWORD PTR [rsp+0x568],rsi
    0x220dd20: mov    rdi,rbx
    0x220dd23: call   1e3e850 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::VictoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>&)@plt>
    0x220dd28: lea    rsi,[r15+0x2d60]
    0x220dd2f: mov    QWORD PTR [rsp+0x300],rsi
    0x220dd37: mov    rdi,rbx
    0x220dd3a: call   1e46c00 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::VisibilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>&)@plt>
    0x220dd3f: lea    rsi,[r15+0x2d90]
    0x220dd46: mov    QWORD PTR [rsp+0x710],rsi
    0x220dd4e: mov    rdi,rbx
    0x220dd51: call   1f446a0 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::Visibility_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>&)@plt>
    0x220dd56: lea    rsi,[r15+0x2dc0]
    0x220dd5d: mov    QWORD PTR [rsp+0x708],rsi
    0x220dd65: mov    rdi,rbx
    0x220dd68: call   1e2ef10 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::VotingBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>&)@plt>
    0x220dd6d: lea    rsi,[r15+0x2df0]
    0x220dd74: mov    QWORD PTR [rsp+0x700],rsi
    0x220dd7c: mov    rdi,rbx
    0x220dd7f: call   1f26030 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::WarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>&)@plt>
    0x220dd84: lea    rsi,[r15+0x2e20]
    0x220dd8b: mov    QWORD PTR [rsp+0x6f8],rsi
    0x220dd93: mov    rdi,rbx
    0x220dd96: call   1e91660 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::WMDCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>&)@plt>
    0x220dd9b: lea    r14,[r15+0x2e50]
    0x220dda2: mov    rdi,rbx
    0x220dda5: mov    rsi,r14
    0x220dda8: call   1e49c20 <void GameCore::Definition::DefinitionCollectionBuilder::BuildCollection<GameCore::Definition::YieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&)@plt>
    0x220ddad: mov    rdi,r13
    0x220ddb0: mov    rsi,r15
    0x220ddb3: mov    rdx,QWORD PTR [rsp+0x30]
    0x220ddb8: call   1f8cd90 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ddbd: mov    rdi,r13
    0x220ddc0: mov    rsi,r15
    0x220ddc3: mov    rdx,QWORD PTR [rsp+0x48]
    0x220ddc8: call   1efcef0 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ddcd: mov    rdi,r13
    0x220ddd0: mov    rsi,r15
    0x220ddd3: mov    rdx,QWORD PTR [rsp+0x60]
    0x220ddd8: call   1f584b0 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220dddd: mov    rdi,r13
    0x220dde0: mov    rsi,r15
    0x220dde3: mov    rbx,QWORD PTR [rsp+0x18]
    0x220dde8: mov    rdx,rbx
    0x220ddeb: call   1fb66b0 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220ddf0: mov    rdi,r13
    0x220ddf3: mov    rsi,r15
    0x220ddf6: mov    QWORD PTR [rsp+0x8],rbp
    0x220ddfb: mov    rdx,rbp
    0x220ddfe: call   1e6d120 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220de03: mov    rdi,r13
    0x220de06: mov    rsi,r15
    0x220de09: mov    rdx,rbx
    0x220de0c: call   1edea60 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220de11: mov    rdi,r13
    0x220de14: mov    rsi,r15
    0x220de17: mov    rdx,rbp
    0x220de1a: call   1ee0c50 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220de1f: mov    rdi,r13
    0x220de22: mov    rsi,r15
    0x220de25: mov    rdx,r12
    0x220de28: call   1e52090 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220de2d: mov    rdi,r13
    0x220de30: mov    rsi,r15
    0x220de33: mov    rdx,r14
    0x220de36: call   1e35880 <GameCore::Definition::ResolveReferences_Adjacency_YieldChangeYieldTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220de3b: mov    rdi,r13
    0x220de3e: mov    rsi,QWORD PTR [rsp+0x2a0]
    0x220de46: mov    rdx,r14
    0x220de49: call   1e4dc60 <GameCore::Definition::ResolveReferences_Adjacent_AppealYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220de4e: mov    rdi,r13
    0x220de51: mov    r12,QWORD PTR [rsp+0xb8]
    0x220de59: mov    rsi,r12
    0x220de5c: mov    rdx,r12
    0x220de5f: call   1f0ad10 <GameCore::Definition::ResolveReferences_AgendaFirstExclusions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220de64: mov    rdi,r13
    0x220de67: mov    rsi,r12
    0x220de6a: mov    rbp,QWORD PTR [rsp+0x140]
    0x220de72: mov    rdx,rbp
    0x220de75: call   1f4d1e0 <GameCore::Definition::ResolveReferences_AgendaRandomAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> const&)@plt>
    0x220de7a: mov    rdi,r13
    0x220de7d: mov    rsi,r12
    0x220de80: mov    rdx,r12
    0x220de83: call   1e84bf0 <GameCore::Definition::ResolveReferences_AgendaSecondExclusions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220de88: mov    rdi,r13
    0x220de8b: mov    rsi,r12
    0x220de8e: mov    rdx,QWORD PTR [rsp+0x58]
    0x220de93: call   1f5cdf0 <GameCore::Definition::ResolveReferences_AgendaTraitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220de98: mov    rdi,r13
    0x220de9b: mov    rbx,QWORD PTR [rsp+0x298]
    0x220dea3: mov    rsi,rbx
    0x220dea6: mov    rdx,QWORD PTR [rsp+0xc0]
    0x220deae: call   1e9aca0 <GameCore::Definition::ResolveReferences_AgendaPreferredLeaderLeaderReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&)@plt>
    0x220deb3: mov    rdi,r13
    0x220deb6: mov    rsi,rbx
    0x220deb9: mov    rdx,rbp
    0x220debc: call   1f803d0 <GameCore::Definition::ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> const&)@plt>
    0x220dec1: mov    rdi,r13
    0x220dec4: mov    rsi,QWORD PTR [rsp+0x2c8]
    0x220decc: mov    rdx,r12
    0x220decf: call   1e4ad70 <GameCore::Definition::ResolveReferences_AgendaTagRandomAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220ded4: mov    rdi,r13
    0x220ded7: mov    rbx,QWORD PTR [rsp+0x538]
    0x220dedf: mov    rsi,rbx
    0x220dee2: mov    QWORD PTR [rsp+0x10],r14
    0x220dee7: mov    rdx,r14
    0x220deea: call   1e83e50 <GameCore::Definition::ResolveReferences_AiBuildSpecializationPriorityReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220deef: mov    rdi,r13
    0x220def2: mov    rsi,rbx
    0x220def5: mov    rdx,r14
    0x220def8: call   1e14450 <GameCore::Definition::ResolveReferences_AiBuildSpecializationYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220defd: mov    rdi,r13
    0x220df00: mov    rbp,QWORD PTR [rsp+0x530]
    0x220df08: mov    rsi,rbp
    0x220df0b: mov    rbx,QWORD PTR [rsp+0xa0]
    0x220df13: mov    rdx,rbx
    0x220df16: call   1ec3c20 <GameCore::Definition::ResolveReferences_AiListMaxDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df1b: mov    rdi,r13
    0x220df1e: mov    rsi,rbp
    0x220df21: mov    rdx,rbx
    0x220df24: call   1eb6480 <GameCore::Definition::ResolveReferences_AiListMinDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df29: mov    rdi,r13
    0x220df2c: mov    rsi,QWORD PTR [rsp+0x148]
    0x220df34: mov    rdx,QWORD PTR [rsp+0x1c8]
    0x220df3c: call   1f57d70 <GameCore::Definition::ResolveReferences_AllianceActionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&)@plt>
    0x220df41: mov    rdi,r13
    0x220df44: mov    r14,QWORD PTR [rsp+0x528]
    0x220df4c: mov    rsi,r14
    0x220df4f: mov    rdx,rbx
    0x220df52: call   1e9e5a0 <GameCore::Definition::ResolveReferences_BarbarianAttackForceMaxDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df57: mov    rdi,r13
    0x220df5a: mov    rsi,r14
    0x220df5d: mov    rdx,rbx
    0x220df60: call   1f8d9c0 <GameCore::Definition::ResolveReferences_BarbarianAttackForceMinDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220df65: mov    rdi,r13
    0x220df68: mov    rbx,QWORD PTR [rsp+0x520]
    0x220df70: mov    rsi,rbx
    0x220df73: mov    rdx,r14
    0x220df76: call   1e2bdc0 <GameCore::Definition::ResolveReferences_BarbarianTribeAttackCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> const&)@plt>
    0x220df7b: mov    rdi,r13
    0x220df7e: mov    rsi,rbx
    0x220df81: mov    rdx,QWORD PTR [rsp+0x28]
    0x220df86: call   1ea10b0 <GameCore::Definition::ResolveReferences_BarbarianTribeRequiredResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220df8b: mov    rdi,r13
    0x220df8e: mov    rsi,rbx
    0x220df91: mov    r12,QWORD PTR [rsp+0x548]
    0x220df99: mov    rdx,r12
    0x220df9c: call   1e3a510 <GameCore::Definition::ResolveReferences_BarbarianTribeTribeNames(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> const&)@plt>
    0x220dfa1: mov    rdi,r13
    0x220dfa4: mov    rsi,QWORD PTR [rsp+0x6e8]
    0x220dfac: mov    rbp,QWORD PTR [rsp+0x540]
    0x220dfb4: mov    rdx,rbp
    0x220dfb7: call   1ef3b70 <GameCore::Definition::ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> const&)@plt>
    0x220dfbc: mov    rdi,r13
    0x220dfbf: mov    rsi,rbp
    0x220dfc2: mov    rdx,rbx
    0x220dfc5: call   1f4c510 <GameCore::Definition::ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> const&)@plt>
    0x220dfca: mov    rdi,r13
    0x220dfcd: mov    rsi,r12
    0x220dfd0: mov    rdx,r14
    0x220dfd3: call   1fa8a60 <GameCore::Definition::ResolveReferences_BarbarianTribeNameAttackCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> const&)@plt>
    0x220dfd8: mov    rdi,r13
    0x220dfdb: mov    rsi,r12
    0x220dfde: mov    rdx,rbx
    0x220dfe1: call   1f05a20 <GameCore::Definition::ResolveReferences_BarbarianTribeNameTribeTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> const&)@plt>
    0x220dfe6: mov    rdi,r13
    0x220dfe9: mov    rsi,QWORD PTR [rsp+0x2d0]
    0x220dff1: mov    rdx,QWORD PTR [rsp+0x288]
    0x220dff9: call   1f43f30 <GameCore::Definition::ResolveReferences_BehaviorTreeTriggerCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> const&)@plt>
    0x220dffe: mov    rdi,r13
    0x220e001: mov    rsi,QWORD PTR [rsp+0x6e0]
    0x220e009: mov    rdx,QWORD PTR [rsp+0x6d8]
    0x220e011: call   1e027d0 <GameCore::Definition::ResolveReferences_BeliefBeliefClassTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> const&)@plt>
    0x220e016: mov    rdi,r13
    0x220e019: mov    rbx,QWORD PTR [rsp+0xc8]
    0x220e021: mov    rsi,rbx
    0x220e024: mov    rdx,QWORD PTR [rsp+0xa0]
    0x220e02c: call   1f8f750 <GameCore::Definition::ResolveReferences_BonusMinorStartingUnitDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220e031: mov    rdi,r13
    0x220e034: mov    rsi,rbx
    0x220e037: mov    rdx,QWORD PTR [rsp+0x20]
    0x220e03c: call   1e38e10 <GameCore::Definition::ResolveReferences_BonusMinorStartingUnitEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e041: mov    rdi,r13
    0x220e044: mov    rsi,rbx
    0x220e047: mov    rdx,QWORD PTR [rsp+0x38]
    0x220e04c: call   1e38c20 <GameCore::Definition::ResolveReferences_BonusMinorStartingUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e051: mov    rdi,r13
    0x220e054: mov    rbp,QWORD PTR [rsp+0xf8]
    0x220e05c: mov    rsi,rbp
    0x220e05f: mov    rbx,QWORD PTR [rsp+0x18]
    0x220e064: mov    rdx,rbx
    0x220e067: call   1e35f10 <GameCore::Definition::ResolveReferences_BoostBoostingCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e06c: mov    rdi,r13
    0x220e06f: mov    rsi,rbp
    0x220e072: mov    rdx,QWORD PTR [rsp+0x8]
    0x220e077: call   1e99560 <GameCore::Definition::ResolveReferences_BoostBoostingTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e07c: mov    rdi,r13
    0x220e07f: mov    rsi,rbp
    0x220e082: mov    rdx,QWORD PTR [rsp+0x278]
    0x220e08a: call   1ee2ac0 <GameCore::Definition::ResolveReferences_BoostBoostReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> const&)@plt>
    0x220e08f: mov    rdi,r13
    0x220e092: mov    rsi,rbp
    0x220e095: mov    rdx,QWORD PTR [rsp+0x50]
    0x220e09a: call   1ef74a0 <GameCore::Definition::ResolveReferences_BoostBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e09f: mov    rdi,r13
    0x220e0a2: mov    rsi,rbp
    0x220e0a5: mov    rdx,rbx
    0x220e0a8: call   1faf920 <GameCore::Definition::ResolveReferences_BoostCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e0ad: mov    rdi,r13
    0x220e0b0: mov    rsi,rbp
    0x220e0b3: mov    rdx,QWORD PTR [rsp+0x30]
    0x220e0b8: call   1f04610 <GameCore::Definition::ResolveReferences_BoostDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e0bd: mov    rdi,r13
    0x220e0c0: mov    rsi,rbp
    0x220e0c3: mov    rdx,QWORD PTR [rsp+0x2e8]
    0x220e0cb: call   1ed3bf0 <GameCore::Definition::ResolveReferences_BoostGovernmentTierReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> const&)@plt>
    0x220e0d0: mov    rdi,r13
    0x220e0d3: mov    rsi,rbp
    0x220e0d6: mov    r12,QWORD PTR [rsp+0x60]
    0x220e0db: mov    rdx,r12
    0x220e0de: call   1f37740 <GameCore::Definition::ResolveReferences_BoostImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220e0e3: mov    rdi,r13
    0x220e0e6: mov    rsi,rbp
    0x220e0e9: mov    r14,QWORD PTR [rsp+0x28]
    0x220e0ee: mov    rdx,r14
    0x220e0f1: call   1ea3900 <GameCore::Definition::ResolveReferences_BoostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e0f6: mov    rdi,r13
    0x220e0f9: mov    rsi,rbp
    0x220e0fc: mov    rdx,QWORD PTR [rsp+0x8]
    0x220e101: call   1f744a0 <GameCore::Definition::ResolveReferences_BoostTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e106: mov    rdi,r13
    0x220e109: mov    rsi,rbp
    0x220e10c: mov    rbx,QWORD PTR [rsp+0x38]
    0x220e111: mov    rdx,rbx
    0x220e114: call   1eeba00 <GameCore::Definition::ResolveReferences_BoostUnit1Reference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e119: mov    rdi,r13
    0x220e11c: mov    rsi,rbp
    0x220e11f: mov    rdx,rbx
    0x220e122: call   1e9c100 <GameCore::Definition::ResolveReferences_BoostUnit2Reference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e127: mov    rdi,r13
    0x220e12a: mov    rsi,QWORD PTR [rsp+0x6d0]
    0x220e132: mov    rdx,QWORD PTR [rsp+0x278]
    0x220e13a: call   1f534e0 <GameCore::Definition::ResolveReferences_BoostHandlerBoostTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> const&)@plt>
    0x220e13f: mov    rdi,r13
    0x220e142: mov    rbp,QWORD PTR [rsp+0x50]
    0x220e147: mov    rsi,rbp
    0x220e14a: mov    rbx,QWORD PTR [rsp+0x30]
    0x220e14f: mov    rdx,rbx
    0x220e152: call   1e55a50 <GameCore::Definition::ResolveReferences_BuildingAdjacentDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e157: mov    rdi,r13
    0x220e15a: mov    rsi,rbp
    0x220e15d: mov    rdx,r12
    0x220e160: call   1e29cf0 <GameCore::Definition::ResolveReferences_BuildingAdjacentImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220e165: mov    rdi,r13
    0x220e168: mov    rsi,rbp
    0x220e16b: mov    rdx,r14
    0x220e16e: call   1f53ce0 <GameCore::Definition::ResolveReferences_BuildingAdjacentResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e173: mov    rdi,r13
    0x220e176: mov    rsi,rbp
    0x220e179: mov    rdx,QWORD PTR [rsp+0x248]
    0x220e181: call   1ee5cc0 <GameCore::Definition::ResolveReferences_BuildingCitizenYieldChangesReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> const&)@plt>
    0x220e186: mov    rdi,r13
    0x220e189: mov    rsi,rbp
    0x220e18c: mov    r14,QWORD PTR [rsp+0x40]
    0x220e191: mov    rdx,r14
    0x220e194: call   1e4c770 <GameCore::Definition::ResolveReferences_BuildingCityAdjacentTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220e199: mov    rdi,r13
    0x220e19c: mov    rsi,rbp
    0x220e19f: mov    rdx,rbp
    0x220e1a2: call   1ead800 <GameCore::Definition::ResolveReferences_BuildingDependentBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e1a7: mov    rdi,r13
    0x220e1aa: mov    rsi,rbp
    0x220e1ad: mov    rdx,QWORD PTR [rsp+0x240]
    0x220e1b5: call   1f962d0 <GameCore::Definition::ResolveReferences_BuildingGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> const&)@plt>
    0x220e1ba: mov    rdi,r13
    0x220e1bd: mov    rsi,rbp
    0x220e1c0: mov    r12,rbp
    0x220e1c3: mov    rdx,QWORD PTR [rsp+0x238]
    0x220e1cb: call   1e4f0c0 <GameCore::Definition::ResolveReferences_BuildingGreatWorkCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> const&)@plt>
    0x220e1d0: mov    rdi,r13
    0x220e1d3: mov    rsi,r12
    0x220e1d6: mov    rdx,QWORD PTR [rsp+0x1f8]
    0x220e1de: call   1ecdd80 <GameCore::Definition::ResolveReferences_BuildingMutuallyExclusiveBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> const&)@plt>
    0x220e1e3: mov    rdi,r13
    0x220e1e6: mov    rsi,r12
    0x220e1e9: mov    rdx,r12
    0x220e1ec: call   1f5f650 <GameCore::Definition::ResolveReferences_BuildingPrereqBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e1f1: mov    rdi,r13
    0x220e1f4: mov    rsi,r12
    0x220e1f7: mov    rdx,QWORD PTR [rsp+0x18]
    0x220e1fc: call   1e7c690 <GameCore::Definition::ResolveReferences_BuildingPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e201: mov    rdi,r13
    0x220e204: mov    rsi,r12
    0x220e207: mov    rdx,rbx
    0x220e20a: call   1e41ed0 <GameCore::Definition::ResolveReferences_BuildingPrereqDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e20f: mov    rdi,r13
    0x220e212: mov    rsi,r12
    0x220e215: mov    rdx,QWORD PTR [rsp+0x8]
    0x220e21a: call   1e19660 <GameCore::Definition::ResolveReferences_BuildingPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e21f: mov    rdi,r13
    0x220e222: mov    rsi,r12
    0x220e225: mov    rdx,QWORD PTR [rsp+0x10]
    0x220e22a: call   1f18290 <GameCore::Definition::ResolveReferences_BuildingPurchaseYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e22f: mov    rdi,r13
    0x220e232: mov    rsi,r12
    0x220e235: mov    rbx,QWORD PTR [rsp+0x218]
    0x220e23d: mov    rdx,rbx
    0x220e240: call   1e94030 <GameCore::Definition::ResolveReferences_BuildingReplacedByCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> const&)@plt>
    0x220e245: mov    rdi,r13
    0x220e248: mov    rsi,r12
    0x220e24b: mov    rdx,rbx
    0x220e24e: call   1f3e730 <GameCore::Definition::ResolveReferences_BuildingReplacesCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> const&)@plt>
    0x220e253: mov    rdi,r13
    0x220e256: mov    rsi,r12
    0x220e259: mov    rbx,QWORD PTR [rsp+0x48]
    0x220e25e: mov    rdx,rbx
    0x220e261: call   1e0c7a0 <GameCore::Definition::ResolveReferences_BuildingRequiredFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220e266: mov    rdi,r13
    0x220e269: mov    rsi,r12
    0x220e26c: mov    rdx,QWORD PTR [rsp+0x78]
    0x220e271: call   1f73f00 <GameCore::Definition::ResolveReferences_BuildingStartingBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> const&)@plt>
    0x220e276: mov    rdi,r13
    0x220e279: mov    rsi,r12
    0x220e27c: mov    rdx,QWORD PTR [rsp+0x58]
    0x220e281: call   1e4a980 <GameCore::Definition::ResolveReferences_BuildingTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e286: mov    rdi,r13
    0x220e289: mov    rsi,r12
    0x220e28c: mov    rdx,QWORD PTR [rsp+0x38]
    0x220e291: call   1eec170 <GameCore::Definition::ResolveReferences_BuildingUnitsPermittedCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e296: mov    rdi,r13
    0x220e299: mov    rsi,r12
    0x220e29c: mov    rdx,rbx
    0x220e29f: call   1ed05c0 <GameCore::Definition::ResolveReferences_BuildingValidFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220e2a4: mov    rdi,r13
    0x220e2a7: mov    rsi,r12
    0x220e2aa: mov    rdx,r14
    0x220e2ad: call   1f631d0 <GameCore::Definition::ResolveReferences_BuildingValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220e2b2: mov    rdi,r13
    0x220e2b5: mov    rsi,r12
    0x220e2b8: mov    r14,QWORD PTR [rsp+0x448]
    0x220e2c0: mov    rdx,r14
    0x220e2c3: call   1f1bc20 <GameCore::Definition::ResolveReferences_BuildingYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> const&)@plt>
    0x220e2c8: mov    rdi,r13
    0x220e2cb: mov    rsi,r12
    0x220e2ce: mov    rdx,QWORD PTR [rsp+0x220]
    0x220e2d6: call   1e05e80 <GameCore::Definition::ResolveReferences_BuildingYieldDistrictCopyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> const&)@plt>
    0x220e2db: mov    rdi,r13
    0x220e2de: mov    rsi,r12
    0x220e2e1: mov    rdx,QWORD PTR [rsp+0x6c0]
    0x220e2e9: call   1e68990 <GameCore::Definition::ResolveReferences_BuildingYieldsPerEra(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> const&)@plt>
    0x220e2ee: mov    rdi,r13
    0x220e2f1: mov    rsi,QWORD PTR [rsp+0x248]
    0x220e2f9: mov    rdx,QWORD PTR [rsp+0x10]
    0x220e2fe: call   1f8d710 <GameCore::Definition::ResolveReferences_Building_CitizenYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e303: mov    rdi,r13
    0x220e306: mov    rbp,QWORD PTR [rsp+0x240]
    0x220e30e: mov    rsi,rbp
    0x220e311: mov    rdx,r12
    0x220e314: call   1fa9c90 <GameCore::Definition::ResolveReferences_Building_GreatPersonPointBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e319: mov    rdi,r13
    0x220e31c: mov    rsi,rbp
    0x220e31f: mov    rdx,QWORD PTR [rsp+0x68]
    0x220e324: call   1ea8480 <GameCore::Definition::ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220e329: mov    rdi,r13
    0x220e32c: mov    rsi,QWORD PTR [rsp+0x238]
    0x220e334: mov    rdx,QWORD PTR [rsp+0xd0]
    0x220e33c: call   1fb04d0 <GameCore::Definition::ResolveReferences_Building_GreatWorkValidObjectTypes(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220e341: mov    rdi,r13
    0x220e344: mov    rbp,QWORD PTR [rsp+0x458]
    0x220e34c: mov    rsi,rbp
    0x220e34f: mov    rdx,r12
    0x220e352: call   1f1b090 <GameCore::Definition::ResolveReferences_Building_ResourceCostBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e357: mov    rdi,r13
    0x220e35a: mov    rsi,rbp
    0x220e35d: mov    rbx,QWORD PTR [rsp+0x28]
    0x220e362: mov    rdx,rbx
    0x220e365: call   1ed8490 <GameCore::Definition::ResolveReferences_Building_ResourceCostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e36a: mov    rdi,r13
    0x220e36d: mov    rsi,QWORD PTR [rsp+0x6c8]
    0x220e375: mov    rdx,r12
    0x220e378: call   1ef8080 <GameCore::Definition::ResolveReferences_Building_TourismBomb_XP2BuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e37d: mov    rdi,r13
    0x220e380: mov    rbp,QWORD PTR [rsp+0x450]
    0x220e388: mov    rsi,rbp
    0x220e38b: mov    rdx,r12
    0x220e38e: call   1efd560 <GameCore::Definition::ResolveReferences_Building_XP2BuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e393: mov    rdi,r13
    0x220e396: mov    rsi,rbp
    0x220e399: mov    rdx,rbx
    0x220e39c: call   1e5cef0 <GameCore::Definition::ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220e3a1: mov    rdi,r13
    0x220e3a4: mov    rsi,r14
    0x220e3a7: mov    r14,QWORD PTR [rsp+0x10]
    0x220e3ac: mov    rdx,r14
    0x220e3af: call   1e51d10 <GameCore::Definition::ResolveReferences_Building_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3b4: mov    rdi,r13
    0x220e3b7: mov    rsi,QWORD PTR [rsp+0x6b0]
    0x220e3bf: mov    rdx,r14
    0x220e3c2: call   1f1b730 <GameCore::Definition::ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3c7: mov    rdi,r13
    0x220e3ca: mov    rbx,QWORD PTR [rsp+0x220]
    0x220e3d2: mov    rsi,rbx
    0x220e3d5: mov    rdx,r12
    0x220e3d8: call   1e01ff0 <GameCore::Definition::ResolveReferences_Building_YieldDistrictCopyBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e3dd: mov    rdi,r13
    0x220e3e0: mov    rsi,rbx
    0x220e3e3: mov    rdx,r14
    0x220e3e6: call   1e2f7f0 <GameCore::Definition::ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3eb: mov    rdi,r13
    0x220e3ee: mov    rsi,rbx
    0x220e3f1: mov    rdx,r14
    0x220e3f4: call   1ead440 <GameCore::Definition::ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e3f9: mov    rdi,r13
    0x220e3fc: mov    rsi,QWORD PTR [rsp+0x6b8]
    0x220e404: mov    rdx,r12
    0x220e407: call   1e7a780 <GameCore::Definition::ResolveReferences_BuildingConditionBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e40c: mov    rdi,r13
    0x220e40f: mov    rbx,QWORD PTR [rsp+0x440]
    0x220e417: mov    rsi,rbx
    0x220e41a: mov    rdx,r12
    0x220e41d: call   1e82940 <GameCore::Definition::ResolveReferences_BuildingPrereqBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e422: mov    rdi,r13
    0x220e425: mov    rsi,rbx
    0x220e428: mov    rdx,r12
    0x220e42b: call   1e5ece0 <GameCore::Definition::ResolveReferences_BuildingPrereqPrereqBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e430: mov    rdi,r13
    0x220e433: mov    rbx,QWORD PTR [rsp+0x218]
    0x220e43b: mov    rsi,rbx
    0x220e43e: mov    rdx,r12
    0x220e441: call   1e20340 <GameCore::Definition::ResolveReferences_BuildingReplaceBaseBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e446: mov    rdi,r13
    0x220e449: mov    rsi,rbx
    0x220e44c: mov    rdx,r12
    0x220e44f: call   1f40dd0 <GameCore::Definition::ResolveReferences_BuildingReplaceReplacementBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e454: mov    rdi,r13
    0x220e457: mov    rbp,QWORD PTR [rsp+0x18]
    0x220e45c: mov    rsi,rbp
    0x220e45f: mov    rdx,QWORD PTR [rsp+0xf8]
    0x220e467: call   1f62750 <GameCore::Definition::ResolveReferences_CivicBoostCollectionRef(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> const&)@plt>
    0x220e46c: mov    rdi,r13
    0x220e46f: mov    rsi,rbp
    0x220e472: mov    rdx,r12
    0x220e475: call   1fa31e0 <GameCore::Definition::ResolveReferences_CivicBuildingCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e47a: mov    rdi,r13
    0x220e47d: mov    rsi,rbp
    0x220e480: mov    rdx,QWORD PTR [rsp+0x30]
    0x220e485: call   1ea60f0 <GameCore::Definition::ResolveReferences_CivicDistrictCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220e48a: mov    rdi,r13
    0x220e48d: mov    rsi,rbp
    0x220e490: mov    r12,QWORD PTR [rsp+0x20]
    0x220e495: mov    rdx,r12
    0x220e498: call   1e45e40 <GameCore::Definition::ResolveReferences_CivicEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e49d: mov    rdi,r13
    0x220e4a0: mov    rsi,rbp
    0x220e4a3: mov    rdx,QWORD PTR [rsp+0xe0]
    0x220e4ab: call   1f2a1d0 <GameCore::Definition::ResolveReferences_CivicGovernmentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220e4b0: mov    rdi,r13
    0x220e4b3: mov    rsi,rbp
    0x220e4b6: mov    rdx,QWORD PTR [rsp+0x88]
    0x220e4be: call   1e1cba0 <GameCore::Definition::ResolveReferences_CivicImprovementTourismCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> const&)@plt>
    0x220e4c3: mov    rdi,r13
    0x220e4c6: mov    rsi,rbp
    0x220e4c9: mov    r14,QWORD PTR [rsp+0x38]
    0x220e4ce: mov    rdx,r14
    0x220e4d1: call   1e1e110 <GameCore::Definition::ResolveReferences_CivicMandatoryObsoleteCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e4d6: mov    rdi,r13
    0x220e4d9: mov    rsi,rbp
    0x220e4dc: mov    rdx,r14
    0x220e4df: call   1ee05e0 <GameCore::Definition::ResolveReferences_CivicObsoleteCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e4e4: mov    rdi,r13
    0x220e4e7: mov    rsi,rbp
    0x220e4ea: mov    rdx,QWORD PTR [rsp+0x90]
    0x220e4f2: call   1faab30 <GameCore::Definition::ResolveReferences_CivicPolicyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220e4f7: mov    rdi,r13
    0x220e4fa: mov    rsi,rbp
    0x220e4fd: mov    rbx,QWORD PTR [rsp+0x3d0]
    0x220e505: mov    rdx,rbx
    0x220e508: call   1e21190 <GameCore::Definition::ResolveReferences_CivicPrereqCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> const&)@plt>
    0x220e50d: mov    rdi,r13
    0x220e510: mov    rsi,rbp
    0x220e513: mov    rdx,QWORD PTR [rsp+0xb0]
    0x220e51b: call   1fa9440 <GameCore::Definition::ResolveReferences_CivicStartingCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> const&)@plt>
    0x220e520: mov    rdi,r13
    0x220e523: mov    rsi,rbp
    0x220e526: mov    rdx,r14
    0x220e529: call   1f52790 <GameCore::Definition::ResolveReferences_CivicUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220e52e: mov    rdi,r13
    0x220e531: mov    rsi,rbx
    0x220e534: mov    rdx,rbp
    0x220e537: call   1e0d000 <GameCore::Definition::ResolveReferences_CivicPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e53c: mov    rdi,r13
    0x220e53f: mov    rsi,rbx
    0x220e542: mov    rdx,rbp
    0x220e545: call   1dff730 <GameCore::Definition::ResolveReferences_CivicPrereqPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e54a: mov    rdi,r13
    0x220e54d: mov    rsi,QWORD PTR [rsp+0x6a0]
    0x220e555: mov    rdx,rbp
    0x220e558: mov    r14,rbp
    0x220e55b: call   1ecc310 <GameCore::Definition::ResolveReferences_CivicRandomCostCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e560: mov    rdi,r13
    0x220e563: mov    rbx,QWORD PTR [rsp+0x80]
    0x220e56b: mov    rsi,rbx
    0x220e56e: mov    rdx,QWORD PTR [rsp+0x698]
    0x220e576: call   1f78f80 <GameCore::Definition::ResolveReferences_CivilizationCitizenNameCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> const&)@plt>
    0x220e57b: mov    rdi,r13
    0x220e57e: mov    rsi,rbx
    0x220e581: mov    rdx,QWORD PTR [rsp+0x6a8]
    0x220e589: call   1e0f840 <GameCore::Definition::ResolveReferences_CivilizationCityNameCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> const&)@plt>
    0x220e58e: mov    rdi,r13
    0x220e591: mov    rsi,rbx
    0x220e594: mov    rdx,QWORD PTR [rsp+0x2e0]
    0x220e59c: call   1f47940 <GameCore::Definition::ResolveReferences_CivilizationReligionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&)@plt>
    0x220e5a1: mov    rdi,r13
    0x220e5a4: mov    rsi,rbx
    0x220e5a7: mov    rdx,QWORD PTR [rsp+0x120]
    0x220e5af: call   1e485e0 <GameCore::Definition::ResolveReferences_CivilizationStartBiasFeatureCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> const&)@plt>
    0x220e5b4: mov    rdi,r13
    0x220e5b7: mov    rsi,rbx
    0x220e5ba: mov    rdx,QWORD PTR [rsp+0x128]
    0x220e5c2: call   1e902c0 <GameCore::Definition::ResolveReferences_CivilizationStartBiasResourceCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> const&)@plt>
    0x220e5c7: mov    rdi,r13
    0x220e5ca: mov    rsi,rbx
    0x220e5cd: mov    rdx,QWORD PTR [rsp+0x2c0]
    0x220e5d5: call   1e1fad0 <GameCore::Definition::ResolveReferences_CivilizationStartBiasRiverCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> const&)@plt>
    0x220e5da: mov    rdi,r13
    0x220e5dd: mov    rsi,rbx
    0x220e5e0: mov    rdx,QWORD PTR [rsp+0x130]
    0x220e5e8: call   1e87320 <GameCore::Definition::ResolveReferences_CivilizationStartBiasTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> const&)@plt>
    0x220e5ed: mov    rdi,r13
    0x220e5f0: mov    rsi,rbx
    0x220e5f3: mov    rdx,QWORD PTR [rsp+0x58]
    0x220e5f8: call   1f57960 <GameCore::Definition::ResolveReferences_CivilizationTraitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e5fd: mov    rdi,r13
    0x220e600: mov    rsi,QWORD PTR [rsp+0xd8]
    0x220e608: mov    rdx,QWORD PTR [rsp+0x1d0]
    0x220e610: call   1e08ad0 <GameCore::Definition::ResolveReferences_CivilizationLevelDiplomaticStartCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> const&)@plt>
    0x220e615: mov    rdi,r13
    0x220e618: mov    rbp,QWORD PTR [rsp+0x1c0]
    0x220e620: mov    rsi,rbp
    0x220e623: mov    rdx,QWORD PTR [rsp+0x690]
    0x220e62b: call   1e703c0 <GameCore::Definition::ResolveReferences_CommemorationTypeCommemorationCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> const&)@plt>
    0x220e630: mov    rdi,r13
    0x220e633: mov    rsi,rbp
    0x220e636: mov    rdx,QWORD PTR [rsp+0x688]
    0x220e63e: call   1fb51d0 <GameCore::Definition::ResolveReferences_CommemorationTypeComplimentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> const&)@plt>
    0x220e643: mov    rdi,r13
    0x220e646: mov    rsi,rbp
    0x220e649: mov    rbx,r12
    0x220e64c: mov    rdx,rbx
    0x220e64f: call   1f16930 <GameCore::Definition::ResolveReferences_CommemorationTypeMaximumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e654: mov    rdi,r13
    0x220e657: mov    rsi,rbp
    0x220e65a: mov    r12,rbp
    0x220e65d: mov    rdx,rbx
    0x220e660: call   1eb5800 <GameCore::Definition::ResolveReferences_CommemorationTypeMinimumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220e665: mov    rdi,r13
    0x220e668: mov    rbp,QWORD PTR [rsp+0xf0]
    0x220e670: mov    rsi,rbp
    0x220e673: mov    rdx,QWORD PTR [rsp+0xe8]
    0x220e67b: call   1efde10 <GameCore::Definition::ResolveReferences_CongressAiChangeDiscussionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> const&)@plt>
    0x220e680: mov    rdi,r13
    0x220e683: mov    rsi,rbp
    0x220e686: mov    rdx,QWORD PTR [rsp+0x70]
    0x220e68b: call   1ecbc40 <GameCore::Definition::ResolveReferences_CongressAiChangePseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220e690: mov    rdi,r13
    0x220e693: mov    rsi,rbp
    0x220e696: mov    rdx,QWORD PTR [rsp+0x228]
    0x220e69e: call   1e11b50 <GameCore::Definition::ResolveReferences_CongressAiChangeResolutionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> const&)@plt>
    0x220e6a3: mov    rdi,r13
    0x220e6a6: mov    rsi,rbp
    0x220e6a9: mov    rdx,QWORD PTR [rsp+0x10]
    0x220e6ae: call   1f54f80 <GameCore::Definition::ResolveReferences_CongressAiChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220e6b3: mov    rdi,r13
    0x220e6b6: mov    rbp,QWORD PTR [rsp+0x1c8]
    0x220e6be: mov    rsi,rbp
    0x220e6c1: mov    rdx,r14
    0x220e6c4: call   1e36610 <GameCore::Definition::ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e6c9: mov    rdi,r13
    0x220e6cc: mov    rsi,rbp
    0x220e6cf: mov    rdx,r14
    0x220e6d2: call   1e419f0 <GameCore::Definition::ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e6d7: mov    rdi,r13
    0x220e6da: mov    rsi,rbp
    0x220e6dd: mov    rbx,QWORD PTR [rsp+0x8]
    0x220e6e2: mov    rdx,rbx
    0x220e6e5: call   1e03060 <GameCore::Definition::ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e6ea: mov    rdi,r13
    0x220e6ed: mov    rsi,rbp
    0x220e6f0: mov    rdx,r14
    0x220e6f3: call   1e33660 <GameCore::Definition::ResolveReferences_DiplomaticActionTargetPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e6f8: mov    rdi,r13
    0x220e6fb: mov    rsi,rbp
    0x220e6fe: mov    rdx,rbx
    0x220e701: call   1e96030 <GameCore::Definition::ResolveReferences_DiplomaticActionTargetPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e706: mov    rdi,r13
    0x220e709: mov    rsi,rbp
    0x220e70c: mov    r14,rbp
    0x220e70f: mov    rbx,QWORD PTR [rsp+0x378]
    0x220e717: mov    rdx,rbx
    0x220e71a: call   1fa16c0 <GameCore::Definition::ResolveReferences_DiplomaticActionValidStates(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e71f: mov    rdi,r13
    0x220e722: mov    rbp,QWORD PTR [rsp+0x3c8]
    0x220e72a: mov    rsi,rbp
    0x220e72d: mov    rdx,QWORD PTR [rsp+0x148]
    0x220e735: call   1e4d340 <GameCore::Definition::ResolveReferences_DiplomaticAction_XP1AllianceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> const&)@plt>
    0x220e73a: mov    rdi,r13
    0x220e73d: mov    rsi,rbp
    0x220e740: mov    rdx,r12
    0x220e743: call   1f4c2a0 <GameCore::Definition::ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> const&)@plt>
    0x220e748: mov    rdi,r13
    0x220e74b: mov    rbp,QWORD PTR [rsp+0x1d0]
    0x220e753: mov    rsi,rbp
    0x220e756: mov    rdx,rbx
    0x220e759: mov    r12,rbx
    0x220e75c: call   1e9e600 <GameCore::Definition::ResolveReferences_DiplomaticStartStateDiplomaticStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e761: mov    rdi,r13
    0x220e764: mov    rsi,rbp
    0x220e767: mov    rbx,rbp
    0x220e76a: mov    rbp,QWORD PTR [rsp+0xd8]
    0x220e772: mov    rdx,rbp
    0x220e775: call   1e49800 <GameCore::Definition::ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e77a: mov    rdi,r13
    0x220e77d: mov    rsi,rbx
    0x220e780: mov    rdx,rbp
    0x220e783: call   1ec5300 <GameCore::Definition::ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e788: mov    rdi,r13
    0x220e78b: mov    rbp,r12
    0x220e78e: mov    rsi,rbp
    0x220e791: mov    rbx,QWORD PTR [rsp+0x3c0]
    0x220e799: mov    rdx,rbx
    0x220e79c: call   1f8d300 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionActionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> const&)@plt>
    0x220e7a1: mov    rdi,r13
    0x220e7a4: mov    rsi,rbp
    0x220e7a7: mov    r12,QWORD PTR [rsp+0x3b8]
    0x220e7af: mov    rdx,r12
    0x220e7b2: call   1e14b80 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionsOut(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> const&)@plt>
    0x220e7b7: mov    rdi,r13
    0x220e7ba: mov    rsi,rbp
    0x220e7bd: mov    rdx,rbx
    0x220e7c0: call   1f309e0 <GameCore::Definition::ResolveReferences_DiplomaticStateValidActions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> const&)@plt>
    0x220e7c5: mov    rdi,r13
    0x220e7c8: mov    rsi,rbx
    0x220e7cb: mov    rdx,r14
    0x220e7ce: call   1e7a050 <GameCore::Definition::ResolveReferences_DiplomaticStateActionDiplomaticActionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&)@plt>
    0x220e7d3: mov    rdi,r13
    0x220e7d6: mov    rsi,rbx
    0x220e7d9: mov    rdx,rbp
    0x220e7dc: call   1f51020 <GameCore::Definition::ResolveReferences_DiplomaticStateActionTransitionStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e7e1: mov    rdi,r13
    0x220e7e4: mov    rsi,r12
    0x220e7e7: mov    rdx,rbp
    0x220e7ea: call   1f75180 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionBaseStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e7ef: mov    rdi,r13
    0x220e7f2: mov    rsi,r12
    0x220e7f5: mov    rdx,rbp
    0x220e7f8: call   1e11c80 <GameCore::Definition::ResolveReferences_DiplomaticStateTransitionTransitionStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e7fd: mov    rdi,r13
    0x220e800: mov    r14,QWORD PTR [rsp+0x3a8]
    0x220e808: mov    rsi,r14
    0x220e80b: mov    rdx,rbp
    0x220e80e: mov    r12,rbp
    0x220e811: call   1f08620 <GameCore::Definition::ResolveReferences_DiplomaticTriggerRequiredStateCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e816: mov    rdi,r13
    0x220e819: mov    rbx,QWORD PTR [rsp+0x3b0]
    0x220e821: mov    rsi,rbx
    0x220e824: mov    rbp,QWORD PTR [rsp+0xd8]
    0x220e82c: mov    rdx,rbp
    0x220e82f: call   1e030b0 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e834: mov    rdi,r13
    0x220e837: mov    rsi,rbx
    0x220e83a: mov    rdx,rbp
    0x220e83d: call   1f0c0d0 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> const&)@plt>
    0x220e842: mov    rdi,r13
    0x220e845: mov    rsi,rbx
    0x220e848: mov    rdx,r12
    0x220e84b: call   1f293a0 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e850: mov    rdi,r13
    0x220e853: mov    rsi,rbx
    0x220e856: mov    rdx,r14
    0x220e859: call   1eee050 <GameCore::Definition::ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> const&)@plt>
    0x220e85e: mov    rdi,r13
    0x220e861: mov    rsi,QWORD PTR [rsp+0x680]
    0x220e869: mov    rdx,r12
    0x220e86c: call   1efa2d0 <GameCore::Definition::ResolveReferences_DiplomaticTriggers_RequiredStateStateReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> const&)@plt>
    0x220e871: mov    rdi,r13
    0x220e874: mov    rbx,QWORD PTR [rsp+0x3a0]
    0x220e87c: mov    rsi,rbx
    0x220e87f: mov    rdx,QWORD PTR [rsp+0x1a0]
    0x220e887: call   1f8a210 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&)@plt>
    0x220e88c: mov    rdi,r13
    0x220e88f: mov    rsi,rbx
    0x220e892: mov    rbp,QWORD PTR [rsp+0x8]
    0x220e897: mov    rdx,rbp
    0x220e89a: call   1e18c40 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e89f: mov    rdi,r13
    0x220e8a2: mov    rsi,rbx
    0x220e8a5: mov    r14,QWORD PTR [rsp+0x58]
    0x220e8aa: mov    rdx,r14
    0x220e8ad: call   1f9aad0 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySourceTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e8b2: mov    rdi,r13
    0x220e8b5: mov    rsi,QWORD PTR [rsp+0x678]
    0x220e8bd: mov    rdx,r14
    0x220e8c0: call   1ed14e0 <GameCore::Definition::ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220e8c5: mov    rdi,r13
    0x220e8c8: mov    rbx,QWORD PTR [rsp+0xe8]
    0x220e8d0: mov    rsi,rbx
    0x220e8d3: mov    rdx,QWORD PTR [rsp+0xf0]
    0x220e8db: call   1fa0f20 <GameCore::Definition::ResolveReferences_DiscussionAiChangeCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> const&)@plt>
    0x220e8e0: mov    rdi,r13
    0x220e8e3: mov    rsi,rbx
    0x220e8e6: mov    rdx,QWORD PTR [rsp+0x150]
    0x220e8ee: call   1f219f0 <GameCore::Definition::ResolveReferences_DiscussionEmergencyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> const&)@plt>
    0x220e8f3: mov    rdi,r13
    0x220e8f6: mov    rbx,QWORD PTR [rsp+0x30]
    0x220e8fb: mov    rsi,rbx
    0x220e8fe: mov    rdx,QWORD PTR [rsp+0x2a0]
    0x220e906: call   1f98c30 <GameCore::Definition::ResolveReferences_DistrictAdjacencyAppealYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> const&)@plt>
    0x220e90b: mov    rdi,r13
    0x220e90e: mov    rsi,rbx
    0x220e911: mov    r12,QWORD PTR [rsp+0x318]
    0x220e919: mov    rdx,r12
    0x220e91c: call   1f7d850 <GameCore::Definition::ResolveReferences_DistrictAdjacencyYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> const&)@plt>
    0x220e921: mov    rdi,r13
    0x220e924: mov    rsi,rbx
    0x220e927: mov    rdx,QWORD PTR [rsp+0x6f0]
    0x220e92f: call   1e954b0 <GameCore::Definition::ResolveReferences_DistrictAppealHousingChangeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> const&)@plt>
    0x220e934: mov    rdi,r13
    0x220e937: mov    rsi,rbx
    0x220e93a: mov    rdx,QWORD PTR [rsp+0x50]
    0x220e93f: call   1e79fc0 <GameCore::Definition::ResolveReferences_DistrictBuildingCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220e944: mov    rdi,r13
    0x220e947: mov    rsi,rbx
    0x220e94a: mov    rdx,QWORD PTR [rsp+0x178]
    0x220e952: call   1f27630 <GameCore::Definition::ResolveReferences_DistrictCitizenGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> const&)@plt>
    0x220e957: mov    rdi,r13
    0x220e95a: mov    rsi,rbx
    0x220e95d: mov    rdx,QWORD PTR [rsp+0x170]
    0x220e965: call   1f4e630 <GameCore::Definition::ResolveReferences_DistrictCitizenYieldChangesReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> const&)@plt>
    0x220e96a: mov    rdi,r13
    0x220e96d: mov    rsi,rbx
    0x220e970: mov    rdx,QWORD PTR [rsp+0x2f0]
    0x220e978: call   1e30910 <GameCore::Definition::ResolveReferences_DistrictExclusionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> const&)@plt>
    0x220e97d: mov    rdi,r13
    0x220e980: mov    rsi,rbx
    0x220e983: mov    rdx,QWORD PTR [rsp+0x168]
    0x220e98b: call   1f16b50 <GameCore::Definition::ResolveReferences_DistrictGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> const&)@plt>
    0x220e990: mov    rdi,r13
    0x220e993: mov    rsi,rbx
    0x220e996: mov    rdx,QWORD PTR [rsp+0x200]
    0x220e99e: call   1f3fec0 <GameCore::Definition::ResolveReferences_DistrictMutuallyExclusiveDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> const&)@plt>
    0x220e9a3: mov    rdi,r13
    0x220e9a6: mov    rsi,rbx
    0x220e9a9: mov    rdx,QWORD PTR [rsp+0x18]
    0x220e9ae: call   1e08510 <GameCore::Definition::ResolveReferences_DistrictPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220e9b3: mov    rdi,r13
    0x220e9b6: mov    rsi,rbx
    0x220e9b9: mov    rdx,rbp
    0x220e9bc: call   1e01790 <GameCore::Definition::ResolveReferences_DistrictPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220e9c1: mov    rdi,r13
    0x220e9c4: mov    rsi,rbx
    0x220e9c7: mov    rdx,QWORD PTR [rsp+0x98]
    0x220e9cf: call   1f04310 <GameCore::Definition::ResolveReferences_DistrictProjectCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220e9d4: mov    rdi,r13
    0x220e9d7: mov    rsi,rbx
    0x220e9da: mov    rbp,QWORD PTR [rsp+0x158]
    0x220e9e2: mov    rdx,rbp
    0x220e9e5: call   1ee6d60 <GameCore::Definition::ResolveReferences_DistrictReplacedByCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> const&)@plt>
    0x220e9ea: mov    rdi,r13
    0x220e9ed: mov    rsi,rbx
    0x220e9f0: mov    rdx,rbp
    0x220e9f3: call   1edef70 <GameCore::Definition::ResolveReferences_DistrictReplacesCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> const&)@plt>
    0x220e9f8: mov    rdi,r13
    0x220e9fb: mov    rsi,rbx
    0x220e9fe: mov    rdx,QWORD PTR [rsp+0x48]
    0x220ea03: call   1f47910 <GameCore::Definition::ResolveReferences_DistrictRequiredFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ea08: mov    rdi,r13
    0x220ea0b: mov    rsi,rbx
    0x220ea0e: mov    rdx,QWORD PTR [rsp+0x78]
    0x220ea13: call   1f97120 <GameCore::Definition::ResolveReferences_DistrictStartingBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> const&)@plt>
    0x220ea18: mov    rdi,r13
    0x220ea1b: mov    rsi,rbx
    0x220ea1e: mov    rdx,QWORD PTR [rsp+0x160]
    0x220ea26: call   1f5b3a0 <GameCore::Definition::ResolveReferences_DistrictTradeRouteYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> const&)@plt>
    0x220ea2b: mov    rdi,r13
    0x220ea2e: mov    rsi,rbx
    0x220ea31: mov    rdx,r14
    0x220ea34: call   1f13460 <GameCore::Definition::ResolveReferences_DistrictTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220ea39: mov    rdi,r13
    0x220ea3c: mov    rsi,rbx
    0x220ea3f: mov    rbp,rbx
    0x220ea42: mov    rdx,QWORD PTR [rsp+0x40]
    0x220ea47: call   1faa0f0 <GameCore::Definition::ResolveReferences_DistrictValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ea4c: mov    rdi,r13
    0x220ea4f: mov    rsi,r12
    0x220ea52: mov    rdx,r15
    0x220ea55: call   1f07370 <GameCore::Definition::ResolveReferences_District_AdjacencyYieldChangeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> const&)@plt>
    0x220ea5a: mov    rdi,r13
    0x220ea5d: mov    rbx,QWORD PTR [rsp+0x178]
    0x220ea65: mov    rsi,rbx
    0x220ea68: mov    rdx,rbp
    0x220ea6b: call   1ee9be0 <GameCore::Definition::ResolveReferences_District_CitizenGreatPersonPointDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ea70: mov    rdi,r13
    0x220ea73: mov    rsi,rbx
    0x220ea76: mov    r12,QWORD PTR [rsp+0x68]
    0x220ea7b: mov    rdx,r12
    0x220ea7e: call   1f98360 <GameCore::Definition::ResolveReferences_District_CitizenGreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220ea83: mov    rdi,r13
    0x220ea86: mov    rbx,QWORD PTR [rsp+0x170]
    0x220ea8e: mov    rsi,rbx
    0x220ea91: mov    rdx,rbp
    0x220ea94: call   1e07b60 <GameCore::Definition::ResolveReferences_District_CitizenYieldChangeDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ea99: mov    rdi,r13
    0x220ea9c: mov    rsi,rbx
    0x220ea9f: mov    r14,QWORD PTR [rsp+0x10]
    0x220eaa4: mov    rdx,r14
    0x220eaa7: call   1e84270 <GameCore::Definition::ResolveReferences_District_CitizenYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220eaac: mov    rdi,r13
    0x220eaaf: mov    rbx,QWORD PTR [rsp+0x168]
    0x220eab7: mov    rsi,rbx
    0x220eaba: mov    rdx,rbp
    0x220eabd: call   1e195e0 <GameCore::Definition::ResolveReferences_District_GreatPersonPointDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eac2: mov    rdi,r13
    0x220eac5: mov    rsi,rbx
    0x220eac8: mov    rdx,r12
    0x220eacb: call   1ee81c0 <GameCore::Definition::ResolveReferences_District_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220ead0: mov    rdi,r13
    0x220ead3: mov    rbx,QWORD PTR [rsp+0x160]
    0x220eadb: mov    rsi,rbx
    0x220eade: mov    rdx,rbp
    0x220eae1: call   1f85ae0 <GameCore::Definition::ResolveReferences_District_TradeRouteYieldDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eae6: mov    rdi,r13
    0x220eae9: mov    rsi,rbx
    0x220eaec: mov    rdx,r14
    0x220eaef: call   1e60350 <GameCore::Definition::ResolveReferences_District_TradeRouteYieldYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220eaf4: mov    rdi,r13
    0x220eaf7: mov    rbx,QWORD PTR [rsp+0x158]
    0x220eaff: mov    rsi,rbx
    0x220eb02: mov    rdx,rbp
    0x220eb05: call   1ed13e0 <GameCore::Definition::ResolveReferences_DistrictReplaceBaseDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eb0a: mov    rdi,r13
    0x220eb0d: mov    rsi,rbx
    0x220eb10: mov    rdx,rbp
    0x220eb13: call   1f26510 <GameCore::Definition::ResolveReferences_DistrictReplaceReplacementDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220eb18: mov    rdi,r13
    0x220eb1b: mov    rbp,QWORD PTR [rsp+0x150]
    0x220eb23: mov    rsi,rbp
    0x220eb26: mov    r14,QWORD PTR [rsp+0x308]
    0x220eb2e: mov    rdx,r14
    0x220eb31: call   1e1fd30 <GameCore::Definition::ResolveReferences_EmergencyAllianceEffects(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> const&)@plt>
    0x220eb36: mov    rdi,r13
    0x220eb39: mov    rsi,rbp
    0x220eb3c: mov    rdx,QWORD PTR [rsp+0x660]
    0x220eb44: call   1f94750 <GameCore::Definition::ResolveReferences_EmergencyAllianceEmergencyTextBlock(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> const&)@plt>
    0x220eb49: mov    rdi,r13
    0x220eb4c: mov    rsi,rbp
    0x220eb4f: mov    rdx,QWORD PTR [rsp+0x670]
    0x220eb57: call   1e66d20 <GameCore::Definition::ResolveReferences_EmergencyAllianceGoalTextBlock(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> const&)@plt>
    0x220eb5c: mov    rdi,r13
    0x220eb5f: mov    rsi,rbp
    0x220eb62: mov    rdx,QWORD PTR [rsp+0x668]
    0x220eb6a: call   1f175f0 <GameCore::Definition::ResolveReferences_EmergencyAllianceRewards(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> const&)@plt>
    0x220eb6f: mov    rdi,r13
    0x220eb72: mov    rbx,QWORD PTR [rsp+0x310]
    0x220eb7a: mov    rsi,rbx
    0x220eb7d: mov    rdx,QWORD PTR [rsp+0xe8]
    0x220eb85: call   1fb09b0 <GameCore::Definition::ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> const&)@plt>
    0x220eb8a: mov    rdi,r13
    0x220eb8d: mov    rsi,rbx
    0x220eb90: mov    rdx,rbp
    0x220eb93: call   1f05bf0 <GameCore::Definition::ResolveReferences_EmergencyAlliance_XP2EmergencyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> const&)@plt>
    0x220eb98: mov    rdi,r13
    0x220eb9b: mov    rsi,rbx
    0x220eb9e: mov    rdx,QWORD PTR [rsp+0x2f8]
    0x220eba6: call   1e51f00 <GameCore::Definition::ResolveReferences_EmergencyAlliance_XP2ScoreSources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> const&)@plt>
    0x220ebab: mov    rdi,r13
    0x220ebae: mov    rsi,r14
    0x220ebb1: mov    rdx,rbp
    0x220ebb4: call   1ef0d70 <GameCore::Definition::ResolveReferences_EmergencyBuffEmergencyRef(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> const&)@plt>
    0x220ebb9: mov    rdi,r13
    0x220ebbc: mov    rbx,QWORD PTR [rsp+0x20]
    0x220ebc1: mov    rsi,rbx
    0x220ebc4: mov    rdx,QWORD PTR [rsp+0xc8]
    0x220ebcc: call   1e12a90 <GameCore::Definition::ResolveReferences_EraBonusMinorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> const&)@plt>
    0x220ebd1: mov    rdi,r13
    0x220ebd4: mov    rsi,rbx
    0x220ebd7: mov    r14,QWORD PTR [rsp+0x18]
    0x220ebdc: mov    rdx,r14
    0x220ebdf: call   1ea2560 <GameCore::Definition::ResolveReferences_EraCivicCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220ebe4: mov    rdi,r13
    0x220ebe7: mov    rsi,rbx
    0x220ebea: mov    rdx,QWORD PTR [rsp+0x118]
    0x220ebf2: call   1f903b0 <GameCore::Definition::ResolveReferences_EraMajorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> const&)@plt>
    0x220ebf7: mov    rdi,r13
    0x220ebfa: mov    rsi,rbx
    0x220ebfd: mov    rdx,QWORD PTR [rsp+0x78]
    0x220ec02: call   1e8a7a0 <GameCore::Definition::ResolveReferences_EraStartingBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> const&)@plt>
    0x220ec07: mov    rdi,r13
    0x220ec0a: mov    rsi,rbx
    0x220ec0d: mov    rdx,QWORD PTR [rsp+0x250]
    0x220ec15: call   1fb6c20 <GameCore::Definition::ResolveReferences_EraStartingCivicBoostedCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> const&)@plt>
    0x220ec1a: mov    rdi,r13
    0x220ec1d: mov    rsi,rbx
    0x220ec20: mov    rdx,QWORD PTR [rsp+0xb0]
    0x220ec28: call   1f29f40 <GameCore::Definition::ResolveReferences_EraStartingCivicCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> const&)@plt>
    0x220ec2d: mov    rdi,r13
    0x220ec30: mov    rsi,rbx
    0x220ec33: mov    rdx,QWORD PTR [rsp+0x2d8]
    0x220ec3b: call   1e73890 <GameCore::Definition::ResolveReferences_EraStartingEraCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> const&)@plt>
    0x220ec40: mov    rdi,r13
    0x220ec43: mov    rsi,rbx
    0x220ec46: mov    rdx,QWORD PTR [rsp+0xa8]
    0x220ec4e: call   1f14380 <GameCore::Definition::ResolveReferences_EraStartingGovernmentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> const&)@plt>
    0x220ec53: mov    rdi,r13
    0x220ec56: mov    rsi,rbx
    0x220ec59: mov    rdx,QWORD PTR [rsp+0x258]
    0x220ec61: call   1e35f60 <GameCore::Definition::ResolveReferences_EraStartingTechnologyBoostedCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> const&)@plt>
    0x220ec66: mov    rdi,r13
    0x220ec69: mov    rsi,rbx
    0x220ec6c: mov    rdx,QWORD PTR [rsp+0x8]
    0x220ec71: call   1ece620 <GameCore::Definition::ResolveReferences_EraTechCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220ec76: mov    rdi,r13
    0x220ec79: mov    rsi,QWORD PTR [rsp+0x658]
    0x220ec81: mov    rbx,QWORD PTR [rsp+0x58]
    0x220ec86: mov    rdx,rbx
    0x220ec89: call   1f354d0 <GameCore::Definition::ResolveReferences_ExcludedAdjacencyTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220ec8e: mov    rdi,r13
    0x220ec91: mov    rsi,QWORD PTR [rsp+0x2f0]
    0x220ec99: mov    rdx,rbx
    0x220ec9c: call   1f8e380 <GameCore::Definition::ResolveReferences_ExcludedDistrictTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220eca1: mov    rdi,r13
    0x220eca4: mov    rsi,QWORD PTR [rsp+0x180]
    0x220ecac: mov    rdx,rbx
    0x220ecaf: call   1e80690 <GameCore::Definition::ResolveReferences_ExcludedGreatPersonClassTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220ecb4: mov    rdi,r13
    0x220ecb7: mov    rbx,QWORD PTR [rsp+0x320]
    0x220ecbf: mov    rsi,rbx
    0x220ecc2: mov    rbp,QWORD PTR [rsp+0xb8]
    0x220ecca: mov    rdx,rbp
    0x220eccd: call   1eef4d0 <GameCore::Definition::ResolveReferences_ExclusiveAgendaAgendaOneReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220ecd2: mov    rdi,r13
    0x220ecd5: mov    rsi,rbx
    0x220ecd8: mov    rdx,rbp
    0x220ecdb: call   1e055d0 <GameCore::Definition::ResolveReferences_ExclusiveAgendaAgendaTwoReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220ece0: mov    rdi,r13
    0x220ece3: mov    rbx,QWORD PTR [rsp+0x48]
    0x220ece8: mov    rsi,rbx
    0x220eceb: mov    rdx,r14
    0x220ecee: call   1f9b700 <GameCore::Definition::ResolveReferences_FeatureAddCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220ecf3: mov    rdi,r13
    0x220ecf6: mov    rsi,rbx
    0x220ecf9: mov    rdx,rbx
    0x220ecfc: call   1f82970 <GameCore::Definition::ResolveReferences_FeatureAdjacentFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ed01: mov    rdi,r13
    0x220ed04: mov    rsi,rbx
    0x220ed07: mov    rbp,QWORD PTR [rsp+0x40]
    0x220ed0c: mov    rdx,rbp
    0x220ed0f: call   1fae600 <GameCore::Definition::ResolveReferences_FeatureAdjacentTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ed14: mov    rdi,r13
    0x220ed17: mov    rsi,rbx
    0x220ed1a: mov    r12,QWORD PTR [rsp+0x328]
    0x220ed22: mov    rdx,r12
    0x220ed25: call   1f316d0 <GameCore::Definition::ResolveReferences_FeatureAdjacentYields(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> const&)@plt>
    0x220ed2a: mov    rdi,r13
    0x220ed2d: mov    rsi,rbx
    0x220ed30: mov    rdx,QWORD PTR [rsp+0x188]
    0x220ed38: call   1e80fe0 <GameCore::Definition::ResolveReferences_FeatureFeatureRemoveCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> const&)@plt>
    0x220ed3d: mov    rdi,r13
    0x220ed40: mov    rsi,rbx
    0x220ed43: mov    rdx,rbp
    0x220ed46: call   1edc420 <GameCore::Definition::ResolveReferences_FeatureNotAdjacentTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ed4b: mov    rdi,r13
    0x220ed4e: mov    rsi,rbx
    0x220ed51: mov    rdx,rbx
    0x220ed54: call   1f0a0b0 <GameCore::Definition::ResolveReferences_FeatureNotNearFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220ed59: mov    rdi,r13
    0x220ed5c: mov    rsi,rbx
    0x220ed5f: mov    rdx,QWORD PTR [rsp+0x8]
    0x220ed64: call   1fa39e0 <GameCore::Definition::ResolveReferences_FeatureRemoveTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220ed69: mov    rdi,r13
    0x220ed6c: mov    rsi,rbx
    0x220ed6f: mov    rdx,QWORD PTR [rsp+0x120]
    0x220ed77: call   1f9d440 <GameCore::Definition::ResolveReferences_FeatureStartBiasFeatureCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> const&)@plt>
    0x220ed7c: mov    rdi,r13
    0x220ed7f: mov    rsi,rbx
    0x220ed82: mov    rdx,QWORD PTR [rsp+0x650]
    0x220ed8a: call   1e07e90 <GameCore::Definition::ResolveReferences_FeatureUnitMovements(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> const&)@plt>
    0x220ed8f: mov    rdi,r13
    0x220ed92: mov    rsi,rbx
    0x220ed95: mov    rdx,rbp
    0x220ed98: call   1e9fdb0 <GameCore::Definition::ResolveReferences_FeatureValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220ed9d: mov    rdi,r13
    0x220eda0: mov    rsi,rbx
    0x220eda3: mov    r14,rbx
    0x220eda6: mov    rbp,QWORD PTR [rsp+0x348]
    0x220edae: mov    rdx,rbp
    0x220edb1: call   1f721a0 <GameCore::Definition::ResolveReferences_FeatureYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> const&)@plt>
    0x220edb6: mov    rdi,r13
    0x220edb9: mov    rsi,r12
    0x220edbc: mov    r12,QWORD PTR [rsp+0x10]
    0x220edc1: mov    rdx,r12
    0x220edc4: call   1f708a0 <GameCore::Definition::ResolveReferences_Feature_AdjacentYieldYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220edc9: mov    rdi,r13
    0x220edcc: mov    rbx,QWORD PTR [rsp+0x188]
    0x220edd4: mov    rsi,rbx
    0x220edd7: mov    rdx,r14
    0x220edda: call   1e747e0 <GameCore::Definition::ResolveReferences_Feature_RemoveFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220eddf: mov    rdi,r13
    0x220ede2: mov    rsi,rbx
    0x220ede5: mov    rdx,r12
    0x220ede8: call   1e47b70 <GameCore::Definition::ResolveReferences_Feature_RemoveYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220eded: mov    rdi,r13
    0x220edf0: mov    rsi,rbp
    0x220edf3: mov    rdx,r12
    0x220edf6: call   1eb5a60 <GameCore::Definition::ResolveReferences_Feature_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220edfb: mov    rdi,r13
    0x220edfe: mov    r14,QWORD PTR [rsp+0x368]
    0x220ee06: mov    rsi,r14
    0x220ee09: mov    rbp,QWORD PTR [rsp+0x350]
    0x220ee11: mov    rdx,rbp
    0x220ee14: call   1e91aa0 <GameCore::Definition::ResolveReferences_GameSpeedGameSpeedScalingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> const&)@plt>
    0x220ee19: mov    rdi,r13
    0x220ee1c: mov    rsi,r14
    0x220ee1f: mov    rbx,QWORD PTR [rsp+0x358]
    0x220ee27: mov    rdx,rbx
    0x220ee2a: call   1f68460 <GameCore::Definition::ResolveReferences_GameSpeedGameSpeedTurnCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> const&)@plt>
    0x220ee2f: mov    rdi,r13
    0x220ee32: mov    rsi,rbp
    0x220ee35: mov    rdx,QWORD PTR [rsp+0x648]
    0x220ee3d: call   1ea5fe0 <GameCore::Definition::ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> const&)@plt>
    0x220ee42: mov    rdi,r13
    0x220ee45: mov    rsi,rbx
    0x220ee48: mov    rdx,r14
    0x220ee4b: call   1e1adb0 <GameCore::Definition::ResolveReferences_GameSpeed_TurnGameSpeedReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> const&)@plt>
    0x220ee50: mov    rdi,r13
    0x220ee53: mov    rbx,QWORD PTR [rsp+0x360]
    0x220ee5b: mov    rsi,rbx
    0x220ee5e: mov    rdx,QWORD PTR [rsp+0x60]
    0x220ee63: call   1ec7ba0 <GameCore::Definition::ResolveReferences_GoodyHutImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220ee68: mov    rdi,r13
    0x220ee6b: mov    rsi,rbx
    0x220ee6e: mov    rdx,QWORD PTR [rsp+0x640]
    0x220ee76: call   1f54030 <GameCore::Definition::ResolveReferences_GoodyHutSubTypeGoodyHutCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> const&)@plt>
    0x220ee7b: mov    rdi,r13
    0x220ee7e: mov    rbx,QWORD PTR [rsp+0xe0]
    0x220ee86: mov    rsi,rbx
    0x220ee89: mov    rbp,QWORD PTR [rsp+0x340]
    0x220ee91: mov    rdx,rbp
    0x220ee94: call   1e1d8c0 <GameCore::Definition::ResolveReferences_GovernmentGovernmentSlotsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> const&)@plt>
    0x220ee99: mov    rdi,r13
    0x220ee9c: mov    rsi,rbx
    0x220ee9f: mov    rdx,QWORD PTR [rsp+0x90]
    0x220eea7: call   1e83530 <GameCore::Definition::ResolveReferences_GovernmentPolicyToUnlockReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220eeac: mov    rdi,r13
    0x220eeaf: mov    rsi,rbx
    0x220eeb2: mov    rdx,QWORD PTR [rsp+0x18]
    0x220eeb7: call   1ebbf20 <GameCore::Definition::ResolveReferences_GovernmentPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220eebc: mov    rdi,r13
    0x220eebf: mov    rsi,rbx
    0x220eec2: mov    rdx,QWORD PTR [rsp+0xa8]
    0x220eeca: call   1ee1830 <GameCore::Definition::ResolveReferences_GovernmentStartingGovernmentCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> const&)@plt>
    0x220eecf: mov    rdi,r13
    0x220eed2: mov    rsi,rbp
    0x220eed5: mov    rdx,rbx
    0x220eed8: call   1e60620 <GameCore::Definition::ResolveReferences_Government_SlotCountGovernmentReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220eedd: mov    rdi,r13
    0x220eee0: mov    rsi,rbp
    0x220eee3: mov    rdx,QWORD PTR [rsp+0x198]
    0x220eeeb: call   1ef81f0 <GameCore::Definition::ResolveReferences_Government_SlotCountSlotReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> const&)@plt>
    0x220eef0: mov    rdi,r13
    0x220eef3: mov    rsi,QWORD PTR [rsp+0x2e8]
    0x220eefb: mov    rdx,rbx
    0x220eefe: call   1f63cf0 <GameCore::Definition::ResolveReferences_GovernmentTierGovernmentsOfTier(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220ef03: mov    rdi,r13
    0x220ef06: mov    rbx,QWORD PTR [rsp+0x190]
    0x220ef0e: mov    rsi,rbx
    0x220ef11: mov    rbp,QWORD PTR [rsp+0x330]
    0x220ef19: mov    rdx,rbp
    0x220ef1c: call   1efe550 <GameCore::Definition::ResolveReferences_GovernorPromotionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> const&)@plt>
    0x220ef21: mov    rdi,r13
    0x220ef24: mov    rsi,rbx
    0x220ef27: mov    rdx,QWORD PTR [rsp+0x290]
    0x220ef2f: call   1e98ab0 <GameCore::Definition::ResolveReferences_GovernorSecretSocietyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> const&)@plt>
    0x220ef34: mov    rdi,r13
    0x220ef37: mov    rsi,rbp
    0x220ef3a: mov    rdx,rbx
    0x220ef3d: mov    r14,rbx
    0x220ef40: call   1ecbc60 <GameCore::Definition::ResolveReferences_GovernorPromotionGovernorCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220ef45: mov    rdi,r13
    0x220ef48: mov    rsi,rbp
    0x220ef4b: mov    rdx,rbp
    0x220ef4e: call   1e68b20 <GameCore::Definition::ResolveReferences_GovernorPromotionPrereqGovernorPromotions(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> const&)@plt>
    0x220ef53: mov    rdi,r13
    0x220ef56: mov    rsi,QWORD PTR [rsp+0x638]
    0x220ef5e: mov    rdx,QWORD PTR [rsp+0x20]
    0x220ef63: call   1e87890 <GameCore::Definition::ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220ef68: mov    rdi,r13
    0x220ef6b: mov    rsi,QWORD PTR [rsp+0x630]
    0x220ef73: mov    rdx,rbp
    0x220ef76: call   1e33380 <GameCore::Definition::ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> const&)@plt>
    0x220ef7b: mov    rdi,r13
    0x220ef7e: mov    rbx,QWORD PTR [rsp+0x338]
    0x220ef86: mov    rsi,rbx
    0x220ef89: mov    rbp,r14
    0x220ef8c: mov    rdx,rbp
    0x220ef8f: call   1f9b4a0 <GameCore::Definition::ResolveReferences_GovernorReplaceBaseGovernorReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220ef94: mov    rdi,r13
    0x220ef97: mov    rsi,rbx
    0x220ef9a: mov    rdx,rbp
    0x220ef9d: call   1e77220 <GameCore::Definition::ResolveReferences_GovernorReplaceReplacementGovernorReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220efa2: mov    rdi,r13
    0x220efa5: mov    r14,QWORD PTR [rsp+0x68]
    0x220efaa: mov    rsi,r14
    0x220efad: mov    rbp,QWORD PTR [rsp+0x30]
    0x220efb2: mov    rdx,rbp
    0x220efb5: call   1f39e40 <GameCore::Definition::ResolveReferences_GreatPersonClassDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220efba: mov    rdi,r13
    0x220efbd: mov    rsi,r14
    0x220efc0: mov    rdx,QWORD PTR [rsp+0x180]
    0x220efc8: call   1e59090 <GameCore::Definition::ResolveReferences_GreatPersonClassExclusionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> const&)@plt>
    0x220efcd: mov    rdi,r13
    0x220efd0: mov    rsi,r14
    0x220efd3: mov    rdx,QWORD PTR [rsp+0x70]
    0x220efd8: call   1f748e0 <GameCore::Definition::ResolveReferences_GreatPersonClassPseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220efdd: mov    rdi,r13
    0x220efe0: mov    rsi,r14
    0x220efe3: mov    rdx,QWORD PTR [rsp+0x38]
    0x220efe8: call   1e793c0 <GameCore::Definition::ResolveReferences_GreatPersonClassUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220efed: mov    rdi,r13
    0x220eff0: mov    rbx,QWORD PTR [rsp+0x1a0]
    0x220eff8: mov    rsi,rbx
    0x220effb: mov    rdx,QWORD PTR [rsp+0xd0]
    0x220f003: call   1f11c30 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220f008: mov    rdi,r13
    0x220f00b: mov    rsi,rbx
    0x220f00e: mov    rdx,rbp
    0x220f011: call   1f7a650 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f016: mov    rdi,r13
    0x220f019: mov    rsi,rbx
    0x220f01c: mov    r12,QWORD PTR [rsp+0x50]
    0x220f021: mov    rdx,r12
    0x220f024: call   1e2d2d0 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f029: mov    rdi,r13
    0x220f02c: mov    rsi,rbx
    0x220f02f: mov    rdx,QWORD PTR [rsp+0x48]
    0x220f034: call   1e67210 <GameCore::Definition::ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f039: mov    rdi,r13
    0x220f03c: mov    rsi,rbx
    0x220f03f: mov    rbp,QWORD PTR [rsp+0x20]
    0x220f044: mov    rdx,rbp
    0x220f047: call   1f42c10 <GameCore::Definition::ResolveReferences_GreatPersonIndividualEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f04c: mov    rdi,r13
    0x220f04f: mov    rsi,rbx
    0x220f052: mov    rdx,r14
    0x220f055: call   1e2f090 <GameCore::Definition::ResolveReferences_GreatPersonIndividualGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f05a: mov    rdi,r13
    0x220f05d: mov    rsi,rbx
    0x220f060: mov    r14,rbx
    0x220f063: mov    rbx,QWORD PTR [rsp+0x370]
    0x220f06b: mov    rdx,rbx
    0x220f06e: call   1e8dc70 <GameCore::Definition::ResolveReferences_GreatPersonIndividualGreatWorkCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> const&)@plt>
    0x220f073: mov    rdi,r13
    0x220f076: mov    rsi,rbx
    0x220f079: mov    rdx,r12
    0x220f07c: call   1e34440 <GameCore::Definition::ResolveReferences_GreatWorkBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f081: mov    rdi,r13
    0x220f084: mov    rsi,rbx
    0x220f087: mov    rdx,rbp
    0x220f08a: call   1f5b1c0 <GameCore::Definition::ResolveReferences_GreatWorkEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f08f: mov    rdi,r13
    0x220f092: mov    rsi,rbx
    0x220f095: mov    rdx,r14
    0x220f098: call   1f98750 <GameCore::Definition::ResolveReferences_GreatWorkGreatPersonReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&)@plt>
    0x220f09d: mov    rdi,r13
    0x220f0a0: mov    rsi,rbx
    0x220f0a3: mov    r14,QWORD PTR [rsp+0xd0]
    0x220f0ab: mov    rdx,r14
    0x220f0ae: call   1e5f2a0 <GameCore::Definition::ResolveReferences_GreatWorkGreatWorkObjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220f0b3: mov    rdi,r13
    0x220f0b6: mov    rsi,rbx
    0x220f0b9: mov    rbp,QWORD PTR [rsp+0x388]
    0x220f0c1: mov    rdx,rbp
    0x220f0c4: call   1e6ea50 <GameCore::Definition::ResolveReferences_GreatWorkYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> const&)@plt>
    0x220f0c9: mov    rdi,r13
    0x220f0cc: mov    rbx,QWORD PTR [rsp+0x398]
    0x220f0d4: mov    rsi,rbx
    0x220f0d7: mov    rdx,r14
    0x220f0da: call   1e44180 <GameCore::Definition::ResolveReferences_GreatWork_ValidSubTypeObjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x220f0df: mov    rdi,r13
    0x220f0e2: mov    rsi,rbx
    0x220f0e5: mov    rdx,QWORD PTR [rsp+0x628]
    0x220f0ed: call   1f65650 <GameCore::Definition::ResolveReferences_GreatWork_ValidSubTypeSlotReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> const&)@plt>
    0x220f0f2: mov    rdi,r13
    0x220f0f5: mov    rsi,rbp
    0x220f0f8: mov    rdx,QWORD PTR [rsp+0x10]
    0x220f0fd: call   1f0b6a0 <GameCore::Definition::ResolveReferences_GreatWork_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f102: mov    rdi,r13
    0x220f105: mov    rsi,r14
    0x220f108: mov    rdx,r12
    0x220f10b: call   1f8abb0 <GameCore::Definition::ResolveReferences_GreatWorkObjectTypeBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f110: mov    rdi,r13
    0x220f113: mov    rsi,r14
    0x220f116: mov    rdx,QWORD PTR [rsp+0x70]
    0x220f11b: call   1f24190 <GameCore::Definition::ResolveReferences_GreatWorkObjectTypePseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220f120: mov    rdi,r13
    0x220f123: mov    rbx,QWORD PTR [rsp+0x380]
    0x220f12b: mov    rsi,rbx
    0x220f12e: mov    rdx,QWORD PTR [rsp+0x20]
    0x220f133: call   1f20640 <GameCore::Definition::ResolveReferences_HeroClassDiscoveryMinEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f138: mov    rdi,r13
    0x220f13b: mov    rsi,rbx
    0x220f13e: mov    rdx,QWORD PTR [rsp+0x38]
    0x220f143: call   1e39ab0 <GameCore::Definition::ResolveReferences_HeroClassUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220f148: mov    rdi,r13
    0x220f14b: mov    rsi,QWORD PTR [rsp+0x620]
    0x220f153: mov    rdx,rbx
    0x220f156: call   1fa9480 <GameCore::Definition::ResolveReferences_HeroClassProgressionHeroClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&)@plt>
    0x220f15b: mov    rdi,r13
    0x220f15e: mov    rbp,QWORD PTR [rsp+0x390]
    0x220f166: mov    rsi,rbp
    0x220f169: mov    rdx,rbx
    0x220f16c: call   1e8d020 <GameCore::Definition::ResolveReferences_HeroClassUnitCommandHeroClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&)@plt>
    0x220f171: mov    rdi,r13
    0x220f174: mov    rsi,rbp
    0x220f177: mov    rdx,QWORD PTR [rsp+0x2a8]
    0x220f17f: call   1e5a2a0 <GameCore::Definition::ResolveReferences_HeroClassUnitCommandUnitCommandReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> const&)@plt>
    0x220f184: mov    rdi,r13
    0x220f187: mov    rbp,QWORD PTR [rsp+0x60]
    0x220f18c: mov    rsi,rbp
    0x220f18f: mov    rax,QWORD PTR [rsp+0x1b0]
    0x220f197: mov    rdx,rax
    0x220f19a: call   1eefc40 <GameCore::Definition::ResolveReferences_ImprovementAdjacencyYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> const&)@plt>
    0x220f19f: mov    rdi,r13
    0x220f1a2: mov    rsi,rbp
    0x220f1a5: mov    rdx,QWORD PTR [rsp+0x1a8]
    0x220f1ad: call   1efe320 <GameCore::Definition::ResolveReferences_ImprovementBonusYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> const&)@plt>
    0x220f1b2: mov    rdi,r13
    0x220f1b5: mov    rsi,rbp
    0x220f1b8: mov    rdx,QWORD PTR [rsp+0x1d8]
    0x220f1c0: call   1dffea0 <GameCore::Definition::ResolveReferences_ImprovementInvalidAdjacentFeature(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> const&)@plt>
    0x220f1c5: mov    rdi,r13
    0x220f1c8: mov    rsi,rbp
    0x220f1cb: mov    r14,QWORD PTR [rsp+0x18]
    0x220f1d0: mov    rdx,r14
    0x220f1d3: call   1e4c720 <GameCore::Definition::ResolveReferences_ImprovementPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f1d8: mov    rdi,r13
    0x220f1db: mov    rsi,rbp
    0x220f1de: mov    rdx,QWORD PTR [rsp+0x8]
    0x220f1e3: call   1f9db40 <GameCore::Definition::ResolveReferences_ImprovementPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f1e8: mov    rdi,r13
    0x220f1eb: mov    rsi,rbp
    0x220f1ee: mov    rdx,QWORD PTR [rsp+0x88]
    0x220f1f6: call   1f97f20 <GameCore::Definition::ResolveReferences_ImprovementTourismCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> const&)@plt>
    0x220f1fb: mov    rdi,r13
    0x220f1fe: mov    rsi,rbp
    0x220f201: mov    rdx,QWORD PTR [rsp+0x58]
    0x220f206: call   1ee80a0 <GameCore::Definition::ResolveReferences_ImprovementTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220f20b: mov    rdi,r13
    0x220f20e: mov    rsi,rbp
    0x220f211: mov    rdx,QWORD PTR [rsp+0x100]
    0x220f219: call   1f36190 <GameCore::Definition::ResolveReferences_ImprovementValidAdjacentResources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> const&)@plt>
    0x220f21e: mov    rdi,r13
    0x220f221: mov    rsi,rbp
    0x220f224: mov    rdx,QWORD PTR [rsp+0x108]
    0x220f22c: call   1eb2180 <GameCore::Definition::ResolveReferences_ImprovementValidAdjacentTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> const&)@plt>
    0x220f231: mov    rdi,r13
    0x220f234: mov    rsi,rbp
    0x220f237: mov    rax,QWORD PTR [rsp+0x1b8]
    0x220f23f: mov    rdx,rax
    0x220f242: call   1e30790 <GameCore::Definition::ResolveReferences_ImprovementValidBuildUnits(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> const&)@plt>
    0x220f247: mov    rdi,r13
    0x220f24a: mov    rsi,rbp
    0x220f24d: mov    rdx,QWORD PTR [rsp+0x48]
    0x220f252: call   1f53a40 <GameCore::Definition::ResolveReferences_ImprovementValidFeatures(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f257: mov    rdi,r13
    0x220f25a: mov    rsi,rbp
    0x220f25d: mov    rdx,QWORD PTR [rsp+0x110]
    0x220f265: call   1e5adc0 <GameCore::Definition::ResolveReferences_ImprovementValidResources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> const&)@plt>
    0x220f26a: mov    rdi,r13
    0x220f26d: mov    rsi,rbp
    0x220f270: mov    rdx,QWORD PTR [rsp+0x40]
    0x220f275: call   1e678b0 <GameCore::Definition::ResolveReferences_ImprovementValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220f27a: mov    rdi,r13
    0x220f27d: mov    rsi,rbp
    0x220f280: mov    rdx,QWORD PTR [rsp+0x1e8]
    0x220f288: call   1eeebb0 <GameCore::Definition::ResolveReferences_ImprovementYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> const&)@plt>
    0x220f28d: mov    rdi,r13
    0x220f290: mov    rsi,rbp
    0x220f293: mov    r12,QWORD PTR [rsp+0x10]
    0x220f298: mov    rdx,r12
    0x220f29b: call   1efce90 <GameCore::Definition::ResolveReferences_ImprovementYieldFromAppealReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f2a0: mov    rdi,r13
    0x220f2a3: mov    rsi,QWORD PTR [rsp+0x1b0]
    0x220f2ab: mov    rdx,r15
    0x220f2ae: call   1f28960 <GameCore::Definition::ResolveReferences_Improvement_AdjacencyYieldChangeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> const&)@plt>
    0x220f2b3: mov    rdi,r13
    0x220f2b6: mov    rbx,QWORD PTR [rsp+0x1a8]
    0x220f2be: mov    rsi,rbx
    0x220f2c1: mov    rdx,rbp
    0x220f2c4: call   1eaf7f0 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangeImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f2c9: mov    rdi,r13
    0x220f2cc: mov    rsi,rbx
    0x220f2cf: mov    rdx,r14
    0x220f2d2: call   1f00340 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f2d7: mov    rdi,r13
    0x220f2da: mov    rsi,rbx
    0x220f2dd: mov    rdx,QWORD PTR [rsp+0x8]
    0x220f2e2: call   1ef5b40 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f2e7: mov    rdi,r13
    0x220f2ea: mov    rsi,rbx
    0x220f2ed: mov    rdx,r12
    0x220f2f0: call   1e48520 <GameCore::Definition::ResolveReferences_Improvement_BonusYieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f2f5: mov    rdi,r13
    0x220f2f8: mov    rbx,QWORD PTR [rsp+0x1d8]
    0x220f300: mov    rsi,rbx
    0x220f303: mov    r12,QWORD PTR [rsp+0x48]
    0x220f308: mov    rdx,r12
    0x220f30b: call   1e34990 <GameCore::Definition::ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f310: mov    rdi,r13
    0x220f313: mov    rsi,rbx
    0x220f316: mov    rdx,rbp
    0x220f319: call   1f0e090 <GameCore::Definition::ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f31e: mov    rdi,r13
    0x220f321: mov    rbx,QWORD PTR [rsp+0x88]
    0x220f329: mov    rsi,rbx
    0x220f32c: mov    rdx,rbp
    0x220f32f: call   1e0ac90 <GameCore::Definition::ResolveReferences_Improvement_TourismImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f334: mov    rdi,r13
    0x220f337: mov    rsi,rbx
    0x220f33a: mov    rdx,r14
    0x220f33d: call   1e2aab0 <GameCore::Definition::ResolveReferences_Improvement_TourismPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f342: mov    rdi,r13
    0x220f345: mov    rsi,rbx
    0x220f348: mov    r14,QWORD PTR [rsp+0x8]
    0x220f34d: mov    rdx,r14
    0x220f350: call   1f35c90 <GameCore::Definition::ResolveReferences_Improvement_TourismPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f355: mov    rdi,r13
    0x220f358: mov    rbx,QWORD PTR [rsp+0x100]
    0x220f360: mov    rsi,rbx
    0x220f363: mov    rdx,rbp
    0x220f366: call   1e9c070 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f36b: mov    rdi,r13
    0x220f36e: mov    rsi,rbx
    0x220f371: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f376: call   1efce10 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f37b: mov    rdi,r13
    0x220f37e: mov    rbx,QWORD PTR [rsp+0x108]
    0x220f386: mov    rsi,rbx
    0x220f389: mov    rdx,rbp
    0x220f38c: call   1e43e60 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f391: mov    rdi,r13
    0x220f394: mov    rsi,rbx
    0x220f397: mov    rdx,QWORD PTR [rsp+0x40]
    0x220f39c: call   1f038f0 <GameCore::Definition::ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220f3a1: mov    rdi,r13
    0x220f3a4: mov    rsi,QWORD PTR [rsp+0x1b8]
    0x220f3ac: mov    rdx,QWORD PTR [rsp+0x38]
    0x220f3b1: call   1f66ae0 <GameCore::Definition::ResolveReferences_Improvement_ValidBuildUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220f3b6: mov    rdi,r13
    0x220f3b9: mov    rbx,QWORD PTR [rsp+0x3d8]
    0x220f3c1: mov    rsi,rbx
    0x220f3c4: mov    rdx,r12
    0x220f3c7: call   1e02370 <GameCore::Definition::ResolveReferences_Improvement_ValidFeatureFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220f3cc: mov    rdi,r13
    0x220f3cf: mov    rsi,rbx
    0x220f3d2: mov    r12,QWORD PTR [rsp+0x18]
    0x220f3d7: mov    rdx,r12
    0x220f3da: call   1e7f5e0 <GameCore::Definition::ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f3df: mov    rdi,r13
    0x220f3e2: mov    rsi,rbx
    0x220f3e5: mov    rdx,r14
    0x220f3e8: call   1e32be0 <GameCore::Definition::ResolveReferences_Improvement_ValidFeaturePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f3ed: mov    rdi,r13
    0x220f3f0: mov    rbx,QWORD PTR [rsp+0x110]
    0x220f3f8: mov    rsi,rbx
    0x220f3fb: mov    rdx,rbp
    0x220f3fe: call   1ed18d0 <GameCore::Definition::ResolveReferences_Improvement_ValidResourceImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f403: mov    rdi,r13
    0x220f406: mov    rsi,rbx
    0x220f409: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f40e: call   1e1e030 <GameCore::Definition::ResolveReferences_Improvement_ValidResourceResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f413: mov    rdi,r13
    0x220f416: mov    rbx,QWORD PTR [rsp+0x1f0]
    0x220f41e: mov    rsi,rbx
    0x220f421: mov    rdx,rbp
    0x220f424: call   1e3baa0 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f429: mov    rdi,r13
    0x220f42c: mov    rsi,rbx
    0x220f42f: mov    rdx,r12
    0x220f432: call   1f60180 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f437: mov    rdi,r13
    0x220f43a: mov    rsi,rbx
    0x220f43d: mov    rdx,r14
    0x220f440: call   1f34860 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f445: mov    rdi,r13
    0x220f448: mov    rsi,rbx
    0x220f44b: mov    rdx,QWORD PTR [rsp+0x40]
    0x220f450: call   1eb7a80 <GameCore::Definition::ResolveReferences_Improvement_ValidTerrainTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220f455: mov    rdi,r13
    0x220f458: mov    rbx,QWORD PTR [rsp+0x1e8]
    0x220f460: mov    rsi,rbx
    0x220f463: mov    rdx,rbp
    0x220f466: call   1fab500 <GameCore::Definition::ResolveReferences_Improvement_YieldChangeImprovementReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220f46b: mov    rdi,r13
    0x220f46e: mov    rsi,rbx
    0x220f471: mov    rdx,QWORD PTR [rsp+0x10]
    0x220f476: call   1e201b0 <GameCore::Definition::ResolveReferences_Improvement_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f47b: mov    rdi,r13
    0x220f47e: mov    rbx,QWORD PTR [rsp+0xc0]
    0x220f486: mov    rsi,rbx
    0x220f489: mov    rdx,QWORD PTR [rsp+0x80]
    0x220f491: call   1e37790 <GameCore::Definition::ResolveReferences_LeaderCivilizationCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f496: mov    rdi,r13
    0x220f499: mov    rsi,rbx
    0x220f49c: mov    rdx,rbx
    0x220f49f: call   1f70d00 <GameCore::Definition::ResolveReferences_LeaderInheritLeaderReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&)@plt>
    0x220f4a4: mov    rdi,r13
    0x220f4a7: mov    rsi,rbx
    0x220f4aa: mov    rdx,QWORD PTR [rsp+0x298]
    0x220f4b2: call   1e9c3a0 <GameCore::Definition::ResolveReferences_LeaderPreferredAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> const&)@plt>
    0x220f4b7: mov    rdi,r13
    0x220f4ba: mov    rsi,rbx
    0x220f4bd: mov    rdx,QWORD PTR [rsp+0x2e0]
    0x220f4c5: call   1e6fc00 <GameCore::Definition::ResolveReferences_LeaderReligionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&)@plt>
    0x220f4ca: mov    rdi,r13
    0x220f4cd: mov    rsi,rbx
    0x220f4d0: mov    rdx,QWORD PTR [rsp+0x58]
    0x220f4d5: call   1f50710 <GameCore::Definition::ResolveReferences_LeaderTraitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x220f4da: mov    rdi,r13
    0x220f4dd: mov    rbx,QWORD PTR [rsp+0x118]
    0x220f4e5: mov    rsi,rbx
    0x220f4e8: mov    rdx,QWORD PTR [rsp+0xa0]
    0x220f4f0: call   1e21fe0 <GameCore::Definition::ResolveReferences_MajorStartingUnitDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220f4f5: mov    rdi,r13
    0x220f4f8: mov    rsi,rbx
    0x220f4fb: mov    r12,QWORD PTR [rsp+0x20]
    0x220f500: mov    rdx,r12
    0x220f503: call   1ed39c0 <GameCore::Definition::ResolveReferences_MajorStartingUnitEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f508: mov    rdi,r13
    0x220f50b: mov    rsi,rbx
    0x220f50e: mov    rdx,QWORD PTR [rsp+0x38]
    0x220f513: call   1edb6f0 <GameCore::Definition::ResolveReferences_MajorStartingUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220f518: mov    rdi,r13
    0x220f51b: mov    rbx,QWORD PTR [rsp+0x438]
    0x220f523: mov    rsi,rbx
    0x220f526: mov    rbp,QWORD PTR [rsp+0x428]
    0x220f52e: mov    rdx,rbp
    0x220f531: call   1e62220 <GameCore::Definition::ResolveReferences_MapGreatPersonClassesReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> const&)@plt>
    0x220f536: mov    rdi,r13
    0x220f539: mov    rsi,rbp
    0x220f53c: mov    r14,QWORD PTR [rsp+0x68]
    0x220f541: mov    rdx,r14
    0x220f544: call   1ead210 <GameCore::Definition::ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f549: mov    rdi,r13
    0x220f54c: mov    rsi,rbp
    0x220f54f: mov    rdx,rbx
    0x220f552: call   1f03c80 <GameCore::Definition::ResolveReferences_Map_GreatPersonClassMapSizeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> const&)@plt>
    0x220f557: mov    rdi,r13
    0x220f55a: mov    rbx,QWORD PTR [rsp+0x3e8]
    0x220f562: mov    rsi,rbx
    0x220f565: mov    rdx,QWORD PTR [rsp+0x1c0]
    0x220f56d: call   1f4d8e0 <GameCore::Definition::ResolveReferences_MomentCommemorationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> const&)@plt>
    0x220f572: mov    rdi,r13
    0x220f575: mov    rsi,rbx
    0x220f578: mov    rdx,r12
    0x220f57b: call   1f58950 <GameCore::Definition::ResolveReferences_MomentMaximumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f580: mov    rdi,r13
    0x220f583: mov    rsi,rbx
    0x220f586: mov    rdx,r12
    0x220f589: call   1f12470 <GameCore::Definition::ResolveReferences_MomentMinimumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f58e: mov    rdi,r13
    0x220f591: mov    rsi,rbx
    0x220f594: mov    rdx,r12
    0x220f597: call   1ea93e0 <GameCore::Definition::ResolveReferences_MomentObsoleteEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f59c: mov    rdi,r13
    0x220f59f: mov    rbx,QWORD PTR [rsp+0x1f8]
    0x220f5a7: mov    rsi,rbx
    0x220f5aa: mov    rbp,QWORD PTR [rsp+0x50]
    0x220f5af: mov    rdx,rbp
    0x220f5b2: call   1e1e810 <GameCore::Definition::ResolveReferences_MutuallyExclusiveBuildingBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f5b7: mov    rdi,r13
    0x220f5ba: mov    rsi,rbx
    0x220f5bd: mov    rdx,rbp
    0x220f5c0: call   1e915e0 <GameCore::Definition::ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f5c5: mov    rdi,r13
    0x220f5c8: mov    rbx,QWORD PTR [rsp+0x200]
    0x220f5d0: mov    rsi,rbx
    0x220f5d3: mov    rbp,QWORD PTR [rsp+0x30]
    0x220f5d8: mov    rdx,rbp
    0x220f5db: call   1e182e0 <GameCore::Definition::ResolveReferences_MutuallyExclusiveDistrictDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f5e0: mov    rdi,r13
    0x220f5e3: mov    rsi,rbx
    0x220f5e6: mov    rdx,rbp
    0x220f5e9: call   1ed4600 <GameCore::Definition::ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f5ee: mov    rdi,r13
    0x220f5f1: mov    rbx,QWORD PTR [rsp+0x420]
    0x220f5f9: mov    rsi,rbx
    0x220f5fc: mov    rbp,QWORD PTR [rsp+0x80]
    0x220f604: mov    rdx,rbp
    0x220f607: call   1ee0d10 <GameCore::Definition::ResolveReferences_NamedDesertDesertCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f60c: mov    rdi,r13
    0x220f60f: mov    rsi,QWORD PTR [rsp+0x618]
    0x220f617: mov    rdx,rbx
    0x220f61a: call   1ed8300 <GameCore::Definition::ResolveReferences_NamedDesertCivilizationNamedDesertReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> const&)@plt>
    0x220f61f: mov    rdi,r13
    0x220f622: mov    rbx,QWORD PTR [rsp+0x418]
    0x220f62a: mov    rsi,rbx
    0x220f62d: mov    rdx,rbp
    0x220f630: call   1e205c0 <GameCore::Definition::ResolveReferences_NamedLakeLakeCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f635: mov    rdi,r13
    0x220f638: mov    rsi,QWORD PTR [rsp+0x610]
    0x220f640: mov    rdx,rbx
    0x220f643: call   1ede3b0 <GameCore::Definition::ResolveReferences_NamedLakeCivilizationNamedLakeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> const&)@plt>
    0x220f648: mov    rdi,r13
    0x220f64b: mov    rbx,QWORD PTR [rsp+0x410]
    0x220f653: mov    rsi,rbx
    0x220f656: mov    rdx,rbp
    0x220f659: call   1ec3aa0 <GameCore::Definition::ResolveReferences_NamedMountainMountainCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f65e: mov    rdi,r13
    0x220f661: mov    rsi,QWORD PTR [rsp+0x608]
    0x220f669: mov    rdx,rbx
    0x220f66c: call   1f40410 <GameCore::Definition::ResolveReferences_NamedMountainCivilizationNamedMountainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> const&)@plt>
    0x220f671: mov    rdi,r13
    0x220f674: mov    rbx,QWORD PTR [rsp+0x408]
    0x220f67c: mov    rsi,rbx
    0x220f67f: mov    rdx,rbp
    0x220f682: call   1f4fc60 <GameCore::Definition::ResolveReferences_NamedOceanOceanCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f687: mov    rdi,r13
    0x220f68a: mov    rsi,QWORD PTR [rsp+0x600]
    0x220f692: mov    rdx,rbx
    0x220f695: call   1e984f0 <GameCore::Definition::ResolveReferences_NamedOceanCivilizationNamedOceanReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> const&)@plt>
    0x220f69a: mov    rdi,r13
    0x220f69d: mov    rbx,QWORD PTR [rsp+0x400]
    0x220f6a5: mov    rsi,rbx
    0x220f6a8: mov    rdx,rbp
    0x220f6ab: call   1fa2c90 <GameCore::Definition::ResolveReferences_NamedRiverRiverCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f6b0: mov    rdi,r13
    0x220f6b3: mov    rsi,QWORD PTR [rsp+0x5f8]
    0x220f6bb: mov    rdx,rbx
    0x220f6be: call   1f9c0e0 <GameCore::Definition::ResolveReferences_NamedRiverCivilizationNamedRiverReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> const&)@plt>
    0x220f6c3: mov    rdi,r13
    0x220f6c6: mov    rbx,QWORD PTR [rsp+0x3f8]
    0x220f6ce: mov    rsi,rbx
    0x220f6d1: mov    rdx,rbp
    0x220f6d4: call   1e37c20 <GameCore::Definition::ResolveReferences_NamedSeaSeaCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f6d9: mov    rdi,r13
    0x220f6dc: mov    rsi,QWORD PTR [rsp+0x5f0]
    0x220f6e4: mov    rdx,rbx
    0x220f6e7: call   1ea7520 <GameCore::Definition::ResolveReferences_NamedSeaCivilizationNamedSeaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> const&)@plt>
    0x220f6ec: mov    rdi,r13
    0x220f6ef: mov    rbx,QWORD PTR [rsp+0x3f0]
    0x220f6f7: mov    rsi,rbx
    0x220f6fa: mov    rdx,rbp
    0x220f6fd: call   1ef2f00 <GameCore::Definition::ResolveReferences_NamedVolcanoVolcanoCivilizations(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220f702: mov    rdi,r13
    0x220f705: mov    rsi,QWORD PTR [rsp+0x5e8]
    0x220f70d: mov    rdx,rbx
    0x220f710: call   1ef20b0 <GameCore::Definition::ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> const&)@plt>
    0x220f715: mov    rdi,r13
    0x220f718: mov    rbx,QWORD PTR [rsp+0x3e0]
    0x220f720: mov    rsi,rbx
    0x220f723: mov    rbp,QWORD PTR [rsp+0x90]
    0x220f72b: mov    rdx,rbp
    0x220f72e: call   1ea42b0 <GameCore::Definition::ResolveReferences_ObsoletePolicyObsoletePolicyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220f733: mov    rdi,r13
    0x220f736: mov    rsi,rbx
    0x220f739: mov    rdx,rbp
    0x220f73c: call   1f93ae0 <GameCore::Definition::ResolveReferences_ObsoletePolicyPolicyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220f741: mov    rdi,r13
    0x220f744: mov    rsi,rbx
    0x220f747: mov    rdx,r14
    0x220f74a: call   1eccf60 <GameCore::Definition::ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f74f: mov    rdi,r13
    0x220f752: mov    rsi,rbp
    0x220f755: mov    rdx,QWORD PTR [rsp+0x5e0]
    0x220f75d: call   1e06f60 <GameCore::Definition::ResolveReferences_PolicyPolicyModifiers(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> const&)@plt>
    0x220f762: mov    rdi,r13
    0x220f765: mov    rsi,rbp
    0x220f768: mov    r12,QWORD PTR [rsp+0x18]
    0x220f76d: mov    rdx,r12
    0x220f770: call   1f04e00 <GameCore::Definition::ResolveReferences_PolicyPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f775: mov    rdi,r13
    0x220f778: mov    rsi,rbp
    0x220f77b: mov    r14,QWORD PTR [rsp+0x8]
    0x220f780: mov    rdx,r14
    0x220f783: call   1e2fcf0 <GameCore::Definition::ResolveReferences_PolicyPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f788: mov    rdi,r13
    0x220f78b: mov    rsi,rbp
    0x220f78e: mov    rdx,QWORD PTR [rsp+0x198]
    0x220f796: call   1e0a8d0 <GameCore::Definition::ResolveReferences_PolicySlotReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> const&)@plt>
    0x220f79b: mov    rdi,r13
    0x220f79e: mov    rbx,QWORD PTR [rsp+0x430]
    0x220f7a6: mov    rsi,rbx
    0x220f7a9: mov    rbp,QWORD PTR [rsp+0x20]
    0x220f7ae: mov    rdx,rbp
    0x220f7b1: call   1f25710 <GameCore::Definition::ResolveReferences_Policy_XP1MaximumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f7b6: mov    rdi,r13
    0x220f7b9: mov    rsi,rbx
    0x220f7bc: mov    rdx,rbp
    0x220f7bf: call   1e43d40 <GameCore::Definition::ResolveReferences_Policy_XP1MinimumGameEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220f7c4: mov    rdi,r13
    0x220f7c7: mov    rbx,QWORD PTR [rsp+0x98]
    0x220f7cf: mov    rsi,rbx
    0x220f7d2: mov    rbp,QWORD PTR [rsp+0x1e0]
    0x220f7da: mov    rdx,rbp
    0x220f7dd: call   1fa5080 <GameCore::Definition::ResolveReferences_ProjectAntecedantProjectCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> const&)@plt>
    0x220f7e2: mov    rdi,r13
    0x220f7e5: mov    rsi,rbx
    0x220f7e8: mov    rdx,QWORD PTR [rsp+0x208]
    0x220f7f0: call   1e6e540 <GameCore::Definition::ResolveReferences_ProjectGreatPersonPointsReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> const&)@plt>
    0x220f7f5: mov    rdi,r13
    0x220f7f8: mov    rsi,rbx
    0x220f7fb: mov    rdx,r12
    0x220f7fe: call   1e8fe50 <GameCore::Definition::ResolveReferences_ProjectPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f803: mov    rdi,r13
    0x220f806: mov    rsi,rbx
    0x220f809: mov    rdx,QWORD PTR [rsp+0x30]
    0x220f80e: call   1f2d960 <GameCore::Definition::ResolveReferences_ProjectPrereqDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220f813: mov    rdi,r13
    0x220f816: mov    rsi,rbx
    0x220f819: mov    rdx,rbp
    0x220f81c: call   1f329a0 <GameCore::Definition::ResolveReferences_ProjectPrereqProjectCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> const&)@plt>
    0x220f821: mov    rdi,r13
    0x220f824: mov    rsi,rbx
    0x220f827: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f82c: call   1fb07a0 <GameCore::Definition::ResolveReferences_ProjectPrereqResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f831: mov    rdi,r13
    0x220f834: mov    rsi,rbx
    0x220f837: mov    rdx,r14
    0x220f83a: call   1e79690 <GameCore::Definition::ResolveReferences_ProjectPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220f83f: mov    rdi,r13
    0x220f842: mov    rsi,rbx
    0x220f845: mov    rbp,QWORD PTR [rsp+0x50]
    0x220f84a: mov    rdx,rbp
    0x220f84d: call   1f641b0 <GameCore::Definition::ResolveReferences_ProjectRequiredBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f852: mov    rdi,r13
    0x220f855: mov    rsi,rbx
    0x220f858: mov    rdx,rbp
    0x220f85b: call   1e3f0b0 <GameCore::Definition::ResolveReferences_ProjectVisualBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f860: mov    rdi,r13
    0x220f863: mov    rsi,rbx
    0x220f866: mov    r12,rbx
    0x220f869: mov    rdx,QWORD PTR [rsp+0x210]
    0x220f871: call   1f02960 <GameCore::Definition::ResolveReferences_ProjectYieldConversionsCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> const&)@plt>
    0x220f876: mov    rdi,r13
    0x220f879: mov    r14,QWORD PTR [rsp+0x460]
    0x220f881: mov    rsi,r14
    0x220f884: mov    rdx,rbp
    0x220f887: call   1f0aa10 <GameCore::Definition::ResolveReferences_Project_BuildingCostConsumedBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f88c: mov    rdi,r13
    0x220f88f: mov    rsi,r14
    0x220f892: mov    rdx,r12
    0x220f895: call   1f29df0 <GameCore::Definition::ResolveReferences_Project_BuildingCostProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f89a: mov    rdi,r13
    0x220f89d: mov    rbx,QWORD PTR [rsp+0x208]
    0x220f8a5: mov    rsi,rbx
    0x220f8a8: mov    rdx,QWORD PTR [rsp+0x68]
    0x220f8ad: call   1eba0c0 <GameCore::Definition::ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x220f8b2: mov    rdi,r13
    0x220f8b5: mov    rsi,rbx
    0x220f8b8: mov    rdx,r12
    0x220f8bb: call   1ece5c0 <GameCore::Definition::ResolveReferences_Project_GreatPersonPointProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f8c0: mov    rdi,r13
    0x220f8c3: mov    rbx,QWORD PTR [rsp+0x478]
    0x220f8cb: mov    rsi,rbx
    0x220f8ce: mov    rdx,r12
    0x220f8d1: call   1f57ae0 <GameCore::Definition::ResolveReferences_Project_ResourceCostProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f8d6: mov    rdi,r13
    0x220f8d9: mov    rsi,rbx
    0x220f8dc: mov    rdx,QWORD PTR [rsp+0x28]
    0x220f8e1: call   1ee2000 <GameCore::Definition::ResolveReferences_Project_ResourceCostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220f8e6: mov    rdi,r13
    0x220f8e9: mov    rbx,QWORD PTR [rsp+0x470]
    0x220f8f1: mov    rsi,rbx
    0x220f8f4: mov    rdx,r14
    0x220f8f7: call   1f661e0 <GameCore::Definition::ResolveReferences_Project_XP2BuildingCostCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> const&)@plt>
    0x220f8fc: mov    rdi,r13
    0x220f8ff: mov    rsi,rbx
    0x220f902: mov    rdx,rbp
    0x220f905: call   1fb83c0 <GameCore::Definition::ResolveReferences_Project_XP2CreateBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f90a: mov    rdi,r13
    0x220f90d: mov    rsi,rbx
    0x220f910: mov    rdx,QWORD PTR [rsp+0x2f8]
    0x220f918: call   1e887a0 <GameCore::Definition::ResolveReferences_Project_XP2EmergencyScoreCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> const&)@plt>
    0x220f91d: mov    rdi,r13
    0x220f920: mov    rsi,rbx
    0x220f923: mov    rdx,rbp
    0x220f926: call   1e8bba0 <GameCore::Definition::ResolveReferences_Project_XP2RequiredBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220f92b: mov    rdi,r13
    0x220f92e: mov    rbx,QWORD PTR [rsp+0x210]
    0x220f936: mov    rsi,rbx
    0x220f939: mov    rdx,r12
    0x220f93c: call   1ee6ab0 <GameCore::Definition::ResolveReferences_Project_YieldConversionProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f941: mov    rdi,r13
    0x220f944: mov    rsi,rbx
    0x220f947: mov    rdx,QWORD PTR [rsp+0x10]
    0x220f94c: call   1ea0140 <GameCore::Definition::ResolveReferences_Project_YieldConversionYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220f951: mov    rdi,r13
    0x220f954: mov    rbx,QWORD PTR [rsp+0x1e0]
    0x220f95c: mov    rsi,rbx
    0x220f95f: mov    rdx,r12
    0x220f962: call   1e6d6d0 <GameCore::Definition::ResolveReferences_ProjectPrereqPrereqProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f967: mov    rdi,r13
    0x220f96a: mov    rsi,rbx
    0x220f96d: mov    rdx,r12
    0x220f970: call   1e04cd0 <GameCore::Definition::ResolveReferences_ProjectPrereqProjectReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220f975: mov    rdi,r13
    0x220f978: mov    r14,QWORD PTR [rsp+0x140]
    0x220f980: mov    rsi,r14
    0x220f983: mov    rbp,QWORD PTR [rsp+0xb8]
    0x220f98b: mov    rdx,rbp
    0x220f98e: call   1e3e970 <GameCore::Definition::ResolveReferences_RandomAgendaAgendaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220f993: mov    rdi,r13
    0x220f996: mov    rsi,r14
    0x220f999: mov    rdx,QWORD PTR [rsp+0xc0]
    0x220f9a1: call   1f878c0 <GameCore::Definition::ResolveReferences_RandomAgendaLeaderCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&)@plt>
    0x220f9a6: mov    rdi,r13
    0x220f9a9: mov    rbx,QWORD PTR [rsp+0x488]
    0x220f9b1: mov    rsi,rbx
    0x220f9b4: mov    rdx,rbp
    0x220f9b7: call   1f0e2d0 <GameCore::Definition::ResolveReferences_RandomAgenda_XP2AgendaReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&)@plt>
    0x220f9bc: mov    rdi,r13
    0x220f9bf: mov    rsi,rbx
    0x220f9c2: mov    rdx,r14
    0x220f9c5: call   1f689f0 <GameCore::Definition::ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> const&)@plt>
    0x220f9ca: mov    rdi,r13
    0x220f9cd: mov    rbx,QWORD PTR [rsp+0x480]
    0x220f9d5: mov    rsi,rbx
    0x220f9d8: mov    r14,QWORD PTR [rsp+0x2c8]
    0x220f9e0: mov    rdx,r14
    0x220f9e3: call   1e81e10 <GameCore::Definition::ResolveReferences_RandomAgendaForCivicAgendaTagCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> const&)@plt>
    0x220f9e8: mov    rdi,r13
    0x220f9eb: mov    rsi,rbx
    0x220f9ee: mov    r12,QWORD PTR [rsp+0x18]
    0x220f9f3: mov    rdx,r12
    0x220f9f6: call   1e775e0 <GameCore::Definition::ResolveReferences_RandomAgendaForCivicCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220f9fb: mov    rdi,r13
    0x220f9fe: mov    rsi,rbx
    0x220fa01: mov    rbp,QWORD PTR [rsp+0x300]
    0x220fa09: mov    rdx,rbp
    0x220fa0c: call   1ea7090 <GameCore::Definition::ResolveReferences_RandomAgendaForCivicVisibilityReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> const&)@plt>
    0x220fa11: mov    rdi,r13
    0x220fa14: mov    rbx,QWORD PTR [rsp+0x490]
    0x220fa1c: mov    rsi,rbx
    0x220fa1f: mov    rdx,r14
    0x220fa22: call   1f43d50 <GameCore::Definition::ResolveReferences_RandomAgendaInEraAgendaTagCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> const&)@plt>
    0x220fa27: mov    rdi,r13
    0x220fa2a: mov    rsi,rbx
    0x220fa2d: mov    rdx,QWORD PTR [rsp+0x20]
    0x220fa32: call   1e10c00 <GameCore::Definition::ResolveReferences_RandomAgendaInEraEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fa37: mov    rdi,r13
    0x220fa3a: mov    rsi,rbx
    0x220fa3d: mov    rdx,rbp
    0x220fa40: call   1f59530 <GameCore::Definition::ResolveReferences_RandomAgendaInEraVisibilityReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> const&)@plt>
    0x220fa45: mov    rdi,r13
    0x220fa48: mov    rbx,QWORD PTR [rsp+0x4b8]
    0x220fa50: mov    rsi,rbx
    0x220fa53: mov    rbp,QWORD PTR [rsp+0x4a8]
    0x220fa5b: mov    rdx,rbp
    0x220fa5e: call   1e6dcb0 <GameCore::Definition::ResolveReferences_RandomEventDamageCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> const&)@plt>
    0x220fa63: mov    rdi,r13
    0x220fa66: mov    rsi,rbx
    0x220fa69: mov    rdx,QWORD PTR [rsp+0x5d8]
    0x220fa71: call   1e29700 <GameCore::Definition::ResolveReferences_RandomEventFrequencyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> const&)@plt>
    0x220fa76: mov    rdi,r13
    0x220fa79: mov    rsi,rbx
    0x220fa7c: mov    rdx,QWORD PTR [rsp+0x48]
    0x220fa81: call   1e104d0 <GameCore::Definition::ResolveReferences_RandomEventNaturalWonderReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220fa86: mov    rdi,r13
    0x220fa89: mov    rsi,rbx
    0x220fa8c: mov    rdx,QWORD PTR [rsp+0x5d0]
    0x220fa94: call   1e15b40 <GameCore::Definition::ResolveReferences_RandomEventPillagedImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> const&)@plt>
    0x220fa99: mov    rdi,r13
    0x220fa9c: mov    rsi,rbx
    0x220fa9f: mov    rdx,QWORD PTR [rsp+0x5c8]
    0x220faa7: call   1ed71f0 <GameCore::Definition::ResolveReferences_RandomEventTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> const&)@plt>
    0x220faac: mov    rdi,r13
    0x220faaf: mov    rsi,rbx
    0x220fab2: mov    rdx,QWORD PTR [rsp+0x5c0]
    0x220faba: call   1ebd950 <GameCore::Definition::ResolveReferences_RandomEventYieldCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> const&)@plt>
    0x220fabf: mov    rdi,r13
    0x220fac2: mov    rsi,rbp
    0x220fac5: mov    rdx,rbx
    0x220fac8: call   1f5c810 <GameCore::Definition::ResolveReferences_RandomEvent_DamageRandomEventReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> const&)@plt>
    0x220facd: mov    rdi,r13
    0x220fad0: mov    rbx,QWORD PTR [rsp+0x228]
    0x220fad8: mov    rsi,rbx
    0x220fadb: mov    rdx,QWORD PTR [rsp+0xf0]
    0x220fae3: call   1e3ef50 <GameCore::Definition::ResolveReferences_ResolutionAiChangeCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> const&)@plt>
    0x220fae8: mov    rdi,r13
    0x220faeb: mov    rsi,rbx
    0x220faee: mov    rdx,QWORD PTR [rsp+0x5b8]
    0x220faf6: call   1f1cc40 <GameCore::Definition::ResolveReferences_ResolutionEffects(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> const&)@plt>
    0x220fafb: mov    rdi,r13
    0x220fafe: mov    rbx,QWORD PTR [rsp+0x28]
    0x220fb03: mov    rsi,rbx
    0x220fb06: mov    rdx,QWORD PTR [rsp+0x260]
    0x220fb0e: call   1fac310 <GameCore::Definition::ResolveReferences_ResourceHarvests(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> const&)@plt>
    0x220fb13: mov    rdi,r13
    0x220fb16: mov    rsi,rbx
    0x220fb19: mov    rdx,QWORD PTR [rsp+0x100]
    0x220fb21: call   1f76550 <GameCore::Definition::ResolveReferences_ResourceImprovementAdjacentResourceCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> const&)@plt>
    0x220fb26: mov    rdi,r13
    0x220fb29: mov    rsi,rbx
    0x220fb2c: mov    rdx,QWORD PTR [rsp+0x110]
    0x220fb34: call   1f86c10 <GameCore::Definition::ResolveReferences_ResourceImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> const&)@plt>
    0x220fb39: mov    rdi,r13
    0x220fb3c: mov    rsi,rbx
    0x220fb3f: mov    rdx,r12
    0x220fb42: call   1f41c20 <GameCore::Definition::ResolveReferences_ResourcePrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220fb47: mov    rdi,r13
    0x220fb4a: mov    rsi,rbx
    0x220fb4d: mov    rdx,QWORD PTR [rsp+0x8]
    0x220fb52: call   1e755a0 <GameCore::Definition::ResolveReferences_ResourcePrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fb57: mov    rdi,r13
    0x220fb5a: mov    rsi,rbx
    0x220fb5d: mov    rdx,QWORD PTR [rsp+0x98]
    0x220fb65: call   1e34690 <GameCore::Definition::ResolveReferences_ResourceResourceProjectCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x220fb6a: mov    rdi,r13
    0x220fb6d: mov    rsi,rbx
    0x220fb70: mov    rdx,QWORD PTR [rsp+0x128]
    0x220fb78: call   1e27150 <GameCore::Definition::ResolveReferences_ResourceStartBiasResourceCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> const&)@plt>
    0x220fb7d: mov    rdi,r13
    0x220fb80: mov    rsi,rbx
    0x220fb83: mov    rdx,QWORD PTR [rsp+0x38]
    0x220fb88: call   1f3f300 <GameCore::Definition::ResolveReferences_ResourceStrategicUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220fb8d: mov    rdi,r13
    0x220fb90: mov    rsi,rbx
    0x220fb93: mov    r12,QWORD PTR [rsp+0x468]
    0x220fb9b: mov    rdx,r12
    0x220fb9e: call   1ef9b10 <GameCore::Definition::ResolveReferences_ResourceTradeRouteYieldChanges(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> const&)@plt>
    0x220fba3: mov    rdi,r13
    0x220fba6: mov    rsi,rbx
    0x220fba9: mov    rdx,QWORD PTR [rsp+0x40]
    0x220fbae: call   1f11fc0 <GameCore::Definition::ResolveReferences_ResourceValidTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220fbb3: mov    rdi,r13
    0x220fbb6: mov    rsi,rbx
    0x220fbb9: mov    r14,QWORD PTR [rsp+0x230]
    0x220fbc1: mov    rdx,r14
    0x220fbc4: call   1e312f0 <GameCore::Definition::ResolveReferences_ResourceYieldChangeCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> const&)@plt>
    0x220fbc9: mov    rdi,r13
    0x220fbcc: mov    rsi,QWORD PTR [rsp+0x5b0]
    0x220fbd4: mov    rdx,rbx
    0x220fbd7: call   1e647a0 <GameCore::Definition::ResolveReferences_Resource_ConditionResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fbdc: mov    rdi,r13
    0x220fbdf: mov    rbp,QWORD PTR [rsp+0x4d8]
    0x220fbe7: mov    rsi,rbp
    0x220fbea: mov    rdx,rbx
    0x220fbed: call   1f14480 <GameCore::Definition::ResolveReferences_Resource_ConsumptionResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fbf2: mov    rdi,r13
    0x220fbf5: mov    rsi,rbp
    0x220fbf8: mov    rbp,QWORD PTR [rsp+0x8]
    0x220fbfd: mov    rdx,rbp
    0x220fc00: call   1e014e0 <GameCore::Definition::ResolveReferences_Resource_ConsumptionTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fc05: mov    rdi,r13
    0x220fc08: mov    rbx,QWORD PTR [rsp+0x260]
    0x220fc10: mov    rsi,rbx
    0x220fc13: mov    rdx,rbp
    0x220fc16: call   1e038a0 <GameCore::Definition::ResolveReferences_Resource_HarvestPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fc1b: mov    rdi,r13
    0x220fc1e: mov    rsi,rbx
    0x220fc21: mov    rbx,QWORD PTR [rsp+0x10]
    0x220fc26: mov    rdx,rbx
    0x220fc29: call   1ea35c0 <GameCore::Definition::ResolveReferences_Resource_HarvestYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220fc2e: mov    rdi,r13
    0x220fc31: mov    rsi,r12
    0x220fc34: mov    rdx,rbx
    0x220fc37: call   1f57250 <GameCore::Definition::ResolveReferences_Resource_TradeRouteYieldYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220fc3c: mov    rdi,r13
    0x220fc3f: mov    rsi,r14
    0x220fc42: mov    rdx,rbx
    0x220fc45: call   1ec39d0 <GameCore::Definition::ResolveReferences_Resource_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220fc4a: mov    rdi,r13
    0x220fc4d: mov    rbp,QWORD PTR [rsp+0x4a0]
    0x220fc55: mov    rsi,rbp
    0x220fc58: mov    rdx,QWORD PTR [rsp+0x20]
    0x220fc5d: call   1e51090 <GameCore::Definition::ResolveReferences_RoutePrereqEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fc62: mov    rdi,r13
    0x220fc65: mov    rsi,rbp
    0x220fc68: mov    r14,QWORD PTR [rsp+0x498]
    0x220fc70: mov    rdx,r14
    0x220fc73: call   1f33e30 <GameCore::Definition::ResolveReferences_RouteValidBuildUnits(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> const&)@plt>
    0x220fc78: mov    rdi,r13
    0x220fc7b: mov    rbx,QWORD PTR [rsp+0x4b0]
    0x220fc83: mov    rsi,rbx
    0x220fc86: mov    r12,QWORD PTR [rsp+0x28]
    0x220fc8b: mov    rdx,r12
    0x220fc8e: call   1e46290 <GameCore::Definition::ResolveReferences_Route_ResourceCostResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fc93: mov    rdi,r13
    0x220fc96: mov    rsi,rbx
    0x220fc99: mov    rdx,rbp
    0x220fc9c: call   1ebba00 <GameCore::Definition::ResolveReferences_Route_ResourceCostRouteReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&)@plt>
    0x220fca1: mov    rdi,r13
    0x220fca4: mov    rsi,r14
    0x220fca7: mov    rdx,rbp
    0x220fcaa: call   1f6e0e0 <GameCore::Definition::ResolveReferences_Route_ValidBuildUnitRouteReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&)@plt>
    0x220fcaf: mov    rdi,r13
    0x220fcb2: mov    rsi,r14
    0x220fcb5: mov    rdx,QWORD PTR [rsp+0x38]
    0x220fcba: call   1e4d0a0 <GameCore::Definition::ResolveReferences_Route_ValidBuildUnitUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220fcbf: mov    rdi,r13
    0x220fcc2: mov    rbx,QWORD PTR [rsp+0x4d0]
    0x220fcca: mov    rsi,rbx
    0x220fccd: mov    r14,QWORD PTR [rsp+0x8]
    0x220fcd2: mov    rdx,r14
    0x220fcd5: call   1fa5a30 <GameCore::Definition::ResolveReferences_Route_XP2PrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fcda: mov    rdi,r13
    0x220fcdd: mov    rsi,rbx
    0x220fce0: mov    rdx,rbp
    0x220fce3: call   1f3f330 <GameCore::Definition::ResolveReferences_Route_XP2RouteReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&)@plt>
    0x220fce8: mov    rdi,r13
    0x220fceb: mov    rbx,QWORD PTR [rsp+0x4c8]
    0x220fcf3: mov    rsi,rbx
    0x220fcf6: mov    rbp,QWORD PTR [rsp+0x4c0]
    0x220fcfe: mov    rdx,rbp
    0x220fd01: call   1fb5420 <GameCore::Definition::ResolveReferences_ScoringCategoryScoringLineItemCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> const&)@plt>
    0x220fd06: mov    rdi,r13
    0x220fd09: mov    rsi,rbp
    0x220fd0c: mov    rdx,rbx
    0x220fd0f: call   1e60f90 <GameCore::Definition::ResolveReferences_ScoringLineItemCategoryReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> const&)@plt>
    0x220fd14: mov    rdi,r13
    0x220fd17: mov    rsi,QWORD PTR [rsp+0x290]
    0x220fd1f: mov    rdx,QWORD PTR [rsp+0x190]
    0x220fd27: call   1f37af0 <GameCore::Definition::ResolveReferences_SecretSocietyGovernorReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x220fd2c: mov    rdi,r13
    0x220fd2f: mov    rbx,QWORD PTR [rsp+0x120]
    0x220fd37: mov    rsi,rbx
    0x220fd3a: mov    rbp,QWORD PTR [rsp+0x80]
    0x220fd42: mov    rdx,rbp
    0x220fd45: call   1f4ed60 <GameCore::Definition::ResolveReferences_StartBiasFeatureCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fd4a: mov    rdi,r13
    0x220fd4d: mov    rsi,rbx
    0x220fd50: mov    rdx,QWORD PTR [rsp+0x48]
    0x220fd55: call   1f6c3a0 <GameCore::Definition::ResolveReferences_StartBiasFeatureFeatureReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x220fd5a: mov    rdi,r13
    0x220fd5d: mov    rbx,QWORD PTR [rsp+0x128]
    0x220fd65: mov    rsi,rbx
    0x220fd68: mov    rdx,rbp
    0x220fd6b: call   1e72740 <GameCore::Definition::ResolveReferences_StartBiasResourceCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fd70: mov    rdi,r13
    0x220fd73: mov    rsi,rbx
    0x220fd76: mov    rdx,r12
    0x220fd79: call   1ebc580 <GameCore::Definition::ResolveReferences_StartBiasResourceResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x220fd7e: mov    rdi,r13
    0x220fd81: mov    rsi,QWORD PTR [rsp+0x2c0]
    0x220fd89: mov    rdx,rbp
    0x220fd8c: call   1f7cfd0 <GameCore::Definition::ResolveReferences_StartBiasRiverCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fd91: mov    rdi,r13
    0x220fd94: mov    rbx,QWORD PTR [rsp+0x130]
    0x220fd9c: mov    rsi,rbx
    0x220fd9f: mov    rdx,rbp
    0x220fda2: call   1e0a450 <GameCore::Definition::ResolveReferences_StartBiasTerrainCivilizationReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&)@plt>
    0x220fda7: mov    rdi,r13
    0x220fdaa: mov    rsi,rbx
    0x220fdad: mov    rdx,QWORD PTR [rsp+0x40]
    0x220fdb2: call   1ec8930 <GameCore::Definition::ResolveReferences_StartBiasTerrainTerrainReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x220fdb7: mov    rdi,r13
    0x220fdba: mov    rsi,QWORD PTR [rsp+0x2d8]
    0x220fdc2: mov    rbp,QWORD PTR [rsp+0x20]
    0x220fdc7: mov    rdx,rbp
    0x220fdca: call   1ea1260 <GameCore::Definition::ResolveReferences_StartEraEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fdcf: mov    rdi,r13
    0x220fdd2: mov    rbx,QWORD PTR [rsp+0x250]
    0x220fdda: mov    rsi,rbx
    0x220fddd: mov    r12,QWORD PTR [rsp+0x18]
    0x220fde2: mov    rdx,r12
    0x220fde5: call   1f1cfd0 <GameCore::Definition::ResolveReferences_StartingBoostedCivicCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220fdea: mov    rdi,r13
    0x220fded: mov    rsi,rbx
    0x220fdf0: mov    rdx,rbp
    0x220fdf3: call   1f4cad0 <GameCore::Definition::ResolveReferences_StartingBoostedCivicEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fdf8: mov    rdi,r13
    0x220fdfb: mov    rbx,QWORD PTR [rsp+0x258]
    0x220fe03: mov    rsi,rbx
    0x220fe06: mov    rdx,rbp
    0x220fe09: call   1f3b6a0 <GameCore::Definition::ResolveReferences_StartingBoostedTechnologyEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe0e: mov    rdi,r13
    0x220fe11: mov    rsi,rbx
    0x220fe14: mov    rdx,r14
    0x220fe17: call   1e6b650 <GameCore::Definition::ResolveReferences_StartingBoostedTechnologyTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x220fe1c: mov    rdi,r13
    0x220fe1f: mov    rbx,QWORD PTR [rsp+0x78]
    0x220fe24: mov    rsi,rbx
    0x220fe27: mov    rdx,QWORD PTR [rsp+0x50]
    0x220fe2c: call   1f86490 <GameCore::Definition::ResolveReferences_StartingBuildingBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220fe31: mov    rdi,r13
    0x220fe34: mov    rsi,rbx
    0x220fe37: mov    rdx,QWORD PTR [rsp+0xa0]
    0x220fe3f: call   1e6e930 <GameCore::Definition::ResolveReferences_StartingBuildingDifficultyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x220fe44: mov    rdi,r13
    0x220fe47: mov    rsi,rbx
    0x220fe4a: mov    r14,QWORD PTR [rsp+0x30]
    0x220fe4f: mov    rdx,r14
    0x220fe52: call   1e03df0 <GameCore::Definition::ResolveReferences_StartingBuildingDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220fe57: mov    rdi,r13
    0x220fe5a: mov    rsi,rbx
    0x220fe5d: mov    rdx,rbp
    0x220fe60: call   1f3b6c0 <GameCore::Definition::ResolveReferences_StartingBuildingEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe65: mov    rdi,r13
    0x220fe68: mov    rbx,QWORD PTR [rsp+0xb0]
    0x220fe70: mov    rsi,rbx
    0x220fe73: mov    rdx,r12
    0x220fe76: call   1e6db90 <GameCore::Definition::ResolveReferences_StartingCivicCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x220fe7b: mov    rdi,r13
    0x220fe7e: mov    rsi,rbx
    0x220fe81: mov    rdx,rbp
    0x220fe84: call   1fa9ee0 <GameCore::Definition::ResolveReferences_StartingCivicEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe89: mov    rdi,r13
    0x220fe8c: mov    rbx,QWORD PTR [rsp+0xa8]
    0x220fe94: mov    rsi,rbx
    0x220fe97: mov    rdx,rbp
    0x220fe9a: call   1e404d0 <GameCore::Definition::ResolveReferences_StartingGovernmentEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220fe9f: mov    rdi,r13
    0x220fea2: mov    rsi,rbx
    0x220fea5: mov    rdx,QWORD PTR [rsp+0xe0]
    0x220fead: call   1f45870 <GameCore::Definition::ResolveReferences_StartingGovernmentGovernmentReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x220feb2: mov    rdi,r13
    0x220feb5: mov    rbp,QWORD PTR [rsp+0x4e8]
    0x220febd: mov    rsi,rbp
    0x220fec0: mov    r12,QWORD PTR [rsp+0x4e0]
    0x220fec8: mov    rdx,r12
    0x220fecb: call   1f233d0 <GameCore::Definition::ResolveReferences_StrategyConditionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> const&)@plt>
    0x220fed0: mov    rdi,r13
    0x220fed3: mov    rsi,rbp
    0x220fed6: mov    rdx,QWORD PTR [rsp+0x5a8]
    0x220fede: call   1ea8e10 <GameCore::Definition::ResolveReferences_StrategyPriorityCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> const&)@plt>
    0x220fee3: mov    rdi,r13
    0x220fee6: mov    rsi,rbp
    0x220fee9: mov    rdx,QWORD PTR [rsp+0x568]
    0x220fef1: call   1f3d630 <GameCore::Definition::ResolveReferences_StrategyVictoryReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> const&)@plt>
    0x220fef6: mov    rdi,r13
    0x220fef9: mov    rsi,rbp
    0x220fefc: mov    rbx,QWORD PTR [rsp+0x4f0]
    0x220ff04: mov    rdx,rbx
    0x220ff07: call   1f19920 <GameCore::Definition::ResolveReferences_StrategyYieldCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> const&)@plt>
    0x220ff0c: mov    rdi,r13
    0x220ff0f: mov    rsi,rbx
    0x220ff12: mov    rdx,QWORD PTR [rsp+0x70]
    0x220ff17: call   1e76db0 <GameCore::Definition::ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x220ff1c: mov    rdi,r13
    0x220ff1f: mov    rsi,rbx
    0x220ff22: mov    rdx,QWORD PTR [rsp+0x10]
    0x220ff27: call   1ec6cf0 <GameCore::Definition::ResolveReferences_Strategy_YieldPriorityYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x220ff2c: mov    rdi,r13
    0x220ff2f: mov    rsi,r12
    0x220ff32: mov    rdx,rbp
    0x220ff35: call   1f7a460 <GameCore::Definition::ResolveReferences_StrategyConditionStrategyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&)@plt>
    0x220ff3a: mov    rdi,r13
    0x220ff3d: mov    rbx,QWORD PTR [rsp+0x8]
    0x220ff42: mov    rsi,rbx
    0x220ff45: mov    rdx,QWORD PTR [rsp+0xf8]
    0x220ff4d: call   1f2c1f0 <GameCore::Definition::ResolveReferences_TechnologyBoostCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> const&)@plt>
    0x220ff52: mov    rdi,r13
    0x220ff55: mov    rsi,rbx
    0x220ff58: mov    rdx,QWORD PTR [rsp+0x50]
    0x220ff5d: call   1f6c2f0 <GameCore::Definition::ResolveReferences_TechnologyBuildingCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x220ff62: mov    rdi,r13
    0x220ff65: mov    rsi,rbx
    0x220ff68: mov    rdx,r14
    0x220ff6b: call   1e836c0 <GameCore::Definition::ResolveReferences_TechnologyDistrictCollectionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x220ff70: mov    rdi,r13
    0x220ff73: mov    rsi,rbx
    0x220ff76: mov    r14,QWORD PTR [rsp+0x38]
    0x220ff7b: mov    rdx,r14
    0x220ff7e: call   1e67b90 <GameCore::Definition::ResolveReferences_TechnologyEmbarkUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220ff83: mov    rdi,r13
    0x220ff86: mov    rsi,rbx
    0x220ff89: mov    rdx,QWORD PTR [rsp+0x20]
    0x220ff8e: call   1e67b60 <GameCore::Definition::ResolveReferences_TechnologyEraReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&)@plt>
    0x220ff93: mov    rdi,r13
    0x220ff96: mov    rsi,rbx
    0x220ff99: mov    rdx,QWORD PTR [rsp+0x60]
    0x220ff9e: call   1f77730 <GameCore::Definition::ResolveReferences_TechnologyImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x220ffa3: mov    rdi,r13
    0x220ffa6: mov    rsi,rbx
    0x220ffa9: mov    rdx,QWORD PTR [rsp+0x88]
    0x220ffb1: call   1e50b00 <GameCore::Definition::ResolveReferences_TechnologyImprovementTourismCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> const&)@plt>
    0x220ffb6: mov    rdi,r13
    0x220ffb9: mov    rsi,rbx
    0x220ffbc: mov    rdx,r14
    0x220ffbf: call   1eeabc0 <GameCore::Definition::ResolveReferences_TechnologyMandatoryObsoleteTechCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220ffc4: mov    rdi,r13
    0x220ffc7: mov    rsi,rbx
    0x220ffca: mov    rdx,r14
    0x220ffcd: call   1ecf460 <GameCore::Definition::ResolveReferences_TechnologyObsoleteTechCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x220ffd2: mov    rdi,r13
    0x220ffd5: mov    rsi,rbx
    0x220ffd8: mov    rdx,QWORD PTR [rsp+0x90]
    0x220ffe0: call   1f52060 <GameCore::Definition::ResolveReferences_TechnologyPolicyCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x220ffe5: mov    rdi,r13
    0x220ffe8: mov    rsi,rbx
    0x220ffeb: mov    rbp,QWORD PTR [rsp+0x4f8]
    0x220fff3: mov    rdx,rbp
    0x220fff6: call   1f83100 <GameCore::Definition::ResolveReferences_TechnologyPrereqTechCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> const&)@plt>
    0x220fffb: mov    rdi,r13
    0x220fffe: mov    rsi,rbx
    0x2210001: mov    rdx,QWORD PTR [rsp+0x98]
    0x2210009: call   1e5bce0 <GameCore::Definition::ResolveReferences_TechnologyProjectCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x221000e: mov    rdi,r13
    0x2210011: mov    rsi,rbx
    0x2210014: mov    rdx,r14
    0x2210017: call   1f1a600 <GameCore::Definition::ResolveReferences_TechnologyUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x221001c: mov    rdi,r13
    0x221001f: mov    rsi,rbp
    0x2210022: mov    rdx,rbx
    0x2210025: call   1f9cc70 <GameCore::Definition::ResolveReferences_TechnologyPrereqPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x221002a: mov    rdi,r13
    0x221002d: mov    rsi,rbp
    0x2210030: mov    rdx,rbx
    0x2210033: call   1f0ee30 <GameCore::Definition::ResolveReferences_TechnologyPrereqTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210038: mov    rdi,r13
    0x221003b: mov    rsi,QWORD PTR [rsp+0x5a0]
    0x2210043: mov    rdx,rbx
    0x2210046: mov    r12,rbx
    0x2210049: call   1fa92c0 <GameCore::Definition::ResolveReferences_TechnologyRandomCostTechnologyReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x221004e: mov    rdi,r13
    0x2210051: mov    rbx,QWORD PTR [rsp+0x40]
    0x2210056: mov    rsi,rbx
    0x2210059: mov    rdx,QWORD PTR [rsp+0x108]
    0x2210061: call   1f89cd0 <GameCore::Definition::ResolveReferences_TerrainImprovementAdjacentTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> const&)@plt>
    0x2210066: mov    rdi,r13
    0x2210069: mov    rsi,rbx
    0x221006c: mov    rdx,QWORD PTR [rsp+0x1f0]
    0x2210074: call   1f046a0 <GameCore::Definition::ResolveReferences_TerrainImprovementCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> const&)@plt>
    0x2210079: mov    rdi,r13
    0x221007c: mov    rsi,rbx
    0x221007f: mov    rdx,QWORD PTR [rsp+0x130]
    0x2210087: call   1eae6b0 <GameCore::Definition::ResolveReferences_TerrainStartBiasTerrainCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> const&)@plt>
    0x221008c: mov    rdi,r13
    0x221008f: mov    rsi,rbx
    0x2210092: mov    rbp,QWORD PTR [rsp+0x500]
    0x221009a: mov    rdx,rbp
    0x221009d: call   1f32900 <GameCore::Definition::ResolveReferences_TerrainTerrainClasses(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> const&)@plt>
    0x22100a2: mov    rdi,r13
    0x22100a5: mov    rsi,rbx
    0x22100a8: mov    rdx,QWORD PTR [rsp+0x28]
    0x22100ad: call   1e3d630 <GameCore::Definition::ResolveReferences_TerrainValidResources(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x22100b2: mov    rdi,r13
    0x22100b5: mov    rsi,QWORD PTR [rsp+0x518]
    0x22100bd: mov    rdx,QWORD PTR [rsp+0x10]
    0x22100c2: call   1f94570 <GameCore::Definition::ResolveReferences_Terrain_YieldChangeYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x22100c7: mov    rdi,r13
    0x22100ca: mov    rsi,rbp
    0x22100cd: mov    rdx,rbx
    0x22100d0: call   1f491d0 <GameCore::Definition::ResolveReferences_TerrainClassTerrains(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&)@plt>
    0x22100d5: mov    rdi,r13
    0x22100d8: mov    rsi,QWORD PTR [rsp+0x58]
    0x22100dd: mov    rdx,QWORD PTR [rsp+0x598]
    0x22100e5: call   1ed4cb0 <GameCore::Definition::ResolveReferences_TraitModifierCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> const&)@plt>
    0x22100ea: mov    rdi,r13
    0x22100ed: mov    rbx,QWORD PTR [rsp+0x288]
    0x22100f5: mov    rsi,rbx
    0x22100f8: mov    rdx,QWORD PTR [rsp+0x578]
    0x2210100: call   1f2b810 <GameCore::Definition::ResolveReferences_TriggeredBehaviorTreeEventReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> const&)@plt>
    0x2210105: mov    rdi,r13
    0x2210108: mov    rsi,rbx
    0x221010b: mov    rdx,QWORD PTR [rsp+0x2d0]
    0x2210113: call   1f2a1c0 <GameCore::Definition::ResolveReferences_TriggeredBehaviorTreeTreeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> const&)@plt>
    0x2210118: mov    rdi,r13
    0x221011b: mov    rbp,QWORD PTR [rsp+0x510]
    0x2210123: mov    rsi,rbp
    0x2210126: mov    rbx,QWORD PTR [rsp+0x508]
    0x221012e: mov    rdx,rbx
    0x2210131: call   1e34c40 <GameCore::Definition::ResolveReferences_TurnPhaseActiveSegment(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> const&)@plt>
    0x2210136: mov    rdi,r13
    0x2210139: mov    rsi,rbp
    0x221013c: mov    rdx,rbx
    0x221013f: call   1f70710 <GameCore::Definition::ResolveReferences_TurnPhaseInactiveSegment(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> const&)@plt>
    0x2210144: mov    rdi,r13
    0x2210147: mov    rbx,r14
    0x221014a: mov    rsi,rbx
    0x221014d: mov    rdx,QWORD PTR [rsp+0x268]
    0x2210155: call   1ec01d0 <GameCore::Definition::ResolveReferences_UnitAiInfoCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> const&)@plt>
    0x221015a: mov    rdi,r13
    0x221015d: mov    rsi,rbx
    0x2210160: mov    rax,QWORD PTR [rsp+0x138]
    0x2210168: mov    rdx,rax
    0x221016b: call   1e304d0 <GameCore::Definition::ResolveReferences_UnitBaseUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> const&)@plt>
    0x2210170: mov    rdi,r13
    0x2210173: mov    rsi,rbx
    0x2210176: mov    rdx,QWORD PTR [rsp+0xc8]
    0x221017e: call   1f51da0 <GameCore::Definition::ResolveReferences_UnitBonusMinorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> const&)@plt>
    0x2210183: mov    rdi,r13
    0x2210186: mov    rsi,rbx
    0x2210189: mov    rdx,QWORD PTR [rsp+0x270]
    0x2210191: call   1ecc8a0 <GameCore::Definition::ResolveReferences_UnitCaptureCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> const&)@plt>
    0x2210196: mov    rdi,r13
    0x2210199: mov    rsi,rbx
    0x221019c: mov    rdx,QWORD PTR [rsp+0x118]
    0x22101a4: call   1e79180 <GameCore::Definition::ResolveReferences_UnitMajorStartingUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> const&)@plt>
    0x22101a9: mov    rdi,r13
    0x22101ac: mov    rsi,rbx
    0x22101af: mov    rbp,QWORD PTR [rsp+0x18]
    0x22101b4: mov    rdx,rbp
    0x22101b7: call   1fabb70 <GameCore::Definition::ResolveReferences_UnitMandatoryObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x22101bc: mov    rdi,r13
    0x22101bf: mov    rsi,rbx
    0x22101c2: mov    r14,r12
    0x22101c5: mov    rdx,r14
    0x22101c8: call   1e57de0 <GameCore::Definition::ResolveReferences_UnitMandatoryObsoleteTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x22101cd: mov    rdi,r13
    0x22101d0: mov    rsi,rbx
    0x22101d3: mov    rdx,rbp
    0x22101d6: call   1e0f2a0 <GameCore::Definition::ResolveReferences_UnitObsoleteCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x22101db: mov    rdi,r13
    0x22101de: mov    rsi,rbx
    0x22101e1: mov    rdx,r14
    0x22101e4: call   1f4c810 <GameCore::Definition::ResolveReferences_UnitObsoleteTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x22101e9: mov    rdi,r13
    0x22101ec: mov    rsi,rbx
    0x22101ef: mov    r12,QWORD PTR [rsp+0x50]
    0x22101f4: mov    rdx,r12
    0x22101f7: call   1e8ce70 <GameCore::Definition::ResolveReferences_UnitPrereqBuildingCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x22101fc: mov    rdi,r13
    0x22101ff: mov    rsi,rbx
    0x2210202: mov    rdx,rbp
    0x2210205: call   1e113d0 <GameCore::Definition::ResolveReferences_UnitPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x221020a: mov    rdi,r13
    0x221020d: mov    rsi,rbx
    0x2210210: mov    rdx,QWORD PTR [rsp+0x30]
    0x2210215: call   1f09d40 <GameCore::Definition::ResolveReferences_UnitPrereqDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x221021a: mov    rdi,r13
    0x221021d: mov    rsi,rbx
    0x2210220: mov    rdx,r14
    0x2210223: call   1e14660 <GameCore::Definition::ResolveReferences_UnitPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210228: mov    rdi,r13
    0x221022b: mov    rsi,rbx
    0x221022e: mov    rdx,QWORD PTR [rsp+0x2b8]
    0x2210236: call   1e9cb20 <GameCore::Definition::ResolveReferences_UnitPromotionClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x221023b: mov    rdi,r13
    0x221023e: mov    rsi,rbx
    0x2210241: mov    rdx,QWORD PTR [rsp+0x70]
    0x2210246: call   1f1cb10 <GameCore::Definition::ResolveReferences_UnitPseudoYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&)@plt>
    0x221024b: mov    rdi,r13
    0x221024e: mov    rsi,rbx
    0x2210251: mov    rbp,QWORD PTR [rsp+0x280]
    0x2210259: mov    rdx,rbp
    0x221025c: call   1e4bda0 <GameCore::Definition::ResolveReferences_UnitReplacedByCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> const&)@plt>
    0x2210261: mov    rdi,r13
    0x2210264: mov    rsi,rbx
    0x2210267: mov    rdx,rbp
    0x221026a: call   1ec4190 <GameCore::Definition::ResolveReferences_UnitReplacesCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> const&)@plt>
    0x221026f: mov    rdi,r13
    0x2210272: mov    rsi,rbx
    0x2210275: mov    rbp,QWORD PTR [rsp+0x28]
    0x221027a: mov    rdx,rbp
    0x221027d: call   1f2f600 <GameCore::Definition::ResolveReferences_UnitStrategicResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x2210282: mov    rdi,r13
    0x2210285: mov    rsi,rbx
    0x2210288: mov    rdx,QWORD PTR [rsp+0x58]
    0x221028d: call   1fac670 <GameCore::Definition::ResolveReferences_UnitTraitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> const&)@plt>
    0x2210292: mov    rdi,r13
    0x2210295: mov    rsi,rbx
    0x2210298: mov    rdx,QWORD PTR [rsp+0x138]
    0x22102a0: call   1f97620 <GameCore::Definition::ResolveReferences_UnitUpgradeUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> const&)@plt>
    0x22102a5: mov    rdi,r13
    0x22102a8: mov    rsi,rbx
    0x22102ab: mov    r14,rbx
    0x22102ae: mov    rdx,QWORD PTR [rsp+0x10]
    0x22102b3: call   1eae2b0 <GameCore::Definition::ResolveReferences_UnitYieldReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x22102b8: mov    rdi,r13
    0x22102bb: mov    rbx,QWORD PTR [rsp+0x560]
    0x22102c3: mov    rsi,rbx
    0x22102c6: mov    rdx,r12
    0x22102c9: call   1fa1750 <GameCore::Definition::ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x22102ce: mov    rdi,r13
    0x22102d1: mov    rsi,rbx
    0x22102d4: mov    r12,r14
    0x22102d7: mov    rdx,r12
    0x22102da: call   1fa1f30 <GameCore::Definition::ResolveReferences_Unit_BuildingPrereqUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x22102df: mov    rdi,r13
    0x22102e2: mov    rsi,QWORD PTR [rsp+0x590]
    0x22102ea: mov    rdx,rbp
    0x22102ed: call   1f53a20 <GameCore::Definition::ResolveReferences_Unit_XP2ResourceReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&)@plt>
    0x22102f2: mov    rdi,r13
    0x22102f5: mov    rsi,QWORD PTR [rsp+0x588]
    0x22102fd: mov    rdx,QWORD PTR [rsp+0x580]
    0x2210305: call   1eb0fc0 <GameCore::Definition::ResolveReferences_UnitAbilityUnitAbilityModifierCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> const&)@plt>
    0x221030a: mov    rdi,r13
    0x221030d: mov    rsi,QWORD PTR [rsp+0x268]
    0x2210315: mov    rdx,QWORD PTR [rsp+0x570]
    0x221031d: call   1e86e90 <GameCore::Definition::ResolveReferences_UnitAiInfoUnitAiTypeReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> const&)@plt>
    0x2210322: mov    rdi,r13
    0x2210325: mov    rsi,QWORD PTR [rsp+0x270]
    0x221032d: mov    rdx,r12
    0x2210330: call   1eae290 <GameCore::Definition::ResolveReferences_UnitCaptureBecomeUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210335: mov    rdi,r13
    0x2210338: mov    rbx,QWORD PTR [rsp+0x2a8]
    0x2210340: mov    rsi,rbx
    0x2210343: mov    r14,QWORD PTR [rsp+0x18]
    0x2210348: mov    rdx,r14
    0x221034b: call   1e7e170 <GameCore::Definition::ResolveReferences_UnitCommandPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2210350: mov    rdi,r13
    0x2210353: mov    rsi,rbx
    0x2210356: mov    rbx,QWORD PTR [rsp+0x8]
    0x221035b: mov    rdx,rbx
    0x221035e: call   1f9ab60 <GameCore::Definition::ResolveReferences_UnitCommandPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210363: mov    rdi,r13
    0x2210366: mov    rbp,QWORD PTR [rsp+0x558]
    0x221036e: mov    rsi,rbp
    0x2210371: mov    rdx,r14
    0x2210374: call   1ec46a0 <GameCore::Definition::ResolveReferences_UnitOperationPrereqCivicReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2210379: mov    rdi,r13
    0x221037c: mov    rsi,rbp
    0x221037f: mov    rdx,rbx
    0x2210382: call   1eae020 <GameCore::Definition::ResolveReferences_UnitOperationPrereqTechReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2210387: mov    rdi,r13
    0x221038a: mov    rsi,rbp
    0x221038d: mov    rdx,QWORD PTR [rsp+0x30]
    0x2210392: call   1fafa50 <GameCore::Definition::ResolveReferences_UnitOperationTargetDistrictReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2210397: mov    rdi,r13
    0x221039a: mov    rbp,QWORD PTR [rsp+0x2b0]
    0x22103a2: mov    rsi,rbp
    0x22103a5: mov    r14,QWORD PTR [rsp+0x550]
    0x22103ad: mov    rdx,r14
    0x22103b0: call   1eb4fe0 <GameCore::Definition::ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> const&)@plt>
    0x22103b5: mov    rdi,r13
    0x22103b8: mov    rsi,rbp
    0x22103bb: mov    rbx,QWORD PTR [rsp+0x2b8]
    0x22103c3: mov    rdx,rbx
    0x22103c6: call   1e48e00 <GameCore::Definition::ResolveReferences_UnitPromotionPromotionClassReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x22103cb: mov    rdi,r13
    0x22103ce: mov    rsi,rbx
    0x22103d1: mov    rdx,rbp
    0x22103d4: call   1f21490 <GameCore::Definition::ResolveReferences_UnitPromotionClassPromotionCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&)@plt>
    0x22103d9: mov    rdi,r13
    0x22103dc: mov    rsi,rbx
    0x22103df: mov    rdx,r12
    0x22103e2: call   1f9eac0 <GameCore::Definition::ResolveReferences_UnitPromotionClassUnitCollection(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x22103e7: mov    rdi,r13
    0x22103ea: mov    rsi,r14
    0x22103ed: mov    rbx,QWORD PTR [rsp+0x2b0]
    0x22103f5: mov    rdx,rbx
    0x22103f8: call   1f8a2a0 <GameCore::Definition::ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&)@plt>
    0x22103fd: mov    rdi,r13
    0x2210400: mov    rsi,r14
    0x2210403: mov    rdx,rbx
    0x2210406: call   1fa3170 <GameCore::Definition::ResolveReferences_UnitPromotionPrereqUnitPromotionReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&)@plt>
    0x221040b: mov    rdi,r13
    0x221040e: mov    rbx,QWORD PTR [rsp+0x280]
    0x2210416: mov    rsi,rbx
    0x2210419: mov    rdx,r12
    0x221041c: call   1e69eb0 <GameCore::Definition::ResolveReferences_UnitReplaceBaseUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210421: mov    rdi,r13
    0x2210424: mov    rsi,rbx
    0x2210427: mov    rdx,r12
    0x221042a: call   1e5ec10 <GameCore::Definition::ResolveReferences_UnitReplaceReplacementUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x221042f: mov    rdi,r13
    0x2210432: mov    rbx,QWORD PTR [rsp+0x138]
    0x221043a: mov    rsi,rbx
    0x221043d: mov    rdx,r12
    0x2210440: call   1f37800 <GameCore::Definition::ResolveReferences_UnitUpgradeUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210445: mov    rdi,r13
    0x2210448: mov    rsi,rbx
    0x221044b: mov    rdx,r12
    0x221044e: mov    rbx,r12
    0x2210451: call   1f90800 <GameCore::Definition::ResolveReferences_UnitUpgradeUpgradeUnitReference(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2210456: mov    rdi,r13
    0x2210459: mov    rbp,QWORD PTR [rsp+0x10]
    0x221045e: mov    rsi,rbp
    0x2210461: mov    r14,QWORD PTR [rsp+0x348]
    0x2210469: mov    rdx,r14
    0x221046c: call   1e58f30 <GameCore::Definition::ResolveReferences_YieldFeatureChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> const&)@plt>
    0x2210471: mov    rdi,r13
    0x2210474: mov    rsi,rbp
    0x2210477: mov    r12,QWORD PTR [rsp+0x1a8]
    0x221047f: mov    rdx,r12
    0x2210482: call   1e99250 <GameCore::Definition::ResolveReferences_YieldImprovementChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> const&)@plt>
    0x2210487: mov    rdi,r13
    0x221048a: mov    rsi,rbp
    0x221048d: mov    rdx,QWORD PTR [rsp+0x230]
    0x2210495: call   1e117a0 <GameCore::Definition::ResolveReferences_YieldResourceChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> const&)@plt>
    0x221049a: mov    rdi,r13
    0x221049d: mov    rsi,rbp
    0x22104a0: mov    r13,QWORD PTR [rsp+0x518]
    0x22104a8: mov    rdx,r13
    0x22104ab: call   1ef18f0 <GameCore::Definition::ResolveReferences_YieldTerrainChange_Refs(Database::IDatabaseConnection1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> const&)@plt>
    0x22104b0: lea    rbp,[rsp+0xa20]
    0x22104b8: mov    rdi,rbp
    0x22104bb: mov    rsi,r15
    0x22104be: call   1f05980 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Adjacency_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>&)@plt>
    0x22104c3: mov    rdi,rbp
    0x22104c6: mov    rsi,QWORD PTR [rsp+0x2a0]
    0x22104ce: call   1e73d30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Adjacent_AppealYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>&)@plt>
    0x22104d3: mov    rdi,rbp
    0x22104d6: mov    rsi,QWORD PTR [rsp+0xb8]
    0x22104de: call   1ec1ab0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>&)@plt>
    0x22104e3: mov    rdi,rbp
    0x22104e6: mov    rsi,QWORD PTR [rsp+0x298]
    0x22104ee: call   1e4fa50 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaPreferredLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>&)@plt>
    0x22104f3: mov    rdi,rbp
    0x22104f6: mov    rsi,QWORD PTR [rsp+0x2c8]
    0x22104fe: call   1e49730 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaTagCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>&)@plt>
    0x2210503: mov    rdi,rbp
    0x2210506: mov    rsi,QWORD PTR [rsp+0xa18]
    0x221050e: call   1f28570 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AgendaTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>&)@plt>
    0x2210513: mov    rdi,rbp
    0x2210516: mov    rsi,QWORD PTR [rsp+0x538]
    0x221051e: call   1f87e60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiBuildSpecializationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>&)@plt>
    0x2210523: mov    rdi,rbp
    0x2210526: mov    rsi,QWORD PTR [rsp+0x578]
    0x221052e: call   1f77550 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>&)@plt>
    0x2210533: mov    rdi,rbp
    0x2210536: mov    rsi,QWORD PTR [rsp+0x530]
    0x221053e: call   1eb9460 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiListCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&)@plt>
    0x2210543: mov    rdi,rbp
    0x2210546: mov    rsi,QWORD PTR [rsp+0xa10]
    0x221054e: call   1e91110 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiOperationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>&)@plt>
    0x2210553: mov    rdi,rbp
    0x2210556: mov    rsi,QWORD PTR [rsp+0xa08]
    0x221055e: call   1ec96b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AiScoutUseCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>&)@plt>
    0x2210563: mov    rdi,rbp
    0x2210566: mov    rsi,QWORD PTR [rsp+0x148]
    0x221056e: call   1f539f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>&)@plt>
    0x2210573: mov    rdi,rbp
    0x2210576: mov    rsi,QWORD PTR [rsp+0xa00]
    0x221057e: call   1e8c880 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AllianceEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>&)@plt>
    0x2210583: mov    rdi,rbp
    0x2210586: mov    rsi,QWORD PTR [rsp+0x9f8]
    0x221058e: call   1eb31a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AllowedMoveCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>&)@plt>
    0x2210593: mov    rdi,rbp
    0x2210596: mov    rsi,QWORD PTR [rsp+0x6f0]
    0x221059e: call   1f97f70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::AppealHousingChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>&)@plt>
    0x22105a3: mov    rdi,rbp
    0x22105a6: mov    rsi,QWORD PTR [rsp+0x528]
    0x22105ae: call   1e38070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianAttackForceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>&)@plt>
    0x22105b3: mov    rdi,rbp
    0x22105b6: mov    rsi,QWORD PTR [rsp+0x520]
    0x22105be: call   1ed2a80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>&)@plt>
    0x22105c3: mov    rdi,rbp
    0x22105c6: mov    rsi,QWORD PTR [rsp+0x9f0]
    0x22105ce: call   1f2d850 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>&)@plt>
    0x22105d3: mov    rdi,rbp
    0x22105d6: mov    rsi,QWORD PTR [rsp+0x6e8]
    0x22105de: call   1fb7070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>&)@plt>
    0x22105e3: mov    rdi,rbp
    0x22105e6: mov    rsi,QWORD PTR [rsp+0x540]
    0x22105ee: call   1f2cb10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>&)@plt>
    0x22105f3: mov    rdi,rbp
    0x22105f6: mov    rsi,QWORD PTR [rsp+0x9e8]
    0x22105fe: call   1f250a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>&)@plt>
    0x2210603: mov    rdi,rbp
    0x2210606: mov    rsi,QWORD PTR [rsp+0x9e0]
    0x221060e: call   1f89270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribeForceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>&)@plt>
    0x2210613: mov    rdi,rbp
    0x2210616: mov    rsi,QWORD PTR [rsp+0x548]
    0x221061e: call   1f76210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BarbarianTribeNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>&)@plt>
    0x2210623: mov    rdi,rbp
    0x2210626: mov    rsi,QWORD PTR [rsp+0x2d0]
    0x221062e: call   1f1a0d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>&)@plt>
    0x2210633: mov    rdi,rbp
    0x2210636: mov    rsi,QWORD PTR [rsp+0x6e0]
    0x221063e: call   1f50200 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BeliefCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>&)@plt>
    0x2210643: mov    rdi,rbp
    0x2210646: mov    rsi,QWORD PTR [rsp+0x6d8]
    0x221064e: call   1f63fc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BeliefClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>&)@plt>
    0x2210653: mov    rdi,rbp
    0x2210656: mov    rsi,QWORD PTR [rsp+0xc8]
    0x221065e: call   1f938f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BonusMinorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>&)@plt>
    0x2210663: mov    rdi,rbp
    0x2210666: mov    rsi,QWORD PTR [rsp+0xf8]
    0x221066e: call   1ea9bc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BoostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>&)@plt>
    0x2210673: mov    rdi,rbp
    0x2210676: mov    rsi,QWORD PTR [rsp+0x6d0]
    0x221067e: call   1f64ae0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BoostHandlerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>&)@plt>
    0x2210683: mov    rdi,rbp
    0x2210686: mov    rsi,QWORD PTR [rsp+0x278]
    0x221068e: call   1f6a040 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BoostNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>&)@plt>
    0x2210693: mov    rdi,rbp
    0x2210696: mov    rsi,QWORD PTR [rsp+0x50]
    0x221069b: call   1f2a130 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>&)@plt>
    0x22106a0: mov    rdi,rbp
    0x22106a3: mov    rsi,QWORD PTR [rsp+0x9d8]
    0x22106ab: call   1e91a80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>&)@plt>
    0x22106b0: mov    rdi,rbp
    0x22106b3: mov    rsi,QWORD PTR [rsp+0x248]
    0x22106bb: call   1f3d480 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>&)@plt>
    0x22106c0: mov    rdi,rbp
    0x22106c3: mov    rsi,QWORD PTR [rsp+0x240]
    0x22106cb: call   1e99770 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>&)@plt>
    0x22106d0: mov    rdi,rbp
    0x22106d3: mov    rsi,QWORD PTR [rsp+0x238]
    0x22106db: call   1f78db0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>&)@plt>
    0x22106e0: mov    rdi,rbp
    0x22106e3: mov    rsi,QWORD PTR [rsp+0x458]
    0x22106eb: call   1ee8ff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>&)@plt>
    0x22106f0: mov    rdi,rbp
    0x22106f3: mov    rsi,QWORD PTR [rsp+0x6c8]
    0x22106fb: call   1f67880 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_TourismBomb_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>&)@plt>
    0x2210700: mov    rdi,rbp
    0x2210703: mov    rsi,QWORD PTR [rsp+0x450]
    0x221070b: call   1e551d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>&)@plt>
    0x2210710: mov    rdi,rbp
    0x2210713: mov    rsi,QWORD PTR [rsp+0x448]
    0x221071b: call   1f90850 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>&)@plt>
    0x2210720: mov    rdi,rbp
    0x2210723: mov    rsi,QWORD PTR [rsp+0x6b0]
    0x221072b: call   1e269b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>&)@plt>
    0x2210730: mov    rdi,rbp
    0x2210733: mov    rsi,QWORD PTR [rsp+0x220]
    0x221073b: call   1f5ece0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>&)@plt>
    0x2210740: mov    rdi,rbp
    0x2210743: mov    rsi,QWORD PTR [rsp+0x6c0]
    0x221074b: call   1f59350 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Building_YieldPerEraCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>&)@plt>
    0x2210750: mov    rdi,rbp
    0x2210753: mov    rsi,QWORD PTR [rsp+0x6b8]
    0x221075b: call   1e31840 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>&)@plt>
    0x2210760: mov    rdi,rbp
    0x2210763: mov    rsi,QWORD PTR [rsp+0x440]
    0x221076b: call   1e7d3f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>&)@plt>
    0x2210770: mov    rdi,rbp
    0x2210773: mov    rsi,QWORD PTR [rsp+0x218]
    0x221077b: call   1f97b00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::BuildingReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>&)@plt>
    0x2210780: mov    rdi,rbp
    0x2210783: mov    rsi,QWORD PTR [rsp+0x9d0]
    0x221078b: call   1f38560 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CalendarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>&)@plt>
    0x2210790: mov    rdi,rbp
    0x2210793: mov    rsi,QWORD PTR [rsp+0x9c8]
    0x221079b: call   1f1d010 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CityEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>&)@plt>
    0x22107a0: mov    rdi,rbp
    0x22107a3: mov    rsi,QWORD PTR [rsp+0x6a8]
    0x22107ab: call   1ecb440 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CityNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>&)@plt>
    0x22107b0: mov    rdi,rbp
    0x22107b3: mov    rsi,QWORD PTR [rsp+0x18]
    0x22107b8: call   1eb0280 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>&)@plt>
    0x22107bd: mov    rdi,rbp
    0x22107c0: mov    rsi,QWORD PTR [rsp+0x9c0]
    0x22107c8: call   1e98a40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Civic_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>&)@plt>
    0x22107cd: mov    rdi,rbp
    0x22107d0: mov    rsi,QWORD PTR [rsp+0x3d0]
    0x22107d8: call   1eb1860 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivicPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>&)@plt>
    0x22107dd: mov    rdi,rbp
    0x22107e0: mov    rsi,QWORD PTR [rsp+0x6a0]
    0x22107e8: call   1f95210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivicRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>&)@plt>
    0x22107ed: mov    rdi,rbp
    0x22107f0: mov    rsi,QWORD PTR [rsp+0x80]
    0x22107f8: call   1f40120 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>&)@plt>
    0x22107fd: mov    rdi,rbp
    0x2210800: mov    rsi,QWORD PTR [rsp+0x698]
    0x2210808: call   1f7a6b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationCitizenNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>&)@plt>
    0x221080d: mov    rdi,rbp
    0x2210810: mov    rsi,QWORD PTR [rsp+0x9b8]
    0x2210818: call   1e41b60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationLeaderCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>&)@plt>
    0x221081d: mov    rdi,rbp
    0x2210820: mov    rsi,QWORD PTR [rsp+0xd8]
    0x2210828: call   1f20ff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>&)@plt>
    0x221082d: mov    rdi,rbp
    0x2210830: mov    rsi,QWORD PTR [rsp+0x9b0]
    0x2210838: call   1dff430 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CivilizationTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>&)@plt>
    0x221083d: mov    rdi,rbp
    0x2210840: mov    rsi,QWORD PTR [rsp+0x9a8]
    0x2210848: call   1e043b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CoastalLowlandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>&)@plt>
    0x221084d: mov    rdi,rbp
    0x2210850: mov    rsi,QWORD PTR [rsp+0x690]
    0x2210858: call   1f7a7f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CommemorationModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>&)@plt>
    0x221085d: mov    rdi,rbp
    0x2210860: mov    rsi,QWORD PTR [rsp+0x1c0]
    0x2210868: call   1fa0240 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CommemorationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>&)@plt>
    0x221086d: mov    rdi,rbp
    0x2210870: mov    rsi,QWORD PTR [rsp+0x688]
    0x2210878: call   1f14dd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ComplimentModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>&)@plt>
    0x221087d: mov    rdi,rbp
    0x2210880: mov    rsi,QWORD PTR [rsp+0xf0]
    0x2210888: call   1e1a430 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CongressAiChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>&)@plt>
    0x221088d: mov    rdi,rbp
    0x2210890: mov    rsi,QWORD PTR [rsp+0x9a0]
    0x2210898: call   1eee750 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ContinentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>&)@plt>
    0x221089d: mov    rdi,rbp
    0x22108a0: mov    rsi,QWORD PTR [rsp+0x998]
    0x22108a8: call   1e45db0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::CorporationNameCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>&)@plt>
    0x22108ad: mov    rdi,rbp
    0x22108b0: mov    rsi,QWORD PTR [rsp+0x990]
    0x22108b8: call   1e15ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DealItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>&)@plt>
    0x22108bd: mov    rdi,rbp
    0x22108c0: mov    rsi,QWORD PTR [rsp+0x988]
    0x22108c8: call   1ee6500 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DefeatCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>&)@plt>
    0x22108cd: mov    rdi,rbp
    0x22108d0: mov    rsi,QWORD PTR [rsp+0x980]
    0x22108d8: call   1f36ab0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DeforestationEffectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>&)@plt>
    0x22108dd: mov    rdi,rbp
    0x22108e0: mov    rsi,QWORD PTR [rsp+0x978]
    0x22108e8: call   1e76010 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DeforestationLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>&)@plt>
    0x22108ed: mov    rdi,rbp
    0x22108f0: mov    rsi,QWORD PTR [rsp+0xa0]
    0x22108f8: call   1f4afb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DifficultyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>&)@plt>
    0x22108fd: mov    rdi,rbp
    0x2210900: mov    rsi,QWORD PTR [rsp+0x1c8]
    0x2210908: call   1e98b40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticActionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>&)@plt>
    0x221090d: mov    rdi,rbp
    0x2210910: mov    rsi,QWORD PTR [rsp+0x3c8]
    0x2210918: call   1ee3810 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticAction_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>&)@plt>
    0x221091d: mov    rdi,rbp
    0x2210920: mov    rsi,QWORD PTR [rsp+0x970]
    0x2210928: call   1fa1bf0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticAction_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>&)@plt>
    0x221092d: mov    rdi,rbp
    0x2210930: mov    rsi,QWORD PTR [rsp+0x1d0]
    0x2210938: call   1f81860 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStartStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>&)@plt>
    0x221093d: mov    rdi,rbp
    0x2210940: mov    rsi,QWORD PTR [rsp+0x378]
    0x2210948: call   1f24340 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStateCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>&)@plt>
    0x221094d: mov    rdi,rbp
    0x2210950: mov    rsi,QWORD PTR [rsp+0x3c0]
    0x2210958: call   1f900a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStateActionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>&)@plt>
    0x221095d: mov    rdi,rbp
    0x2210960: mov    rsi,QWORD PTR [rsp+0x3b8]
    0x2210968: call   1e278f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticStateTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>&)@plt>
    0x221096d: mov    rdi,rbp
    0x2210970: mov    rsi,QWORD PTR [rsp+0x3a8]
    0x2210978: call   1f8ab10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticTriggerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>&)@plt>
    0x221097d: mov    rdi,rbp
    0x2210980: mov    rsi,QWORD PTR [rsp+0x3b0]
    0x2210988: call   1ed3ec0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>&)@plt>
    0x221098d: mov    rdi,rbp
    0x2210990: mov    rsi,QWORD PTR [rsp+0x680]
    0x2210998: call   1e95990 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>&)@plt>
    0x221099d: mov    rdi,rbp
    0x22109a0: mov    rsi,QWORD PTR [rsp+0x3a0]
    0x22109a8: call   1f88e30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>&)@plt>
    0x22109ad: mov    rdi,rbp
    0x22109b0: mov    rsi,QWORD PTR [rsp+0x678]
    0x22109b8: call   1e59620 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>&)@plt>
    0x22109bd: mov    rdi,rbp
    0x22109c0: mov    rsi,QWORD PTR [rsp+0xe8]
    0x22109c8: call   1f0ce60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DiscussionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>&)@plt>
    0x22109cd: mov    rdi,rbp
    0x22109d0: mov    rsi,QWORD PTR [rsp+0x30]
    0x22109d5: call   1e69be0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DistrictCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&)@plt>
    0x22109da: mov    rdi,rbp
    0x22109dd: mov    rsi,QWORD PTR [rsp+0x318]
    0x22109e5: call   1ea3200 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>&)@plt>
    0x22109ea: mov    rdi,rbp
    0x22109ed: mov    rsi,QWORD PTR [rsp+0x968]
    0x22109f5: call   1ef2370 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_BuildChargeProductionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>&)@plt>
    0x22109fa: mov    rdi,rbp
    0x22109fd: mov    rsi,QWORD PTR [rsp+0x178]
    0x2210a05: call   1e8d080 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&)@plt>
    0x2210a0a: mov    rdi,rbp
    0x2210a0d: mov    rsi,QWORD PTR [rsp+0x170]
    0x2210a15: call   1f9fbc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_CitizenYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>&)@plt>
    0x2210a1a: mov    rdi,rbp
    0x2210a1d: mov    rsi,QWORD PTR [rsp+0x168]
    0x2210a25: call   1e4bdd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>&)@plt>
    0x2210a2a: mov    rdi,rbp
    0x2210a2d: mov    rsi,QWORD PTR [rsp+0x160]
    0x2210a35: call   1e18470 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>&)@plt>
    0x2210a3a: mov    rdi,rbp
    0x2210a3d: mov    rsi,QWORD PTR [rsp+0x960]
    0x2210a45: call   1e49af0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::District_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>&)@plt>
    0x2210a4a: mov    rdi,rbp
    0x2210a4d: mov    rsi,QWORD PTR [rsp+0x158]
    0x2210a55: call   1e197f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::DistrictReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>&)@plt>
    0x2210a5a: mov    rdi,rbp
    0x2210a5d: mov    rsi,QWORD PTR [rsp+0x150]
    0x2210a65: call   1f15990 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyAllianceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>&)@plt>
    0x2210a6a: mov    rdi,rbp
    0x2210a6d: mov    rsi,QWORD PTR [rsp+0x310]
    0x2210a75: call   1e02bc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyAlliance_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>&)@plt>
    0x2210a7a: mov    rdi,rbp
    0x2210a7d: mov    rsi,QWORD PTR [rsp+0x308]
    0x2210a85: call   1f8fc10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyBuffCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>&)@plt>
    0x2210a8a: mov    rdi,rbp
    0x2210a8d: mov    rsi,QWORD PTR [rsp+0x670]
    0x2210a95: call   1e13670 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyGoalTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>&)@plt>
    0x2210a9a: mov    rdi,rbp
    0x2210a9d: mov    rsi,QWORD PTR [rsp+0x668]
    0x2210aa5: call   1eb5830 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyRewardCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>&)@plt>
    0x2210aaa: mov    rdi,rbp
    0x2210aad: mov    rsi,QWORD PTR [rsp+0x2f8]
    0x2210ab5: call   1ee8ac0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyScoreSourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>&)@plt>
    0x2210aba: mov    rdi,rbp
    0x2210abd: mov    rsi,QWORD PTR [rsp+0x660]
    0x2210ac5: call   1e22e30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EmergencyTextCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>&)@plt>
    0x2210aca: mov    rdi,rbp
    0x2210acd: mov    rsi,QWORD PTR [rsp+0x20]
    0x2210ad2: call   1ed81e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::EraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>&)@plt>
    0x2210ad7: mov    rdi,rbp
    0x2210ada: mov    rsi,QWORD PTR [rsp+0x958]
    0x2210ae2: call   1f8d0f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Era_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>&)@plt>
    0x2210ae7: mov    rdi,rbp
    0x2210aea: mov    rsi,QWORD PTR [rsp+0x950]
    0x2210af2: call   1f20020 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Era_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>&)@plt>
    0x2210af7: mov    rdi,rbp
    0x2210afa: mov    rsi,QWORD PTR [rsp+0x658]
    0x2210b02: call   1e41930 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExcludedAdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>&)@plt>
    0x2210b07: mov    rdi,rbp
    0x2210b0a: mov    rsi,QWORD PTR [rsp+0x2f0]
    0x2210b12: call   1f3cf60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExcludedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>&)@plt>
    0x2210b17: mov    rdi,rbp
    0x2210b1a: mov    rsi,QWORD PTR [rsp+0x180]
    0x2210b22: call   1f888a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>&)@plt>
    0x2210b27: mov    rdi,rbp
    0x2210b2a: mov    rsi,QWORD PTR [rsp+0x320]
    0x2210b32: call   1f9de70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ExclusiveAgendaCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>&)@plt>
    0x2210b37: mov    rdi,rbp
    0x2210b3a: mov    rsi,QWORD PTR [rsp+0x948]
    0x2210b42: call   1e423f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::FavoredReligionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>&)@plt>
    0x2210b47: mov    rdi,rbp
    0x2210b4a: mov    rsi,QWORD PTR [rsp+0x48]
    0x2210b4f: call   1e150c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::FeatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>&)@plt>
    0x2210b54: mov    rdi,rbp
    0x2210b57: mov    rsi,QWORD PTR [rsp+0x328]
    0x2210b5f: call   1e4ffb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_AdjacentYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>&)@plt>
    0x2210b64: mov    rdi,rbp
    0x2210b67: mov    rsi,QWORD PTR [rsp+0x940]
    0x2210b6f: call   1f85a30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_FloodplainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>&)@plt>
    0x2210b74: mov    rdi,rbp
    0x2210b77: mov    rsi,QWORD PTR [rsp+0x188]
    0x2210b7f: call   1ee1ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_RemoveCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>&)@plt>
    0x2210b84: mov    rdi,rbp
    0x2210b87: mov    rsi,QWORD PTR [rsp+0x650]
    0x2210b8f: call   1eb1210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_UnitMovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>&)@plt>
    0x2210b94: mov    rdi,rbp
    0x2210b97: mov    rsi,QWORD PTR [rsp+0x938]
    0x2210b9f: call   1f867d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>&)@plt>
    0x2210ba4: mov    rdi,rbp
    0x2210ba7: mov    rsi,r14
    0x2210baa: call   1e50bd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Feature_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>&)@plt>
    0x2210baf: mov    rdi,rbp
    0x2210bb2: mov    rsi,QWORD PTR [rsp+0x930]
    0x2210bba: call   1f21b30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::FlavorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>&)@plt>
    0x2210bbf: mov    rdi,rbp
    0x2210bc2: mov    rsi,QWORD PTR [rsp+0x368]
    0x2210bca: call   1e00180 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeedCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>&)@plt>
    0x2210bcf: mov    rdi,rbp
    0x2210bd2: mov    rsi,QWORD PTR [rsp+0x648]
    0x2210bda: call   1e7f960 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeed_DurationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>&)@plt>
    0x2210bdf: mov    rdi,rbp
    0x2210be2: mov    rsi,QWORD PTR [rsp+0x350]
    0x2210bea: call   1efae40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeed_ScalingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>&)@plt>
    0x2210bef: mov    rdi,rbp
    0x2210bf2: mov    rsi,QWORD PTR [rsp+0x358]
    0x2210bfa: call   1f815f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GameSpeed_TurnCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>&)@plt>
    0x2210bff: mov    rdi,rbp
    0x2210c02: mov    rsi,QWORD PTR [rsp+0x360]
    0x2210c0a: call   1f74120 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GoodyHutCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>&)@plt>
    0x2210c0f: mov    rdi,rbp
    0x2210c12: mov    rsi,QWORD PTR [rsp+0x640]
    0x2210c1a: call   1f91f30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GoodyHutSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>&)@plt>
    0x2210c1f: mov    rdi,rbp
    0x2210c22: mov    rsi,QWORD PTR [rsp+0x928]
    0x2210c2a: call   1eeda40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>&)@plt>
    0x2210c2f: mov    rdi,rbp
    0x2210c32: mov    rsi,QWORD PTR [rsp+0x920]
    0x2210c3a: call   1e1c090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GossipCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>&)@plt>
    0x2210c3f: mov    rdi,rbp
    0x2210c42: mov    rsi,QWORD PTR [rsp+0xe0]
    0x2210c4a: call   1f246b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>&)@plt>
    0x2210c4f: mov    rdi,rbp
    0x2210c52: mov    rsi,QWORD PTR [rsp+0x340]
    0x2210c5a: call   1fa63b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Government_SlotCountCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>&)@plt>
    0x2210c5f: mov    rdi,rbp
    0x2210c62: mov    rsi,QWORD PTR [rsp+0x918]
    0x2210c6a: call   1e37ee0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Government_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>&)@plt>
    0x2210c6f: mov    rdi,rbp
    0x2210c72: mov    rsi,QWORD PTR [rsp+0x910]
    0x2210c7a: call   1ebc3b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentBonusNameCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>&)@plt>
    0x2210c7f: mov    rdi,rbp
    0x2210c82: mov    rsi,QWORD PTR [rsp+0x198]
    0x2210c8a: call   1e9ad00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentSlotCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>&)@plt>
    0x2210c8f: mov    rdi,rbp
    0x2210c92: mov    rsi,QWORD PTR [rsp+0x2e8]
    0x2210c9a: call   1e93d80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernmentTierCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>&)@plt>
    0x2210c9f: mov    rdi,rbp
    0x2210ca2: mov    rsi,QWORD PTR [rsp+0x190]
    0x2210caa: call   1ef9cc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>&)@plt>
    0x2210caf: mov    rdi,rbp
    0x2210cb2: mov    rsi,QWORD PTR [rsp+0x908]
    0x2210cba: call   1f59090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Governor_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>&)@plt>
    0x2210cbf: mov    rdi,rbp
    0x2210cc2: mov    rsi,QWORD PTR [rsp+0x900]
    0x2210cca: call   1f037f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorCannotAssignCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>&)@plt>
    0x2210ccf: mov    rdi,rbp
    0x2210cd2: mov    rsi,QWORD PTR [rsp+0x8f8]
    0x2210cda: call   1e937a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorModifiersCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>&)@plt>
    0x2210cdf: mov    rdi,rbp
    0x2210ce2: mov    rsi,QWORD PTR [rsp+0x330]
    0x2210cea: call   1e91060 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>&)@plt>
    0x2210cef: mov    rdi,rbp
    0x2210cf2: mov    rsi,QWORD PTR [rsp+0x638]
    0x2210cfa: call   1e8ad90 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>&)@plt>
    0x2210cff: mov    rdi,rbp
    0x2210d02: mov    rsi,QWORD PTR [rsp+0x630]
    0x2210d0a: call   1e5d2a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>&)@plt>
    0x2210d0f: mov    rdi,rbp
    0x2210d12: mov    rsi,QWORD PTR [rsp+0x8f0]
    0x2210d1a: call   1e82310 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>&)@plt>
    0x2210d1f: mov    rdi,rbp
    0x2210d22: mov    rsi,QWORD PTR [rsp+0x8e8]
    0x2210d2a: call   1f3aaa0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorPromotionSetCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>&)@plt>
    0x2210d2f: mov    rdi,rbp
    0x2210d32: mov    rsi,QWORD PTR [rsp+0x338]
    0x2210d3a: call   1e5de50 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GovernorReplaceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>&)@plt>
    0x2210d3f: mov    rdi,rbp
    0x2210d42: mov    rsi,QWORD PTR [rsp+0x68]
    0x2210d47: call   1f965f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>&)@plt>
    0x2210d4c: mov    rdi,rbp
    0x2210d4f: mov    rsi,QWORD PTR [rsp+0x1a0]
    0x2210d57: call   1e707b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatPersonIndividualCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>&)@plt>
    0x2210d5c: mov    rdi,rbp
    0x2210d5f: mov    rsi,QWORD PTR [rsp+0x370]
    0x2210d67: call   1f9f170 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>&)@plt>
    0x2210d6c: mov    rdi,rbp
    0x2210d6f: mov    rsi,QWORD PTR [rsp+0x8e0]
    0x2210d77: call   1e11c10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>&)@plt>
    0x2210d7c: mov    rdi,rbp
    0x2210d7f: mov    rsi,QWORD PTR [rsp+0x8d8]
    0x2210d87: call   1e5cd10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>&)@plt>
    0x2210d8c: mov    rdi,rbp
    0x2210d8f: mov    rsi,QWORD PTR [rsp+0x398]
    0x2210d97: call   1eab210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>&)@plt>
    0x2210d9c: mov    rdi,rbp
    0x2210d9f: mov    rsi,QWORD PTR [rsp+0x388]
    0x2210da7: call   1e527d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWork_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>&)@plt>
    0x2210dac: mov    rdi,rbp
    0x2210daf: mov    rsi,QWORD PTR [rsp+0x8d0]
    0x2210db7: call   1e9c8a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>&)@plt>
    0x2210dbc: mov    rdi,rbp
    0x2210dbf: mov    rsi,QWORD PTR [rsp+0xd0]
    0x2210dc7: call   1f38110 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkObjectTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>&)@plt>
    0x2210dcc: mov    rdi,rbp
    0x2210dcf: mov    rsi,QWORD PTR [rsp+0x628]
    0x2210dd7: call   1f59ec0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::GreatWorkSlotTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>&)@plt>
    0x2210ddc: mov    rdi,rbp
    0x2210ddf: mov    rsi,QWORD PTR [rsp+0x8c8]
    0x2210de7: call   1e2da30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HappinessCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>&)@plt>
    0x2210dec: mov    rdi,rbp
    0x2210def: mov    rsi,QWORD PTR [rsp+0x8c0]
    0x2210df7: call   1e07bb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Happiness_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>&)@plt>
    0x2210dfc: mov    rdi,rbp
    0x2210dff: mov    rsi,QWORD PTR [rsp+0x380]
    0x2210e07: call   1ee2600 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HeroClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>&)@plt>
    0x2210e0c: mov    rdi,rbp
    0x2210e0f: mov    rsi,QWORD PTR [rsp+0x620]
    0x2210e17: call   1ea6620 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HeroClassProgressionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>&)@plt>
    0x2210e1c: mov    rdi,rbp
    0x2210e1f: mov    rsi,QWORD PTR [rsp+0x390]
    0x2210e27: call   1f4e7f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::HeroClassUnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>&)@plt>
    0x2210e2c: mov    rdi,rbp
    0x2210e2f: mov    rsi,QWORD PTR [rsp+0x60]
    0x2210e34: call   1f5d400 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ImprovementCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>&)@plt>
    0x2210e39: mov    rdi,rbp
    0x2210e3c: mov    rsi,QWORD PTR [rsp+0x1b0]
    0x2210e44: call   1e8abe0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_AdjacencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>&)@plt>
    0x2210e49: mov    rdi,rbp
    0x2210e4c: mov    rsi,r12
    0x2210e4f: call   1f438d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>&)@plt>
    0x2210e54: mov    rdi,rbp
    0x2210e57: mov    rsi,QWORD PTR [rsp+0x1d8]
    0x2210e5f: call   1e42a10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&)@plt>
    0x2210e64: mov    rdi,rbp
    0x2210e67: mov    rsi,QWORD PTR [rsp+0x8b8]
    0x2210e6f: call   1ea1b80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>&)@plt>
    0x2210e74: mov    rdi,rbp
    0x2210e77: mov    rsi,QWORD PTR [rsp+0x88]
    0x2210e7f: call   1e633d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_TourismCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>&)@plt>
    0x2210e84: mov    rdi,rbp
    0x2210e87: mov    rsi,QWORD PTR [rsp+0x100]
    0x2210e8f: call   1f4bd70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&)@plt>
    0x2210e94: mov    rdi,rbp
    0x2210e97: mov    rsi,QWORD PTR [rsp+0x108]
    0x2210e9f: call   1f77190 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&)@plt>
    0x2210ea4: mov    rdi,rbp
    0x2210ea7: mov    rsi,QWORD PTR [rsp+0x1b8]
    0x2210eaf: call   1fae900 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>&)@plt>
    0x2210eb4: mov    rdi,rbp
    0x2210eb7: mov    rsi,QWORD PTR [rsp+0x3d8]
    0x2210ebf: call   1f35dc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>&)@plt>
    0x2210ec4: mov    rdi,rbp
    0x2210ec7: mov    rsi,QWORD PTR [rsp+0x110]
    0x2210ecf: call   1ed3290 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>&)@plt>
    0x2210ed4: mov    rdi,rbp
    0x2210ed7: mov    rsi,QWORD PTR [rsp+0x1f0]
    0x2210edf: call   1e62960 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_ValidTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>&)@plt>
    0x2210ee4: mov    rdi,rbp
    0x2210ee7: mov    rsi,QWORD PTR [rsp+0x8b0]
    0x2210eef: call   1f02b20 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>&)@plt>
    0x2210ef4: mov    rdi,rbp
    0x2210ef7: mov    rsi,QWORD PTR [rsp+0x1e8]
    0x2210eff: call   1fb0710 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>&)@plt>
    0x2210f04: mov    rdi,rbp
    0x2210f07: mov    rsi,QWORD PTR [rsp+0x8a8]
    0x2210f0f: call   1e1e790 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>&)@plt>
    0x2210f14: mov    rdi,rbp
    0x2210f17: mov    rsi,QWORD PTR [rsp+0x8a0]
    0x2210f1f: call   1f047a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::KindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>&)@plt>
    0x2210f24: mov    rdi,rbp
    0x2210f27: mov    rsi,QWORD PTR [rsp+0xc0]
    0x2210f2f: call   1fa6be0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::LeaderCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>&)@plt>
    0x2210f34: mov    rdi,rbp
    0x2210f37: mov    rsi,QWORD PTR [rsp+0x898]
    0x2210f3f: call   1fad540 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Leader_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>&)@plt>
    0x2210f44: mov    rdi,rbp
    0x2210f47: mov    rsi,QWORD PTR [rsp+0x890]
    0x2210f4f: call   1f20a60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::LeaderTraitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>&)@plt>
    0x2210f54: mov    rdi,rbp
    0x2210f57: mov    rsi,QWORD PTR [rsp+0x888]
    0x2210f5f: call   1f455f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::LoyaltyLevelCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>&)@plt>
    0x2210f64: mov    rdi,rbp
    0x2210f67: mov    rsi,QWORD PTR [rsp+0x118]
    0x2210f6f: call   1e36750 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MajorStartingUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>&)@plt>
    0x2210f74: mov    rdi,rbp
    0x2210f77: mov    rsi,QWORD PTR [rsp+0x438]
    0x2210f7f: call   1f32300 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MapCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>&)@plt>
    0x2210f84: mov    rdi,rbp
    0x2210f87: mov    rsi,QWORD PTR [rsp+0x428]
    0x2210f8f: call   1f46d60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Map_GreatPersonClassCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>&)@plt>
    0x2210f94: mov    rdi,rbp
    0x2210f97: mov    rsi,QWORD PTR [rsp+0x880]
    0x2210f9f: call   1f8cf30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Map_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>&)@plt>
    0x2210fa4: mov    rdi,rbp
    0x2210fa7: mov    rsi,QWORD PTR [rsp+0x878]
    0x2210faf: call   1e58520 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MapTemperatureCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>&)@plt>
    0x2210fb4: mov    rdi,rbp
    0x2210fb7: mov    rsi,QWORD PTR [rsp+0x870]
    0x2210fbf: call   1f15250 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MinorCivBonusCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>&)@plt>
    0x2210fc4: mov    rdi,rbp
    0x2210fc7: mov    rsi,QWORD PTR [rsp+0x3e8]
    0x2210fcf: call   1e06090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>&)@plt>
    0x2210fd4: mov    rdi,rbp
    0x2210fd7: mov    rsi,QWORD PTR [rsp+0x868]
    0x2210fdf: call   1f34e10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentDataTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>&)@plt>
    0x2210fe4: mov    rdi,rbp
    0x2210fe7: mov    rsi,QWORD PTR [rsp+0x860]
    0x2210fef: call   1f81b30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentIllustrationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>&)@plt>
    0x2210ff4: mov    rdi,rbp
    0x2210ff7: mov    rsi,QWORD PTR [rsp+0x858]
    0x2210fff: call   1eeb6a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MomentIllustrationTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>&)@plt>
    0x2211004: mov    rdi,rbp
    0x2211007: mov    rsi,QWORD PTR [rsp+0x850]
    0x221100f: call   1f64170 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MonthCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>&)@plt>
    0x2211014: mov    rdi,rbp
    0x2211017: mov    rsi,QWORD PTR [rsp+0x1f8]
    0x221101f: call   1fb4ad0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>&)@plt>
    0x2211024: mov    rdi,rbp
    0x2211027: mov    rsi,QWORD PTR [rsp+0x200]
    0x221102f: call   1ee9500 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>&)@plt>
    0x2211034: mov    rdi,rbp
    0x2211037: mov    rsi,QWORD PTR [rsp+0x420]
    0x221103f: call   1f898b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedDesertCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>&)@plt>
    0x2211044: mov    rdi,rbp
    0x2211047: mov    rsi,QWORD PTR [rsp+0x618]
    0x221104f: call   1f5c560 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedDesertCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>&)@plt>
    0x2211054: mov    rdi,rbp
    0x2211057: mov    rsi,QWORD PTR [rsp+0x418]
    0x221105f: call   1e2c800 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedLakeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>&)@plt>
    0x2211064: mov    rdi,rbp
    0x2211067: mov    rsi,QWORD PTR [rsp+0x610]
    0x221106f: call   1e1c290 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedLakeCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>&)@plt>
    0x2211074: mov    rdi,rbp
    0x2211077: mov    rsi,QWORD PTR [rsp+0x410]
    0x221107f: call   1e74ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedMountainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>&)@plt>
    0x2211084: mov    rdi,rbp
    0x2211087: mov    rsi,QWORD PTR [rsp+0x608]
    0x221108f: call   1f71d30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedMountainCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>&)@plt>
    0x2211094: mov    rdi,rbp
    0x2211097: mov    rsi,QWORD PTR [rsp+0x408]
    0x221109f: call   1f406b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedOceanCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>&)@plt>
    0x22110a4: mov    rdi,rbp
    0x22110a7: mov    rsi,QWORD PTR [rsp+0x600]
    0x22110af: call   1f177e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedOceanCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>&)@plt>
    0x22110b4: mov    rdi,rbp
    0x22110b7: mov    rsi,QWORD PTR [rsp+0x400]
    0x22110bf: call   1eb7970 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>&)@plt>
    0x22110c4: mov    rdi,rbp
    0x22110c7: mov    rsi,QWORD PTR [rsp+0x5f8]
    0x22110cf: call   1f14070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedRiverCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>&)@plt>
    0x22110d4: mov    rdi,rbp
    0x22110d7: mov    rsi,QWORD PTR [rsp+0x3f8]
    0x22110df: call   1f9a250 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedSeaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>&)@plt>
    0x22110e4: mov    rdi,rbp
    0x22110e7: mov    rsi,QWORD PTR [rsp+0x5f0]
    0x22110ef: call   1f89230 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedSeaCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>&)@plt>
    0x22110f4: mov    rdi,rbp
    0x22110f7: mov    rsi,QWORD PTR [rsp+0x3f0]
    0x22110ff: call   1e53680 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedVolcanoCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>&)@plt>
    0x2211104: mov    rdi,rbp
    0x2211107: mov    rsi,QWORD PTR [rsp+0x5e8]
    0x221110f: call   1eaf020 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>&)@plt>
    0x2211114: mov    rdi,rbp
    0x2211117: mov    rsi,QWORD PTR [rsp+0x848]
    0x221111f: call   1f5efd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NodeDefinitionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>&)@plt>
    0x2211124: mov    rdi,rbp
    0x2211127: mov    rsi,QWORD PTR [rsp+0x840]
    0x221112f: call   1e6cb10 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::NotificationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>&)@plt>
    0x2211134: mov    rdi,rbp
    0x2211137: mov    rsi,QWORD PTR [rsp+0x3e0]
    0x221113f: call   1e06620 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ObsoletePolicyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>&)@plt>
    0x2211144: mov    rdi,rbp
    0x2211147: mov    rsi,QWORD PTR [rsp+0x838]
    0x221114f: call   1dff230 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PlotEvalConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>&)@plt>
    0x2211154: mov    rdi,rbp
    0x2211157: mov    rsi,QWORD PTR [rsp+0x90]
    0x221115f: call   1f72390 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PolicyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&)@plt>
    0x2211164: mov    rdi,rbp
    0x2211167: mov    rsi,QWORD PTR [rsp+0x830]
    0x221116f: call   1e4c270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>&)@plt>
    0x2211174: mov    rdi,rbp
    0x2211177: mov    rsi,QWORD PTR [rsp+0x430]
    0x221117f: call   1e8d850 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Policy_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>&)@plt>
    0x2211184: mov    rdi,rbp
    0x2211187: mov    rsi,QWORD PTR [rsp+0x5e0]
    0x221118f: call   1f28110 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PolicyModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>&)@plt>
    0x2211194: mov    rdi,rbp
    0x2211197: mov    rsi,QWORD PTR [rsp+0x828]
    0x221119f: call   1f1b7e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PrevailingWindCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>&)@plt>
    0x22111a4: mov    rdi,rbp
    0x22111a7: mov    rsi,QWORD PTR [rsp+0x98]
    0x22111af: call   1e8cad0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProjectCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>&)@plt>
    0x22111b4: mov    rdi,rbp
    0x22111b7: mov    rsi,QWORD PTR [rsp+0x460]
    0x22111bf: call   1eab1f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_BuildingCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>&)@plt>
    0x22111c4: mov    rdi,rbp
    0x22111c7: mov    rsi,QWORD PTR [rsp+0x208]
    0x22111cf: call   1e4cfc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_GreatPersonPointCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>&)@plt>
    0x22111d4: mov    rdi,rbp
    0x22111d7: mov    rsi,QWORD PTR [rsp+0x820]
    0x22111df: call   1eae890 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>&)@plt>
    0x22111e4: mov    rdi,rbp
    0x22111e7: mov    rsi,QWORD PTR [rsp+0x478]
    0x22111ef: call   1ef36a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>&)@plt>
    0x22111f4: mov    rdi,rbp
    0x22111f7: mov    rsi,QWORD PTR [rsp+0x818]
    0x22111ff: call   1e243c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_XP1CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>&)@plt>
    0x2211204: mov    rdi,rbp
    0x2211207: mov    rsi,QWORD PTR [rsp+0x470]
    0x221120f: call   1ef2100 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>&)@plt>
    0x2211214: mov    rdi,rbp
    0x2211217: mov    rsi,QWORD PTR [rsp+0x210]
    0x221121f: call   1e797a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Project_YieldConversionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>&)@plt>
    0x2211224: mov    rdi,rbp
    0x2211227: mov    rsi,QWORD PTR [rsp+0x1e0]
    0x221122f: call   1e79af0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProjectPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>&)@plt>
    0x2211234: mov    rdi,rbp
    0x2211237: mov    rsi,QWORD PTR [rsp+0x810]
    0x221123f: call   1e3ce60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProposalBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>&)@plt>
    0x2211244: mov    rdi,rbp
    0x2211247: mov    rsi,QWORD PTR [rsp+0x808]
    0x221124f: call   1e363f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ProposalTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>&)@plt>
    0x2211254: mov    rdi,rbp
    0x2211257: mov    rsi,QWORD PTR [rsp+0x70]
    0x221125c: call   1e0a990 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::PseudoYieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>&)@plt>
    0x2211261: mov    rdi,rbp
    0x2211264: mov    rsi,QWORD PTR [rsp+0x800]
    0x221126c: call   1efb550 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::QuestCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>&)@plt>
    0x2211271: mov    rdi,rbp
    0x2211274: mov    rsi,QWORD PTR [rsp+0x140]
    0x221127c: call   1fa09d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>&)@plt>
    0x2211281: mov    rdi,rbp
    0x2211284: mov    rsi,QWORD PTR [rsp+0x488]
    0x221128c: call   1e0b9a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgenda_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>&)@plt>
    0x2211291: mov    rdi,rbp
    0x2211294: mov    rsi,QWORD PTR [rsp+0x7f8]
    0x221129c: call   1f8d090 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaCivicTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>&)@plt>
    0x22112a1: mov    rdi,rbp
    0x22112a4: mov    rsi,QWORD PTR [rsp+0x7f0]
    0x22112ac: call   1edeed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaEraTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>&)@plt>
    0x22112b1: mov    rdi,rbp
    0x22112b4: mov    rsi,QWORD PTR [rsp+0x480]
    0x22112bc: call   1e276c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaForCivicCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>&)@plt>
    0x22112c1: mov    rdi,rbp
    0x22112c4: mov    rsi,QWORD PTR [rsp+0x490]
    0x22112cc: call   1f33a50 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomAgendaInEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>&)@plt>
    0x22112d1: mov    rdi,rbp
    0x22112d4: mov    rsi,QWORD PTR [rsp+0x4b8]
    0x22112dc: call   1e0d1c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEventCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>&)@plt>
    0x22112e1: mov    rdi,rbp
    0x22112e4: mov    rsi,QWORD PTR [rsp+0x4a8]
    0x22112ec: call   1e0e510 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_DamageCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>&)@plt>
    0x22112f1: mov    rdi,rbp
    0x22112f4: mov    rsi,QWORD PTR [rsp+0x7e8]
    0x22112fc: call   1fb7210 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>&)@plt>
    0x2211301: mov    rdi,rbp
    0x2211304: mov    rsi,QWORD PTR [rsp+0x7e0]
    0x221130c: call   1eeecd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_FeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>&)@plt>
    0x2211311: mov    rdi,rbp
    0x2211314: mov    rsi,QWORD PTR [rsp+0x5d8]
    0x221131c: call   1f32160 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_FrequencyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>&)@plt>
    0x2211321: mov    rdi,rbp
    0x2211324: mov    rsi,QWORD PTR [rsp+0x7d8]
    0x221132c: call   1e8fe70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_ImprovementPlacementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>&)@plt>
    0x2211331: mov    rdi,rbp
    0x2211334: mov    rsi,QWORD PTR [rsp+0x7d0]
    0x221133c: call   1ee1200 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_NotificationCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>&)@plt>
    0x2211341: mov    rdi,rbp
    0x2211344: mov    rsi,QWORD PTR [rsp+0x7c8]
    0x221134c: call   1f28100 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>&)@plt>
    0x2211351: mov    rdi,rbp
    0x2211354: mov    rsi,QWORD PTR [rsp+0x7c0]
    0x221135c: call   1f156d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>&)@plt>
    0x2211361: mov    rdi,rbp
    0x2211364: mov    rsi,QWORD PTR [rsp+0x5d0]
    0x221136c: call   1e41770 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_PillagedImprovementCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&)@plt>
    0x2211371: mov    rdi,rbp
    0x2211374: mov    rsi,QWORD PTR [rsp+0x5c8]
    0x221137c: call   1f9b1f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_TerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>&)@plt>
    0x2211381: mov    rdi,rbp
    0x2211384: mov    rsi,QWORD PTR [rsp+0x5c0]
    0x221138c: call   1ec24c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RandomEvent_YieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>&)@plt>
    0x2211391: mov    rdi,rbp
    0x2211394: mov    rsi,QWORD PTR [rsp+0x7b8]
    0x221139c: call   1ec5c40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RealismSettingCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>&)@plt>
    0x22113a1: mov    rdi,rbp
    0x22113a4: mov    rsi,QWORD PTR [rsp+0x2e0]
    0x22113ac: call   1e52020 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ReligionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>&)@plt>
    0x22113b1: mov    rdi,rbp
    0x22113b4: mov    rsi,QWORD PTR [rsp+0x228]
    0x22113bc: call   1e07bd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResolutionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>&)@plt>
    0x22113c1: mov    rdi,rbp
    0x22113c4: mov    rsi,QWORD PTR [rsp+0x5b8]
    0x22113cc: call   1e22930 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResolutionEffectCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>&)@plt>
    0x22113d1: mov    rdi,rbp
    0x22113d4: mov    rsi,QWORD PTR [rsp+0x28]
    0x22113d9: call   1e96be0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResourceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>&)@plt>
    0x22113de: mov    rdi,rbp
    0x22113e1: mov    rsi,QWORD PTR [rsp+0x5b0]
    0x22113e9: call   1e38400 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_ConditionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>&)@plt>
    0x22113ee: mov    rdi,rbp
    0x22113f1: mov    rsi,QWORD PTR [rsp+0x4d8]
    0x22113f9: call   1fa66a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_ConsumptionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>&)@plt>
    0x22113fe: mov    rdi,rbp
    0x2211401: mov    rsi,QWORD PTR [rsp+0x7b0]
    0x2211409: call   1f595b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_DistributionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>&)@plt>
    0x221140e: mov    rdi,rbp
    0x2211411: mov    rsi,QWORD PTR [rsp+0x260]
    0x2211419: call   1e69170 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_HarvestCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>&)@plt>
    0x221141e: mov    rdi,rbp
    0x2211421: mov    rsi,QWORD PTR [rsp+0x7a8]
    0x2211429: call   1f852d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_SeaLuxuryCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>&)@plt>
    0x221142e: mov    rdi,rbp
    0x2211431: mov    rsi,QWORD PTR [rsp+0x7a0]
    0x2211439: call   1e18070 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_SeaStrategicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>&)@plt>
    0x221143e: mov    rdi,rbp
    0x2211441: mov    rsi,QWORD PTR [rsp+0x468]
    0x2211449: call   1e33e60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>&)@plt>
    0x221144e: mov    rdi,rbp
    0x2211451: mov    rsi,QWORD PTR [rsp+0x798]
    0x2211459: call   1e18d00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_ValidFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>&)@plt>
    0x221145e: mov    rdi,rbp
    0x2211461: mov    rsi,QWORD PTR [rsp+0x230]
    0x2211469: call   1f8af70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Resource_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>&)@plt>
    0x221146e: mov    rdi,rbp
    0x2211471: mov    rsi,QWORD PTR [rsp+0x790]
    0x2211479: call   1ee7b30 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResourceCorporationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>&)@plt>
    0x221147e: mov    rdi,rbp
    0x2211481: mov    rsi,QWORD PTR [rsp+0x788]
    0x2211489: call   1e00ed0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ResourceIndustryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>&)@plt>
    0x221148e: mov    rdi,rbp
    0x2211491: mov    rsi,QWORD PTR [rsp+0x4a0]
    0x2211499: call   1e4ecd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::RouteCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>&)@plt>
    0x221149e: mov    rdi,rbp
    0x22114a1: mov    rsi,QWORD PTR [rsp+0x4b0]
    0x22114a9: call   1f140c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Route_ResourceCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>&)@plt>
    0x22114ae: mov    rdi,rbp
    0x22114b1: mov    rsi,QWORD PTR [rsp+0x498]
    0x22114b9: call   1e236c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Route_ValidBuildUnitCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>&)@plt>
    0x22114be: mov    rdi,rbp
    0x22114c1: mov    rsi,QWORD PTR [rsp+0x4d0]
    0x22114c9: call   1f215f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Route_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>&)@plt>
    0x22114ce: mov    rdi,rbp
    0x22114d1: mov    rsi,QWORD PTR [rsp+0x780]
    0x22114d9: call   1e65150 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SavingTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>&)@plt>
    0x22114de: mov    rdi,rbp
    0x22114e1: mov    rsi,QWORD PTR [rsp+0x778]
    0x22114e9: call   1f50ff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ScenarioSpecificCommandCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>&)@plt>
    0x22114ee: mov    rdi,rbp
    0x22114f1: mov    rsi,QWORD PTR [rsp+0x4c8]
    0x22114f9: call   1f4b220 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ScoringCategoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>&)@plt>
    0x22114fe: mov    rdi,rbp
    0x2211501: mov    rsi,QWORD PTR [rsp+0x4c0]
    0x2211509: call   1e9bad0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::ScoringLineItemCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>&)@plt>
    0x221150e: mov    rdi,rbp
    0x2211511: mov    rsi,QWORD PTR [rsp+0x770]
    0x2211519: call   1eef770 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SeasonCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>&)@plt>
    0x221151e: mov    rdi,rbp
    0x2211521: mov    rsi,QWORD PTR [rsp+0x290]
    0x2211529: call   1ed4530 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SecretSocietyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>&)@plt>
    0x221152e: mov    rdi,rbp
    0x2211531: mov    rsi,QWORD PTR [rsp+0x768]
    0x2211539: call   1fad8b0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::SettlementPreferenceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>&)@plt>
    0x221153e: mov    rdi,rbp
    0x2211541: mov    rsi,QWORD PTR [rsp+0x120]
    0x2211549: call   1eb8730 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasFeatureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>&)@plt>
    0x221154e: mov    rdi,rbp
    0x2211551: mov    rsi,QWORD PTR [rsp+0x128]
    0x2211559: call   1ed1100 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasResourceCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>&)@plt>
    0x221155e: mov    rdi,rbp
    0x2211561: mov    rsi,QWORD PTR [rsp+0x2c0]
    0x2211569: call   1f37e60 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasRiverCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>&)@plt>
    0x221156e: mov    rdi,rbp
    0x2211571: mov    rsi,QWORD PTR [rsp+0x130]
    0x2211579: call   1fb83e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartBiasTerrainCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>&)@plt>
    0x221157e: mov    rdi,rbp
    0x2211581: mov    rsi,QWORD PTR [rsp+0x2d8]
    0x2211589: call   1e10980 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartEraCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>&)@plt>
    0x221158e: mov    rdi,rbp
    0x2211591: mov    rsi,QWORD PTR [rsp+0x760]
    0x2211599: call   1f1e030 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartEra_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>&)@plt>
    0x221159e: mov    rdi,rbp
    0x22115a1: mov    rsi,QWORD PTR [rsp+0x250]
    0x22115a9: call   1f279c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingBoostedCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>&)@plt>
    0x22115ae: mov    rdi,rbp
    0x22115b1: mov    rsi,QWORD PTR [rsp+0x258]
    0x22115b9: call   1f09460 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingBoostedTechnologyCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>&)@plt>
    0x22115be: mov    rdi,rbp
    0x22115c1: mov    rsi,QWORD PTR [rsp+0x78]
    0x22115c6: call   1f475f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingBuildingCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>&)@plt>
    0x22115cb: mov    rdi,rbp
    0x22115ce: mov    rsi,QWORD PTR [rsp+0xb0]
    0x22115d6: call   1e0b5a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingCivicCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>&)@plt>
    0x22115db: mov    rdi,rbp
    0x22115de: mov    rsi,QWORD PTR [rsp+0xa8]
    0x22115e6: call   1e7e040 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StartingGovernmentCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>&)@plt>
    0x22115eb: mov    rdi,rbp
    0x22115ee: mov    rsi,QWORD PTR [rsp+0x4e8]
    0x22115f6: call   1f1f3e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StrategyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>&)@plt>
    0x22115fb: mov    rdi,rbp
    0x22115fe: mov    rsi,QWORD PTR [rsp+0x5a8]
    0x2211606: call   1f246e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Strategy_PriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>&)@plt>
    0x221160b: mov    rdi,rbp
    0x221160e: mov    rsi,QWORD PTR [rsp+0x4f0]
    0x2211616: call   1eb71c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Strategy_YieldPriorityCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>&)@plt>
    0x221161b: mov    rdi,rbp
    0x221161e: mov    rsi,QWORD PTR [rsp+0x4e0]
    0x2211626: call   1e6bc20 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::StrategyConditionCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>&)@plt>
    0x221162b: mov    rdi,rbp
    0x221162e: mov    rsi,QWORD PTR [rsp+0x758]
    0x2211636: call   1fb7cf0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TargetTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>&)@plt>
    0x221163b: mov    rdi,rbp
    0x221163e: mov    rsi,QWORD PTR [rsp+0x8]
    0x2211643: call   1e91440 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TechnologyCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>&)@plt>
    0x2211648: mov    rdi,rbp
    0x221164b: mov    rsi,QWORD PTR [rsp+0x750]
    0x2211653: call   1e63380 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Technology_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>&)@plt>
    0x2211658: mov    rdi,rbp
    0x221165b: mov    rsi,QWORD PTR [rsp+0x4f8]
    0x2211663: call   1e85fd0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TechnologyPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>&)@plt>
    0x2211668: mov    rdi,rbp
    0x221166b: mov    rsi,QWORD PTR [rsp+0x5a0]
    0x2211673: call   1ed5380 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TechnologyRandomCostCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>&)@plt>
    0x2211678: mov    rdi,rbp
    0x221167b: mov    rsi,QWORD PTR [rsp+0x40]
    0x2211680: call   1f81db0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TerrainCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>&)@plt>
    0x2211685: mov    rdi,rbp
    0x2211688: mov    rsi,r13
    0x221168b: call   1f25e70 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Terrain_YieldChangeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>&)@plt>
    0x2211690: mov    rdi,rbp
    0x2211693: mov    rsi,QWORD PTR [rsp+0x500]
    0x221169b: call   1e1bf00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TerrainClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>&)@plt>
    0x22116a0: mov    rdi,rbp
    0x22116a3: mov    rsi,QWORD PTR [rsp+0x58]
    0x22116a8: call   1f0f270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TraitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>&)@plt>
    0x22116ad: mov    rdi,rbp
    0x22116b0: mov    rsi,QWORD PTR [rsp+0x598]
    0x22116b8: call   1ee26c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TraitModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>&)@plt>
    0x22116bd: mov    rdi,rbp
    0x22116c0: mov    rsi,QWORD PTR [rsp+0x288]
    0x22116c8: call   1f5cc80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>&)@plt>
    0x22116cd: mov    rdi,rbp
    0x22116d0: mov    rsi,QWORD PTR [rsp+0x510]
    0x22116d8: call   1e7cff0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TurnPhaseCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>&)@plt>
    0x22116dd: mov    rdi,rbp
    0x22116e0: mov    rsi,QWORD PTR [rsp+0x508]
    0x22116e8: call   1ea2590 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TurnSegmentCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>&)@plt>
    0x22116ed: mov    rdi,rbp
    0x22116f0: mov    rsi,QWORD PTR [rsp+0x748]
    0x22116f8: call   1f459e0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TurnTimerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>&)@plt>
    0x22116fd: mov    rdi,rbp
    0x2211700: mov    rsi,QWORD PTR [rsp+0x740]
    0x2211708: call   1ee2c00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::TypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>&)@plt>
    0x221170d: mov    rdi,rbp
    0x2211710: mov    rsi,rbx
    0x2211713: call   1fa1530 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>&)@plt>
    0x2211718: mov    rdi,rbp
    0x221171b: mov    rsi,QWORD PTR [rsp+0x560]
    0x2211723: call   1e99d00 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_BuildingPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>&)@plt>
    0x2211728: mov    rdi,rbp
    0x221172b: mov    rsi,QWORD PTR [rsp+0x738]
    0x2211733: call   1e97a80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_MODECollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>&)@plt>
    0x2211738: mov    rdi,rbp
    0x221173b: mov    rsi,QWORD PTR [rsp+0x730]
    0x2211743: call   1f884d0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_RebellionTagCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>&)@plt>
    0x2211748: mov    rdi,rbp
    0x221174b: mov    rsi,QWORD PTR [rsp+0x728]
    0x2211753: call   1e6b460 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>&)@plt>
    0x2211758: mov    rdi,rbp
    0x221175b: mov    rsi,QWORD PTR [rsp+0x590]
    0x2211763: call   1f33cf0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Unit_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>&)@plt>
    0x2211768: mov    rdi,rbp
    0x221176b: mov    rsi,QWORD PTR [rsp+0x588]
    0x2211773: call   1ee0270 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAbilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>&)@plt>
    0x2211778: mov    rdi,rbp
    0x221177b: mov    rsi,QWORD PTR [rsp+0x580]
    0x2211783: call   1f848a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAbilityModifierCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>&)@plt>
    0x2211788: mov    rdi,rbp
    0x221178b: mov    rsi,QWORD PTR [rsp+0x268]
    0x2211793: call   1f49950 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAiInfoCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>&)@plt>
    0x2211798: mov    rdi,rbp
    0x221179b: mov    rsi,QWORD PTR [rsp+0x570]
    0x22117a3: call   1f71930 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitAiTypeCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>&)@plt>
    0x22117a8: mov    rdi,rbp
    0x22117ab: mov    rsi,QWORD PTR [rsp+0x270]
    0x22117b3: call   1e96790 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitCaptureCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>&)@plt>
    0x22117b8: mov    rdi,rbp
    0x22117bb: mov    rsi,QWORD PTR [rsp+0x2a8]
    0x22117c3: call   1f0b240 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitCommandCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>&)@plt>
    0x22117c8: mov    rdi,rbp
    0x22117cb: mov    rsi,QWORD PTR [rsp+0x558]
    0x22117d3: call   1ed90f0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitOperationCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>&)@plt>
    0x22117d8: mov    rdi,rbp
    0x22117db: mov    rsi,QWORD PTR [rsp+0x720]
    0x22117e3: call   1eac4a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitOperation_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>&)@plt>
    0x22117e8: mov    rdi,rbp
    0x22117eb: mov    rsi,QWORD PTR [rsp+0x2b0]
    0x22117f3: call   1f18380 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitPromotionCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>&)@plt>
    0x22117f8: mov    rdi,rbp
    0x22117fb: mov    rsi,QWORD PTR [rsp+0x2b8]
    0x2211803: call   1e242c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitPromotionClassCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>&)@plt>
    0x2211808: mov    rdi,rbp
    0x221180b: mov    rsi,QWORD PTR [rsp+0x550]
    0x2211813: call   1eba6a0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitPromotionPrereqCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>&)@plt>
    0x2211818: mov    rdi,rbp
    0x221181b: mov    rsi,QWORD PTR [rsp+0x280]
    0x2211823: call   1e8f980 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitReplaceCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>&)@plt>
    0x2211828: mov    rdi,rbp
    0x221182b: mov    rsi,QWORD PTR [rsp+0x718]
    0x2211833: call   1e0adc0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitRetreat_XP1CollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>&)@plt>
    0x2211838: mov    rdi,rbp
    0x221183b: mov    rsi,QWORD PTR [rsp+0x138]
    0x2211843: call   1e78700 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::UnitUpgradeCollectionBuilder, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>&)@plt>
    0x2211848: mov    rdi,rbp
    0x221184b: mov    rsi,QWORD PTR [rsp+0x568]
    0x2211853: call   1e6b2c0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::VictoryCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>&)@plt>
    0x2211858: mov    rdi,rbp
    0x221185b: mov    rsi,QWORD PTR [rsp+0x300]
    0x2211863: call   1f85bb0 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::VisibilityCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>&)@plt>
    0x2211868: mov    rdi,rbp
    0x221186b: mov    rsi,QWORD PTR [rsp+0x710]
    0x2211873: call   1f2dc40 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::Visibility_XP2CollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>&)@plt>
    0x2211878: mov    rdi,rbp
    0x221187b: mov    rsi,QWORD PTR [rsp+0x708]
    0x2211883: call   1e36c80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::VotingBlockerCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>&)@plt>
    0x2211888: mov    rdi,rbp
    0x221188b: mov    rsi,QWORD PTR [rsp+0x700]
    0x2211893: call   1f5b790 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::WarCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>&)@plt>
    0x2211898: mov    rdi,rbp
    0x221189b: mov    rsi,QWORD PTR [rsp+0x6f8]
    0x22118a3: call   1e4c820 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::WMDCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>&)@plt>
    0x22118a8: mov    rdi,rbp
    0x22118ab: mov    rsi,QWORD PTR [rsp+0x10]
    0x22118b0: call   1e9bc80 <void GameCore::Definition::DefinitionCollectionBuilder::ResolveProperties<GameCore::Definition::YieldCollectionBuilder, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>&)@plt>
    0x22118b5: add    rsp,0xa28
    0x22118bc: pop    rbx
    0x22118bd: pop    r12
    0x22118bf: pop    r13
    0x22118c1: pop    r14
    0x22118c3: pop    r15
    0x22118c5: pop    rbp
    0x22118c6: ret
    */
    throw "TODO: reconstruct 0x220c0b0";
}
// XP2 pending 0x2212110
const GameCore::Definition::Adjacency_YieldChangeCollection & GameCore::Definition::Repository::GetAdjacency_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212110: mov    rax,rdi
    0x2212113: ret
    */
    throw "TODO: reconstruct 0x2212110";
}
// XP2 pending 0x2212120
const GameCore::Definition::Adjacent_AppealYieldChangeCollection & GameCore::Definition::Repository::GetAdjacent_AppealYieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212120: lea    rax,[rdi+0x18]
    0x2212124: ret
    */
    throw "TODO: reconstruct 0x2212120";
}
// XP2 pending 0x2212130
const GameCore::Definition::AgendaCollection & GameCore::Definition::Repository::GetAgendaDefinitions() const {
    /* XP2 assembly
    0x2212130: lea    rax,[rdi+0x30]
    0x2212134: ret
    */
    throw "TODO: reconstruct 0x2212130";
}
// XP2 pending 0x2212140
const GameCore::Definition::AgendaPreferredLeaderCollection & GameCore::Definition::Repository::GetAgendaPreferredLeaderDefinitions() const {
    /* XP2 assembly
    0x2212140: lea    rax,[rdi+0x60]
    0x2212144: ret
    */
    throw "TODO: reconstruct 0x2212140";
}
// XP2 pending 0x2212150
const GameCore::Definition::AgendaTagCollection & GameCore::Definition::Repository::GetAgendaTagDefinitions() const {
    /* XP2 assembly
    0x2212150: lea    rax,[rdi+0x78]
    0x2212154: ret
    */
    throw "TODO: reconstruct 0x2212150";
}
// XP2 pending 0x2212160
const GameCore::Definition::AgendaTraitCollection & GameCore::Definition::Repository::GetAgendaTraitDefinitions() const {
    /* XP2 assembly
    0x2212160: lea    rax,[rdi+0xa8]
    0x2212167: ret
    */
    throw "TODO: reconstruct 0x2212160";
}
// XP2 pending 0x2212170
const GameCore::Definition::AiBuildSpecializationCollection & GameCore::Definition::Repository::GetAiBuildSpecializationDefinitions() const {
    /* XP2 assembly
    0x2212170: lea    rax,[rdi+0xc0]
    0x2212177: ret
    */
    throw "TODO: reconstruct 0x2212170";
}
// XP2 pending 0x2212180
const GameCore::Definition::AiEventCollection & GameCore::Definition::Repository::GetAiEventDefinitions() const {
    /* XP2 assembly
    0x2212180: lea    rax,[rdi+0xd8]
    0x2212187: ret
    */
    throw "TODO: reconstruct 0x2212180";
}
// XP2 pending 0x2212190
const GameCore::Definition::AiListCollection & GameCore::Definition::Repository::GetAiListDefinitions() const {
    /* XP2 assembly
    0x2212190: lea    rax,[rdi+0x108]
    0x2212197: ret
    */
    throw "TODO: reconstruct 0x2212190";
}
// XP2 pending 0x22121a0
const GameCore::Definition::AiOperationTypeCollection & GameCore::Definition::Repository::GetAiOperationTypeDefinitions() const {
    /* XP2 assembly
    0x22121a0: lea    rax,[rdi+0x120]
    0x22121a7: ret
    */
    throw "TODO: reconstruct 0x22121a0";
}
// XP2 pending 0x22121b0
const GameCore::Definition::AiScoutUseCollection & GameCore::Definition::Repository::GetAiScoutUseDefinitions() const {
    /* XP2 assembly
    0x22121b0: lea    rax,[rdi+0x150]
    0x22121b7: ret
    */
    throw "TODO: reconstruct 0x22121b0";
}
// XP2 pending 0x22121c0
const GameCore::Definition::AllianceCollection & GameCore::Definition::Repository::GetAllianceDefinitions() const {
    /* XP2 assembly
    0x22121c0: lea    rax,[rdi+0x180]
    0x22121c7: ret
    */
    throw "TODO: reconstruct 0x22121c0";
}
// XP2 pending 0x22121d0
const GameCore::Definition::AllianceEffectCollection & GameCore::Definition::Repository::GetAllianceEffectDefinitions() const {
    /* XP2 assembly
    0x22121d0: lea    rax,[rdi+0x1b0]
    0x22121d7: ret
    */
    throw "TODO: reconstruct 0x22121d0";
}
// XP2 pending 0x22121e0
const GameCore::Definition::AllowedMoveCollection & GameCore::Definition::Repository::GetAllowedMoveDefinitions() const {
    /* XP2 assembly
    0x22121e0: lea    rax,[rdi+0x1c8]
    0x22121e7: ret
    */
    throw "TODO: reconstruct 0x22121e0";
}
// XP2 pending 0x22121f0
const GameCore::Definition::AppealHousingChangeCollection & GameCore::Definition::Repository::GetAppealHousingChangeDefinitions() const {
    /* XP2 assembly
    0x22121f0: lea    rax,[rdi+0x1f8]
    0x22121f7: ret
    */
    throw "TODO: reconstruct 0x22121f0";
}
// XP2 pending 0x2212200
const GameCore::Definition::BarbarianAttackForceCollection & GameCore::Definition::Repository::GetBarbarianAttackForceDefinitions() const {
    /* XP2 assembly
    0x2212200: lea    rax,[rdi+0x210]
    0x2212207: ret
    */
    throw "TODO: reconstruct 0x2212200";
}
// XP2 pending 0x2212210
const GameCore::Definition::BarbarianTribeCollection & GameCore::Definition::Repository::GetBarbarianTribeDefinitions() const {
    /* XP2 assembly
    0x2212210: lea    rax,[rdi+0x240]
    0x2212217: ret
    */
    throw "TODO: reconstruct 0x2212210";
}
// XP2 pending 0x2212220
const GameCore::Definition::BarbarianTribe_ExtraUnitCollection & GameCore::Definition::Repository::GetBarbarianTribe_ExtraUnitDefinitions() const {
    /* XP2 assembly
    0x2212220: lea    rax,[rdi+0x270]
    0x2212227: ret
    */
    throw "TODO: reconstruct 0x2212220";
}
// XP2 pending 0x2212230
const GameCore::Definition::BarbarianTribe_MapConditionCollection & GameCore::Definition::Repository::GetBarbarianTribe_MapConditionDefinitions() const {
    /* XP2 assembly
    0x2212230: lea    rax,[rdi+0x288]
    0x2212237: ret
    */
    throw "TODO: reconstruct 0x2212230";
}
// XP2 pending 0x2212240
const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & GameCore::Definition::Repository::GetBarbarianTribe_MapConditionSetDefinitions() const {
    /* XP2 assembly
    0x2212240: lea    rax,[rdi+0x2a0]
    0x2212247: ret
    */
    throw "TODO: reconstruct 0x2212240";
}
// XP2 pending 0x2212250
const GameCore::Definition::BarbarianTribe_UnitConditionCollection & GameCore::Definition::Repository::GetBarbarianTribe_UnitConditionDefinitions() const {
    /* XP2 assembly
    0x2212250: lea    rax,[rdi+0x2d0]
    0x2212257: ret
    */
    throw "TODO: reconstruct 0x2212250";
}
// XP2 pending 0x2212260
const GameCore::Definition::BarbarianTribeForceCollection & GameCore::Definition::Repository::GetBarbarianTribeForceDefinitions() const {
    /* XP2 assembly
    0x2212260: lea    rax,[rdi+0x2e8]
    0x2212267: ret
    */
    throw "TODO: reconstruct 0x2212260";
}
// XP2 pending 0x2212270
const GameCore::Definition::BarbarianTribeNameCollection & GameCore::Definition::Repository::GetBarbarianTribeNameDefinitions() const {
    /* XP2 assembly
    0x2212270: lea    rax,[rdi+0x300]
    0x2212277: ret
    */
    throw "TODO: reconstruct 0x2212270";
}
// XP2 pending 0x2212280
const GameCore::Definition::BehaviorTreeCollection & GameCore::Definition::Repository::GetBehaviorTreeDefinitions() const {
    /* XP2 assembly
    0x2212280: lea    rax,[rdi+0x330]
    0x2212287: ret
    */
    throw "TODO: reconstruct 0x2212280";
}
// XP2 pending 0x2212290
const GameCore::Definition::BeliefCollection & GameCore::Definition::Repository::GetBeliefDefinitions() const {
    /* XP2 assembly
    0x2212290: lea    rax,[rdi+0x348]
    0x2212297: ret
    */
    throw "TODO: reconstruct 0x2212290";
}
// XP2 pending 0x22122a0
const GameCore::Definition::BeliefClassCollection & GameCore::Definition::Repository::GetBeliefClassDefinitions() const {
    /* XP2 assembly
    0x22122a0: lea    rax,[rdi+0x378]
    0x22122a7: ret
    */
    throw "TODO: reconstruct 0x22122a0";
}
// XP2 pending 0x22122b0
const GameCore::Definition::BonusMinorStartingUnitCollection & GameCore::Definition::Repository::GetBonusMinorStartingUnitDefinitions() const {
    /* XP2 assembly
    0x22122b0: lea    rax,[rdi+0x3a8]
    0x22122b7: ret
    */
    throw "TODO: reconstruct 0x22122b0";
}
// XP2 pending 0x22122c0
const GameCore::Definition::BoostCollection & GameCore::Definition::Repository::GetBoostDefinitions() const {
    /* XP2 assembly
    0x22122c0: lea    rax,[rdi+0x3c0]
    0x22122c7: ret
    */
    throw "TODO: reconstruct 0x22122c0";
}
// XP2 pending 0x22122d0
const GameCore::Definition::BoostHandlerCollection & GameCore::Definition::Repository::GetBoostHandlerDefinitions() const {
    /* XP2 assembly
    0x22122d0: lea    rax,[rdi+0x3d8]
    0x22122d7: ret
    */
    throw "TODO: reconstruct 0x22122d0";
}
// XP2 pending 0x22122e0
const GameCore::Definition::BoostNameCollection & GameCore::Definition::Repository::GetBoostNameDefinitions() const {
    /* XP2 assembly
    0x22122e0: lea    rax,[rdi+0x3f0]
    0x22122e7: ret
    */
    throw "TODO: reconstruct 0x22122e0";
}
// XP2 pending 0x22122f0
const GameCore::Definition::BuildingCollection & GameCore::Definition::Repository::GetBuildingDefinitions() const {
    /* XP2 assembly
    0x22122f0: lea    rax,[rdi+0x420]
    0x22122f7: ret
    */
    throw "TODO: reconstruct 0x22122f0";
}
// XP2 pending 0x2212300
const GameCore::Definition::Building_BuildChargeProductionCollection & GameCore::Definition::Repository::GetBuilding_BuildChargeProductionDefinitions() const {
    /* XP2 assembly
    0x2212300: lea    rax,[rdi+0x450]
    0x2212307: ret
    */
    throw "TODO: reconstruct 0x2212300";
}
// XP2 pending 0x2212310
const GameCore::Definition::Building_CitizenYieldChangeCollection & GameCore::Definition::Repository::GetBuilding_CitizenYieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212310: lea    rax,[rdi+0x468]
    0x2212317: ret
    */
    throw "TODO: reconstruct 0x2212310";
}
// XP2 pending 0x2212320
const GameCore::Definition::Building_GreatPersonPointCollection & GameCore::Definition::Repository::GetBuilding_GreatPersonPointDefinitions() const {
    /* XP2 assembly
    0x2212320: lea    rax,[rdi+0x480]
    0x2212327: ret
    */
    throw "TODO: reconstruct 0x2212320";
}
// XP2 pending 0x2212330
const GameCore::Definition::Building_GreatWorkCollection & GameCore::Definition::Repository::GetBuilding_GreatWorkDefinitions() const {
    /* XP2 assembly
    0x2212330: lea    rax,[rdi+0x498]
    0x2212337: ret
    */
    throw "TODO: reconstruct 0x2212330";
}
// XP2 pending 0x2212340
const GameCore::Definition::Building_ResourceCostCollection & GameCore::Definition::Repository::GetBuilding_ResourceCostDefinitions() const {
    /* XP2 assembly
    0x2212340: lea    rax,[rdi+0x4b0]
    0x2212347: ret
    */
    throw "TODO: reconstruct 0x2212340";
}
// XP2 pending 0x2212350
const GameCore::Definition::Building_TourismBomb_XP2Collection & GameCore::Definition::Repository::GetBuilding_TourismBomb_XP2Definitions() const {
    /* XP2 assembly
    0x2212350: lea    rax,[rdi+0x4c8]
    0x2212357: ret
    */
    throw "TODO: reconstruct 0x2212350";
}
// XP2 pending 0x2212360
const GameCore::Definition::Building_XP2Collection & GameCore::Definition::Repository::GetBuilding_XP2Definitions() const {
    /* XP2 assembly
    0x2212360: lea    rax,[rdi+0x4f8]
    0x2212367: ret
    */
    throw "TODO: reconstruct 0x2212360";
}
// XP2 pending 0x2212370
const GameCore::Definition::Building_YieldChangeCollection & GameCore::Definition::Repository::GetBuilding_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212370: lea    rax,[rdi+0x528]
    0x2212377: ret
    */
    throw "TODO: reconstruct 0x2212370";
}
// XP2 pending 0x2212380
const GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & GameCore::Definition::Repository::GetBuilding_YieldChangeBonusWithPowerDefinitions() const {
    /* XP2 assembly
    0x2212380: lea    rax,[rdi+0x540]
    0x2212387: ret
    */
    throw "TODO: reconstruct 0x2212380";
}
// XP2 pending 0x2212390
const GameCore::Definition::Building_YieldDistrictCopyCollection & GameCore::Definition::Repository::GetBuilding_YieldDistrictCopyDefinitions() const {
    /* XP2 assembly
    0x2212390: lea    rax,[rdi+0x558]
    0x2212397: ret
    */
    throw "TODO: reconstruct 0x2212390";
}
// XP2 pending 0x22123a0
const GameCore::Definition::Building_YieldPerEraCollection & GameCore::Definition::Repository::GetBuilding_YieldPerEraDefinitions() const {
    /* XP2 assembly
    0x22123a0: lea    rax,[rdi+0x570]
    0x22123a7: ret
    */
    throw "TODO: reconstruct 0x22123a0";
}
// XP2 pending 0x22123b0
const GameCore::Definition::BuildingConditionCollection & GameCore::Definition::Repository::GetBuildingConditionDefinitions() const {
    /* XP2 assembly
    0x22123b0: lea    rax,[rdi+0x588]
    0x22123b7: ret
    */
    throw "TODO: reconstruct 0x22123b0";
}
// XP2 pending 0x22123c0
const GameCore::Definition::BuildingPrereqCollection & GameCore::Definition::Repository::GetBuildingPrereqDefinitions() const {
    /* XP2 assembly
    0x22123c0: lea    rax,[rdi+0x5b8]
    0x22123c7: ret
    */
    throw "TODO: reconstruct 0x22123c0";
}
// XP2 pending 0x22123d0
const GameCore::Definition::BuildingReplaceCollection & GameCore::Definition::Repository::GetBuildingReplaceDefinitions() const {
    /* XP2 assembly
    0x22123d0: lea    rax,[rdi+0x5d0]
    0x22123d7: ret
    */
    throw "TODO: reconstruct 0x22123d0";
}
// XP2 pending 0x22123e0
const GameCore::Definition::CalendarCollection & GameCore::Definition::Repository::GetCalendarDefinitions() const {
    /* XP2 assembly
    0x22123e0: lea    rax,[rdi+0x5e8]
    0x22123e7: ret
    */
    throw "TODO: reconstruct 0x22123e0";
}
// XP2 pending 0x22123f0
const GameCore::Definition::CityEventCollection & GameCore::Definition::Repository::GetCityEventDefinitions() const {
    /* XP2 assembly
    0x22123f0: lea    rax,[rdi+0x618]
    0x22123f7: ret
    */
    throw "TODO: reconstruct 0x22123f0";
}
// XP2 pending 0x2212400
const GameCore::Definition::CityNameCollection & GameCore::Definition::Repository::GetCityNameDefinitions() const {
    /* XP2 assembly
    0x2212400: lea    rax,[rdi+0x648]
    0x2212407: ret
    */
    throw "TODO: reconstruct 0x2212400";
}
// XP2 pending 0x2212410
const GameCore::Definition::CivicCollection & GameCore::Definition::Repository::GetCivicDefinitions() const {
    /* XP2 assembly
    0x2212410: lea    rax,[rdi+0x660]
    0x2212417: ret
    */
    throw "TODO: reconstruct 0x2212410";
}
// XP2 pending 0x2212420
const GameCore::Definition::Civic_XP2Collection & GameCore::Definition::Repository::GetCivic_XP2Definitions() const {
    /* XP2 assembly
    0x2212420: lea    rax,[rdi+0x690]
    0x2212427: ret
    */
    throw "TODO: reconstruct 0x2212420";
}
// XP2 pending 0x2212430
const GameCore::Definition::CivicPrereqCollection & GameCore::Definition::Repository::GetCivicPrereqDefinitions() const {
    /* XP2 assembly
    0x2212430: lea    rax,[rdi+0x6c0]
    0x2212437: ret
    */
    throw "TODO: reconstruct 0x2212430";
}
// XP2 pending 0x2212440
const GameCore::Definition::CivicRandomCostCollection & GameCore::Definition::Repository::GetCivicRandomCostDefinitions() const {
    /* XP2 assembly
    0x2212440: lea    rax,[rdi+0x6d8]
    0x2212447: ret
    */
    throw "TODO: reconstruct 0x2212440";
}
// XP2 pending 0x2212450
const GameCore::Definition::CivilizationCollection & GameCore::Definition::Repository::GetCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212450: lea    rax,[rdi+0x6f0]
    0x2212457: ret
    */
    throw "TODO: reconstruct 0x2212450";
}
// XP2 pending 0x2212460
const GameCore::Definition::CivilizationCitizenNameCollection & GameCore::Definition::Repository::GetCivilizationCitizenNameDefinitions() const {
    /* XP2 assembly
    0x2212460: lea    rax,[rdi+0x720]
    0x2212467: ret
    */
    throw "TODO: reconstruct 0x2212460";
}
// XP2 pending 0x2212470
const GameCore::Definition::CivilizationLeaderCollection & GameCore::Definition::Repository::GetCivilizationLeaderDefinitions() const {
    /* XP2 assembly
    0x2212470: lea    rax,[rdi+0x738]
    0x2212477: ret
    */
    throw "TODO: reconstruct 0x2212470";
}
// XP2 pending 0x2212480
const GameCore::Definition::CivilizationLevelCollection & GameCore::Definition::Repository::GetCivilizationLevelDefinitions() const {
    /* XP2 assembly
    0x2212480: lea    rax,[rdi+0x750]
    0x2212487: ret
    */
    throw "TODO: reconstruct 0x2212480";
}
// XP2 pending 0x2212490
const GameCore::Definition::CivilizationTraitCollection & GameCore::Definition::Repository::GetCivilizationTraitDefinitions() const {
    /* XP2 assembly
    0x2212490: lea    rax,[rdi+0x780]
    0x2212497: ret
    */
    throw "TODO: reconstruct 0x2212490";
}
// XP2 pending 0x22124a0
const GameCore::Definition::CoastalLowlandCollection & GameCore::Definition::Repository::GetCoastalLowlandDefinitions() const {
    /* XP2 assembly
    0x22124a0: lea    rax,[rdi+0x798]
    0x22124a7: ret
    */
    throw "TODO: reconstruct 0x22124a0";
}
// XP2 pending 0x22124b0
const GameCore::Definition::CommemorationModifiersCollection & GameCore::Definition::Repository::GetCommemorationModifiersDefinitions() const {
    /* XP2 assembly
    0x22124b0: lea    rax,[rdi+0x7c8]
    0x22124b7: ret
    */
    throw "TODO: reconstruct 0x22124b0";
}
// XP2 pending 0x22124c0
const GameCore::Definition::CommemorationTypeCollection & GameCore::Definition::Repository::GetCommemorationTypeDefinitions() const {
    /* XP2 assembly
    0x22124c0: lea    rax,[rdi+0x7e0]
    0x22124c7: ret
    */
    throw "TODO: reconstruct 0x22124c0";
}
// XP2 pending 0x22124d0
const GameCore::Definition::ComplimentModifiersCollection & GameCore::Definition::Repository::GetComplimentModifiersDefinitions() const {
    /* XP2 assembly
    0x22124d0: lea    rax,[rdi+0x810]
    0x22124d7: ret
    */
    throw "TODO: reconstruct 0x22124d0";
}
// XP2 pending 0x22124e0
const GameCore::Definition::CongressAiChangeCollection & GameCore::Definition::Repository::GetCongressAiChangeDefinitions() const {
    /* XP2 assembly
    0x22124e0: lea    rax,[rdi+0x828]
    0x22124e7: ret
    */
    throw "TODO: reconstruct 0x22124e0";
}
// XP2 pending 0x22124f0
const GameCore::Definition::ContinentCollection & GameCore::Definition::Repository::GetContinentDefinitions() const {
    /* XP2 assembly
    0x22124f0: lea    rax,[rdi+0x840]
    0x22124f7: ret
    */
    throw "TODO: reconstruct 0x22124f0";
}
// XP2 pending 0x2212500
const GameCore::Definition::CorporationNameCollection & GameCore::Definition::Repository::GetCorporationNameDefinitions() const {
    /* XP2 assembly
    0x2212500: lea    rax,[rdi+0x870]
    0x2212507: ret
    */
    throw "TODO: reconstruct 0x2212500";
}
// XP2 pending 0x2212510
const GameCore::Definition::DealItemCollection & GameCore::Definition::Repository::GetDealItemDefinitions() const {
    /* XP2 assembly
    0x2212510: lea    rax,[rdi+0x888]
    0x2212517: ret
    */
    throw "TODO: reconstruct 0x2212510";
}
// XP2 pending 0x2212520
const GameCore::Definition::DefeatCollection & GameCore::Definition::Repository::GetDefeatDefinitions() const {
    /* XP2 assembly
    0x2212520: lea    rax,[rdi+0x8b8]
    0x2212527: ret
    */
    throw "TODO: reconstruct 0x2212520";
}
// XP2 pending 0x2212530
const GameCore::Definition::DeforestationEffectCollection & GameCore::Definition::Repository::GetDeforestationEffectDefinitions() const {
    /* XP2 assembly
    0x2212530: lea    rax,[rdi+0x8e8]
    0x2212537: ret
    */
    throw "TODO: reconstruct 0x2212530";
}
// XP2 pending 0x2212540
const GameCore::Definition::DeforestationLevelCollection & GameCore::Definition::Repository::GetDeforestationLevelDefinitions() const {
    /* XP2 assembly
    0x2212540: lea    rax,[rdi+0x918]
    0x2212547: ret
    */
    throw "TODO: reconstruct 0x2212540";
}
// XP2 pending 0x2212550
const GameCore::Definition::DifficultyCollection & GameCore::Definition::Repository::GetDifficultyDefinitions() const {
    /* XP2 assembly
    0x2212550: lea    rax,[rdi+0x948]
    0x2212557: ret
    */
    throw "TODO: reconstruct 0x2212550";
}
// XP2 pending 0x2212560
const GameCore::Definition::DiplomaticActionCollection & GameCore::Definition::Repository::GetDiplomaticActionDefinitions() const {
    /* XP2 assembly
    0x2212560: lea    rax,[rdi+0x978]
    0x2212567: ret
    */
    throw "TODO: reconstruct 0x2212560";
}
// XP2 pending 0x2212570
const GameCore::Definition::DiplomaticAction_XP1Collection & GameCore::Definition::Repository::GetDiplomaticAction_XP1Definitions() const {
    /* XP2 assembly
    0x2212570: lea    rax,[rdi+0x9a8]
    0x2212577: ret
    */
    throw "TODO: reconstruct 0x2212570";
}
// XP2 pending 0x2212580
const GameCore::Definition::DiplomaticAction_XP2Collection & GameCore::Definition::Repository::GetDiplomaticAction_XP2Definitions() const {
    /* XP2 assembly
    0x2212580: lea    rax,[rdi+0x9d8]
    0x2212587: ret
    */
    throw "TODO: reconstruct 0x2212580";
}
// XP2 pending 0x2212590
const GameCore::Definition::DiplomaticStartStateCollection & GameCore::Definition::Repository::GetDiplomaticStartStateDefinitions() const {
    /* XP2 assembly
    0x2212590: lea    rax,[rdi+0xa08]
    0x2212597: ret
    */
    throw "TODO: reconstruct 0x2212590";
}
// XP2 pending 0x22125a0
const GameCore::Definition::DiplomaticStateCollection & GameCore::Definition::Repository::GetDiplomaticStateDefinitions() const {
    /* XP2 assembly
    0x22125a0: lea    rax,[rdi+0xa20]
    0x22125a7: ret
    */
    throw "TODO: reconstruct 0x22125a0";
}
// XP2 pending 0x22125b0
const GameCore::Definition::DiplomaticStateActionCollection & GameCore::Definition::Repository::GetDiplomaticStateActionDefinitions() const {
    /* XP2 assembly
    0x22125b0: lea    rax,[rdi+0xa50]
    0x22125b7: ret
    */
    throw "TODO: reconstruct 0x22125b0";
}
// XP2 pending 0x22125c0
const GameCore::Definition::DiplomaticStateTransitionCollection & GameCore::Definition::Repository::GetDiplomaticStateTransitionDefinitions() const {
    /* XP2 assembly
    0x22125c0: lea    rax,[rdi+0xa68]
    0x22125c7: ret
    */
    throw "TODO: reconstruct 0x22125c0";
}
// XP2 pending 0x22125d0
const GameCore::Definition::DiplomaticTriggerCollection & GameCore::Definition::Repository::GetDiplomaticTriggerDefinitions() const {
    /* XP2 assembly
    0x22125d0: lea    rax,[rdi+0xa80]
    0x22125d7: ret
    */
    throw "TODO: reconstruct 0x22125d0";
}
// XP2 pending 0x22125e0
const GameCore::Definition::DiplomaticTriggeredTransitionCollection & GameCore::Definition::Repository::GetDiplomaticTriggeredTransitionDefinitions() const {
    /* XP2 assembly
    0x22125e0: lea    rax,[rdi+0xab0]
    0x22125e7: ret
    */
    throw "TODO: reconstruct 0x22125e0";
}
// XP2 pending 0x22125f0
const GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & GameCore::Definition::Repository::GetDiplomaticTriggers_RequiredStateDefinitions() const {
    /* XP2 assembly
    0x22125f0: lea    rax,[rdi+0xac8]
    0x22125f7: ret
    */
    throw "TODO: reconstruct 0x22125f0";
}
// XP2 pending 0x2212600
const GameCore::Definition::DiplomaticVisibilitySourceCollection & GameCore::Definition::Repository::GetDiplomaticVisibilitySourceDefinitions() const {
    /* XP2 assembly
    0x2212600: lea    rax,[rdi+0xae0]
    0x2212607: ret
    */
    throw "TODO: reconstruct 0x2212600";
}
// XP2 pending 0x2212610
const GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & GameCore::Definition::Repository::GetDiplomaticVisibilitySource_XP1Definitions() const {
    /* XP2 assembly
    0x2212610: lea    rax,[rdi+0xb10]
    0x2212617: ret
    */
    throw "TODO: reconstruct 0x2212610";
}
// XP2 pending 0x2212620
const GameCore::Definition::DiscussionCollection & GameCore::Definition::Repository::GetDiscussionDefinitions() const {
    /* XP2 assembly
    0x2212620: lea    rax,[rdi+0xb40]
    0x2212627: ret
    */
    throw "TODO: reconstruct 0x2212620";
}
// XP2 pending 0x2212630
const GameCore::Definition::DistrictCollection & GameCore::Definition::Repository::GetDistrictDefinitions() const {
    /* XP2 assembly
    0x2212630: lea    rax,[rdi+0xb70]
    0x2212637: ret
    */
    throw "TODO: reconstruct 0x2212630";
}
// XP2 pending 0x2212640
const GameCore::Definition::District_AdjacencyCollection & GameCore::Definition::Repository::GetDistrict_AdjacencyDefinitions() const {
    /* XP2 assembly
    0x2212640: lea    rax,[rdi+0xba0]
    0x2212647: ret
    */
    throw "TODO: reconstruct 0x2212640";
}
// XP2 pending 0x2212650
const GameCore::Definition::District_BuildChargeProductionCollection & GameCore::Definition::Repository::GetDistrict_BuildChargeProductionDefinitions() const {
    /* XP2 assembly
    0x2212650: lea    rax,[rdi+0xbb8]
    0x2212657: ret
    */
    throw "TODO: reconstruct 0x2212650";
}
// XP2 pending 0x2212660
const GameCore::Definition::District_CitizenGreatPersonPointCollection & GameCore::Definition::Repository::GetDistrict_CitizenGreatPersonPointDefinitions() const {
    /* XP2 assembly
    0x2212660: lea    rax,[rdi+0xbd0]
    0x2212667: ret
    */
    throw "TODO: reconstruct 0x2212660";
}
// XP2 pending 0x2212670
const GameCore::Definition::District_CitizenYieldChangeCollection & GameCore::Definition::Repository::GetDistrict_CitizenYieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212670: lea    rax,[rdi+0xbe8]
    0x2212677: ret
    */
    throw "TODO: reconstruct 0x2212670";
}
// XP2 pending 0x2212680
const GameCore::Definition::District_GreatPersonPointCollection & GameCore::Definition::Repository::GetDistrict_GreatPersonPointDefinitions() const {
    /* XP2 assembly
    0x2212680: lea    rax,[rdi+0xc00]
    0x2212687: ret
    */
    throw "TODO: reconstruct 0x2212680";
}
// XP2 pending 0x2212690
const GameCore::Definition::District_TradeRouteYieldCollection & GameCore::Definition::Repository::GetDistrict_TradeRouteYieldDefinitions() const {
    /* XP2 assembly
    0x2212690: lea    rax,[rdi+0xc18]
    0x2212697: ret
    */
    throw "TODO: reconstruct 0x2212690";
}
// XP2 pending 0x22126a0
const GameCore::Definition::District_XP2Collection & GameCore::Definition::Repository::GetDistrict_XP2Definitions() const {
    /* XP2 assembly
    0x22126a0: lea    rax,[rdi+0xc30]
    0x22126a7: ret
    */
    throw "TODO: reconstruct 0x22126a0";
}
// XP2 pending 0x22126b0
const GameCore::Definition::DistrictReplaceCollection & GameCore::Definition::Repository::GetDistrictReplaceDefinitions() const {
    /* XP2 assembly
    0x22126b0: lea    rax,[rdi+0xc60]
    0x22126b7: ret
    */
    throw "TODO: reconstruct 0x22126b0";
}
// XP2 pending 0x22126c0
const GameCore::Definition::EmergencyAllianceCollection & GameCore::Definition::Repository::GetEmergencyAllianceDefinitions() const {
    /* XP2 assembly
    0x22126c0: lea    rax,[rdi+0xc90]
    0x22126c7: ret
    */
    throw "TODO: reconstruct 0x22126c0";
}
// XP2 pending 0x22126d0
const GameCore::Definition::EmergencyAlliance_XP2Collection & GameCore::Definition::Repository::GetEmergencyAlliance_XP2Definitions() const {
    /* XP2 assembly
    0x22126d0: lea    rax,[rdi+0xcc0]
    0x22126d7: ret
    */
    throw "TODO: reconstruct 0x22126d0";
}
// XP2 pending 0x22126e0
const GameCore::Definition::EmergencyBuffCollection & GameCore::Definition::Repository::GetEmergencyBuffDefinitions() const {
    /* XP2 assembly
    0x22126e0: lea    rax,[rdi+0xcf0]
    0x22126e7: ret
    */
    throw "TODO: reconstruct 0x22126e0";
}
// XP2 pending 0x22126f0
const GameCore::Definition::EmergencyGoalTextCollection & GameCore::Definition::Repository::GetEmergencyGoalTextDefinitions() const {
    /* XP2 assembly
    0x22126f0: lea    rax,[rdi+0xd08]
    0x22126f7: ret
    */
    throw "TODO: reconstruct 0x22126f0";
}
// XP2 pending 0x2212700
const GameCore::Definition::EmergencyRewardCollection & GameCore::Definition::Repository::GetEmergencyRewardDefinitions() const {
    /* XP2 assembly
    0x2212700: lea    rax,[rdi+0xd38]
    0x2212707: ret
    */
    throw "TODO: reconstruct 0x2212700";
}
// XP2 pending 0x2212710
const GameCore::Definition::EmergencyScoreSourceCollection & GameCore::Definition::Repository::GetEmergencyScoreSourceDefinitions() const {
    /* XP2 assembly
    0x2212710: lea    rax,[rdi+0xd50]
    0x2212717: ret
    */
    throw "TODO: reconstruct 0x2212710";
}
// XP2 pending 0x2212720
const GameCore::Definition::EmergencyTextCollection & GameCore::Definition::Repository::GetEmergencyTextDefinitions() const {
    /* XP2 assembly
    0x2212720: lea    rax,[rdi+0xd80]
    0x2212727: ret
    */
    throw "TODO: reconstruct 0x2212720";
}
// XP2 pending 0x2212730
const GameCore::Definition::EraCollection & GameCore::Definition::Repository::GetEraDefinitions() const {
    /* XP2 assembly
    0x2212730: lea    rax,[rdi+0xdb0]
    0x2212737: ret
    */
    throw "TODO: reconstruct 0x2212730";
}
// XP2 pending 0x2212740
const GameCore::Definition::Era_XP1Collection & GameCore::Definition::Repository::GetEra_XP1Definitions() const {
    /* XP2 assembly
    0x2212740: lea    rax,[rdi+0xde0]
    0x2212747: ret
    */
    throw "TODO: reconstruct 0x2212740";
}
// XP2 pending 0x2212750
const GameCore::Definition::Era_XP2Collection & GameCore::Definition::Repository::GetEra_XP2Definitions() const {
    /* XP2 assembly
    0x2212750: lea    rax,[rdi+0xe10]
    0x2212757: ret
    */
    throw "TODO: reconstruct 0x2212750";
}
// XP2 pending 0x2212760
const GameCore::Definition::ExcludedAdjacencyCollection & GameCore::Definition::Repository::GetExcludedAdjacencyDefinitions() const {
    /* XP2 assembly
    0x2212760: lea    rax,[rdi+0xe40]
    0x2212767: ret
    */
    throw "TODO: reconstruct 0x2212760";
}
// XP2 pending 0x2212770
const GameCore::Definition::ExcludedDistrictCollection & GameCore::Definition::Repository::GetExcludedDistrictDefinitions() const {
    /* XP2 assembly
    0x2212770: lea    rax,[rdi+0xe58]
    0x2212777: ret
    */
    throw "TODO: reconstruct 0x2212770";
}
// XP2 pending 0x2212780
const GameCore::Definition::ExcludedGreatPersonClassCollection & GameCore::Definition::Repository::GetExcludedGreatPersonClassDefinitions() const {
    /* XP2 assembly
    0x2212780: lea    rax,[rdi+0xe70]
    0x2212787: ret
    */
    throw "TODO: reconstruct 0x2212780";
}
// XP2 pending 0x2212790
const GameCore::Definition::ExclusiveAgendaCollection & GameCore::Definition::Repository::GetExclusiveAgendaDefinitions() const {
    /* XP2 assembly
    0x2212790: lea    rax,[rdi+0xe88]
    0x2212797: ret
    */
    throw "TODO: reconstruct 0x2212790";
}
// XP2 pending 0x22127a0
const GameCore::Definition::FavoredReligionCollection & GameCore::Definition::Repository::GetFavoredReligionDefinitions() const {
    /* XP2 assembly
    0x22127a0: lea    rax,[rdi+0xea0]
    0x22127a7: ret
    */
    throw "TODO: reconstruct 0x22127a0";
}
// XP2 pending 0x22127b0
const GameCore::Definition::FeatureCollection & GameCore::Definition::Repository::GetFeatureDefinitions() const {
    /* XP2 assembly
    0x22127b0: lea    rax,[rdi+0xeb8]
    0x22127b7: ret
    */
    throw "TODO: reconstruct 0x22127b0";
}
// XP2 pending 0x22127c0
const GameCore::Definition::Feature_AdjacentYieldCollection & GameCore::Definition::Repository::GetFeature_AdjacentYieldDefinitions() const {
    /* XP2 assembly
    0x22127c0: lea    rax,[rdi+0xee8]
    0x22127c7: ret
    */
    throw "TODO: reconstruct 0x22127c0";
}
// XP2 pending 0x22127d0
const GameCore::Definition::Feature_FloodplainCollection & GameCore::Definition::Repository::GetFeature_FloodplainDefinitions() const {
    /* XP2 assembly
    0x22127d0: lea    rax,[rdi+0xf00]
    0x22127d7: ret
    */
    throw "TODO: reconstruct 0x22127d0";
}
// XP2 pending 0x22127e0
const GameCore::Definition::Feature_RemoveCollection & GameCore::Definition::Repository::GetFeature_RemoveDefinitions() const {
    /* XP2 assembly
    0x22127e0: lea    rax,[rdi+0xf30]
    0x22127e7: ret
    */
    throw "TODO: reconstruct 0x22127e0";
}
// XP2 pending 0x22127f0
const GameCore::Definition::Feature_UnitMovementCollection & GameCore::Definition::Repository::GetFeature_UnitMovementDefinitions() const {
    /* XP2 assembly
    0x22127f0: lea    rax,[rdi+0xf48]
    0x22127f7: ret
    */
    throw "TODO: reconstruct 0x22127f0";
}
// XP2 pending 0x2212800
const GameCore::Definition::Feature_XP2Collection & GameCore::Definition::Repository::GetFeature_XP2Definitions() const {
    /* XP2 assembly
    0x2212800: lea    rax,[rdi+0xf78]
    0x2212807: ret
    */
    throw "TODO: reconstruct 0x2212800";
}
// XP2 pending 0x2212810
const GameCore::Definition::Feature_YieldChangeCollection & GameCore::Definition::Repository::GetFeature_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212810: lea    rax,[rdi+0xfa8]
    0x2212817: ret
    */
    throw "TODO: reconstruct 0x2212810";
}
// XP2 pending 0x2212820
const GameCore::Definition::FlavorCollection & GameCore::Definition::Repository::GetFlavorDefinitions() const {
    /* XP2 assembly
    0x2212820: lea    rax,[rdi+0xfc0]
    0x2212827: ret
    */
    throw "TODO: reconstruct 0x2212820";
}
// XP2 pending 0x2212830
const GameCore::Definition::GameSpeedCollection & GameCore::Definition::Repository::GetGameSpeedDefinitions() const {
    /* XP2 assembly
    0x2212830: lea    rax,[rdi+0xff0]
    0x2212837: ret
    */
    throw "TODO: reconstruct 0x2212830";
}
// XP2 pending 0x2212840
const GameCore::Definition::GameSpeed_DurationCollection & GameCore::Definition::Repository::GetGameSpeed_DurationDefinitions() const {
    /* XP2 assembly
    0x2212840: lea    rax,[rdi+0x1020]
    0x2212847: ret
    */
    throw "TODO: reconstruct 0x2212840";
}
// XP2 pending 0x2212850
const GameCore::Definition::GameSpeed_ScalingCollection & GameCore::Definition::Repository::GetGameSpeed_ScalingDefinitions() const {
    /* XP2 assembly
    0x2212850: lea    rax,[rdi+0x1038]
    0x2212857: ret
    */
    throw "TODO: reconstruct 0x2212850";
}
// XP2 pending 0x2212860
const GameCore::Definition::GameSpeed_TurnCollection & GameCore::Definition::Repository::GetGameSpeed_TurnDefinitions() const {
    /* XP2 assembly
    0x2212860: lea    rax,[rdi+0x1068]
    0x2212867: ret
    */
    throw "TODO: reconstruct 0x2212860";
}
// XP2 pending 0x2212870
const GameCore::Definition::GoodyHutCollection & GameCore::Definition::Repository::GetGoodyHutDefinitions() const {
    /* XP2 assembly
    0x2212870: lea    rax,[rdi+0x1080]
    0x2212877: ret
    */
    throw "TODO: reconstruct 0x2212870";
}
// XP2 pending 0x2212880
const GameCore::Definition::GoodyHutSubTypeCollection & GameCore::Definition::Repository::GetGoodyHutSubTypeDefinitions() const {
    /* XP2 assembly
    0x2212880: lea    rax,[rdi+0x10b0]
    0x2212887: ret
    */
    throw "TODO: reconstruct 0x2212880";
}
// XP2 pending 0x2212890
const GameCore::Definition::GoodyHutSubType_XP2Collection & GameCore::Definition::Repository::GetGoodyHutSubType_XP2Definitions() const {
    /* XP2 assembly
    0x2212890: lea    rax,[rdi+0x10e0]
    0x2212897: ret
    */
    throw "TODO: reconstruct 0x2212890";
}
// XP2 pending 0x22128a0
const GameCore::Definition::GossipCollection & GameCore::Definition::Repository::GetGossipDefinitions() const {
    /* XP2 assembly
    0x22128a0: lea    rax,[rdi+0x1110]
    0x22128a7: ret
    */
    throw "TODO: reconstruct 0x22128a0";
}
// XP2 pending 0x22128b0
const GameCore::Definition::GovernmentCollection & GameCore::Definition::Repository::GetGovernmentDefinitions() const {
    /* XP2 assembly
    0x22128b0: lea    rax,[rdi+0x1140]
    0x22128b7: ret
    */
    throw "TODO: reconstruct 0x22128b0";
}
// XP2 pending 0x22128c0
const GameCore::Definition::Government_SlotCountCollection & GameCore::Definition::Repository::GetGovernment_SlotCountDefinitions() const {
    /* XP2 assembly
    0x22128c0: lea    rax,[rdi+0x1170]
    0x22128c7: ret
    */
    throw "TODO: reconstruct 0x22128c0";
}
// XP2 pending 0x22128d0
const GameCore::Definition::Government_XP2Collection & GameCore::Definition::Repository::GetGovernment_XP2Definitions() const {
    /* XP2 assembly
    0x22128d0: lea    rax,[rdi+0x1188]
    0x22128d7: ret
    */
    throw "TODO: reconstruct 0x22128d0";
}
// XP2 pending 0x22128e0
const GameCore::Definition::GovernmentBonusNameCollection & GameCore::Definition::Repository::GetGovernmentBonusNameDefinitions() const {
    /* XP2 assembly
    0x22128e0: lea    rax,[rdi+0x11b8]
    0x22128e7: ret
    */
    throw "TODO: reconstruct 0x22128e0";
}
// XP2 pending 0x22128f0
const GameCore::Definition::GovernmentSlotCollection & GameCore::Definition::Repository::GetGovernmentSlotDefinitions() const {
    /* XP2 assembly
    0x22128f0: lea    rax,[rdi+0x11e8]
    0x22128f7: ret
    */
    throw "TODO: reconstruct 0x22128f0";
}
// XP2 pending 0x2212900
const GameCore::Definition::GovernmentTierCollection & GameCore::Definition::Repository::GetGovernmentTierDefinitions() const {
    /* XP2 assembly
    0x2212900: lea    rax,[rdi+0x1218]
    0x2212907: ret
    */
    throw "TODO: reconstruct 0x2212900";
}
// XP2 pending 0x2212910
const GameCore::Definition::GovernorCollection & GameCore::Definition::Repository::GetGovernorDefinitions() const {
    /* XP2 assembly
    0x2212910: lea    rax,[rdi+0x1248]
    0x2212917: ret
    */
    throw "TODO: reconstruct 0x2212910";
}
// XP2 pending 0x2212920
const GameCore::Definition::Governor_XP2Collection & GameCore::Definition::Repository::GetGovernor_XP2Definitions() const {
    /* XP2 assembly
    0x2212920: lea    rax,[rdi+0x1278]
    0x2212927: ret
    */
    throw "TODO: reconstruct 0x2212920";
}
// XP2 pending 0x2212930
const GameCore::Definition::GovernorCannotAssignCollection & GameCore::Definition::Repository::GetGovernorCannotAssignDefinitions() const {
    /* XP2 assembly
    0x2212930: lea    rax,[rdi+0x12a8]
    0x2212937: ret
    */
    throw "TODO: reconstruct 0x2212930";
}
// XP2 pending 0x2212940
const GameCore::Definition::GovernorModifiersCollection & GameCore::Definition::Repository::GetGovernorModifiersDefinitions() const {
    /* XP2 assembly
    0x2212940: lea    rax,[rdi+0x12d8]
    0x2212947: ret
    */
    throw "TODO: reconstruct 0x2212940";
}
// XP2 pending 0x2212950
const GameCore::Definition::GovernorPromotionCollection & GameCore::Definition::Repository::GetGovernorPromotionDefinitions() const {
    /* XP2 assembly
    0x2212950: lea    rax,[rdi+0x12f0]
    0x2212957: ret
    */
    throw "TODO: reconstruct 0x2212950";
}
// XP2 pending 0x2212960
const GameCore::Definition::GovernorPromotionConditionCollection & GameCore::Definition::Repository::GetGovernorPromotionConditionDefinitions() const {
    /* XP2 assembly
    0x2212960: lea    rax,[rdi+0x1320]
    0x2212967: ret
    */
    throw "TODO: reconstruct 0x2212960";
}
// XP2 pending 0x2212970
const GameCore::Definition::GovernorPromotionModifierCollection & GameCore::Definition::Repository::GetGovernorPromotionModifierDefinitions() const {
    /* XP2 assembly
    0x2212970: lea    rax,[rdi+0x1350]
    0x2212977: ret
    */
    throw "TODO: reconstruct 0x2212970";
}
// XP2 pending 0x2212980
const GameCore::Definition::GovernorPromotionPrereqCollection & GameCore::Definition::Repository::GetGovernorPromotionPrereqDefinitions() const {
    /* XP2 assembly
    0x2212980: lea    rax,[rdi+0x1368]
    0x2212987: ret
    */
    throw "TODO: reconstruct 0x2212980";
}
// XP2 pending 0x2212990
const GameCore::Definition::GovernorPromotionSetCollection & GameCore::Definition::Repository::GetGovernorPromotionSetDefinitions() const {
    /* XP2 assembly
    0x2212990: lea    rax,[rdi+0x1380]
    0x2212997: ret
    */
    throw "TODO: reconstruct 0x2212990";
}
// XP2 pending 0x22129a0
const GameCore::Definition::GovernorReplaceCollection & GameCore::Definition::Repository::GetGovernorReplaceDefinitions() const {
    /* XP2 assembly
    0x22129a0: lea    rax,[rdi+0x1398]
    0x22129a7: ret
    */
    throw "TODO: reconstruct 0x22129a0";
}
// XP2 pending 0x22129b0
const GameCore::Definition::GreatPersonClassCollection & GameCore::Definition::Repository::GetGreatPersonClassDefinitions() const {
    /* XP2 assembly
    0x22129b0: lea    rax,[rdi+0x13b0]
    0x22129b7: ret
    */
    throw "TODO: reconstruct 0x22129b0";
}
// XP2 pending 0x22129c0
const GameCore::Definition::GreatPersonIndividualCollection & GameCore::Definition::Repository::GetGreatPersonIndividualDefinitions() const {
    /* XP2 assembly
    0x22129c0: lea    rax,[rdi+0x13e0]
    0x22129c7: ret
    */
    throw "TODO: reconstruct 0x22129c0";
}
// XP2 pending 0x22129d0
const GameCore::Definition::GreatWorkCollection & GameCore::Definition::Repository::GetGreatWorkDefinitions() const {
    /* XP2 assembly
    0x22129d0: lea    rax,[rdi+0x1410]
    0x22129d7: ret
    */
    throw "TODO: reconstruct 0x22129d0";
}
// XP2 pending 0x22129e0
const GameCore::Definition::GreatWork_ImprovementTypeCollection & GameCore::Definition::Repository::GetGreatWork_ImprovementTypeDefinitions() const {
    /* XP2 assembly
    0x22129e0: lea    rax,[rdi+0x1440]
    0x22129e7: ret
    */
    throw "TODO: reconstruct 0x22129e0";
}
// XP2 pending 0x22129f0
const GameCore::Definition::GreatWork_MODECollection & GameCore::Definition::Repository::GetGreatWork_MODEDefinitions() const {
    /* XP2 assembly
    0x22129f0: lea    rax,[rdi+0x1470]
    0x22129f7: ret
    */
    throw "TODO: reconstruct 0x22129f0";
}
// XP2 pending 0x2212a00
const GameCore::Definition::GreatWork_ValidSubTypeCollection & GameCore::Definition::Repository::GetGreatWork_ValidSubTypeDefinitions() const {
    /* XP2 assembly
    0x2212a00: lea    rax,[rdi+0x14a0]
    0x2212a07: ret
    */
    throw "TODO: reconstruct 0x2212a00";
}
// XP2 pending 0x2212a10
const GameCore::Definition::GreatWork_YieldChangeCollection & GameCore::Definition::Repository::GetGreatWork_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212a10: lea    rax,[rdi+0x14b8]
    0x2212a17: ret
    */
    throw "TODO: reconstruct 0x2212a10";
}
// XP2 pending 0x2212a20
const GameCore::Definition::GreatWorkModifierCollection & GameCore::Definition::Repository::GetGreatWorkModifierDefinitions() const {
    /* XP2 assembly
    0x2212a20: lea    rax,[rdi+0x14d0]
    0x2212a27: ret
    */
    throw "TODO: reconstruct 0x2212a20";
}
// XP2 pending 0x2212a30
const GameCore::Definition::GreatWorkObjectTypeCollection & GameCore::Definition::Repository::GetGreatWorkObjectTypeDefinitions() const {
    /* XP2 assembly
    0x2212a30: lea    rax,[rdi+0x14e8]
    0x2212a37: ret
    */
    throw "TODO: reconstruct 0x2212a30";
}
// XP2 pending 0x2212a40
const GameCore::Definition::GreatWorkSlotTypeCollection & GameCore::Definition::Repository::GetGreatWorkSlotTypeDefinitions() const {
    /* XP2 assembly
    0x2212a40: lea    rax,[rdi+0x1518]
    0x2212a47: ret
    */
    throw "TODO: reconstruct 0x2212a40";
}
// XP2 pending 0x2212a50
const GameCore::Definition::HappinessCollection & GameCore::Definition::Repository::GetHappinessDefinitions() const {
    /* XP2 assembly
    0x2212a50: lea    rax,[rdi+0x1548]
    0x2212a57: ret
    */
    throw "TODO: reconstruct 0x2212a50";
}
// XP2 pending 0x2212a60
const GameCore::Definition::Happiness_XP1Collection & GameCore::Definition::Repository::GetHappiness_XP1Definitions() const {
    /* XP2 assembly
    0x2212a60: lea    rax,[rdi+0x1578]
    0x2212a67: ret
    */
    throw "TODO: reconstruct 0x2212a60";
}
// XP2 pending 0x2212a70
const GameCore::Definition::HeroClassCollection & GameCore::Definition::Repository::GetHeroClassDefinitions() const {
    /* XP2 assembly
    0x2212a70: lea    rax,[rdi+0x15a8]
    0x2212a77: ret
    */
    throw "TODO: reconstruct 0x2212a70";
}
// XP2 pending 0x2212a80
const GameCore::Definition::HeroClassProgressionCollection & GameCore::Definition::Repository::GetHeroClassProgressionDefinitions() const {
    /* XP2 assembly
    0x2212a80: lea    rax,[rdi+0x15d8]
    0x2212a87: ret
    */
    throw "TODO: reconstruct 0x2212a80";
}
// XP2 pending 0x2212a90
const GameCore::Definition::HeroClassUnitCommandCollection & GameCore::Definition::Repository::GetHeroClassUnitCommandDefinitions() const {
    /* XP2 assembly
    0x2212a90: lea    rax,[rdi+0x15f0]
    0x2212a97: ret
    */
    throw "TODO: reconstruct 0x2212a90";
}
// XP2 pending 0x2212aa0
const GameCore::Definition::ImprovementCollection & GameCore::Definition::Repository::GetImprovementDefinitions() const {
    /* XP2 assembly
    0x2212aa0: lea    rax,[rdi+0x1608]
    0x2212aa7: ret
    */
    throw "TODO: reconstruct 0x2212aa0";
}
// XP2 pending 0x2212ab0
const GameCore::Definition::Improvement_AdjacencyCollection & GameCore::Definition::Repository::GetImprovement_AdjacencyDefinitions() const {
    /* XP2 assembly
    0x2212ab0: lea    rax,[rdi+0x1638]
    0x2212ab7: ret
    */
    throw "TODO: reconstruct 0x2212ab0";
}
// XP2 pending 0x2212ac0
const GameCore::Definition::Improvement_BonusYieldChangeCollection & GameCore::Definition::Repository::GetImprovement_BonusYieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212ac0: lea    rax,[rdi+0x1650]
    0x2212ac7: ret
    */
    throw "TODO: reconstruct 0x2212ac0";
}
// XP2 pending 0x2212ad0
const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & GameCore::Definition::Repository::GetImprovement_InvalidAdjacentFeatureDefinitions() const {
    /* XP2 assembly
    0x2212ad0: lea    rax,[rdi+0x1668]
    0x2212ad7: ret
    */
    throw "TODO: reconstruct 0x2212ad0";
}
// XP2 pending 0x2212ae0
const GameCore::Definition::Improvement_MODECollection & GameCore::Definition::Repository::GetImprovement_MODEDefinitions() const {
    /* XP2 assembly
    0x2212ae0: lea    rax,[rdi+0x1680]
    0x2212ae7: ret
    */
    throw "TODO: reconstruct 0x2212ae0";
}
// XP2 pending 0x2212af0
const GameCore::Definition::Improvement_TourismCollection & GameCore::Definition::Repository::GetImprovement_TourismDefinitions() const {
    /* XP2 assembly
    0x2212af0: lea    rax,[rdi+0x16b0]
    0x2212af7: ret
    */
    throw "TODO: reconstruct 0x2212af0";
}
// XP2 pending 0x2212b00
const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & GameCore::Definition::Repository::GetImprovement_ValidAdjacentResourceDefinitions() const {
    /* XP2 assembly
    0x2212b00: lea    rax,[rdi+0x16e0]
    0x2212b07: ret
    */
    throw "TODO: reconstruct 0x2212b00";
}
// XP2 pending 0x2212b10
const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & GameCore::Definition::Repository::GetImprovement_ValidAdjacentTerrainDefinitions() const {
    /* XP2 assembly
    0x2212b10: lea    rax,[rdi+0x16f8]
    0x2212b17: ret
    */
    throw "TODO: reconstruct 0x2212b10";
}
// XP2 pending 0x2212b20
const GameCore::Definition::Improvement_ValidBuildUnitCollection & GameCore::Definition::Repository::GetImprovement_ValidBuildUnitDefinitions() const {
    /* XP2 assembly
    0x2212b20: lea    rax,[rdi+0x1710]
    0x2212b27: ret
    */
    throw "TODO: reconstruct 0x2212b20";
}
// XP2 pending 0x2212b30
const GameCore::Definition::Improvement_ValidFeatureCollection & GameCore::Definition::Repository::GetImprovement_ValidFeatureDefinitions() const {
    /* XP2 assembly
    0x2212b30: lea    rax,[rdi+0x1728]
    0x2212b37: ret
    */
    throw "TODO: reconstruct 0x2212b30";
}
// XP2 pending 0x2212b40
const GameCore::Definition::Improvement_ValidResourceCollection & GameCore::Definition::Repository::GetImprovement_ValidResourceDefinitions() const {
    /* XP2 assembly
    0x2212b40: lea    rax,[rdi+0x1740]
    0x2212b47: ret
    */
    throw "TODO: reconstruct 0x2212b40";
}
// XP2 pending 0x2212b50
const GameCore::Definition::Improvement_ValidTerrainCollection & GameCore::Definition::Repository::GetImprovement_ValidTerrainDefinitions() const {
    /* XP2 assembly
    0x2212b50: lea    rax,[rdi+0x1758]
    0x2212b57: ret
    */
    throw "TODO: reconstruct 0x2212b50";
}
// XP2 pending 0x2212b60
const GameCore::Definition::Improvement_XP2Collection & GameCore::Definition::Repository::GetImprovement_XP2Definitions() const {
    /* XP2 assembly
    0x2212b60: lea    rax,[rdi+0x1770]
    0x2212b67: ret
    */
    throw "TODO: reconstruct 0x2212b60";
}
// XP2 pending 0x2212b70
const GameCore::Definition::Improvement_YieldChangeCollection & GameCore::Definition::Repository::GetImprovement_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x2212b70: lea    rax,[rdi+0x17a0]
    0x2212b77: ret
    */
    throw "TODO: reconstruct 0x2212b70";
}
// XP2 pending 0x2212b80
const GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection & GameCore::Definition::Repository::GetImprovement_YieldsOutsideTerritoryDefinitions() const {
    /* XP2 assembly
    0x2212b80: lea    rax,[rdi+0x17b8]
    0x2212b87: ret
    */
    throw "TODO: reconstruct 0x2212b80";
}
// XP2 pending 0x2212b90
const GameCore::Definition::KindCollection & GameCore::Definition::Repository::GetKindDefinitions() const {
    /* XP2 assembly
    0x2212b90: lea    rax,[rdi+0x17e8]
    0x2212b97: ret
    */
    throw "TODO: reconstruct 0x2212b90";
}
// XP2 pending 0x2212ba0
const GameCore::Definition::LeaderCollection & GameCore::Definition::Repository::GetLeaderDefinitions() const {
    /* XP2 assembly
    0x2212ba0: lea    rax,[rdi+0x1800]
    0x2212ba7: ret
    */
    throw "TODO: reconstruct 0x2212ba0";
}
// XP2 pending 0x2212bb0
const GameCore::Definition::Leader_XP2Collection & GameCore::Definition::Repository::GetLeader_XP2Definitions() const {
    /* XP2 assembly
    0x2212bb0: lea    rax,[rdi+0x1830]
    0x2212bb7: ret
    */
    throw "TODO: reconstruct 0x2212bb0";
}
// XP2 pending 0x2212bc0
const GameCore::Definition::LeaderTraitCollection & GameCore::Definition::Repository::GetLeaderTraitDefinitions() const {
    /* XP2 assembly
    0x2212bc0: lea    rax,[rdi+0x1860]
    0x2212bc7: ret
    */
    throw "TODO: reconstruct 0x2212bc0";
}
// XP2 pending 0x2212bd0
const GameCore::Definition::LoyaltyLevelCollection & GameCore::Definition::Repository::GetLoyaltyLevelDefinitions() const {
    /* XP2 assembly
    0x2212bd0: lea    rax,[rdi+0x1878]
    0x2212bd7: ret
    */
    throw "TODO: reconstruct 0x2212bd0";
}
// XP2 pending 0x2212be0
const GameCore::Definition::MajorStartingUnitCollection & GameCore::Definition::Repository::GetMajorStartingUnitDefinitions() const {
    /* XP2 assembly
    0x2212be0: lea    rax,[rdi+0x18a8]
    0x2212be7: ret
    */
    throw "TODO: reconstruct 0x2212be0";
}
// XP2 pending 0x2212bf0
const GameCore::Definition::MapCollection & GameCore::Definition::Repository::GetMapDefinitions() const {
    /* XP2 assembly
    0x2212bf0: lea    rax,[rdi+0x18c0]
    0x2212bf7: ret
    */
    throw "TODO: reconstruct 0x2212bf0";
}
// XP2 pending 0x2212c00
const GameCore::Definition::Map_GreatPersonClassCollection & GameCore::Definition::Repository::GetMap_GreatPersonClassDefinitions() const {
    /* XP2 assembly
    0x2212c00: lea    rax,[rdi+0x18f0]
    0x2212c07: ret
    */
    throw "TODO: reconstruct 0x2212c00";
}
// XP2 pending 0x2212c10
const GameCore::Definition::Map_XP2Collection & GameCore::Definition::Repository::GetMap_XP2Definitions() const {
    /* XP2 assembly
    0x2212c10: lea    rax,[rdi+0x1908]
    0x2212c17: ret
    */
    throw "TODO: reconstruct 0x2212c10";
}
// XP2 pending 0x2212c20
const GameCore::Definition::MapTemperatureCollection & GameCore::Definition::Repository::GetMapTemperatureDefinitions() const {
    /* XP2 assembly
    0x2212c20: lea    rax,[rdi+0x1938]
    0x2212c27: ret
    */
    throw "TODO: reconstruct 0x2212c20";
}
// XP2 pending 0x2212c30
const GameCore::Definition::MinorCivBonusCollection & GameCore::Definition::Repository::GetMinorCivBonusDefinitions() const {
    /* XP2 assembly
    0x2212c30: lea    rax,[rdi+0x1968]
    0x2212c37: ret
    */
    throw "TODO: reconstruct 0x2212c30";
}
// XP2 pending 0x2212c40
const GameCore::Definition::MomentCollection & GameCore::Definition::Repository::GetMomentDefinitions() const {
    /* XP2 assembly
    0x2212c40: lea    rax,[rdi+0x1998]
    0x2212c47: ret
    */
    throw "TODO: reconstruct 0x2212c40";
}
// XP2 pending 0x2212c50
const GameCore::Definition::MomentDataTypeCollection & GameCore::Definition::Repository::GetMomentDataTypeDefinitions() const {
    /* XP2 assembly
    0x2212c50: lea    rax,[rdi+0x19c8]
    0x2212c57: ret
    */
    throw "TODO: reconstruct 0x2212c50";
}
// XP2 pending 0x2212c60
const GameCore::Definition::MomentIllustrationCollection & GameCore::Definition::Repository::GetMomentIllustrationDefinitions() const {
    /* XP2 assembly
    0x2212c60: lea    rax,[rdi+0x19f8]
    0x2212c67: ret
    */
    throw "TODO: reconstruct 0x2212c60";
}
// XP2 pending 0x2212c70
const GameCore::Definition::MomentIllustrationTypeCollection & GameCore::Definition::Repository::GetMomentIllustrationTypeDefinitions() const {
    /* XP2 assembly
    0x2212c70: lea    rax,[rdi+0x1a10]
    0x2212c77: ret
    */
    throw "TODO: reconstruct 0x2212c70";
}
// XP2 pending 0x2212c80
const GameCore::Definition::MonthCollection & GameCore::Definition::Repository::GetMonthDefinitions() const {
    /* XP2 assembly
    0x2212c80: lea    rax,[rdi+0x1a40]
    0x2212c87: ret
    */
    throw "TODO: reconstruct 0x2212c80";
}
// XP2 pending 0x2212c90
const GameCore::Definition::MutuallyExclusiveBuildingCollection & GameCore::Definition::Repository::GetMutuallyExclusiveBuildingDefinitions() const {
    /* XP2 assembly
    0x2212c90: lea    rax,[rdi+0x1a70]
    0x2212c97: ret
    */
    throw "TODO: reconstruct 0x2212c90";
}
// XP2 pending 0x2212ca0
const GameCore::Definition::MutuallyExclusiveDistrictCollection & GameCore::Definition::Repository::GetMutuallyExclusiveDistrictDefinitions() const {
    /* XP2 assembly
    0x2212ca0: lea    rax,[rdi+0x1a88]
    0x2212ca7: ret
    */
    throw "TODO: reconstruct 0x2212ca0";
}
// XP2 pending 0x2212cb0
const GameCore::Definition::NamedDesertCollection & GameCore::Definition::Repository::GetNamedDesertDefinitions() const {
    /* XP2 assembly
    0x2212cb0: lea    rax,[rdi+0x1aa0]
    0x2212cb7: ret
    */
    throw "TODO: reconstruct 0x2212cb0";
}
// XP2 pending 0x2212cc0
const GameCore::Definition::NamedDesertCivilizationCollection & GameCore::Definition::Repository::GetNamedDesertCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212cc0: lea    rax,[rdi+0x1ad0]
    0x2212cc7: ret
    */
    throw "TODO: reconstruct 0x2212cc0";
}
// XP2 pending 0x2212cd0
const GameCore::Definition::NamedLakeCollection & GameCore::Definition::Repository::GetNamedLakeDefinitions() const {
    /* XP2 assembly
    0x2212cd0: lea    rax,[rdi+0x1ae8]
    0x2212cd7: ret
    */
    throw "TODO: reconstruct 0x2212cd0";
}
// XP2 pending 0x2212ce0
const GameCore::Definition::NamedLakeCivilizationCollection & GameCore::Definition::Repository::GetNamedLakeCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212ce0: lea    rax,[rdi+0x1b18]
    0x2212ce7: ret
    */
    throw "TODO: reconstruct 0x2212ce0";
}
// XP2 pending 0x2212cf0
const GameCore::Definition::NamedMountainCollection & GameCore::Definition::Repository::GetNamedMountainDefinitions() const {
    /* XP2 assembly
    0x2212cf0: lea    rax,[rdi+0x1b30]
    0x2212cf7: ret
    */
    throw "TODO: reconstruct 0x2212cf0";
}
// XP2 pending 0x2212d00
const GameCore::Definition::NamedMountainCivilizationCollection & GameCore::Definition::Repository::GetNamedMountainCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212d00: lea    rax,[rdi+0x1b60]
    0x2212d07: ret
    */
    throw "TODO: reconstruct 0x2212d00";
}
// XP2 pending 0x2212d10
const GameCore::Definition::NamedOceanCollection & GameCore::Definition::Repository::GetNamedOceanDefinitions() const {
    /* XP2 assembly
    0x2212d10: lea    rax,[rdi+0x1b78]
    0x2212d17: ret
    */
    throw "TODO: reconstruct 0x2212d10";
}
// XP2 pending 0x2212d20
const GameCore::Definition::NamedOceanCivilizationCollection & GameCore::Definition::Repository::GetNamedOceanCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212d20: lea    rax,[rdi+0x1ba8]
    0x2212d27: ret
    */
    throw "TODO: reconstruct 0x2212d20";
}
// XP2 pending 0x2212d30
const GameCore::Definition::NamedRiverCollection & GameCore::Definition::Repository::GetNamedRiverDefinitions() const {
    /* XP2 assembly
    0x2212d30: lea    rax,[rdi+0x1bc0]
    0x2212d37: ret
    */
    throw "TODO: reconstruct 0x2212d30";
}
// XP2 pending 0x2212d40
const GameCore::Definition::NamedRiverCivilizationCollection & GameCore::Definition::Repository::GetNamedRiverCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212d40: lea    rax,[rdi+0x1bf0]
    0x2212d47: ret
    */
    throw "TODO: reconstruct 0x2212d40";
}
// XP2 pending 0x2212d50
const GameCore::Definition::NamedSeaCollection & GameCore::Definition::Repository::GetNamedSeaDefinitions() const {
    /* XP2 assembly
    0x2212d50: lea    rax,[rdi+0x1c08]
    0x2212d57: ret
    */
    throw "TODO: reconstruct 0x2212d50";
}
// XP2 pending 0x2212d60
const GameCore::Definition::NamedSeaCivilizationCollection & GameCore::Definition::Repository::GetNamedSeaCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212d60: lea    rax,[rdi+0x1c38]
    0x2212d67: ret
    */
    throw "TODO: reconstruct 0x2212d60";
}
// XP2 pending 0x2212d70
const GameCore::Definition::NamedVolcanoCollection & GameCore::Definition::Repository::GetNamedVolcanoDefinitions() const {
    /* XP2 assembly
    0x2212d70: lea    rax,[rdi+0x1c50]
    0x2212d77: ret
    */
    throw "TODO: reconstruct 0x2212d70";
}
// XP2 pending 0x2212d80
const GameCore::Definition::NamedVolcanoCivilizationCollection & GameCore::Definition::Repository::GetNamedVolcanoCivilizationDefinitions() const {
    /* XP2 assembly
    0x2212d80: lea    rax,[rdi+0x1c80]
    0x2212d87: ret
    */
    throw "TODO: reconstruct 0x2212d80";
}
// XP2 pending 0x2212d90
const GameCore::Definition::NodeDefinitionCollection & GameCore::Definition::Repository::GetNodeDefinitionDefinitions() const {
    /* XP2 assembly
    0x2212d90: lea    rax,[rdi+0x1c98]
    0x2212d97: ret
    */
    throw "TODO: reconstruct 0x2212d90";
}
// XP2 pending 0x2212da0
const GameCore::Definition::NotificationCollection & GameCore::Definition::Repository::GetNotificationDefinitions() const {
    /* XP2 assembly
    0x2212da0: lea    rax,[rdi+0x1cc8]
    0x2212da7: ret
    */
    throw "TODO: reconstruct 0x2212da0";
}
// XP2 pending 0x2212db0
const GameCore::Definition::ObsoletePolicyCollection & GameCore::Definition::Repository::GetObsoletePolicyDefinitions() const {
    /* XP2 assembly
    0x2212db0: lea    rax,[rdi+0x1cf8]
    0x2212db7: ret
    */
    throw "TODO: reconstruct 0x2212db0";
}
// XP2 pending 0x2212dc0
const GameCore::Definition::PlotEvalConditionCollection & GameCore::Definition::Repository::GetPlotEvalConditionDefinitions() const {
    /* XP2 assembly
    0x2212dc0: lea    rax,[rdi+0x1d10]
    0x2212dc7: ret
    */
    throw "TODO: reconstruct 0x2212dc0";
}
// XP2 pending 0x2212dd0
const GameCore::Definition::PolicyCollection & GameCore::Definition::Repository::GetPolicyDefinitions() const {
    /* XP2 assembly
    0x2212dd0: lea    rax,[rdi+0x1d40]
    0x2212dd7: ret
    */
    throw "TODO: reconstruct 0x2212dd0";
}
// XP2 pending 0x2212de0
const GameCore::Definition::Policy_GovernmentExclusive_XP2Collection & GameCore::Definition::Repository::GetPolicy_GovernmentExclusive_XP2Definitions() const {
    /* XP2 assembly
    0x2212de0: lea    rax,[rdi+0x1d70]
    0x2212de7: ret
    */
    throw "TODO: reconstruct 0x2212de0";
}
// XP2 pending 0x2212df0
const GameCore::Definition::Policy_XP1Collection & GameCore::Definition::Repository::GetPolicy_XP1Definitions() const {
    /* XP2 assembly
    0x2212df0: lea    rax,[rdi+0x1d88]
    0x2212df7: ret
    */
    throw "TODO: reconstruct 0x2212df0";
}
// XP2 pending 0x2212e00
const GameCore::Definition::PolicyModifierCollection & GameCore::Definition::Repository::GetPolicyModifierDefinitions() const {
    /* XP2 assembly
    0x2212e00: lea    rax,[rdi+0x1db8]
    0x2212e07: ret
    */
    throw "TODO: reconstruct 0x2212e00";
}
// XP2 pending 0x2212e10
const GameCore::Definition::PrevailingWindCollection & GameCore::Definition::Repository::GetPrevailingWindDefinitions() const {
    /* XP2 assembly
    0x2212e10: lea    rax,[rdi+0x1dd0]
    0x2212e17: ret
    */
    throw "TODO: reconstruct 0x2212e10";
}
// XP2 pending 0x2212e20
const GameCore::Definition::ProjectCollection & GameCore::Definition::Repository::GetProjectDefinitions() const {
    /* XP2 assembly
    0x2212e20: lea    rax,[rdi+0x1de8]
    0x2212e27: ret
    */
    throw "TODO: reconstruct 0x2212e20";
}
// XP2 pending 0x2212e30
const GameCore::Definition::Project_BuildingCostCollection & GameCore::Definition::Repository::GetProject_BuildingCostDefinitions() const {
    /* XP2 assembly
    0x2212e30: lea    rax,[rdi+0x1e18]
    0x2212e37: ret
    */
    throw "TODO: reconstruct 0x2212e30";
}
// XP2 pending 0x2212e40
const GameCore::Definition::Project_GreatPersonPointCollection & GameCore::Definition::Repository::GetProject_GreatPersonPointDefinitions() const {
    /* XP2 assembly
    0x2212e40: lea    rax,[rdi+0x1e30]
    0x2212e47: ret
    */
    throw "TODO: reconstruct 0x2212e40";
}
// XP2 pending 0x2212e50
const GameCore::Definition::Project_MODECollection & GameCore::Definition::Repository::GetProject_MODEDefinitions() const {
    /* XP2 assembly
    0x2212e50: lea    rax,[rdi+0x1e48]
    0x2212e57: ret
    */
    throw "TODO: reconstruct 0x2212e50";
}
// XP2 pending 0x2212e60
const GameCore::Definition::Project_ResourceCostCollection & GameCore::Definition::Repository::GetProject_ResourceCostDefinitions() const {
    /* XP2 assembly
    0x2212e60: lea    rax,[rdi+0x1e78]
    0x2212e67: ret
    */
    throw "TODO: reconstruct 0x2212e60";
}
// XP2 pending 0x2212e70
const GameCore::Definition::Project_XP1Collection & GameCore::Definition::Repository::GetProject_XP1Definitions() const {
    /* XP2 assembly
    0x2212e70: lea    rax,[rdi+0x1e90]
    0x2212e77: ret
    */
    throw "TODO: reconstruct 0x2212e70";
}
// XP2 pending 0x2212e80
const GameCore::Definition::Project_XP2Collection & GameCore::Definition::Repository::GetProject_XP2Definitions() const {
    /* XP2 assembly
    0x2212e80: lea    rax,[rdi+0x1ec0]
    0x2212e87: ret
    */
    throw "TODO: reconstruct 0x2212e80";
}
// XP2 pending 0x2212e90
const GameCore::Definition::Project_YieldConversionCollection & GameCore::Definition::Repository::GetProject_YieldConversionDefinitions() const {
    /* XP2 assembly
    0x2212e90: lea    rax,[rdi+0x1ef0]
    0x2212e97: ret
    */
    throw "TODO: reconstruct 0x2212e90";
}
// XP2 pending 0x2212ea0
const GameCore::Definition::ProjectPrereqCollection & GameCore::Definition::Repository::GetProjectPrereqDefinitions() const {
    /* XP2 assembly
    0x2212ea0: lea    rax,[rdi+0x1f08]
    0x2212ea7: ret
    */
    throw "TODO: reconstruct 0x2212ea0";
}
// XP2 pending 0x2212eb0
const GameCore::Definition::ProposalBlockerCollection & GameCore::Definition::Repository::GetProposalBlockerDefinitions() const {
    /* XP2 assembly
    0x2212eb0: lea    rax,[rdi+0x1f20]
    0x2212eb7: ret
    */
    throw "TODO: reconstruct 0x2212eb0";
}
// XP2 pending 0x2212ec0
const GameCore::Definition::ProposalTypeCollection & GameCore::Definition::Repository::GetProposalTypeDefinitions() const {
    /* XP2 assembly
    0x2212ec0: lea    rax,[rdi+0x1f50]
    0x2212ec7: ret
    */
    throw "TODO: reconstruct 0x2212ec0";
}
// XP2 pending 0x2212ed0
const GameCore::Definition::PseudoYieldCollection & GameCore::Definition::Repository::GetPseudoYieldDefinitions() const {
    /* XP2 assembly
    0x2212ed0: lea    rax,[rdi+0x1f80]
    0x2212ed7: ret
    */
    throw "TODO: reconstruct 0x2212ed0";
}
// XP2 pending 0x2212ee0
const GameCore::Definition::QuestCollection & GameCore::Definition::Repository::GetQuestDefinitions() const {
    /* XP2 assembly
    0x2212ee0: lea    rax,[rdi+0x1fb0]
    0x2212ee7: ret
    */
    throw "TODO: reconstruct 0x2212ee0";
}
// XP2 pending 0x2212ef0
const GameCore::Definition::RandomAgendaCollection & GameCore::Definition::Repository::GetRandomAgendaDefinitions() const {
    /* XP2 assembly
    0x2212ef0: lea    rax,[rdi+0x1fe0]
    0x2212ef7: ret
    */
    throw "TODO: reconstruct 0x2212ef0";
}
// XP2 pending 0x2212f00
const GameCore::Definition::RandomAgenda_XP2Collection & GameCore::Definition::Repository::GetRandomAgenda_XP2Definitions() const {
    /* XP2 assembly
    0x2212f00: lea    rax,[rdi+0x2010]
    0x2212f07: ret
    */
    throw "TODO: reconstruct 0x2212f00";
}
// XP2 pending 0x2212f10
const GameCore::Definition::RandomAgendaCivicTagCollection & GameCore::Definition::Repository::GetRandomAgendaCivicTagDefinitions() const {
    /* XP2 assembly
    0x2212f10: lea    rax,[rdi+0x2040]
    0x2212f17: ret
    */
    throw "TODO: reconstruct 0x2212f10";
}
// XP2 pending 0x2212f20
const GameCore::Definition::RandomAgendaEraTagCollection & GameCore::Definition::Repository::GetRandomAgendaEraTagDefinitions() const {
    /* XP2 assembly
    0x2212f20: lea    rax,[rdi+0x2058]
    0x2212f27: ret
    */
    throw "TODO: reconstruct 0x2212f20";
}
// XP2 pending 0x2212f30
const GameCore::Definition::RandomAgendaForCivicCollection & GameCore::Definition::Repository::GetRandomAgendaForCivicDefinitions() const {
    /* XP2 assembly
    0x2212f30: lea    rax,[rdi+0x2070]
    0x2212f37: ret
    */
    throw "TODO: reconstruct 0x2212f30";
}
// XP2 pending 0x2212f40
const GameCore::Definition::RandomAgendaInEraCollection & GameCore::Definition::Repository::GetRandomAgendaInEraDefinitions() const {
    /* XP2 assembly
    0x2212f40: lea    rax,[rdi+0x20a0]
    0x2212f47: ret
    */
    throw "TODO: reconstruct 0x2212f40";
}
// XP2 pending 0x2212f50
const GameCore::Definition::RandomEventCollection & GameCore::Definition::Repository::GetRandomEventDefinitions() const {
    /* XP2 assembly
    0x2212f50: lea    rax,[rdi+0x20d0]
    0x2212f57: ret
    */
    throw "TODO: reconstruct 0x2212f50";
}
// XP2 pending 0x2212f60
const GameCore::Definition::RandomEvent_DamageCollection & GameCore::Definition::Repository::GetRandomEvent_DamageDefinitions() const {
    /* XP2 assembly
    0x2212f60: lea    rax,[rdi+0x2100]
    0x2212f67: ret
    */
    throw "TODO: reconstruct 0x2212f60";
}
// XP2 pending 0x2212f70
const GameCore::Definition::RandomEvent_DamagedUnitCollection & GameCore::Definition::Repository::GetRandomEvent_DamagedUnitDefinitions() const {
    /* XP2 assembly
    0x2212f70: lea    rax,[rdi+0x2118]
    0x2212f77: ret
    */
    throw "TODO: reconstruct 0x2212f70";
}
// XP2 pending 0x2212f80
const GameCore::Definition::RandomEvent_FeatureCollection & GameCore::Definition::Repository::GetRandomEvent_FeatureDefinitions() const {
    /* XP2 assembly
    0x2212f80: lea    rax,[rdi+0x2130]
    0x2212f87: ret
    */
    throw "TODO: reconstruct 0x2212f80";
}
// XP2 pending 0x2212f90
const GameCore::Definition::RandomEvent_FrequencyCollection & GameCore::Definition::Repository::GetRandomEvent_FrequencyDefinitions() const {
    /* XP2 assembly
    0x2212f90: lea    rax,[rdi+0x2148]
    0x2212f97: ret
    */
    throw "TODO: reconstruct 0x2212f90";
}
// XP2 pending 0x2212fa0
const GameCore::Definition::RandomEvent_ImprovementPlacementCollection & GameCore::Definition::Repository::GetRandomEvent_ImprovementPlacementDefinitions() const {
    /* XP2 assembly
    0x2212fa0: lea    rax,[rdi+0x2160]
    0x2212fa7: ret
    */
    throw "TODO: reconstruct 0x2212fa0";
}
// XP2 pending 0x2212fb0
const GameCore::Definition::RandomEvent_NotificationCollection & GameCore::Definition::Repository::GetRandomEvent_NotificationDefinitions() const {
    /* XP2 assembly
    0x2212fb0: lea    rax,[rdi+0x2178]
    0x2212fb7: ret
    */
    throw "TODO: reconstruct 0x2212fb0";
}
// XP2 pending 0x2212fc0
const GameCore::Definition::RandomEvent_PillagedBuildingCollection & GameCore::Definition::Repository::GetRandomEvent_PillagedBuildingDefinitions() const {
    /* XP2 assembly
    0x2212fc0: lea    rax,[rdi+0x2190]
    0x2212fc7: ret
    */
    throw "TODO: reconstruct 0x2212fc0";
}
// XP2 pending 0x2212fd0
const GameCore::Definition::RandomEvent_PillagedDistrictCollection & GameCore::Definition::Repository::GetRandomEvent_PillagedDistrictDefinitions() const {
    /* XP2 assembly
    0x2212fd0: lea    rax,[rdi+0x21a8]
    0x2212fd7: ret
    */
    throw "TODO: reconstruct 0x2212fd0";
}
// XP2 pending 0x2212fe0
const GameCore::Definition::RandomEvent_PillagedImprovementCollection & GameCore::Definition::Repository::GetRandomEvent_PillagedImprovementDefinitions() const {
    /* XP2 assembly
    0x2212fe0: lea    rax,[rdi+0x21c0]
    0x2212fe7: ret
    */
    throw "TODO: reconstruct 0x2212fe0";
}
// XP2 pending 0x2212ff0
const GameCore::Definition::RandomEvent_TerrainCollection & GameCore::Definition::Repository::GetRandomEvent_TerrainDefinitions() const {
    /* XP2 assembly
    0x2212ff0: lea    rax,[rdi+0x21d8]
    0x2212ff7: ret
    */
    throw "TODO: reconstruct 0x2212ff0";
}
// XP2 pending 0x2213000
const GameCore::Definition::RandomEvent_YieldCollection & GameCore::Definition::Repository::GetRandomEvent_YieldDefinitions() const {
    /* XP2 assembly
    0x2213000: lea    rax,[rdi+0x21f0]
    0x2213007: ret
    */
    throw "TODO: reconstruct 0x2213000";
}
// XP2 pending 0x2213010
const GameCore::Definition::RealismSettingCollection & GameCore::Definition::Repository::GetRealismSettingDefinitions() const {
    /* XP2 assembly
    0x2213010: lea    rax,[rdi+0x2208]
    0x2213017: ret
    */
    throw "TODO: reconstruct 0x2213010";
}
// XP2 pending 0x2213020
const GameCore::Definition::ReligionCollection & GameCore::Definition::Repository::GetReligionDefinitions() const {
    /* XP2 assembly
    0x2213020: lea    rax,[rdi+0x2238]
    0x2213027: ret
    */
    throw "TODO: reconstruct 0x2213020";
}
// XP2 pending 0x2213030
const GameCore::Definition::ResolutionCollection & GameCore::Definition::Repository::GetResolutionDefinitions() const {
    /* XP2 assembly
    0x2213030: lea    rax,[rdi+0x2268]
    0x2213037: ret
    */
    throw "TODO: reconstruct 0x2213030";
}
// XP2 pending 0x2213040
const GameCore::Definition::ResolutionEffectCollection & GameCore::Definition::Repository::GetResolutionEffectDefinitions() const {
    /* XP2 assembly
    0x2213040: lea    rax,[rdi+0x2298]
    0x2213047: ret
    */
    throw "TODO: reconstruct 0x2213040";
}
// XP2 pending 0x2213050
const GameCore::Definition::ResourceCollection & GameCore::Definition::Repository::GetResourceDefinitions() const {
    /* XP2 assembly
    0x2213050: lea    rax,[rdi+0x22b0]
    0x2213057: ret
    */
    throw "TODO: reconstruct 0x2213050";
}
// XP2 pending 0x2213060
const GameCore::Definition::Resource_ConditionCollection & GameCore::Definition::Repository::GetResource_ConditionDefinitions() const {
    /* XP2 assembly
    0x2213060: lea    rax,[rdi+0x22e0]
    0x2213067: ret
    */
    throw "TODO: reconstruct 0x2213060";
}
// XP2 pending 0x2213070
const GameCore::Definition::Resource_ConsumptionCollection & GameCore::Definition::Repository::GetResource_ConsumptionDefinitions() const {
    /* XP2 assembly
    0x2213070: lea    rax,[rdi+0x2310]
    0x2213077: ret
    */
    throw "TODO: reconstruct 0x2213070";
}
// XP2 pending 0x2213080
const GameCore::Definition::Resource_DistributionCollection & GameCore::Definition::Repository::GetResource_DistributionDefinitions() const {
    /* XP2 assembly
    0x2213080: lea    rax,[rdi+0x2340]
    0x2213087: ret
    */
    throw "TODO: reconstruct 0x2213080";
}
// XP2 pending 0x2213090
const GameCore::Definition::Resource_HarvestCollection & GameCore::Definition::Repository::GetResource_HarvestDefinitions() const {
    /* XP2 assembly
    0x2213090: lea    rax,[rdi+0x2358]
    0x2213097: ret
    */
    throw "TODO: reconstruct 0x2213090";
}
// XP2 pending 0x22130a0
const GameCore::Definition::Resource_SeaLuxuryCollection & GameCore::Definition::Repository::GetResource_SeaLuxuryDefinitions() const {
    /* XP2 assembly
    0x22130a0: lea    rax,[rdi+0x2370]
    0x22130a7: ret
    */
    throw "TODO: reconstruct 0x22130a0";
}
// XP2 pending 0x22130b0
const GameCore::Definition::Resource_SeaStrategicCollection & GameCore::Definition::Repository::GetResource_SeaStrategicDefinitions() const {
    /* XP2 assembly
    0x22130b0: lea    rax,[rdi+0x2388]
    0x22130b7: ret
    */
    throw "TODO: reconstruct 0x22130b0";
}
// XP2 pending 0x22130c0
const GameCore::Definition::Resource_TradeRouteYieldCollection & GameCore::Definition::Repository::GetResource_TradeRouteYieldDefinitions() const {
    /* XP2 assembly
    0x22130c0: lea    rax,[rdi+0x23a0]
    0x22130c7: ret
    */
    throw "TODO: reconstruct 0x22130c0";
}
// XP2 pending 0x22130d0
const GameCore::Definition::Resource_ValidFeatureCollection & GameCore::Definition::Repository::GetResource_ValidFeatureDefinitions() const {
    /* XP2 assembly
    0x22130d0: lea    rax,[rdi+0x23b8]
    0x22130d7: ret
    */
    throw "TODO: reconstruct 0x22130d0";
}
// XP2 pending 0x22130e0
const GameCore::Definition::Resource_YieldChangeCollection & GameCore::Definition::Repository::GetResource_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x22130e0: lea    rax,[rdi+0x23d0]
    0x22130e7: ret
    */
    throw "TODO: reconstruct 0x22130e0";
}
// XP2 pending 0x22130f0
const GameCore::Definition::ResourceCorporationCollection & GameCore::Definition::Repository::GetResourceCorporationDefinitions() const {
    /* XP2 assembly
    0x22130f0: lea    rax,[rdi+0x23e8]
    0x22130f7: ret
    */
    throw "TODO: reconstruct 0x22130f0";
}
// XP2 pending 0x2213100
const GameCore::Definition::ResourceIndustryCollection & GameCore::Definition::Repository::GetResourceIndustryDefinitions() const {
    /* XP2 assembly
    0x2213100: lea    rax,[rdi+0x2418]
    0x2213107: ret
    */
    throw "TODO: reconstruct 0x2213100";
}
// XP2 pending 0x2213110
const GameCore::Definition::RouteCollection & GameCore::Definition::Repository::GetRouteDefinitions() const {
    /* XP2 assembly
    0x2213110: lea    rax,[rdi+0x2448]
    0x2213117: ret
    */
    throw "TODO: reconstruct 0x2213110";
}
// XP2 pending 0x2213120
const GameCore::Definition::Route_ResourceCostCollection & GameCore::Definition::Repository::GetRoute_ResourceCostDefinitions() const {
    /* XP2 assembly
    0x2213120: lea    rax,[rdi+0x2478]
    0x2213127: ret
    */
    throw "TODO: reconstruct 0x2213120";
}
// XP2 pending 0x2213130
const GameCore::Definition::Route_ValidBuildUnitCollection & GameCore::Definition::Repository::GetRoute_ValidBuildUnitDefinitions() const {
    /* XP2 assembly
    0x2213130: lea    rax,[rdi+0x2490]
    0x2213137: ret
    */
    throw "TODO: reconstruct 0x2213130";
}
// XP2 pending 0x2213140
const GameCore::Definition::Route_XP2Collection & GameCore::Definition::Repository::GetRoute_XP2Definitions() const {
    /* XP2 assembly
    0x2213140: lea    rax,[rdi+0x24a8]
    0x2213147: ret
    */
    throw "TODO: reconstruct 0x2213140";
}
// XP2 pending 0x2213150
const GameCore::Definition::SavingTypeCollection & GameCore::Definition::Repository::GetSavingTypeDefinitions() const {
    /* XP2 assembly
    0x2213150: lea    rax,[rdi+0x24d8]
    0x2213157: ret
    */
    throw "TODO: reconstruct 0x2213150";
}
// XP2 pending 0x2213160
const GameCore::Definition::ScenarioSpecificCommandCollection & GameCore::Definition::Repository::GetScenarioSpecificCommandDefinitions() const {
    /* XP2 assembly
    0x2213160: lea    rax,[rdi+0x2508]
    0x2213167: ret
    */
    throw "TODO: reconstruct 0x2213160";
}
// XP2 pending 0x2213170
const GameCore::Definition::ScoringCategoryCollection & GameCore::Definition::Repository::GetScoringCategoryDefinitions() const {
    /* XP2 assembly
    0x2213170: lea    rax,[rdi+0x2520]
    0x2213177: ret
    */
    throw "TODO: reconstruct 0x2213170";
}
// XP2 pending 0x2213180
const GameCore::Definition::ScoringLineItemCollection & GameCore::Definition::Repository::GetScoringLineItemDefinitions() const {
    /* XP2 assembly
    0x2213180: lea    rax,[rdi+0x2550]
    0x2213187: ret
    */
    throw "TODO: reconstruct 0x2213180";
}
// XP2 pending 0x2213190
const GameCore::Definition::SeasonCollection & GameCore::Definition::Repository::GetSeasonDefinitions() const {
    /* XP2 assembly
    0x2213190: lea    rax,[rdi+0x2580]
    0x2213197: ret
    */
    throw "TODO: reconstruct 0x2213190";
}
// XP2 pending 0x22131a0
const GameCore::Definition::SecretSocietyCollection & GameCore::Definition::Repository::GetSecretSocietyDefinitions() const {
    /* XP2 assembly
    0x22131a0: lea    rax,[rdi+0x25b0]
    0x22131a7: ret
    */
    throw "TODO: reconstruct 0x22131a0";
}
// XP2 pending 0x22131b0
const GameCore::Definition::SettlementPreferenceCollection & GameCore::Definition::Repository::GetSettlementPreferenceDefinitions() const {
    /* XP2 assembly
    0x22131b0: lea    rax,[rdi+0x25e0]
    0x22131b7: ret
    */
    throw "TODO: reconstruct 0x22131b0";
}
// XP2 pending 0x22131c0
const GameCore::Definition::StartBiasFeatureCollection & GameCore::Definition::Repository::GetStartBiasFeatureDefinitions() const {
    /* XP2 assembly
    0x22131c0: lea    rax,[rdi+0x2610]
    0x22131c7: ret
    */
    throw "TODO: reconstruct 0x22131c0";
}
// XP2 pending 0x22131d0
const GameCore::Definition::StartBiasResourceCollection & GameCore::Definition::Repository::GetStartBiasResourceDefinitions() const {
    /* XP2 assembly
    0x22131d0: lea    rax,[rdi+0x2628]
    0x22131d7: ret
    */
    throw "TODO: reconstruct 0x22131d0";
}
// XP2 pending 0x22131e0
const GameCore::Definition::StartBiasRiverCollection & GameCore::Definition::Repository::GetStartBiasRiverDefinitions() const {
    /* XP2 assembly
    0x22131e0: lea    rax,[rdi+0x2640]
    0x22131e7: ret
    */
    throw "TODO: reconstruct 0x22131e0";
}
// XP2 pending 0x22131f0
const GameCore::Definition::StartBiasTerrainCollection & GameCore::Definition::Repository::GetStartBiasTerrainDefinitions() const {
    /* XP2 assembly
    0x22131f0: lea    rax,[rdi+0x2670]
    0x22131f7: ret
    */
    throw "TODO: reconstruct 0x22131f0";
}
// XP2 pending 0x2213200
const GameCore::Definition::StartEraCollection & GameCore::Definition::Repository::GetStartEraDefinitions() const {
    /* XP2 assembly
    0x2213200: lea    rax,[rdi+0x2688]
    0x2213207: ret
    */
    throw "TODO: reconstruct 0x2213200";
}
// XP2 pending 0x2213210
const GameCore::Definition::StartEra_XP2Collection & GameCore::Definition::Repository::GetStartEra_XP2Definitions() const {
    /* XP2 assembly
    0x2213210: lea    rax,[rdi+0x26b8]
    0x2213217: ret
    */
    throw "TODO: reconstruct 0x2213210";
}
// XP2 pending 0x2213220
const GameCore::Definition::StartingBoostedCivicCollection & GameCore::Definition::Repository::GetStartingBoostedCivicDefinitions() const {
    /* XP2 assembly
    0x2213220: lea    rax,[rdi+0x26e8]
    0x2213227: ret
    */
    throw "TODO: reconstruct 0x2213220";
}
// XP2 pending 0x2213230
const GameCore::Definition::StartingBoostedTechnologyCollection & GameCore::Definition::Repository::GetStartingBoostedTechnologyDefinitions() const {
    /* XP2 assembly
    0x2213230: lea    rax,[rdi+0x2700]
    0x2213237: ret
    */
    throw "TODO: reconstruct 0x2213230";
}
// XP2 pending 0x2213240
const GameCore::Definition::StartingBuildingCollection & GameCore::Definition::Repository::GetStartingBuildingDefinitions() const {
    /* XP2 assembly
    0x2213240: lea    rax,[rdi+0x2718]
    0x2213247: ret
    */
    throw "TODO: reconstruct 0x2213240";
}
// XP2 pending 0x2213250
const GameCore::Definition::StartingCivicCollection & GameCore::Definition::Repository::GetStartingCivicDefinitions() const {
    /* XP2 assembly
    0x2213250: lea    rax,[rdi+0x2730]
    0x2213257: ret
    */
    throw "TODO: reconstruct 0x2213250";
}
// XP2 pending 0x2213260
const GameCore::Definition::StartingGovernmentCollection & GameCore::Definition::Repository::GetStartingGovernmentDefinitions() const {
    /* XP2 assembly
    0x2213260: lea    rax,[rdi+0x2748]
    0x2213267: ret
    */
    throw "TODO: reconstruct 0x2213260";
}
// XP2 pending 0x2213270
const GameCore::Definition::StrategyCollection & GameCore::Definition::Repository::GetStrategyDefinitions() const {
    /* XP2 assembly
    0x2213270: lea    rax,[rdi+0x2760]
    0x2213277: ret
    */
    throw "TODO: reconstruct 0x2213270";
}
// XP2 pending 0x2213280
const GameCore::Definition::Strategy_PriorityCollection & GameCore::Definition::Repository::GetStrategy_PriorityDefinitions() const {
    /* XP2 assembly
    0x2213280: lea    rax,[rdi+0x2790]
    0x2213287: ret
    */
    throw "TODO: reconstruct 0x2213280";
}
// XP2 pending 0x2213290
const GameCore::Definition::Strategy_YieldPriorityCollection & GameCore::Definition::Repository::GetStrategy_YieldPriorityDefinitions() const {
    /* XP2 assembly
    0x2213290: lea    rax,[rdi+0x27a8]
    0x2213297: ret
    */
    throw "TODO: reconstruct 0x2213290";
}
// XP2 pending 0x22132a0
const GameCore::Definition::StrategyConditionCollection & GameCore::Definition::Repository::GetStrategyConditionDefinitions() const {
    /* XP2 assembly
    0x22132a0: lea    rax,[rdi+0x27c0]
    0x22132a7: ret
    */
    throw "TODO: reconstruct 0x22132a0";
}
// XP2 pending 0x22132b0
const GameCore::Definition::TargetTypeCollection & GameCore::Definition::Repository::GetTargetTypeDefinitions() const {
    /* XP2 assembly
    0x22132b0: lea    rax,[rdi+0x27d8]
    0x22132b7: ret
    */
    throw "TODO: reconstruct 0x22132b0";
}
// XP2 pending 0x22132c0
const GameCore::Definition::TechnologyCollection & GameCore::Definition::Repository::GetTechnologyDefinitions() const {
    /* XP2 assembly
    0x22132c0: lea    rax,[rdi+0x2808]
    0x22132c7: ret
    */
    throw "TODO: reconstruct 0x22132c0";
}
// XP2 pending 0x22132d0
const GameCore::Definition::Technology_XP2Collection & GameCore::Definition::Repository::GetTechnology_XP2Definitions() const {
    /* XP2 assembly
    0x22132d0: lea    rax,[rdi+0x2838]
    0x22132d7: ret
    */
    throw "TODO: reconstruct 0x22132d0";
}
// XP2 pending 0x22132e0
const GameCore::Definition::TechnologyPrereqCollection & GameCore::Definition::Repository::GetTechnologyPrereqDefinitions() const {
    /* XP2 assembly
    0x22132e0: lea    rax,[rdi+0x2868]
    0x22132e7: ret
    */
    throw "TODO: reconstruct 0x22132e0";
}
// XP2 pending 0x22132f0
const GameCore::Definition::TechnologyRandomCostCollection & GameCore::Definition::Repository::GetTechnologyRandomCostDefinitions() const {
    /* XP2 assembly
    0x22132f0: lea    rax,[rdi+0x2880]
    0x22132f7: ret
    */
    throw "TODO: reconstruct 0x22132f0";
}
// XP2 pending 0x2213300
const GameCore::Definition::TerrainCollection & GameCore::Definition::Repository::GetTerrainDefinitions() const {
    /* XP2 assembly
    0x2213300: lea    rax,[rdi+0x2898]
    0x2213307: ret
    */
    throw "TODO: reconstruct 0x2213300";
}
// XP2 pending 0x2213310
const GameCore::Definition::Terrain_YieldChangeCollection & GameCore::Definition::Repository::GetTerrain_YieldChangeDefinitions() const {
    /* XP2 assembly
    0x2213310: lea    rax,[rdi+0x28c8]
    0x2213317: ret
    */
    throw "TODO: reconstruct 0x2213310";
}
// XP2 pending 0x2213320
const GameCore::Definition::TerrainClassCollection & GameCore::Definition::Repository::GetTerrainClassDefinitions() const {
    /* XP2 assembly
    0x2213320: lea    rax,[rdi+0x28e0]
    0x2213327: ret
    */
    throw "TODO: reconstruct 0x2213320";
}
// XP2 pending 0x2213330
const GameCore::Definition::TraitCollection & GameCore::Definition::Repository::GetTraitDefinitions() const {
    /* XP2 assembly
    0x2213330: lea    rax,[rdi+0x2910]
    0x2213337: ret
    */
    throw "TODO: reconstruct 0x2213330";
}
// XP2 pending 0x2213340
const GameCore::Definition::TraitModifierCollection & GameCore::Definition::Repository::GetTraitModifierDefinitions() const {
    /* XP2 assembly
    0x2213340: lea    rax,[rdi+0x2940]
    0x2213347: ret
    */
    throw "TODO: reconstruct 0x2213340";
}
// XP2 pending 0x2213350
const GameCore::Definition::TriggeredBehaviorTreeCollection & GameCore::Definition::Repository::GetTriggeredBehaviorTreeDefinitions() const {
    /* XP2 assembly
    0x2213350: lea    rax,[rdi+0x2958]
    0x2213357: ret
    */
    throw "TODO: reconstruct 0x2213350";
}
// XP2 pending 0x2213360
const GameCore::Definition::TurnPhaseCollection & GameCore::Definition::Repository::GetTurnPhaseDefinitions() const {
    /* XP2 assembly
    0x2213360: lea    rax,[rdi+0x2988]
    0x2213367: ret
    */
    throw "TODO: reconstruct 0x2213360";
}
// XP2 pending 0x2213370
const GameCore::Definition::TurnSegmentCollection & GameCore::Definition::Repository::GetTurnSegmentDefinitions() const {
    /* XP2 assembly
    0x2213370: lea    rax,[rdi+0x29a0]
    0x2213377: ret
    */
    throw "TODO: reconstruct 0x2213370";
}
// XP2 pending 0x2213380
const GameCore::Definition::TurnTimerCollection & GameCore::Definition::Repository::GetTurnTimerDefinitions() const {
    /* XP2 assembly
    0x2213380: lea    rax,[rdi+0x29d0]
    0x2213387: ret
    */
    throw "TODO: reconstruct 0x2213380";
}
// XP2 pending 0x2213390
const GameCore::Definition::TypeCollection & GameCore::Definition::Repository::GetTypeDefinitions() const {
    /* XP2 assembly
    0x2213390: lea    rax,[rdi+0x2a00]
    0x2213397: ret
    */
    throw "TODO: reconstruct 0x2213390";
}
// XP2 pending 0x22133a0
const GameCore::Definition::UnitCollection & GameCore::Definition::Repository::GetUnitDefinitions() const {
    /* XP2 assembly
    0x22133a0: lea    rax,[rdi+0x2a30]
    0x22133a7: ret
    */
    throw "TODO: reconstruct 0x22133a0";
}
// XP2 pending 0x22133b0
const GameCore::Definition::Unit_BuildingPrereqCollection & GameCore::Definition::Repository::GetUnit_BuildingPrereqDefinitions() const {
    /* XP2 assembly
    0x22133b0: lea    rax,[rdi+0x2a60]
    0x22133b7: ret
    */
    throw "TODO: reconstruct 0x22133b0";
}
// XP2 pending 0x22133c0
const GameCore::Definition::Unit_MODECollection & GameCore::Definition::Repository::GetUnit_MODEDefinitions() const {
    /* XP2 assembly
    0x22133c0: lea    rax,[rdi+0x2a78]
    0x22133c7: ret
    */
    throw "TODO: reconstruct 0x22133c0";
}
// XP2 pending 0x22133d0
const GameCore::Definition::Unit_RebellionTagCollection & GameCore::Definition::Repository::GetUnit_RebellionTagDefinitions() const {
    /* XP2 assembly
    0x22133d0: lea    rax,[rdi+0x2aa8]
    0x22133d7: ret
    */
    throw "TODO: reconstruct 0x22133d0";
}
// XP2 pending 0x22133e0
const GameCore::Definition::Unit_RockbandResult_XP2Collection & GameCore::Definition::Repository::GetUnit_RockbandResult_XP2Definitions() const {
    /* XP2 assembly
    0x22133e0: lea    rax,[rdi+0x2ac0]
    0x22133e7: ret
    */
    throw "TODO: reconstruct 0x22133e0";
}
// XP2 pending 0x22133f0
const GameCore::Definition::Unit_XP2Collection & GameCore::Definition::Repository::GetUnit_XP2Definitions() const {
    /* XP2 assembly
    0x22133f0: lea    rax,[rdi+0x2af0]
    0x22133f7: ret
    */
    throw "TODO: reconstruct 0x22133f0";
}
// XP2 pending 0x2213400
const GameCore::Definition::UnitAbilityCollection & GameCore::Definition::Repository::GetUnitAbilityDefinitions() const {
    /* XP2 assembly
    0x2213400: lea    rax,[rdi+0x2b20]
    0x2213407: ret
    */
    throw "TODO: reconstruct 0x2213400";
}
// XP2 pending 0x2213410
const GameCore::Definition::UnitAbilityModifierCollection & GameCore::Definition::Repository::GetUnitAbilityModifierDefinitions() const {
    /* XP2 assembly
    0x2213410: lea    rax,[rdi+0x2b50]
    0x2213417: ret
    */
    throw "TODO: reconstruct 0x2213410";
}
// XP2 pending 0x2213420
const GameCore::Definition::UnitAiInfoCollection & GameCore::Definition::Repository::GetUnitAiInfoDefinitions() const {
    /* XP2 assembly
    0x2213420: lea    rax,[rdi+0x2b68]
    0x2213427: ret
    */
    throw "TODO: reconstruct 0x2213420";
}
// XP2 pending 0x2213430
const GameCore::Definition::UnitAiTypeCollection & GameCore::Definition::Repository::GetUnitAiTypeDefinitions() const {
    /* XP2 assembly
    0x2213430: lea    rax,[rdi+0x2b80]
    0x2213437: ret
    */
    throw "TODO: reconstruct 0x2213430";
}
// XP2 pending 0x2213440
const GameCore::Definition::UnitCaptureCollection & GameCore::Definition::Repository::GetUnitCaptureDefinitions() const {
    /* XP2 assembly
    0x2213440: lea    rax,[rdi+0x2bb0]
    0x2213447: ret
    */
    throw "TODO: reconstruct 0x2213440";
}
// XP2 pending 0x2213450
const GameCore::Definition::UnitCommandCollection & GameCore::Definition::Repository::GetUnitCommandDefinitions() const {
    /* XP2 assembly
    0x2213450: lea    rax,[rdi+0x2bc8]
    0x2213457: ret
    */
    throw "TODO: reconstruct 0x2213450";
}
// XP2 pending 0x2213460
const GameCore::Definition::UnitOperationCollection & GameCore::Definition::Repository::GetUnitOperationDefinitions() const {
    /* XP2 assembly
    0x2213460: lea    rax,[rdi+0x2bf8]
    0x2213467: ret
    */
    throw "TODO: reconstruct 0x2213460";
}
// XP2 pending 0x2213470
const GameCore::Definition::UnitOperation_XP2Collection & GameCore::Definition::Repository::GetUnitOperation_XP2Definitions() const {
    /* XP2 assembly
    0x2213470: lea    rax,[rdi+0x2c28]
    0x2213477: ret
    */
    throw "TODO: reconstruct 0x2213470";
}
// XP2 pending 0x2213480
const GameCore::Definition::UnitPromotionCollection & GameCore::Definition::Repository::GetUnitPromotionDefinitions() const {
    /* XP2 assembly
    0x2213480: lea    rax,[rdi+0x2c58]
    0x2213487: ret
    */
    throw "TODO: reconstruct 0x2213480";
}
// XP2 pending 0x2213490
const GameCore::Definition::UnitPromotionClassCollection & GameCore::Definition::Repository::GetUnitPromotionClassDefinitions() const {
    /* XP2 assembly
    0x2213490: lea    rax,[rdi+0x2c88]
    0x2213497: ret
    */
    throw "TODO: reconstruct 0x2213490";
}
// XP2 pending 0x22134a0
const GameCore::Definition::UnitPromotionPrereqCollection & GameCore::Definition::Repository::GetUnitPromotionPrereqDefinitions() const {
    /* XP2 assembly
    0x22134a0: lea    rax,[rdi+0x2cb8]
    0x22134a7: ret
    */
    throw "TODO: reconstruct 0x22134a0";
}
// XP2 pending 0x22134b0
const GameCore::Definition::UnitReplaceCollection & GameCore::Definition::Repository::GetUnitReplaceDefinitions() const {
    /* XP2 assembly
    0x22134b0: lea    rax,[rdi+0x2cd0]
    0x22134b7: ret
    */
    throw "TODO: reconstruct 0x22134b0";
}
// XP2 pending 0x22134c0
const GameCore::Definition::UnitRetreat_XP1Collection & GameCore::Definition::Repository::GetUnitRetreat_XP1Definitions() const {
    /* XP2 assembly
    0x22134c0: lea    rax,[rdi+0x2d00]
    0x22134c7: ret
    */
    throw "TODO: reconstruct 0x22134c0";
}
// XP2 pending 0x22134d0
const GameCore::Definition::UnitUpgradeCollection & GameCore::Definition::Repository::GetUnitUpgradeDefinitions() const {
    /* XP2 assembly
    0x22134d0: lea    rax,[rdi+0x2d18]
    0x22134d7: ret
    */
    throw "TODO: reconstruct 0x22134d0";
}
// XP2 pending 0x22134e0
const GameCore::Definition::VictoryCollection & GameCore::Definition::Repository::GetVictoryDefinitions() const {
    /* XP2 assembly
    0x22134e0: lea    rax,[rdi+0x2d30]
    0x22134e7: ret
    */
    throw "TODO: reconstruct 0x22134e0";
}
// XP2 pending 0x22134f0
const GameCore::Definition::VisibilityCollection & GameCore::Definition::Repository::GetVisibilityDefinitions() const {
    /* XP2 assembly
    0x22134f0: lea    rax,[rdi+0x2d60]
    0x22134f7: ret
    */
    throw "TODO: reconstruct 0x22134f0";
}
// XP2 pending 0x2213500
const GameCore::Definition::Visibility_XP2Collection & GameCore::Definition::Repository::GetVisibility_XP2Definitions() const {
    /* XP2 assembly
    0x2213500: lea    rax,[rdi+0x2d90]
    0x2213507: ret
    */
    throw "TODO: reconstruct 0x2213500";
}
// XP2 pending 0x2213510
const GameCore::Definition::VotingBlockerCollection & GameCore::Definition::Repository::GetVotingBlockerDefinitions() const {
    /* XP2 assembly
    0x2213510: lea    rax,[rdi+0x2dc0]
    0x2213517: ret
    */
    throw "TODO: reconstruct 0x2213510";
}
// XP2 pending 0x2213520
const GameCore::Definition::WarCollection & GameCore::Definition::Repository::GetWarDefinitions() const {
    /* XP2 assembly
    0x2213520: lea    rax,[rdi+0x2df0]
    0x2213527: ret
    */
    throw "TODO: reconstruct 0x2213520";
}
// XP2 pending 0x2213530
const GameCore::Definition::WMDCollection & GameCore::Definition::Repository::GetWMDDefinitions() const {
    /* XP2 assembly
    0x2213530: lea    rax,[rdi+0x2e20]
    0x2213537: ret
    */
    throw "TODO: reconstruct 0x2213530";
}
// XP2 pending 0x2213540
const GameCore::Definition::YieldCollection & GameCore::Definition::Repository::GetYieldDefinitions() const {
    /* XP2 assembly
    0x2213540: lea    rax,[rdi+0x2e50]
    0x2213547: ret
    */
    throw "TODO: reconstruct 0x2213540";
}
#endif // XP2 scaffold

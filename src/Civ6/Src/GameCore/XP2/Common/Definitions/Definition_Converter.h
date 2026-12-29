#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Definition {

class Utility {
public:
    // XP2 declaration 0x21f1070
    static GameCore::YieldTypes NameToYieldType(int yieldName);
    // XP2 declaration 0x21f10f0
    static GameCore::BeliefClassTypes NameToBeliefClassType(int beliefClassName);
    // XP2 declaration 0x21f1150
    static GameCore::BeliefYieldTypes NameToBeliefYieldType(int beliefYieldType);
    // XP2 declaration 0x21f11b0
    static GameCore::DiplomaticSourceTypes NameToDiplomaticSourceType(int diploSourceType);
    // XP2 declaration 0x21f1230
    static GameCore::CostProgressionModels NameToCostProgressionModel(int modelName);
    // XP2 declaration 0x21f12d0
    static GameCore::DomainTypes NameToDomainType(int domainName);
    // XP2 declaration 0x21f1320
    static GameCore::FormationClassTypes NameToFormationClassType(int formationName);
    // XP2 declaration 0x21f1380
    static GameCore::PlunderTypes NameToPlunderType(int plunderName);
    // XP2 declaration 0x21f13e0
    static GameCore::GreatWorkSlotTypes NameToGreatWorkSlotType(int greatWorkSlotType);
    // XP2 declaration 0x21f14a0
    static GameCore::GreatWorkObjectTypes NameToGreatWorkObjectType(int greatWorkObjectType);
    // XP2 declaration 0x21f1570
    static GameCore::TourismSourceTypes NameToTourismSourceType(int tourismSourceType);
    // XP2 declaration 0x21f15f0
    static GameCore::MilitaryFormationTypes NameToMilitaryFormationType(int militaryFormationType);
    // XP2 declaration 0x21f1620
    static GameCore::FreePowerSourceTypes NameToFreePowerSourceType(int freePowerSourceType);
    // XP2 declaration 0x21f1680
    static GameCore::ResourceUsageType NameToResourceUsageType(int resourceUsageType);
    // XP2 declaration 0x21f16d0
    static GameCore::DirectionTypes NameToDirectionType(int directionType);
    // XP2 declaration 0x21f1730
    static const char * GreatPersonActionAttachmentTargetTypeToName(const GameCore::GreatPersonActionAttachmentTargetTypes attachmentTargetType);
    // XP2 declaration 0x21f1750
    static bool IsResourceBonus(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f17f0
    static bool IsResourceLuxury(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f1880
    static bool IsResourceStrategic(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f1910
    static bool IsResourceArtifact(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f19a0
    static bool IsResourceLeyline(const GameCore::ResourceTypes resource);
};

} // namespace GameCore::Definition

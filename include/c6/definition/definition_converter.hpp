#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Utility
namespace GameCore::Definition {
class Utility {
public:
    // XP2 declaration 0x21f10f0  stock definition
    static GameCore::BeliefClassTypes NameToBeliefClassType(int beliefClassName);
    // XP2 declaration 0x21f1230  stock definition
    static GameCore::CostProgressionModels NameToCostProgressionModel(int modelName);
    // XP2 declaration 0x21f13e0  stock definition
    static GameCore::GreatWorkSlotTypes NameToGreatWorkSlotType(int greatWorkSlotType);
    // XP2 declaration 0x21f14a0  stock definition
    static GameCore::GreatWorkObjectTypes NameToGreatWorkObjectType(int greatWorkObjectType);
    // XP2 declaration 0x21f16d0  stock definition
    static GameCore::DirectionTypes NameToDirectionType(int directionType);
    // XP2 declaration 0x21f1730  stock definition
    static const char * GreatPersonActionAttachmentTargetTypeToName(const GameCore::GreatPersonActionAttachmentTargetTypes attachmentTargetType);
    // XP2 declaration 0x21f1750  stock definition
    static bool IsResourceBonus(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f1910  stock definition
    static bool IsResourceArtifact(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f19a0
    static bool IsResourceLeyline(const GameCore::ResourceTypes resource);
};
}
#endif // XP2 scaffold

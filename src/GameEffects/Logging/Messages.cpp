// Messages for GameEffects.log about definitions, modifiers and requirements.
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IRequirement.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/Logging/Functions.hpp"

#include <sstream>

namespace GameEffects::Logging {

// Linux XP2 RVA 0x2329600
void TypeNotInTypesTable(const std::string& type) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "<" << type << "> is missing from the Types table.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x2329800
void TypeIsNotExpectedKind(const std::string& type, const std::string& kind) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Expected <" << type << "> to be of kind <" << kind << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x23299b0
void ErrorLoadingModifierDefinitions() {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "There was an error loading modifier definitions.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x2329b20
void LoadedModifierDefinitions(uint count) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Loaded " << count << " modifier definitions.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x2329e40
void ErrorLoadingRequirementDefinitions() {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "There was an error loading Requirement definitions.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x2329fb0
void LoadedRequirementDefinitions(uint count) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Loaded " << count << " Requirement definitions.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232a2d0
void ErrorLoadingRequirementSetDefinitions() {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "There was an error loading RequirementSet definitions.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232a440
void LoadedRequirementSetDefinitions(uint count) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Loaded " << count << " RequirementSet definitions.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232a760
void FailedToCreateRequirement(const RequirementDefinitionReference& definition, const std::string& object,
                               const std::string& reason) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Failed to create Requirement <" << definition->GetId() << "> to <" << object << "> because <" << reason
                << ">.";
        LogWarning(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = definition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232aa50
void FailedToCreateRequirementSet(const RequirementSetDefinitionReference& definition, const std::string& object,
                                  const std::string& reason) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Failed to create RequirementSet <" << definition->GetId() << "> to <" << object << "> because <" << reason
                << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232ac30
void ModifierIsInvalid(const ModifierDefinitionReference& modifierDefinition, const std::string& reason) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "<" << modifierDefinition->GetId() << "> is invalid because <" << reason << ">.";
        LogWarning(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232af00
void FailedToAttachModifier(const ModifierDefinitionReference& modifierDefinition, const std::string& object,
                            const std::string& reason) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Failed to Attach Modifier <" << modifierDefinition->GetId() << "> to <" << object << "> because <" << reason
                << ">.";
        LogWarning(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232b1f0
void AttachingModifier(const std::string& modifier, const ModifierDefinitionReference& modifierDefinition,
                       const std::string& object) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Attaching Modifier <" << modifier << "> to <" << object << ">.";
        LogMessage(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232b4c0
void AttachingModifierWithState(const std::string& modifier, const ModifierDefinitionReference& modifierDefinition,
                                const std::string& object, uint subject_count, bool activated, bool wasActivated) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Attaching Modifier <" << modifier << "> to <" << object << ">. Affecting " << subject_count
                << " objects.  Activated - " << activated << " Was Activated - " << wasActivated;
        LogMessage(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232b9d0
void DetachingModifier(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Detaching Modifier <" << modifier << "> from <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c070
void ApplyingEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Applying effect from <" << modifier << "> to <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c220
void FailedToApplyEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Failed to apply effect from <" << modifier << "> to <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c950
void RemovingEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Removing effect of <" << modifier << "> from <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232cb00
void FailedToRemoveEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Failed to remove effect of <" << modifier << "> from <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232cfd0
void CreatedRequirementSet(const IRequirementSet* requirementSet, const IModifierObject* context, const IModifierObject* subject) {
    if (GetLogPriority() >= LogPriority::Diagnostic) {
        std::stringstream message;
        const std::string contextName = context ? context->ToString() : "null";
        message << "Created Requirement Set <" << requirementSet->ToString() << "> with Context <" << contextName << "> and Subject <"
                << subject->ToString() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232d230
void CreatedRequirement(const IRequirement* requirement, const IModifierObject* context, const IModifierObject* subject) {
    if (GetLogPriority() >= LogPriority::Diagnostic) {
        std::stringstream message;
        const std::string contextName = context ? context->ToString() : "null";
        message << "Created Requirement <" << requirement->ToString() << "> with Context <" << contextName << "> and Subject <"
                << subject->ToString() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232dc60
void DuplicateRequirementDefinition(IRequirementDefinition* a, IRequirementDefinition* b) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Requirement <" << a->GetId() << "> is a duplicate of <" << b->GetId() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232e700
void FailedToBuildFactoryMissingCollection(CollectionTypeId collectionId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Could not build a modifier factory because the collection <";
        message << collectionId;
        message << "> doesn't exist.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232e890
void FailedToBuildFactoryMissingEffect(EffectTypeId effectId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Could not build a modifier factory because the effect <";
        message << effectId;
        message << "> doesn't exist.";
        LogWarning(message.str());
    }
}

} // namespace GameEffects::Logging

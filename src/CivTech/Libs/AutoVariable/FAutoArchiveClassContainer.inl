#pragma once

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include <algorithm>

unsigned int FAutoArchive_CreateClassNameMap();
AutoVariableNameMap* FAutoArchive_GetClassNameMap(unsigned int mapID);

// Linux XP2 RVA 0x2a67e60
template<class ClassType>
FAutoArchiveClassContainerBase<ClassType>::FAutoArchiveClassContainerBase(
    ClassType& owner, const AutoVariableString& typeName, FGameSyncInterface* gameSyncManager)
    : FAutoArchive(typeName, gameSyncManager), m_classInstance(owner) {}

// Linux XP2 RVA 0x2a67470
template<class ClassType>
FAutoArchiveClassContainer<ClassType>::FAutoArchiveClassContainer(
    ClassType& owner, const AutoVariableString& typeName, FGameSyncInterface* gameSyncManager)
    : FAutoArchiveClassContainerBase<ClassType>(owner, typeName, gameSyncManager) {}

// Linux XP2 RVA 0x2a67ec0
template<class ClassType>
const AutoVariableString* FAutoArchiveClassContainerBase<ClassType>::getVariableName(const FAutoVariableBase& var) const {
    auto pos = std::find(this->variables.begin(), this->variables.end(), &var);
    const size_t index = pos - this->variables.begin();
    AutoVariableNameMap* names = getNames();
    if (names) {
        AutoVariableNameMap::const_iterator it = names->find(index);
        if (it != names->end()) return &it->second;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a67f70
template<class ClassType>
void FAutoArchiveClassContainerBase<ClassType>::setVariableName(
    const FAutoVariableBase& var, const AutoVariableString& name) {
    AutoVariableNameMap* names = getNames();
    if (names) {
        const size_t index = std::distance(this->variables.begin(), std::find(this->variables.begin(), this->variables.end(), &var));
        AutoVariableNameMap::const_iterator it = names->find(index);
        if (it == names->end()) (*names)[index] = name;
    }
}

// Linux XP2 RVA 0x2a68060
template<class ClassType>
AutoVariableNameMap* FAutoArchiveClassContainerBase<ClassType>::getNames() const {
    static unsigned int sNameMapID = FAutoArchive_CreateClassNameMap();
    return FAutoArchive_GetClassNameMap(sNameMapID);
}

// Linux XP2 RVA 0x2a68030
template<class ClassType>
AutoVariableString FAutoArchiveClassContainer<ClassType>::debugDump(const FAutoVariableBase&) const {
    return AutoVariableString();
}

// Linux XP2 RVA 0x2a68040
template<class ClassType>
AutoVariableString FAutoArchiveClassContainer<ClassType>::stackTraceRemark(const FAutoVariableBase&) const {
    return AutoVariableString();
}

#pragma once

#include "FAutoArchiveClassContainer.hpp"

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

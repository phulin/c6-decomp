#pragma once
#include "GameEffects/ModifierSystem.hpp"
#include "MSVC2012.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "uint.hpp"
#include "uint64.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierFactory.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Modifiers/DynamicModifierArchive.inl"
#include "GameEffects/Modifiers/DynamicModifierDummy_t.hpp"
#include "GameEffects/SimpleModifierDefinition.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "Serialization/IStream.hpp"
inline int GameEffects::ModifierSystem::GetNextModifierId() const { return m_nextModifierId; }
inline void GameEffects::ModifierSystem::SetNextModifierId(int value) { this->m_nextModifierId = value; }
inline GameEffects::ModifierLibrary & GameEffects::ModifierSystem::GetLibrary() { return m_ModifierLibrary; }
inline void GameEffects::ModifierSystem::ClearAllModifierDefinitions() {
    m_ModifierDefinitions.clear();
}
inline void GameEffects::ModifierSystem::Initialize() {
    m_ModifierLibrary.Initialize();
    m_CollectionOwnerTypeId = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
}

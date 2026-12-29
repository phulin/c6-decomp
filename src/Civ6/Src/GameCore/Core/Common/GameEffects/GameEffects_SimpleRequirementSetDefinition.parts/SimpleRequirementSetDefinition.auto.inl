#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleRequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
inline GameEffects::SimpleRequirementSetDefinition::SimpleRequirementSetDefinition(
    GameEffects::RequirementSetId && id,
    GameEffects::RequirementSetTypeId typeId,
    std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char>>> && requirements)
    : m_Id(std::move(id)), m_TypeId(typeId), m_Requirements(std::move(requirements)) {}

#pragma once
#include "GameEffects/SimpleRequirementSetDefinition.hpp"
#include "GameEffects/Memory/Allocator.inl"
inline GameEffects::SimpleRequirementSetDefinition::SimpleRequirementSetDefinition(
    GameEffects::RequirementSetId && id,
    GameEffects::RequirementSetTypeId typeId,
    std::vector<std::basic_string<char>, GameEffects::Memory::Allocator<std::basic_string<char>>> && requirements)
    : m_Id(std::move(id)), m_TypeId(typeId), m_Requirements(std::move(requirements)) {}
inline GameEffects::SimpleRequirementSetDefinition::~SimpleRequirementSetDefinition() = default;

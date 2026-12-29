#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

// Linux XP2 RVA 0x26a4db0
bool GameCore::Player::Operations::BaseHandler::CanBeInterrupted() const {
    return false;
}

// Linux XP2 RVA 0x2b56010
bool GameCore::Player::Operations::BaseHandler::Deactivate() {
    return true;
}

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b55fc0
BaseHandler::BaseHandler() : m_eOperationType(Types::INVALID), m_ePlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2b55fe0
void BaseHandler::Initialize(PlayerTypes ePlayer, const ParameterMap & kParameters) {
    m_ePlayer = ePlayer;
    m_kParameters = kParameters;
}

// Linux XP2 RVA 0x2b55ff0
void BaseHandler::Initialize(PlayerTypes ePlayer, const Request & kRequest) {
    m_ePlayer = ePlayer;
    m_kParameters = kRequest.GetParameters();
}

// Linux XP2 RVA 0x2b56020
bool BaseHandler::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (pkRequest) {
        pkRequest->m_eType = GetType();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b56040
bool BaseHandler::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x2b56050
bool BaseHandler::Read(::Serialization::IStream & loadFrom) {
    return true;
}

} // namespace GameCore::Player::Operations

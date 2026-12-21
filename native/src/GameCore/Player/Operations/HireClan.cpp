#include "GameCore/Player/Operations/HireClan.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a58b0
HireClan::~HireClan() = default;

// Linux XP2 RVA 0x26a4dc0
HireClan::HireClan() {
    m_eOperationType = Types::TypeHash::HIRE_CLAN;
}

// Linux XP2 RVA 0x26a55d0
bool HireClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x26a5780
bool HireClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x26a5790
bool HireClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}

// Linux XP2 RVA 0x26a57a0
BaseHandler * HireClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_HireClan.cpp",
        305, 51, 0) HireClan();
}

} // namespace GameCore::Player::Operations

#include "GameCore/Player/Operations/InciteClan.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a6230
InciteClan::~InciteClan() = default;

// Linux XP2 RVA 0x26a5960
InciteClan::InciteClan() {
    m_eOperationType = Types::TypeHash::INCITE_CLAN;
}

// Linux XP2 RVA 0x26a5f70
bool InciteClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x26a60e0
bool InciteClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x26a60f0
bool InciteClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}

// Linux XP2 RVA 0x26a6100
BaseHandler * InciteClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_InciteClan.cpp",
        265, 51, 0) InciteClan();
}

} // namespace GameCore::Player::Operations

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/City/Commands/NameCity.cpp.h"

namespace GameCore::City::Commands {

static const int CurrentVersion_GameCore_City_Commands_NameCity = 1;

// Linux XP2 RVA 0x281c2f0
void NameCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281c380
bool NameCity::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_City_Commands_NameCity;
    saveTo << uiModifiers;
    Serialization::operator<<(saveTo, sName);
    return true;
}

// Linux XP2 RVA 0x281c3c0
bool NameCity::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    Serialization::operator>>(loadFrom, sName);
    return true;
}

// Linux XP2 RVA 0x281c490
bool NameCity::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance* pkDistrict, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return true;
}

// Linux XP2 RVA 0x281c4a0
void NameCity::Start(GameCore::City::Instance* pkCity,
                     GameCore::District::Instance* pkDistrict,
                     const GameCore::City::Commands::Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (parameters) {
        const auto& sName = parameters->sName;
        if (pkCity) {
            uint uiDuplicateCount = 0;
            uint uiPrevDuplicateCount = 0;
            auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
            String::BasicU8 attemptStr(sName);
            do {
                uiPrevDuplicateCount = uiDuplicateCount;
                for (const auto& city : player.GetCities()) {
                    const String::BasicU8& sCityName = city.GetName();
                    if (attemptStr != sCityName) continue;
                    attemptStr.Format("%s %d", sName.c_str(), ++uiDuplicateCount);
                    break;

                }
            } while (uiPrevDuplicateCount != uiDuplicateCount);
            pkCity->SetName(attemptStr.c_str());
        }
        BaseHandler::Start(pkCity, pkDistrict, kRequest);
    }
}

// Linux XP2 RVA 0x281c690
SharedParameters::InstanceRef NameCity::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_NameCity.cpp"),
        128, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281c820
bool NameCity::UpdatesEndTurnBlockingState() const {
    return true;
}

// Linux XP2 RVA 0x281c400
bool NameCity::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* name = parameters.FindVariant(0xd98081f5u)) sName = name->GetAs<const char>();
    return true;
}

// Linux XP2 RVA 0x281c440
AutoVariableString NameCity::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u",
        uiModifiers);
    return result;
}

} // namespace GameCore::City::Commands

#include "GameCore/City/Commands/NameCity.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/NameCity.cpp.h"

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281c320
GameCore::City::Commands::NameCity * NameCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.cpp",
        21, 51, 0) NameCity();
}

// Linux XP2 RVA 0x281c2f0
void NameCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281c360
NameCity::NameCity() {
    m_uiCommandTypeHash = Types::NAME_CITY;
}

// Linux XP2 RVA 0x281c380
bool NameCity::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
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
                    if (attemptStr == sCityName) {
                        attemptStr.Format("%s %d", sName.c_str(), ++uiDuplicateCount);
                        break;
                    }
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.cpp",
        128, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281c820
bool NameCity::UpdatesEndTurnBlockingState() const {
    return true;
}

// Linux XP2 RVA 0x281c830
NameCity::ClassParameters* NameCity::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281c840
const NameCity::ClassParameters* NameCity::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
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

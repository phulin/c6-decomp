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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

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
        if (pkCity) {
            const auto& requestedName = parameters->sName;
            auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
            String::BasicU8 name(requestedName);
            int suffix = 0;
            for (;;) {
                int nextSuffix = suffix;
                const auto& cities = player.GetCities();
                auto city = cities.begin();
                const auto end = cities.end();
                while (city != end) {
                    {
                        String::BasicU8 cityName((*city).GetName());
                        if (name == cityName) {
                            nextSuffix = suffix + 1;
                            name.Format("%s %d", requestedName.c_str(), nextSuffix);
                            break;
                        }
                    }
                    ++city;
                }
                if (suffix == nextSuffix) break;
                suffix = nextSuffix;
            }
            pkCity->SetName(name.c_str());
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

} // namespace GameCore::City::Commands

#include "GameCore/City/Commands/NameCity.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::City::Commands {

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

// Linux XP2 RVA 0x281c490
bool NameCity::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance* pkDistrict, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return true;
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

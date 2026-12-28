#pragma once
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
namespace GameCore::City::Commands {
inline GameCore::City::Commands::NameCity * NameCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.cpp",
        21, 51, 0) NameCity();
}
}
namespace GameCore::City::Commands {
inline NameCity::NameCity() {
    m_uiCommandTypeHash = Types::NAME_CITY;
}
}
namespace GameCore::City::Commands {
inline NameCity::ClassParameters* NameCity::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const NameCity::ClassParameters* NameCity::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

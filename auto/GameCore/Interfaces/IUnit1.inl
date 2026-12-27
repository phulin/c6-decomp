#pragma once
#include "GameCore/Interfaces/IUnit1.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Interfaces/IUnitExperience1.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "GameCore/Unit/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "lua_State.hpp"
namespace GameCore::Interfaces {
inline IUnit1::~IUnit1() = default;
}
namespace GameCore::Interfaces {
inline ::Types::GUID IUnit1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2ae7465d, 0x80c6, 0x48f9,
            {0x97, 0xc9, 0xc5, 0x43, 0x85, 0x90, 0x32, 0x93}};
    return id;
}
}

#pragma once
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
#include "Types/Vector.inl"
namespace GameCore::Messages {
inline const char * CivicsCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CivicsCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h",
                41, 51, 0) CivicsCommand();
}
}

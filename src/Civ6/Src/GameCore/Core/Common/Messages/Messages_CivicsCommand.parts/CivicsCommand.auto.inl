#pragma once
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Messages {
inline const char * CivicsCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CivicsCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_CivicsCommand.h"),
                41, 51, 0) CivicsCommand();
}
}

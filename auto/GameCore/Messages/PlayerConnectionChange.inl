#pragma once
#include "GameCore/Messages/PlayerConnectionChange.hpp"
#include "Platform/String.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Data/VariantKey.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/SlotStatus.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
namespace GameCore::Messages {
inline void PlayerConnectionChange::TriggerAIUpdate() const {
    if (GameCore::Game::Processor::IsNewTurn()) {
        return;
    }
    GameCore::Game::GetInstance().Update();
}
}
namespace GameCore::Messages {
inline const char * PlayerConnectionChange::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerConnectionChange::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h",
                30, 51, 0) PlayerConnectionChange();
}
}

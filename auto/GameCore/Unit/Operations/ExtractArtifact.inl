#pragma once
#include "GameCore/Unit/Operations/ExtractArtifact.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline ExtractArtifact * ExtractArtifact::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.cpp",
        41, 51, 0) ExtractArtifact();
}
}
namespace GameCore::Unit::Operations {
inline ExtractArtifact::ExtractArtifact() {
    m_uiOperationTypeHash = GetOperationHash();
}
}

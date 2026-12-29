#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
namespace GameCore::Definition {
inline bool Utility::IsResourceLeyline(const ResourceTypes resource) {
    static const auto ARTIFACT_LEYLINE = Utilities::MakeHash("RESOURCECLASS_LEY_LINE");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == ARTIFACT_LEYLINE;
}
}

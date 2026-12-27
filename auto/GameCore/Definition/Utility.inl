#pragma once
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Definition {
inline bool Utility::IsResourceLeyline(const ResourceTypes resource) {
    static const auto ARTIFACT_LEYLINE = Utilities::MakeHash("RESOURCECLASS_LEY_LINE");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == ARTIFACT_LEYLINE;
}
}

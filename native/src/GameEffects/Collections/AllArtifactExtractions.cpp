#include "GameEffects/Collections/AllArtifactExtractions.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e040
const char * AllArtifactExtractions::GetTypeName() { return "COLLECTION_ALL_ARTIFACT_EXTRACTIONS"; }

// Linux XP2 RVA 0x233e050
void AllArtifactExtractions::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

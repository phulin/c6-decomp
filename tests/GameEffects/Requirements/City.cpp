#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityTransferTypeMatches.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <cassert>
#include <string_view>

using namespace GameEffects;
using namespace std::literals;

int main() {
    TypeInfo transfer;
    Requirements::CityTransferTypeMatches::GetTypeInfo(transfer);
    assert(transfer.GetArguments().size() == 1);
    const auto* key = transfer.GetArguments().front().GetName();
    assert(key == "TransferType"sv);
    using Transfer = GameCore::CityTransferTypes;
    for (const auto& entry : {std::pair<const char*, Transfer>{"BY_COMBAT", Transfer::BY_COMBAT},
                             {"BY_GIFT", Transfer::BY_GIFT}, {"BY_LIBERATION", Transfer::BY_LIBERATION},
                             {"BY_CULTURAL_IDENTITY", Transfer::BY_CULTURAL_IDENTITY},
                             {"BY_SETTLER", Transfer::BY_SETTLER}}) {
        ArgumentList arguments{{key, entry.first}};
        ArgumentProcessor processor(arguments, {});
        const auto value = processor.GetStringValue("TransferType", "");
        assert(GameCore::Utilities::MakeHash(value.c_str()) == static_cast<unsigned>(entry.second));
    }

    TypeInfo district;
    Requirements::CityHasDistrict::GetTypeInfo(district);
    const auto& args = district.GetArguments();
    assert(args.size() == 3);
    assert(args[0].GetName() == "DistrictType"sv && args[0].GetDatabaseKind() == "KIND_DISTRICT"sv);
    assert(args[1].GetName() == "ExactMatch"sv && args[1].GetDefaultValue() == "false"sv);
    assert(args[2].GetName() == "MustBeFunctioning"sv && args[2].GetDefaultValue() == "true"sv);
}

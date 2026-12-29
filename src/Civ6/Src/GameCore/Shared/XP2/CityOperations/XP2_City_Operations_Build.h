#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::City::Operations { struct Request; }

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

namespace GameCore::City::Operations::XP2 {

class Build : public GameCore::City::Operations::Build {
public:
    // XP2 declaration 0x2824300
    static void Register();
    // XP2 declaration 0x2824330
    static GameCore::City::Operations::XP2::Build * Create();
    // XP2 declaration 0x28243a0
    Build();
    // XP2 declaration 0x28244f0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::City::Operations::Operation & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x28243c0
    virtual void Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kOperation);
};

} // namespace GameCore::City::Operations::XP2

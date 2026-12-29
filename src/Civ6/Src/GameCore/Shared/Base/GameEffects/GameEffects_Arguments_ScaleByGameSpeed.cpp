#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/ArgumentFunctions.cpp.h"

// The functions a modifier argument can name. Each registers itself on startup.
namespace {

using GameEffects::ArgumentNumeric;
using GameEffects::ArgumentString;
using GameEffects::ModifierObjectReference;

class ScaleByGameSpeedFunction : public GameEffects::ArgumentFunction {
public:
    // Linux XP2 RVA 0x23f8ba0
    const char* GetTypeName() const override { return "ScaleByGameSpeed"; }

    // Linux XP2 RVA 0x23f8bb0
    bool DependsOnOwner() const override { return false; }

    // Linux XP2 RVA 0x23f8bc0
    bool Apply(const ArgumentNumeric& input, const ArgumentString&, const ArgumentString&, ArgumentNumeric& output,
               const ModifierObjectReference&) const override {
        output = GameCore::Rules::Economic::Get().AdjustForGameSpeed(input);
        return true;
    }
};

ScaleByGameSpeedFunction gs;

} // namespace

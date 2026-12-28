#if AU < 3
#include "Data/KeyedTypedVariant.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/AI/ResolutionBestOption.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/AI/ResolutionAnalysis.inl"
#include "auto/GameCore/AI/ResolutionAnalyzer.inl"
#include "auto/Platform/Job.inl"
#include "auto/Platform/JobID.inl"
#endif
#if AU < 4
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceCultureAI.inl"
#include "auto/GameCore/AI/CultureAi.inl"
#endif

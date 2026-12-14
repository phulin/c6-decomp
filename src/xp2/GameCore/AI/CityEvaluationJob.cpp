#include "xp2/GameCore/AI/CityEvaluationJob.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fd3bb0
CityEvaluationJob::CityEvaluationJob() {
    /* XP2 assembly
    0x1fd3bb0: push   rbx
    0x1fd3bb1: mov    rbx,rdi
    0x1fd3bb4: call   1f4b010 <Platform::Job::Job()@plt>
    0x1fd3bb9: mov    rax,QWORD PTR [rip+0x1b4d3c0]        # 3b20f80 <vtable for GameCore::AI::CityEvaluationJob+0x11d450>
    0x1fd3bc0: add    rax,0x10
    0x1fd3bc4: mov    QWORD PTR [rbx],rax
    0x1fd3bc7: mov    QWORD PTR [rbx+0x28],0x0
    0x1fd3bcf: mov    BYTE PTR [rbx+0x30],0x0
    0x1fd3bd3: pop    rbx
    0x1fd3bd4: ret
    */
    xp2::unimplemented(0x1fd3bb0);
}

// XP2 pending 0x1fd3be0
void CityEvaluationJob::Initialize(xp2::Type<"Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> >"> & evaluations) {
    /* XP2 assembly
    0x1fd3be0: mov    QWORD PTR [rdi+0x28],rsi
    0x1fd3be4: ret
    */
    xp2::unimplemented(0x1fd3be0);
}

// XP2 pending 0x1fe6ae0
CityEvaluationJob::~CityEvaluationJob() {
    /* XP2 assembly
    0x1fe6ae0: push   rbx
    0x1fe6ae1: mov    rbx,rdi
    0x1fe6ae4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x1fe6ae9: mov    rdi,rbx
    0x1fe6aec: pop    rbx
    0x1fe6aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x1fe6ae0);
}

} // namespace xp2::GameCore::AI

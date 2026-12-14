#pragma once

namespace fastdelegate {

namespace detail { class GenericClass; }

// XP2 DWARF 0x070b65fe and 0x070b6368.
class DelegateMemento {
    using GenericMemFuncType = void (detail::GenericClass::*)();
    detail::GenericClass* m_pthis;
    GenericMemFuncType m_pFunction;
};

namespace detail {
template<class GenericMemFunc, class StaticFuncPtr, class UnvoidStaticFuncPtr>
class ClosurePtr : public DelegateMemento {};

template<class RetType, class... Params>
using DelegateClosure = ClosurePtr<RetType (GenericClass::*)(Params...),
                                   RetType (*)(Params...), RetType (*)(Params...)>;
}

template<class Param1, class RetType>
class FastDelegate1 {
    detail::DelegateClosure<RetType, Param1> m_Closure;
};

template<class Param1, class Param2, class RetType>
class FastDelegate2 {
    detail::DelegateClosure<RetType, Param1, Param2> m_Closure;
};

template<class Param1, class Param2, class Param3, class Param4, class RetType>
class FastDelegate4 {
    detail::DelegateClosure<RetType, Param1, Param2, Param3, Param4> m_Closure;
};

template<class Param1, class Param2, class Param3, class Param4, class Param5, class RetType>
class FastDelegate5 {
    detail::DelegateClosure<RetType, Param1, Param2, Param3, Param4, Param5> m_Closure;
};

} // namespace fastdelegate

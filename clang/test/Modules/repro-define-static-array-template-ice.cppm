module;
#include <meta>
export module T;

struct A
{
};

template <typename T> struct IdDefinition
{
  static consteval auto foo() { return std::define_static_array(std::vector<A>{{}}); }
  inline static constexpr auto B = foo();
};

IdDefinition<A> a{};

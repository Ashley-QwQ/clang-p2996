// Cross-translation-unit regression reproducer; intentionally no import std.
// Exercise the debug-info path that evaluates inline static constexpr members
// while completing the class type in CodeGen.
// RUN: rm -rf %t && mkdir -p %t
// RUN: split-file %s %t
// RUN: %clangxx -g -std=c++2c -freflection -fparameter-reflection -fexpansion-statements -nostdinc++ -isystem %S/../../../build/libcxx-regression/include/c++/v1 -isystem %S/../../../libcxx/include -x c++-module --precompile %t/T.cppm -o %t/T.pcm
// RUN: %clangxx -g -std=c++2c -freflection -fparameter-reflection -fexpansion-statements -nostdinc++ -isystem %S/../../../build/libcxx-regression/include/c++/v1 -isystem %S/../../../libcxx/include -c %t/T.cppm -fmodule-file=T=%t/T.pcm -o %t/T.o
// RUN: %clangxx -g -std=c++2c -freflection -fparameter-reflection -fexpansion-statements -nostdinc++ -isystem %S/../../../build/libcxx-regression/include/c++/v1 -isystem %S/../../../libcxx/include -c %t/Use.cpp -fmodule-file=T=%t/T.pcm -o %t/Use.o
// RUN: %clangxx %t/T.o %t/Use.o -L%S/../../../build/libcxx-regression/libcxx/test-suite-install/lib -Wl,-rpath,%S/../../../build/libcxx-regression/libcxx/test-suite-install/lib -lc++ -o %t/module-link
// RUN: %t/module-link

//--- T.cppm
module;
#include <stddef.h>
#include <string.h>
// The regression libc++ headers use using_if_exists for the global C
// declaration. Make the C library declaration explicit in this test TU.
extern "C" void *memcpy(void *, const void *, size_t);
#include <meta>
export module T;

export struct A
{
};

export template <typename T> struct IdDefinition
{
  static consteval auto foo() { return std::define_static_array(std::vector<A>{{}}); }
  inline static constexpr auto B = foo();
};

IdDefinition<A> a{};

//--- Use.cpp
import T;

int main()
{
  return IdDefinition<A>::B.size() == 1 ? 0 : 1;
}

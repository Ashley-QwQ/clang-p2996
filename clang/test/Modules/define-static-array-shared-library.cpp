// RUN: rm -rf %t && mkdir -p %t
// RUN: split-file %s %t
// RUN: %clangxx -std=c++2c -freflection -fexpansion-statements -fPIC -nostdinc++ -isystem %S/../../../build/libcxx-regression/include/c++/v1 -isystem %S/../../../libcxx/include -x c++-module --precompile %t/A.cppm -o %t/A.pcm
// RUN: %clangxx -std=c++2c -freflection -fexpansion-statements -fPIC -nostdinc++ -isystem %S/../../../build/libcxx-regression/include/c++/v1 -isystem %S/../../../libcxx/include -c %t/A.cppm -fmodule-file=A=%t/A.pcm -o %t/A.o
// RUN: %clangxx -std=c++2c -freflection -fexpansion-statements -fPIC -nostdinc++ -isystem %S/../../../build/libcxx-regression/include/c++/v1 -isystem %S/../../../libcxx/include -c %t/main.cpp -fmodule-file=A=%t/A.pcm -o %t/main.o
// RUN: %clangxx -shared -Wl,--no-undefined %t/A.o %t/main.o -L%S/../../../build/libcxx-regression/libcxx/test-suite-install/lib -Wl,-rpath,%S/../../../build/libcxx-regression/libcxx/test-suite-install/lib -lc++ -o %t/libA.so

// Reproduce the module-interface/importing-translation-unit layout and link
// it as a shared library. Keep define_static_array in the const member
// function and retain the constexpr span declaration.

//--- A.cppm
module;
#include <stddef.h>
#include <string.h>
// Match the C declarations needed by the regression libc++ headers.
extern "C" void *memcpy(void *, const void *, size_t);
#include <meta>
export module A;

export struct A {
  int foo() const {
    constexpr std::span<const std::meta::info> Definitions =
        std::define_static_array(std::vector<std::meta::info>{^^int});
    int Count = 0;
    template for (constexpr auto D : Definitions) {
      ++Count;
    }
    return Count;
  }
};

//--- main.cpp
import A;
int main() {
  A value;
  return value.foo() != 1;
}

// RUN: rm -rf %t && mkdir -p %t
// RUN: split-file %s %t
// RUN: %clangxx -std=c++2c %t/NoModule.cpp -o %t/no-module
// RUN: %t/no-module
// RUN: %clangxx -std=c++2c -x c++-module --precompile %t/M.cppm -o %t/M.pcm
// RUN: %clangxx -std=c++2c -c %t/M.cppm -fmodule-file=M=%t/M.pcm -o %t/M.o
// RUN: %clangxx -std=c++2c -c %t/Use.cpp -fmodule-file=M=%t/M.pcm -o %t/Use.o
// RUN: %clangxx %t/M.o %t/Use.o -o %t/module-link
// RUN: %t/module-link

// Model the actual value type passed to libc++'s FixedArray by
// define_static_array: a range of member pointers, not std::meta::info.
// This keeps the test focused on the variable-template specialization whose
// mangled name contains member-pointer NTTPs.

//--- NoModule.cpp
template <typename T, T... Vals>
inline constexpr T FixedArray[sizeof...(Vals)] = {Vals...};

struct S {
  int first;
  int second;
};

using member_ptr = int S::*;
auto get_members() {
  return &FixedArray<member_ptr, &S::first, &S::second>[0];
}

int main() {
  S value{17, 25};
  return value.*get_members()[0] == 17 &&
                 value.*get_members()[1] == 25
             ? 0
             : 1;
}

//--- M.cppm
export module M;

export struct S {
  int first;
  int second;
};

export using member_ptr = int S::*;

export template <typename T, T... Vals>
inline constexpr T FixedArray[sizeof...(Vals)] = {Vals...};

//--- Use.cpp
import M;

auto get_members() {
  return &FixedArray<member_ptr, &S::first, &S::second>[0];
}

auto get_scalar_values() {
  return &FixedArray<int, 17, 25>[0];
}

int main() {
  S value{17, 25};
  return value.*get_members()[0] == 17 &&
                 value.*get_members()[1] == 25 &&
                 get_scalar_values()[1] == 25
             ? 0
             : 1;
}

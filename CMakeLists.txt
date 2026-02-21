# CMakeList.txt : CMake project for Benchmark, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.14)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("MatrixMultiplication")

# Add source to this project's executable.
add_executable (MatrixMultiplication   "Int_IJK_Square.cpp" "Int_IKJ_Square.cpp" "Int_KIJ_Square.cpp"     "Int_IJK_Square.h" "Int_IKJ_Square.h" "Int_KIJ_Square.h" "FillMatInt.h" "FillMatInt.cpp" "benchmark.cpp" "Int_IKJ_Square_Blocked.cpp" "Int_IKJ_Square_Blocked.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET MatrixMultiplication PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.

include(FetchContent)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  googlebenchmark
  GIT_REPOSITORY https://github.com/google/benchmark.git
  GIT_TAG v1.8.3
)

FetchContent_MakeAvailable(googlebenchmark)

target_link_libraries(MatrixMultiplication PRIVATE benchmark::benchmark benchmark::benchmark_main)
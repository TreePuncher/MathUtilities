
find_path(SIMDE_INCLUDE_DIRS "simde/arm/neon.h")
include(CheckIPOSupported)

add_executable (MathUtilities "MathUtilities.cpp" "MathUtilities.hpp" "BuildSettings.hpp" "MathTests.cpp")
target_include_directories(MathUtilities PRIVATE ${SIMDE_INCLUDE_DIRS})

target_compile_options(MathUtilities PRIVATE "$<$<CONFIG:Release>:/Zi>")
target_link_options(MathUtilities PRIVATE "$<$<CONFIG:Release>:/DEBUG>")
target_link_options(MathUtilities PRIVATE "$<$<CONFIG:Release>:/OPT:REF>")
target_link_options(MathUtilities PRIVATE "$<$<CONFIG:Release>:/OPT:ICF>")
#set_property(TARGET MathUtilities PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)

if (MSVC)
    target_compile_options(MathUtilities PRIVATE /arch:AVX2)
else ()
    target_compile_options(MathUtilities PRIVATE -mavx2)
endif ()

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET MathUtilities PROPERTY CXX_STANDARD 23)
endif()
